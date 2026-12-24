cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

# MSVC runtime library flags are selected by an abstraction
cmake_policy(SET CMP0091 NEW)

# Reproducible configure: pin locale/timezone/hash seed for every rebrew
# invocation CMake spawns (source selection, ordering, native timestamps).
# Clock-capable runners receive the reference PE time at link.
set(ENV{LC_ALL} "C")
set(ENV{TZ} "UTC")
set(ENV{PYTHONHASHSEED} "0")
# CMake identifies the compiler before it installs the untimed launcher.
set(_rebrew_configure_epoch "$ENV{SOURCE_DATE_EPOCH}")
unset(ENV{SOURCE_DATE_EPOCH})
project(rebrew C)
set(ENV{SOURCE_DATE_EPOCH} "${_rebrew_configure_epoch}")

# Default epoch for steps that support SOURCE_DATE_EPOCH.
if(NOT DEFINED ENV{SOURCE_DATE_EPOCH} OR "$ENV{SOURCE_DATE_EPOCH}" STREQUAL "")
  set(ENV{SOURCE_DATE_EPOCH} "0")
elseif(NOT "$ENV{SOURCE_DATE_EPOCH}" MATCHES "^[0-9]+$")
  message(FATAL_ERROR "SOURCE_DATE_EPOCH must be a non-negative integer, got '$ENV{SOURCE_DATE_EPOCH}'")
endif()

include("${PROJECT_SOURCE_DIR}/cmake/verify-sdk-inputs.cmake")

include(CheckCSourceCompiles)
include(CMakePushCheckState)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Shipped mode is Release: CMAKE_C_FLAGS_RELEASE carries no optimization of
# its own; per-function /O2 resolves from metadata. Default an unconfigured
# tree to Release so plain `cmake --build build` cannot silently produce the
# Makefile generator's empty-config build with no visible sign.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Release)
endif()

# Watch membership here; metadata still selects each target's sources.
file(GLOB_RECURSE rebrew_sources CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/src/*.c"
  "${PROJECT_SOURCE_DIR}/src/*.h")
list(SORT rebrew_sources)
file(GLOB_RECURSE _REBREW_LIBRARY_INPUTS CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/src/*.toml"
  "${PROJECT_SOURCE_DIR}/references/*.toml"
  "${PROJECT_SOURCE_DIR}/stubs/*.toml")
list(FILTER _REBREW_LIBRARY_INPUTS INCLUDE REGEX "/rebrew-libraries(\\.toml|\\.d/[^/]+\\.toml)$")
list(SORT _REBREW_LIBRARY_INPUTS)
file(GLOB _REBREW_ROOT_LIBRARY_INPUTS CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/rebrew-libraries.toml"
  "${PROJECT_SOURCE_DIR}/rebrew-libraries.d/*.toml")
list(SORT _REBREW_ROOT_LIBRARY_INPUTS)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  ${_REBREW_LIBRARY_INPUTS} ${_REBREW_ROOT_LIBRARY_INPUTS})

# Record the build environment (buildinfo): toolchain versions and the
# pinned inputs, so a rebuild can be attempted faithfully. Deterministic:
# sorted paths, no timestamps, no hostnames.
file(RELATIVE_PATH _rebrew_rel_compiler "${PROJECT_SOURCE_DIR}" "${CMAKE_C_COMPILER}")
set(_rebrew_buildinfo "")
string(APPEND _rebrew_buildinfo "cmake=${CMAKE_VERSION}\n")
string(APPEND _rebrew_buildinfo "system=${CMAKE_SYSTEM_NAME}/${CMAKE_SYSTEM_PROCESSOR}\n")
string(APPEND _rebrew_buildinfo "build_type=${CMAKE_BUILD_TYPE}\n")
string(APPEND _rebrew_buildinfo "compiler=${_rebrew_rel_compiler}\n")
string(APPEND _rebrew_buildinfo "compiler_version=${CMAKE_C_COMPILER_VERSION}\n")
string(APPEND _rebrew_buildinfo "generator=${CMAKE_GENERATOR}\n")
# Host formatter version: recorded before the >=18 target gate near the
# end of this file, so a rebuild on another host can see why formatting
# differed. Empty when clang-format is absent or unparseable, mirroring
# the rebrew= line below.
set(_rebrew_clang_format_version "")
find_program(_rebrew_clang_format NAMES clang-format)
if(_rebrew_clang_format)
  execute_process(
    COMMAND "${_rebrew_clang_format}" --version
    OUTPUT_VARIABLE _rebrew_clang_format_output
    RESULT_VARIABLE _rebrew_clang_format_rc)
  if(_rebrew_clang_format_rc EQUAL 0 AND _rebrew_clang_format_output MATCHES "version ([0-9\\.]+)")
    set(_rebrew_clang_format_version "${CMAKE_MATCH_1}")
  endif()
endif()
string(APPEND _rebrew_buildinfo "clang_format=${_rebrew_clang_format_version}\n")
string(APPEND _rebrew_buildinfo "pe_runner=${REBREW_PE_RUNNER}\n")
string(APPEND _rebrew_buildinfo "source_date_epoch=$ENV{SOURCE_DATE_EPOCH}\n")
foreach(_src IN LISTS rebrew_sources)
  file(RELATIVE_PATH _src_rel "${PROJECT_SOURCE_DIR}" "${_src}")
  string(APPEND _rebrew_buildinfo "source=${_src_rel}\n")
endforeach()
file(WRITE "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt" "${_rebrew_buildinfo}")
# Pinned rebrew release the configure helpers run: uv.lock hashes imply it
# but do not name it; CMAKE_C_COMPILER is only the driver wrapper path.
# Captured here, with the rest of buildinfo, so even a configure that later
# stops on a missing reference binary records the tool that ran.
set(_rebrew_venv_bin "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
# Always record the line (empty on probe failure/missing venv): an absent
# line is indistinguishable from an unconfigured tree when diffing buildinfos.
set(_rebrew_tool_version "")
if(EXISTS "${_rebrew_venv_bin}")
  execute_process(
    COMMAND "${_rebrew_venv_bin}" --version
    OUTPUT_VARIABLE _rebrew_tool_version
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _rebrew_tool_version_rc)
  if(NOT _rebrew_tool_version_rc EQUAL 0)
    set(_rebrew_tool_version "")
  endif()
endif()
file(APPEND "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt" "rebrew=${_rebrew_tool_version}\n")
foreach(_cfg IN ITEMS rebrew-project.toml uv.lock .python-version toolchain-images.lock)
  if(EXISTS "${PROJECT_SOURCE_DIR}/${_cfg}")
    file(SHA256 "${PROJECT_SOURCE_DIR}/${_cfg}" _cfg_hash)
    file(APPEND "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt" "${_cfg}=${_cfg_hash}\n")
  endif()
endforeach()
# A missing image must still allow the reference-input diagnostic to run.
if(DEFINED _rebrew_cmake_profile AND NOT "${_rebrew_cmake_profile}" STREQUAL "")
  # Profile msvc-6.0-sp5 names image rebrew/msvc:6.0-sp5-win32 (drop prefix).
  string(REGEX REPLACE "^msvc-" "" _rebrew_toolchain_tag "${_rebrew_cmake_profile}")
  set(_rebrew_toolchain_image "rebrew/msvc:${_rebrew_toolchain_tag}-win32")
  set(_rebrew_toolchain_image_id "")
  if(EXISTS "${_rebrew_venv_bin}")
    execute_process(
      COMMAND "${_rebrew_venv_bin}" toolchain status "${_rebrew_cmake_profile}" --unshare --json
      OUTPUT_VARIABLE _rebrew_toolchain_status
      RESULT_VARIABLE _rebrew_toolchain_image_rc
      ERROR_QUIET)
    if(_rebrew_toolchain_image_rc EQUAL 0)
      string(JSON _rebrew_toolchain_image_id ERROR_VARIABLE _rebrew_image_json_error
        GET "${_rebrew_toolchain_status}" image_id)
      if(_rebrew_image_json_error)
        set(_rebrew_toolchain_image_id "")
      endif()
    endif()
  endif()
  file(APPEND "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt"
    "toolchain_profile=${_rebrew_cmake_profile}\n")
  file(APPEND "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt"
    "toolchain_image=${_rebrew_toolchain_image}\n")
  file(APPEND "${CMAKE_BINARY_DIR}/rebrew-buildinfo.txt"
    "toolchain_image_id=${_rebrew_toolchain_image_id}\n")
endif()

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------

option(ENABLE_CLANG_TIDY "Enable clang-tidy" OFF)
if (ENABLE_CLANG_TIDY)
  find_program(CLANG_TIDY_BIN NAMES "clang-tidy")
  if(NOT CLANG_TIDY_BIN)
    message(FATAL_ERROR
      "ENABLE_CLANG_TIDY=ON but clang-tidy not found; install clang-tidy 18+ "
      "(apt-get install clang-tidy) or configure with ENABLE_CLANG_TIDY=OFF")
  endif()
  execute_process(COMMAND "${CLANG_TIDY_BIN}" --version
    OUTPUT_VARIABLE _rebrew_tidy_version_output
    ERROR_VARIABLE _rebrew_tidy_version_output
    RESULT_VARIABLE _rebrew_tidy_version_rc)
  if(NOT _rebrew_tidy_version_rc EQUAL 0
     OR NOT _rebrew_tidy_version_output MATCHES "version ([0-9]+)")
    message(FATAL_ERROR
      "clang-tidy version probe failed (${CLANG_TIDY_BIN}); install clang-tidy "
      "18+ or configure with ENABLE_CLANG_TIDY=OFF")
  endif()
  if(CMAKE_MATCH_1 LESS 18)
    message(FATAL_ERROR
      "clang-tidy ${CMAKE_MATCH_1} < 18: .clang-tidy checks probed under 18; "
      "upgrade clang-tidy or configure with ENABLE_CLANG_TIDY=OFF")
  endif()
  set(CMAKE_C_CLANG_TIDY "${CLANG_TIDY_BIN}")
endif()

option(REBREW_WERROR "Treat warnings as errors" OFF)
option(REBREW_BUILD_SERVER "Build server.dll reconstruction" ON)
option(REBREW_BUILD_SERVERDE "Build the German server.dll (server_de.dll) comparison link" OFF)
option(REBREW_BUILD_GOLD "Build Europa1400Gold.exe reconstruction" OFF)
option(REBREW_BUILD_GOLDTL "Build Europa1400Gold_TL.exe reconstruction" OFF)
option(REBREW_BUILD_GOLDDE "Build GildeGold.exe comparison link" OFF)
option(REBREW_BUILD_GOLDDETL "Build GildeGold_TL.exe comparison link" OFF)
option(REBREW_DEBUG_INFO "Emit /Z7 + /debug and PDB files. OFF = byte-identity build: original DLL has no debug directory" OFF)

# Fresh-clone preflight: every enabled target reads its reference PE at
# configure (source selection, native timestamps). Without original/ that
# surfaced as "Child return code: 2" over a JSON blob. Name the missing
# file and the remedy instead; paths match docs/build.md#reference-inputs.
# Disabled targets need no reference, so only check enabled ones.
set(_rebrew_missing_refs "")
if(REBREW_BUILD_SERVER AND NOT EXISTS "${PROJECT_SOURCE_DIR}/original/Server/server.dll")
  list(APPEND _rebrew_missing_refs "original/Server/server.dll (server.dll)")
endif()
if(REBREW_BUILD_SERVERDE AND NOT EXISTS "${PROJECT_SOURCE_DIR}/original/de/server.dll")
  list(APPEND _rebrew_missing_refs "original/de/server.dll (server_de.dll)")
endif()
if(REBREW_BUILD_GOLD AND NOT EXISTS "${PROJECT_SOURCE_DIR}/original/Europa1400Gold.exe")
  list(APPEND _rebrew_missing_refs "original/Europa1400Gold.exe (Europa1400Gold.exe)")
endif()
if(REBREW_BUILD_GOLDTL AND NOT EXISTS "${PROJECT_SOURCE_DIR}/original/Europa1400Gold_TL.exe")
  list(APPEND _rebrew_missing_refs "original/Europa1400Gold_TL.exe (Europa1400Gold_TL.exe)")
endif()
if(REBREW_BUILD_GOLDDE AND NOT EXISTS "${PROJECT_SOURCE_DIR}/original/de/GildeGold.exe")
  list(APPEND _rebrew_missing_refs "original/de/GildeGold.exe (GildeGold.exe)")
endif()
if(REBREW_BUILD_GOLDDETL AND NOT EXISTS "${PROJECT_SOURCE_DIR}/original/de/GildeGold_TL.exe")
  list(APPEND _rebrew_missing_refs "original/de/GildeGold_TL.exe (GildeGold_TL.exe)")
endif()
if(_rebrew_missing_refs)
  message(FATAL_ERROR
    "missing reference binary for enabled target(s): ${_rebrew_missing_refs}. "
    "Supply your own game files at those paths (see docs/build.md#reference-inputs), "
    "or configure with the target off (e.g. -DREBREW_BUILD_SERVER=OFF).")
endif()

if(REBREW_BUILD_GOLD OR REBREW_BUILD_GOLDTL OR REBREW_BUILD_GOLDDE OR REBREW_BUILD_GOLDDETL)
  set(MSS32_ARCHIVE "${PROJECT_SOURCE_DIR}/references/mss-6.1c/mss32.lib")
  include("${PROJECT_SOURCE_DIR}/cmake/verify-mss32.cmake")
endif()

# ---------------------------------------------------------------------------
# Architecture detection
# ---------------------------------------------------------------------------

math(EXPR bits "8 * ${CMAKE_SIZEOF_VOID_P}")
message(STATUS "Building ${bits}-bit Europa 1400 (rebrew)")
if (NOT bits EQUAL 32)
  message(WARNING "Only 32-bit executables are supported for decompilation matching")
endif()

# ---------------------------------------------------------------------------
# MSVC decompilation compiler detection
# ---------------------------------------------------------------------------

set(MSVC_FOR_DECOMP FALSE)
if (MSVC)
  # Visual C++ 6.0 -> cl version 12.x
  # Visual C++ 4.2 -> cl version 10.2.0
  if (CMAKE_C_COMPILER_VERSION VERSION_LESS "13.0")
    set(MSVC_FOR_DECOMP TRUE)
  endif()
endif()
message(STATUS "MSVC for decompilation: ${MSVC_FOR_DECOMP}")

if(MSVC_FOR_DECOMP AND DEFINED REBREW_CMAKE_AR_COMMAND)
  set(CMAKE_C_COMPILER_LAUNCHER "${CMAKE_COMMAND};-E;env;${REBREW_CMAKE_UNTIMED_ENV}")
endif()

# ---------------------------------------------------------------------------
# Warning helpers
# ---------------------------------------------------------------------------

# Probe the compiler before enabling a warning for the build.
# MSVC does not accept GCC-style -W flags; /W3 already covers its warnings.
function(add_c_warning warning_name)
  if(MSVC)
    return()
  endif()
  if(REBREW_WERROR)
    set(compiler_option "-Werror=${warning_name}")
  else()
    set(compiler_option "-W${warning_name}")
  endif()
  string(MAKE_C_IDENTIFIER "COMPILER_SUPPORTS${compiler_option}" varname)

  cmake_push_check_state(RESET)
  set(CMAKE_REQUIRED_FLAGS "${compiler_option} -Werror")
  check_c_source_compiles("int main(void) { return 0; }" ${varname})
  cmake_pop_check_state()

  if(${varname})
    add_compile_options(${compiler_option})
  endif()
endfunction()

add_c_warning(parentheses)

# ---------------------------------------------------------------------------
# Vendored libraries (docs/vendoring.md)
# ---------------------------------------------------------------------------

# references/zlib and references/minizip must equal their pinned pristine
# upstream plus references/vendor/<name>/*.patch; any drift stops configure.
if(EXISTS "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
  set(REBREW_BIN "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
else()
  # Bare host `rebrew` is unpinned (uv.lock pins 6.119.0); refuse it like
  # cmake/toolchain-rebrew-msvc.cmake refuses a PATH fallback.
  message(FATAL_ERROR "pinned rebrew not found at ${PROJECT_SOURCE_DIR}/.venv/bin/rebrew; "
    "run 'make setup' (or 'uv sync --frozen --extra dev') first")
endif()
file(GLOB_RECURSE _VENDOR_INPUTS CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/references/vendor/*"
  "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3/*"
  "${PROJECT_SOURCE_DIR}/references/zlib/*"
  "${PROJECT_SOURCE_DIR}/references/minizip/*")
list(SORT _VENDOR_INPUTS)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  ${_VENDOR_INPUTS})
execute_process(
  COMMAND "${REBREW_BIN}" library vendor
          references/vendor/zlib/vendor.toml references/vendor/minizip/vendor.toml
          --root "${PROJECT_SOURCE_DIR}"
  RESULT_VARIABLE _VENDOR_RC)
if(NOT _VENDOR_RC EQUAL 0)
  message(FATAL_ERROR "Vendored sources differ from pristine upstream + patches")
endif()

# Load the edition's source and external-library lists from Rebrew metadata.
function(rebrew_load_target_inputs image edition)
  string(TOLOWER "${edition}" suffix)
  set(manifest "${CMAKE_BINARY_DIR}/rebrew-sources-${suffix}.cmake")
  execute_process(
    COMMAND "${REBREW_BIN}" build cmake-sources --target "${image}" -o "${manifest}"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    COMMAND_ERROR_IS_FATAL ANY)
  include("${manifest}")
  set(${edition}_SOURCES "${REBREW_SOURCES}" PARENT_SCOPE)
  set(${edition}_EXTERNAL_LIBS "${REBREW_EXTERNAL_LIBS}" PARENT_SCOPE)
endfunction()

# Use native epochs only with runners that support a guest clock.
function(rebrew_clock_arg runner epoch output)
  if(runner STREQUAL "wibo")
    set(${output} --unset=SOURCE_DATE_EPOCH PARENT_SCOPE)
  else()
    set(${output} "SOURCE_DATE_EPOCH=${epoch}" PARENT_SCOPE)
  endif()
endfunction()

# Track the reference image and its link timestamp.
function(rebrew_use_native_link_time target image runner)
  execute_process(
    COMMAND "${REBREW_BIN}" binary pe --target "${image}" --json
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE pe
    COMMAND_ERROR_IS_FATAL ANY)
  string(JSON link_epoch GET "${pe}" timestamp)
  if(NOT "${link_epoch}" MATCHES "^[0-9]+$" OR link_epoch GREATER 2147483647)
    message(FATAL_ERROR "${image}: the native clock requires a link timestamp in 0..2147483647, got ${link_epoch}")
  endif()
  string(JSON reference GET "${pe}" binary)
  string(REPLACE ";" "\;" reference "${reference}")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/rebrew-project.toml" "${reference}")
  # Pin the full hermetic env: `cmake -E env` otherwise inherits the build
  # shell's LC_ALL/TZ/PYTHONHASHSEED, and the configure-time ENV above does
  # not persist into the build shell that runs the link.
  rebrew_clock_arg("${runner}" "${link_epoch}" link_clock)
  string(JOIN " " link_env "${link_clock}" ${REBREW_CMAKE_ENV} "REBREW_RUNNER=${runner}")
  set_property(TARGET ${target} PROPERTY RULE_LAUNCH_LINK
    "\"${CMAKE_COMMAND}\" -E env ${link_env}")
  if(ARGC GREATER 3)
    set(${ARGV3} "${pe}" PARENT_SCOPE)
  endif()
endfunction()

# Apply the edition's native source order and first-VA overrides.
function(rebrew_order_sources source_var image module)
  execute_process(
    COMMAND "${REBREW_BIN}" build order-sources ${${source_var}} --target "${image}" --module "${module}" ${ARGN}
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE ordered
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE order_rc)
  if(NOT order_rc EQUAL 0)
    message(FATAL_ERROR "rebrew build order-sources failed for ${image}")
  endif()
  string(REPLACE "\n" ";" ordered "${ordered}")
  set(${source_var} "${ordered}" PARENT_SCOPE)
endfunction()

# These vendored files sit outside the metadata-selected src/ tree.
set(REBREW_ZLIB_SOURCES
  adler32.c
  compress.c
  crc32.c
  deflate.c
  gzio.c
  infblock.c
  infcodes.c
  inffast.c
  inflate.c
  inftrees.c
  infutil.c
  trees.c
  uncompr.c
  zutil.c
)
list(TRANSFORM REBREW_ZLIB_SOURCES PREPEND "${PROJECT_SOURCE_DIR}/references/zlib/")
list(APPEND REBREW_ZLIB_SOURCES "${PROJECT_SOURCE_DIR}/references/minizip/unzip.c")

include("${PROJECT_SOURCE_DIR}/cmake/server.cmake")
include("${PROJECT_SOURCE_DIR}/cmake/clients.cmake")

# ---------------------------------------------------------------------------
# MSVC for decompilation: match original compiler flags
# ---------------------------------------------------------------------------

if (MSVC_FOR_DECOMP)
  if(TARGET server_dll)
    # bss_late too: compiled -MD it names MSVCRT as a default library, and LINK then resolves late CRT
    # references (such as the OLDNAMES alias targets) to MSVCRT.dll imports instead of LIBCMT members.
    set_property(TARGET server_dll bss_late PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  endif()
  if(TARGET server_de_dll)
    set_property(TARGET server_de_dll bss_late_de PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
  endif()

  # The compile line is the one `rebrew test` measures with: base_cflags and
  # cflags of rebrew-project.toml, nothing else. One macro more reorders the
  # code of d2_CreateTutorialChapter3, and /W3 under wibo that of
  # gm_AmountToUnits.
  set(CMAKE_C_FLAGS "/D \"_WIN32_WINNT=0x0400\"")
  set(CMAKE_C_FLAGS_DEBUG "/Gm /Zi /Od /D \"_DEBUG\"")
  set(CMAKE_C_FLAGS_RELEASE "")
  # Only Release byte-matches the reference: Debug (/Od, /incremental:yes),
  # RelWithDebInfo (/Zi + /debug PDB) and MinSizeRel (/O1) change codegen or
  # emit debug data the reference lacks. Refuse every other config at
  # configure instead of producing a plausible wrong image. Per-function /O2
  # resolves from metadata, so Release itself needs no config flags.
  # Multi-config generators leave CMAKE_BUILD_TYPE empty and list their
  # configs in CMAKE_CONFIGURATION_TYPES; a literal "$<CONFIG>" comparison
  # never matches at configure time, so test that list instead.
  set(_rebrew_bad_config "")
  if(CMAKE_BUILD_TYPE AND NOT CMAKE_BUILD_TYPE STREQUAL "Release")
    set(_rebrew_bad_config "${CMAKE_BUILD_TYPE}")
  endif()
  if(NOT _rebrew_bad_config AND CMAKE_CONFIGURATION_TYPES)
    set(_rebrew_bad_config "${CMAKE_CONFIGURATION_TYPES}")
    list(REMOVE_ITEM _rebrew_bad_config Release)
  endif()
  if(_rebrew_bad_config)
    message(FATAL_ERROR
      "Build config '${_rebrew_bad_config}' cannot byte-match the reference "
      "(only Release does); configure with -DCMAKE_BUILD_TYPE=Release "
      "(see docs/build.md)")
  endif()
  unset(_rebrew_bad_config)
  set(CMAKE_C_FLAGS_RELWITHDEBINFO "/Zi /D \"NDEBUG\"")
  set(CMAKE_C_FLAGS_MINSIZEREL "/O1 /D \"NDEBUG\"")

  foreach(_link_kind IN ITEMS EXE SHARED)
    set(CMAKE_${_link_kind}_LINKER_FLAGS "/machine:I386")
    set(CMAKE_${_link_kind}_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_${_link_kind}_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_${_link_kind}_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
    set(CMAKE_${_link_kind}_LINKER_FLAGS_MINSIZEREL "/incremental:no")
  endforeach()
  set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

  if(TARGET server_dll)
    set_property(TARGET server_dll APPEND PROPERTY LINK_DEPENDS
      "${PROJECT_SOURCE_DIR}/layout/server.dll/common-data-order.txt"
      "${PROJECT_SOURCE_DIR}/layout/server.dll/import-includes.rsp"
      "${PROJECT_SOURCE_DIR}/layout/server.dll/native-archive-includes.rsp"
      "${PROJECT_SOURCE_DIR}/layout/server.dll/game-includes.rsp")
    target_link_options(server_dll PRIVATE
      "/ORDER:@${PROJECT_SOURCE_DIR}/layout/server.dll/common-data-order.txt")
    # The order file places readonly COMDATs as well as COMMON data.
    # Retention anchors keep real readonly owners and native CRT/import placement.
    # The stock tcschr alias contributes native final-thunk alignment; no padding object.
    # The untouched stock reference leaves the PE checksum at LINK's default zero.
    # LINK uses Microsoft's runtime for import sorting; CL and stock archives stay SP5.
    target_link_options(server_dll PRIVATE
      "/REBREW_TOOLCHAIN:msvc-6.0-sp5-crt"
      "/OPT:REF" "/NODEFAULTLIB:LIBCMTD"
      "@${PROJECT_SOURCE_DIR}/layout/server.dll/import-includes.rsp"
      "@${PROJECT_SOURCE_DIR}/layout/server.dll/native-archive-includes.rsp"
      "@${PROJECT_SOURCE_DIR}/layout/server.dll/game-includes.rsp"
      "/MAP:${CMAKE_CURRENT_BINARY_DIR}/server.map")
    if(REBREW_DEBUG_INFO)
      target_compile_options(server_dll PRIVATE /Z7)
      target_link_options(server_dll PRIVATE /debug)
    endif()
  endif()

  if(TARGET server_de_dll)
    set_property(TARGET server_de_dll PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
    # The forced include mirrors server_de.dll's base_cflags in rebrew-project.toml (D14).
    target_compile_options(server_de_dll PRIVATE
      "/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp"
      "SHELL:/FI \"${PROJECT_SOURCE_DIR}/src/Develop/Units/Error/serverde_build.h\"")
    rebrew_server_exports(server_de_dll server_de.dll native-export-de)
    set_property(TARGET server_de_dll APPEND PROPERTY LINK_DEPENDS
      "${PROJECT_SOURCE_DIR}/layout/server_de.dll/native-archive-includes.rsp"
      "${PROJECT_SOURCE_DIR}/layout/server_de.dll/common-data-order.txt")
    target_link_options(server_de_dll PRIVATE
      "/REBREW_TOOLCHAIN:msvc-6.0-sp5-crt"
      "/OPT:REF" "/NODEFAULTLIB:LIBCMTD"
      # Fold the two stock strncnt bodies at the native a_map.obj address.
      "/OPT:ICF"
      # LIBCMT objects in the reference's order, one /INCLUDE per object.
      "@${PROJECT_SOURCE_DIR}/layout/server_de.dll/native-archive-includes.rsp"
      # selectany and literal COMDATs in the German binary's order (O18).
      "/ORDER:@${PROJECT_SOURCE_DIR}/layout/server_de.dll/common-data-order.txt"
      "/MAP:${CMAKE_CURRENT_BINARY_DIR}/server.map")
  endif()
endif()

# ---------------------------------------------------------------------------
# Per-file CFLAGS come from rebrew-functions.toml, not from the sources
# ---------------------------------------------------------------------------
# `rebrew build cmake-flags` resolves each TU's effective flags from managed
# metadata and project defaults. rebrew-functions.toml is a configure
# dependency, so editing it reconfigures. Source comments do not select flags.
function(rebrew_apply_cflags target_name cmake_target source_list suffix)
  set(_rebrew_sources_txt "${CMAKE_BINARY_DIR}/rebrew-sources${suffix}.txt")
  set(_rebrew_cflags_cmake "${CMAKE_BINARY_DIR}/rebrew-cflags${suffix}.cmake")
  file(WRITE "${_rebrew_sources_txt}" "")
  foreach(_src IN LISTS ${source_list})
    if(NOT IS_ABSOLUTE "${_src}")
      set(_abs "${PROJECT_SOURCE_DIR}/${_src}")
    else()
      set(_abs "${_src}")
    endif()
    file(RELATIVE_PATH _rel "${PROJECT_SOURCE_DIR}" "${_abs}")
    file(APPEND "${_rebrew_sources_txt}" "${_rel}\n")
  endforeach()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
               "${PROJECT_SOURCE_DIR}/rebrew-functions.toml")
  execute_process(
    COMMAND "${REBREW_BIN}" build cmake-flags
            --target "${target_name}"
            --cmake-target "${cmake_target}"
            --sources-file "${_rebrew_sources_txt}"
            --output "${_rebrew_cflags_cmake}"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    RESULT_VARIABLE _rebrew_flags_rc)
  if(NOT _rebrew_flags_rc EQUAL 0)
    message(FATAL_ERROR
      "rebrew build cmake-flags failed (rc=${_rebrew_flags_rc}). It refuses a file "
      "whose functions resolve to different flags, because a translation unit "
      "compiles with one flag set; split the file or align the metadata.")
  endif()
  include("${_rebrew_cflags_cmake}")
  message(STATUS "rebrew: ${target_name} per-file CFLAGS resolved from metadata")
endfunction()

if(MSVC_FOR_DECOMP)
  if(TARGET server_dll)
    rebrew_apply_cflags("server.dll" server_dll SERVER_SOURCES "")
  endif()
  if(TARGET server_de_dll)
    rebrew_apply_cflags("server_de.dll" server_de_dll SERVERDE_SOURCES "-serverde")
    # The stock infblock TU matches the German library with consistent floating-point precision.
    set_property(SOURCE references/zlib/infblock.c APPEND PROPERTY COMPILE_OPTIONS
      "$<$<STREQUAL:$<TARGET_PROPERTY:NAME>,server_de_dll>:/Op>")
  endif()
  if(TARGET europa1400gold)
    rebrew_apply_cflags("Europa1400Gold.exe" europa1400gold GOLD_SOURCES "-gold")
  endif()
  if(TARGET europa1400gold_tl)
    rebrew_apply_cflags("Europa1400Gold_TL.exe" europa1400gold_tl GOLDTL_SOURCES "-goldtl")
  endif()
  if(TARGET gildegold)
    rebrew_apply_cflags("GildeGold.exe" gildegold GOLDDE_SOURCES "-goldde")
  endif()
  if(TARGET gildegold_tl)
    rebrew_apply_cflags("GildeGold_TL.exe" gildegold_tl GOLDDETL_SOURCES "-golddetl")
  endif()
endif()

# ---------------------------------------------------------------------------
# clang-format target
# ---------------------------------------------------------------------------

find_program(CLANGFORMAT_BIN NAMES clang-format)
if(EXISTS "${CLANGFORMAT_BIN}")
  execute_process(COMMAND "${CLANGFORMAT_BIN}" --version
    OUTPUT_VARIABLE "CLANGFORMAT_VERSION_OUTPUT"
    RESULT_VARIABLE "CLANGFORMAT_RESULT"
  )
  if(CLANGFORMAT_RESULT EQUAL 0 AND CLANGFORMAT_VERSION_OUTPUT MATCHES "version ([0-9\\.]+)")
    set(CLANGFORMAT_VERSION "${CMAKE_MATCH_1}")
    # .clang-format uses InsertBraces/QualifierAlignment (clang-format 18+);
    # 17 silently reformats differently, so the floor is the measured one.
    set(CLANGFORMAT_VERSION_REQUIRED "18.0")
    message(DEBUG "Found clang-format version ${CLANGFORMAT_VERSION} (needs ${CLANGFORMAT_VERSION_REQUIRED})")
    if(CLANGFORMAT_VERSION VERSION_GREATER_EQUAL "${CLANGFORMAT_VERSION_REQUIRED}")
      string(REPLACE ";" "\n" rebrew_sources_lines "${rebrew_sources}")
      file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rebrew_sources.txt" "${rebrew_sources_lines}\n")
      # EXCLUDE_FROM_ALL: in-place formatting of every source is on request
      # (`--target clang-format`), never part of a plain build.
      add_custom_target(clang-format EXCLUDE_FROM_ALL
        COMMAND ${CLANGFORMAT_BIN} -i "--files=${CMAKE_CURRENT_BINARY_DIR}/rebrew_sources.txt"
        COMMENT "Format every reconstructed source in place")
    else()
      # Fail loudly: a silent skip makes --target clang-format vanish with no
      # configure-time signal that the host tool is too old. WARNING, not
      # FATAL_ERROR: the default build never invokes this target, so an old
      # host clang-format must not break plain builds.
      message(WARNING "clang-format ${CLANGFORMAT_VERSION} < ${CLANGFORMAT_VERSION_REQUIRED}: "
        "clang-format target disabled; upgrade clang-format or formatting differs from the tree")
    endif()
  endif()
endif()

# The deliverable is the raw toolchain output; verification reports remaining differences.
if(MSVC_FOR_DECOMP AND TARGET server_dll)
  # EXCLUDE_FROM_ALL: verification runs on request (`--target final`); a plain
  # build only compiles and links.
  # Hermetic env: verify recompiles functions, so it must stamp objects
  # like a direct `rebrew test` (see Makefile/gate.sh) instead of inheriting
  # the build shell's LC_ALL/TZ/PYTHONHASHSEED/SOURCE_DATE_EPOCH/runner.
  add_custom_target(final EXCLUDE_FROM_ALL
    COMMAND "${CMAKE_COMMAND}" -E env ${REBREW_CMAKE_UNTIMED_ENV}
      "${REBREW_BIN}" verify --whole-binary --built "$<TARGET_FILE:server_dll>" --json --target server.dll
    DEPENDS server_dll
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    COMMENT "Verify raw server.dll against the reference"
    VERBATIM)
endif()
