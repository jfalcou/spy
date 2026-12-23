##======================================================================================================================
##  SPDX-FileCopyrightText: SPY Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## cmake-format and cmake-lint settings for the copacabana projects

with section("parse"):
  additional_commands = {
      "cpmaddpackage": {
          "pargs": {"nargs": "*"},
          "kwargs": {
              "NAME": 1,
              "VERSION": 1,
              "GIT_TAG": 1,
              "GIT_REPOSITORY": 1,
              "GITHUB_REPOSITORY": 1,
              "GITLAB_REPOSITORY": 1,
              "BITBUCKET_REPOSITORY": 1,
              "SOURCE_DIR": 1,
              "SOURCE_SUBDIR": 1,
              "DOWNLOAD_ONLY": 1,
              "DOWNLOAD_COMMAND": 1,
              "FIND_PACKAGE_ARGUMENTS": 1,
              "NO_CACHE": 1,
              "SYSTEM": 1,
              "GIT_SHALLOW": 1,
              "EXCLUDE_FROM_ALL": 1,
              "CUSTOM_CACHE_KEY": 1,
              "URL": 1,
              "URL_HASH": 1,
              "OPTIONS": "*",
              "PATCHES": "*",
          },
      }
  }
  additional_commands["cpmfindpackage"] = additional_commands["cpmaddpackage"]

  additional_commands["cpmdeclarepackage"] = additional_commands["cpmaddpackage"]

  additional_commands["copa_add_option"] = {"pargs": {"nargs": "*"}, "kwargs": {"LABEL": 1}}
  additional_commands["copa_glob_failure_unit"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"RELATIVE": 1, "PATTERN": 1, "INTERFACE": 1}}
  additional_commands["copa_glob_unit"] = {"pargs": {"nargs": "*", "flags": ["QUIET", "IMPLICIT"]}, "kwargs": {"RELATIVE": 1, "PATTERN": 1, "INTERFACE": 1, "PCH": 1, "EXTENSION": 1, "DESTINATION": 1, "TARGET": 1, "DEPENDENCIES": "*", "EXTERNALS": "*", "PROPERTIES": "*"}}
  additional_commands["copa_make_failure_unit"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"FILE": 1, "INTERFACE": 1, "ROOT": 1, "NAME": 1}}
  additional_commands["copa_make_single_unit"] = {"pargs": {"nargs": "*"}, "kwargs": {"NAME": 1, "INTERFACE": 1, "EXTENSION": 1, "ROOT": 1, "DESTINATION": 1, "PCH": 1, "TARGET": 1, "DEPENDENCIES": "*", "FILES": "*", "EXTERNALS": "*", "PROPERTIES": "*"}}
  additional_commands["copa_make_unit"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"INTERFACE": 1, "EXTENSION": 1, "ROOT": 1, "DESTINATION": 1, "PCH": 1, "IMPLICIT": 1, "TARGET": 1, "DEPENDENCIES": "*", "FILES": "*", "EXTERNALS": "*", "PROPERTIES": "*"}}
  additional_commands["copa_project_version"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"MAJOR": 1, "MINOR": 1, "PATCH": 1, "REPOSITORY": 1}}
  additional_commands["copa_sanitizer_flags"] = {"pargs": {"nargs": "*", "flags": ["ENABLE_ASAN", "ENABLE_UBSAN", "ENABLE_TSAN", "ENABLE_MSAN"]}}
  additional_commands["copa_setup_compile_cost"] = {"pargs": {"nargs": "*"}, "kwargs": {"PREFIX": 1, "DEPENDS": 1, "EXCLUDE": 1, "BASELINE": 1}}
  additional_commands["copa_setup_coverage"] = {"pargs": {"nargs": "*"}, "kwargs": {"PREFIX": 1, "FILTER": 1, "DEPENDS": 1}}
  additional_commands["copa_setup_cpack"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"VENDOR": 1, "DESCRIPTION": 1, "LICENSE_FILE": 1, "MAINTAINER": 1, "DEB_DEPENDENCIES": "*", "RPM_DEPENDENCIES": "*"}}
  additional_commands["copa_setup_doxygen"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"SOURCE": 1, "DESTINATION": 1, "TARGET": 1, "GODBOLT_COMPILER": 1, "GODBOLT_OPTIONS": 1, "COLOR_HUE": 1, "COLOR_SATURATION": 1, "COLOR_LIGHTNESS": 1, "COLOR_GAMMA": 1, "GODBOLT_LIBRARIES": "*", "TAGFILES": "*", "HIDDEN_NAMESPACES": "*"}}
  additional_commands["copa_setup_install"] = {"pargs": {"nargs": "*"}, "kwargs": {"LIBRARY": 1, "NAMESPACE": 1, "COMPATIBILITY": 1, "CONFIG": 1, "DESTINATION": 1, "ARCH_INDEPENDENT": 1, "LIB": "*", "INCLUDE": "*", "DOC": "*", "FEATURES": "*"}}
  additional_commands["copa_setup_pch"] = {"pargs": {"nargs": "*", "flags": ["AUTONOMOUS"]}, "kwargs": {"TARGET": 1, "INTERFACES": "*", "HEADERS": "*", "PROPERTIES": "*"}}
  additional_commands["copa_setup_precommit_hooks"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}}
  additional_commands["copa_setup_sanitizers"] = {"pargs": {"nargs": "*", "flags": ["ENABLE_ASAN", "ENABLE_UBSAN", "ENABLE_TSAN", "ENABLE_MSAN"]}}
  additional_commands["copa_setup_standalone"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}, "kwargs": {"SOURCE": 1, "DESTINATION": 1, "FILE": 1, "ROOT": 1, "TARGET": 1, "OUTPUT": 1}}
  additional_commands["copa_setup_time_trace"] = {"pargs": {"nargs": "*"}, "kwargs": {"PREFIX": 1, "DEPENDS": 1, "SCAN": 1}}
  additional_commands["copa_show_options"] = {"pargs": {"nargs": "*", "flags": ["QUIET"]}}

with section("format"):
  command_case = "unchanged"

  max_subgroups_hwrap = 3

  line_width = 120
  tab_size = 2

with section("markup"):
  enable_markup = False
  canonicalize_hashrulers = False

with section("lint"):
  function_pattern = "[a-z_][0-9a-z_]*"
  macro_pattern = "[a-z_][0-9a-z_]*"

  local_var_pattern = "[A-Za-z_][0-9A-Za-z_]*"
  argument_var_pattern = "[A-Za-z_][0-9A-Za-z_]*"
