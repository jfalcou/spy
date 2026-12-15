#!/usr/bin/env python3
##======================================================================================================================
##  SPY - C++ Information Broker
##  Copyright : SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
"""Compile the rows of .github/matrices/godbolt.yml on Compiler Explorer, with the headers of the working tree.

    python3 .github/scripts/godbolt.py [text]

With a text, only the rows whose name contains it are compiled. Each row is "passed", "failed", or "not checked" when
Compiler Explorer gives no answer or no longer has the compiler. After a row without an answer, the next ones are not
sent. The exit code is 1 if a row failed, and 0 otherwise.
"""
import json
import os
import pathlib
import re
import sys
import time
import urllib.error
import urllib.request

import yaml

ROOT = pathlib.Path(__file__).resolve().parents[2]
API = "https://godbolt.org/api/compiler"
TIMEOUT = 120
DELAYS = (5, 30, 60)
ANNOTATED_LINES = 20
ANSI = re.compile(r"\x1b\[[0-9;]*[mK]")


class NoAnswer(Exception):
    """The service is unreachable, or refuses the request."""


def headers():
    include = ROOT / "include"
    return [{"filename": path.relative_to(include).as_posix(), "contents": path.read_text(encoding="utf-8")}
            for path in sorted(include.rglob("*.hpp"))]


def post(url, body):
    """Return the answer as JSON, after a few attempts."""
    request = urllib.request.Request(url, json.dumps(body).encode(),
                                     {"Content-Type": "application/json", "Accept": "application/json"})
    reason = ""
    for delay in (0, *DELAYS):
        time.sleep(delay)
        try:
            with urllib.request.urlopen(request, timeout=TIMEOUT) as answer:
                return json.load(answer)
        except urllib.error.HTTPError as error:
            reason = f"HTTP {error.code}"
            if error.code != 429 and error.code < 500:
                break
        except (OSError, ValueError) as error:
            reason = str(error) or type(error).__name__
    raise NoAnswer(reason)


def check(row, files):
    """Return the status of a row and its diagnostics."""
    source = ROOT / "test" / "godbolt" / f"{row['file']}.cpp"
    answer = post(f"{API}/{row['compiler']}/compile", {
        "source": source.read_text(encoding="utf-8"),
        "files": files + [{"filename": name, "contents": ""} for name in row.get("empty", [])],
        "options": {
            "userArguments": f"{row['options']} -I.",
            "compilerOptions": {"skipAsm": True},
            "filters": {"execute": False},
        },
    })
    text = ANSI.sub("", "\n".join(line["text"] for line in answer["stderr"] + answer["stdout"]))
    if answer["code"] < 0 or answer["timedOut"]:
        return "not checked", text or "timed out"
    return ("failed" if answer["code"] else "passed"), text


def escape(text, separators=""):
    """Escape a value of a workflow command as @actions/core does, with ':' and ',' for a property."""
    for character in "%\r\n" + separators:
        text = text.replace(character, f"%{ord(character):02X}")
    return text


def report(results):
    """Write the annotations and the summary of the job on GitHub, with the diagnostics of each row not passed."""
    if "GITHUB_STEP_SUMMARY" not in os.environ:
        return
    with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as summary:
        summary.write("| Row | File | Result |\n|---|---|---|\n")
        for row, status, _ in results:
            summary.write(f"| {row['name']} | {row['file']} | {status} |\n")
        for row, status, diagnostics in results:
            if status == "passed":
                continue
            level = "error" if status == "failed" else "warning"
            title = escape(f"Compiler Explorer, {row['name']}: {status}", ":,")
            message = escape("\n".join(diagnostics.splitlines()[:ANNOTATED_LINES]))
            print(f"::{level} title={title}::{message}")
            summary.write(f"\n<details><summary>{row['name']}: {status}</summary>\n\n")
            summary.write(f"````\n{diagnostics}\n````\n\n</details>\n")


def main():
    text = sys.argv[1] if len(sys.argv) > 1 else ""
    matrix = ROOT / ".github" / "matrices" / "godbolt.yml"
    rows = [row for row in yaml.safe_load(matrix.read_text(encoding="utf-8"))["rows"] if text in row["name"]]
    if not rows:
        sys.exit(f"godbolt.py: no row contains {text!r}")

    files, results, reason = headers(), [], ""
    for row in rows:
        status, diagnostics = "not checked", reason
        if not reason:
            try:
                status, diagnostics = check(row, files)
            except NoAnswer as error:
                diagnostics = reason = str(error)
        results.append((row, status, diagnostics))
        print(f"{status:<12} {row['name']:<18} {row['file']}", flush=True)
        if status != "passed":
            print(diagnostics, flush=True)
    report(results)
    return int(any(status == "failed" for _, status, _ in results))


if __name__ == "__main__":
    sys.exit(main())
