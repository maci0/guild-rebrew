cmake_minimum_required(VERSION 3.19 FATAL_ERROR)

# MSVC runtime library flags are selected by an abstraction
cmake_policy(SET CMP0091 NEW)

project(rebrew C)

include(CheckCSourceCompiles)
include(CMakeDependentOption)
include(CMakePushCheckState)

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Watch membership here; metadata still selects each target's sources.
file(GLOB_RECURSE rebrew_sources CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/src/*.c"
  "${PROJECT_SOURCE_DIR}/src/*.h")
file(GLOB_RECURSE _REBREW_LIBRARY_INPUTS CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/src/*.toml"
  "${PROJECT_SOURCE_DIR}/references/*.toml"
  "${PROJECT_SOURCE_DIR}/stubs/*.toml")
list(FILTER _REBREW_LIBRARY_INPUTS INCLUDE REGEX "/rebrew-libraries(\\.toml|\\.d/[^/]+\\.toml)$")
file(GLOB _REBREW_ROOT_LIBRARY_INPUTS CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/rebrew-libraries.toml"
  "${PROJECT_SOURCE_DIR}/rebrew-libraries.d/*.toml")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  ${_REBREW_LIBRARY_INPUTS} ${_REBREW_ROOT_LIBRARY_INPUTS})

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------

option(ENABLE_CLANG_TIDY "Enable clang-tidy" OFF)
if (ENABLE_CLANG_TIDY)
  find_program(CLANG_TIDY_BIN NAMES "clang-tidy")
  set(CMAKE_C_CLANG_TIDY "${CLANG_TIDY_BIN}")
endif()

option(REBREW_WERROR "Treat warnings as errors" OFF)
option(REBREW_BUILD_SERVER "Build server.dll reconstruction" ON)
option(REBREW_BUILD_SERVERDE "Build the German server.dll (server_de.dll) comparison link" OFF)
option(REBREW_BUILD_GOLD "Build Europa1400Gold.exe reconstruction" OFF)
option(REBREW_BUILD_GOLDTL "Build Europa1400Gold_TL.exe reconstruction" OFF)
option(REBREW_ALLOW_NAKED "Allow __declspec(naked)+__asm for byte-identical verification build (fenced #ifdef)" ON)
option(REBREW_DEBUG_INFO "Emit /Z7 + /debug and PDB files. OFF = byte-identity build: original DLL has no debug directory" OFF)

if(REBREW_BUILD_GOLD OR REBREW_BUILD_GOLDTL)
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

# ---------------------------------------------------------------------------
# Warning helpers
# ---------------------------------------------------------------------------

function(add_c_warning WARNING)
  if(REBREW_WERROR)
    set(compiler_option "-Werror=${WARNING}")
  else()
    set(compiler_option "-W${WARNING}")
  endif()
  string(MAKE_C_IDENTIFIER "COMPILER_SUPPORTS${compiler_option}" varname)

  cmake_push_check_state(RESET)
  set(CMAKE_REQUIRED_FLAGS "${compiler_option} ")
  if(MSVC)
    string(APPEND CMAKE_REQUIRED_FLAGS "/WX")
  else()
    string(APPEND CMAKE_REQUIRED_FLAGS "-Werror")
  endif()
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
  set(_VENDOR_REBREW "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
else()
  find_program(_VENDOR_REBREW rebrew REQUIRED)
endif()
file(GLOB_RECURSE _VENDOR_INPUTS CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/references/vendor/*"
  "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3/*"
  "${PROJECT_SOURCE_DIR}/references/zlib/*"
  "${PROJECT_SOURCE_DIR}/references/minizip/*")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  ${_VENDOR_INPUTS})
execute_process(
  COMMAND "${_VENDOR_REBREW}" library vendor
          references/vendor/zlib/vendor.toml references/vendor/minizip/vendor.toml
          --root "${PROJECT_SOURCE_DIR}"
  RESULT_VARIABLE _VENDOR_RC)
if(NOT _VENDOR_RC EQUAL 0)
  message(FATAL_ERROR "Vendored sources differ from pristine upstream + patches")
endif()

# ---------------------------------------------------------------------------
# server.dll target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_SERVER)
  # Source metadata selects server TUs.
  # Unified tree: game logic shared by all three binaries lives once in
  # src/ (target identities live in the metadata stores). The source list is
  # metadata-selected (rebrew build cmake-sources), not globbed: a GOLD/GOLDTL-only
  # TU linked into server.dll is a composition break (foreign bytes at best,
  # duplicate symbols at worst).
  if(EXISTS "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
    set(_REBREW_SRC_BIN "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
  else()
    find_program(_REBREW_SRC_BIN rebrew REQUIRED)
  endif()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
               "${PROJECT_SOURCE_DIR}/rebrew-functions.toml")
  execute_process(
    COMMAND "${_REBREW_SRC_BIN}" build cmake-sources --target "server.dll"
            -o ${CMAKE_BINARY_DIR}/rebrew-sources-server.cmake
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _REBREW_SOURCES_RC)
  if(NOT _REBREW_SOURCES_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build cmake-sources failed for server.dll")
  endif()
  include(${CMAKE_BINARY_DIR}/rebrew-sources-server.cmake)
  set(SERVER_SOURCES ${REBREW_SOURCES})

  list(FILTER SERVER_SOURCES INCLUDE REGEX "\\.c$")
  # Exclude leading-underscore probes from the metadata-selected source list.
  list(FILTER SERVER_SOURCES EXCLUDE REGEX "/_[^/]*\\.c$")
  list(FILTER SERVER_SOURCES EXCLUDE REGEX "/crt/")
  list(FILTER SERVER_SOURCES EXCLUDE REGEX "/zlib/")
  # Pure CRT bodies and data live in LIBCMT, so nothing under crt_region is
  # compiled. amsg_exit.c in particular: /INCLUDE:__CRT_INIT@12 pulls
  # dllcrt0.obj for /ENTRY, which defines _amsg_exit itself (LNK2005 otherwise).
  list(FILTER SERVER_SOURCES EXCLUDE REGEX "/crt_region/")



  if(NOT MSVC_FOR_DECOMP)
    set(_MSVC_ONLY_SOURCES
      "crt_memset.c"
      "crt_memmove.c"
      "crt_memmove2.c"
      "crt_strcmp.c"
      "crt_strcat.c"
    )
    foreach(_f IN LISTS _MSVC_ONLY_SOURCES)
      list(FILTER SERVER_SOURCES EXCLUDE REGEX "/${_f}$")
    endforeach()
  endif()

  set(ZLIB_SOURCES
    "${PROJECT_SOURCE_DIR}/references/zlib/adler32.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/compress.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/crc32.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/deflate.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/gzio.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/infblock.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/infcodes.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/inffast.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/inflate.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/inftrees.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/infutil.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/trees.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/uncompr.c"
    "${PROJECT_SOURCE_DIR}/references/zlib/zutil.c"
  )
  # minizip's unzip.c, vendored beside zlib (docs/vendoring.md); its rows are
  # outside src/, so cmake-sources does not list it.
  set(MINIZIP_SOURCES "${PROJECT_SOURCE_DIR}/references/minizip/unzip.c")


  # Order objects by original function VA and omit zlib files absent from
  # the original. The --first-va table supplies the
  # vendored files' first-function VAs (pristine vendor C remains unchanged); the
  # --exclude list drops files absent from the original server.dll.
  list(APPEND SERVER_SOURCES ${ZLIB_SOURCES} ${MINIZIP_SOURCES})
  list(REMOVE_DUPLICATES SERVER_SOURCES)
  execute_process(
    COMMAND "${_REBREW_SRC_BIN}" build order-sources ${SERVER_SOURCES}
      --target server.dll --module SERVER
      --first-va adler32.c=0x10001000
      --first-va crc32.c=0x100011f0
      --first-va deflate.c=0x10001330
      --first-va infblock.c=0x10003d20
      --first-va infcodes.c=0x10004b80
      --first-va inffast.c=0x10005390
      --first-va inflate.c=0x10005720
      --first-va inftrees.c=0x10005d00
      --first-va infutil.c=0x10006440
      --first-va net.c=0x10006c80
      --first-va trees.c=0x10006ec0
      --first-va unzip.c=0x10008a50
      --first-va bss_head.c=0x10001000
      --first-va zutil.c=0x100092e0
      --first-va bss_head2.c=0x100092e1
      --first-va spiel_data.c=0x100156b0
      --first-va gzio.c=0x100036d0
      --exclude compress.c --exclude uncompr.c
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE ORDERED_SOURCES
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE ORDER_RC)
  if(NOT ORDER_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build order-sources failed")
  endif()
  string(REPLACE "\n" ";" SERVER_SOURCES "${ORDERED_SOURCES}")

  # Early BSS owners are ordinary objects. The bss_late static archive follows
  # the stock libraries to place its retained BSS later.
  list(FILTER SERVER_SOURCES EXCLUDE REGEX "/bss_late\\.c$")
  add_library(server_dll SHARED ${SERVER_SOURCES})
  add_library(bss_late STATIC "${PROJECT_SOURCE_DIR}/src/bss_layout/bss_late.c")

  target_include_directories(server_dll PRIVATE
    # Unified tree: src/Develop mirrors D:\Develop (game headers live at its
    # root); src/ holds rebrew scaffolding (generated bss_layout/, .def files).
    "${PROJECT_SOURCE_DIR}/src/Develop"
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3"
  )

  # Link unchanged stock archives in config order.
  target_link_libraries(server_dll PRIVATE ${REBREW_EXTERNAL_LIBS} bss_late)

  set_property(TARGET server_dll PROPERTY OUTPUT_NAME "server")
  set_property(TARGET server_dll PROPERTY PREFIX "")
  set_property(TARGET server_dll PROPERTY SUFFIX ".dll")

  if(MSVC_FOR_DECOMP)
    # Native LIB owns the export timestamp; native LINK owns the COFF timestamp.
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
      "${PROJECT_SOURCE_DIR}/rebrew-project.toml")
    execute_process(
      COMMAND "${_REBREW_SRC_BIN}" binary pe --target server.dll --json
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
      RESULT_VARIABLE _SERVER_TIMESTAMP_RC OUTPUT_VARIABLE _SERVER_TIMESTAMPS
      OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT _SERVER_TIMESTAMP_RC EQUAL 0)
      message(FATAL_ERROR "Cannot read native server build timestamps")
    endif()
    string(JSON _SERVER_LINK_EPOCH GET "${_SERVER_TIMESTAMPS}" timestamp)
    string(JSON _SERVER_EXPORT_EPOCH GET "${_SERVER_TIMESTAMPS}" export_timestamp)
    string(JSON _SERVER_REFERENCE GET "${_SERVER_TIMESTAMPS}" binary)
    foreach(_epoch IN ITEMS _SERVER_LINK_EPOCH _SERVER_EXPORT_EPOCH)
      if(NOT "${${_epoch}}" MATCHES "^[0-9]+$" OR "${${_epoch}}" GREATER 2147483647)
        message(FATAL_ERROR "Native Wine clock requires ${_epoch} in 0..2147483647")
      endif()
    endforeach()
    string(REPLACE ";" "\\;" _SERVER_REFERENCE "${_SERVER_REFERENCE}")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_SERVER_REFERENCE}")
    set(_SERVER_EXPORT_DIR "${CMAKE_CURRENT_BINARY_DIR}/native-export")
    set(_SERVER_EXP "${_SERVER_EXPORT_DIR}/server.exp")
    set(_SERVER_ARCHIVE_COMMAND "${CMAKE_AR}")
    if (DEFINED REBREW_CMAKE_AR_COMMAND)
      set(_SERVER_ARCHIVE_COMMAND ${REBREW_CMAKE_AR_COMMAND})
    endif()
    add_custom_command(OUTPUT "${_SERVER_EXP}"
      BYPRODUCTS "${_SERVER_EXPORT_DIR}/server.lib"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${_SERVER_EXPORT_DIR}"
      COMMAND "${CMAKE_COMMAND}" -E env "SOURCE_DATE_EPOCH=${_SERVER_EXPORT_EPOCH}"
        ${_SERVER_ARCHIVE_COMMAND} /nologo /MACHINE:IX86
        "/DEF:${PROJECT_SOURCE_DIR}/src/server.def" "/OUT:${_SERVER_EXPORT_DIR}/server.lib"
      DEPENDS "${PROJECT_SOURCE_DIR}/src/server.def" "${_SERVER_REFERENCE}"
        "${PROJECT_SOURCE_DIR}/rebrew-project.toml"
      VERBATIM)
    set_source_files_properties("${_SERVER_EXP}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(server_dll PRIVATE "${_SERVER_EXP}")
    set_property(TARGET server_dll PROPERTY RULE_LAUNCH_LINK
      "\"${CMAKE_COMMAND}\" -E env SOURCE_DATE_EPOCH=${_SERVER_LINK_EPOCH} \"REBREW_TOOLCHAIN_OVERLAY_DIR=${PROJECT_SOURCE_DIR}/cmake/toolchain-overlays\"")
  else()
    target_sources(server_dll PRIVATE "${PROJECT_SOURCE_DIR}/src/server.def")
  endif()

  # Plain VC6 SP5 preserves all game matches and supplies the matching stock CRT.
  # The server's x87 comparisons exclude the Processor Pack code generator.
  # zlib optimization comes from the scoped metadata table. A source-wide
  # COMPILE_FLAGS "/O2" is appended for every target once that table uses
  # APPEND_STRING, so the files would compile as "/O2 /O2 /Gd".

  # Unified sources carry client-only branches guarded by target macros; the
  # server reference does not have the client's savegame compensation code.
  target_compile_definitions(server_dll PRIVATE REBREW_SERVER=1)

  if (MSVC)
    target_compile_options(server_dll PRIVATE /W3)

    if (CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL "15")
      target_compile_definitions(server_dll PRIVATE "_CRT_SECURE_NO_WARNINGS")
    endif()
  endif()

  message(STATUS "server.dll: src/ (${SERVER_SOURCES_COUNT} source files)")
  list(LENGTH SERVER_SOURCES SERVER_SOURCES_COUNT)
  message(STATUS "server.dll: found ${SERVER_SOURCES_COUNT} source files")

  if(REBREW_ALLOW_NAKED)
    target_compile_definitions(server_dll PRIVATE REBREW_ALLOW_NAKED=1)
    message(STATUS "server.dll: REBREW_ALLOW_NAKED=1 (naked+__asm fenced for byte-identical build)")
  endif()
endif()

# ---------------------------------------------------------------------------
# German server.dll (server_de.dll, module SERVERDE) comparison target
# ---------------------------------------------------------------------------
# Same shared sources as server.dll, selected and ordered by SERVERDE rows and
# compiled by the Processor Pack code generator (docs/de/decisions.md D11, D14).

if(REBREW_BUILD_SERVERDE)
  if(EXISTS "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
    set(_REBREW_SERVERDE_BIN "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
  else()
    find_program(_REBREW_SERVERDE_BIN rebrew REQUIRED)
  endif()
  execute_process(
    COMMAND "${_REBREW_SERVERDE_BIN}" build cmake-sources --target "server_de.dll"
            -o ${CMAKE_BINARY_DIR}/rebrew-sources-serverde.cmake
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _REBREW_SERVERDE_RC)
  if(NOT _REBREW_SERVERDE_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build cmake-sources failed for server_de.dll")
  endif()
  include(${CMAKE_BINARY_DIR}/rebrew-sources-serverde.cmake)
  set(SERVERDE_SOURCES ${REBREW_SOURCES})
  set(SERVERDE_EXTERNAL_LIBS ${REBREW_EXTERNAL_LIBS})
  # The German server links the Platform SDK import libraries of Visual Studio .NET 2003
  # (docs/de/decisions.md O16, docs/platform-sdk-inputs.md); without the local copies the
  # link keeps VC6's.
  set(_SERVERDE_PSDK "${PROJECT_SOURCE_DIR}/references/vs2003-psdk/lib")
  if(EXISTS "${_SERVERDE_PSDK}/kernel32.lib")
    # A single library name lets LINK share the explicit and default Kernel32 searches.
    message(STATUS "server_de.dll: Platform SDK import libraries from ${_SERVERDE_PSDK}")
  endif()
  list(FILTER SERVERDE_SOURCES INCLUDE REGEX "\\.c$")
  list(FILTER SERVERDE_SOURCES EXCLUDE REGEX "/_[^/]*\\.c$")
  list(FILTER SERVERDE_SOURCES EXCLUDE REGEX "/crt_region/")
  # shortcut: the English layout's data-owner TUs supply the globals until German data rows
  # exist; their contents and positions are English (docs/de/decisions.md O15).
  foreach(_data_tu
      src/bss_layout/bss_head.c src/bss_layout/bss_head2.c
      src/Develop/Units/net/net.c src/Develop/Units/vfs/readonly_strings.c
      src/Develop/DieGildeAddOn/game/spiel_data.c src/Develop/DieGildeAddOn/game/game_float_constants.c
      src/Develop/DieGildeAddOn/game/type_adjustments.c)
    list(APPEND SERVERDE_SOURCES "${PROJECT_SOURCE_DIR}/${_data_tu}")
  endforeach()

  # First VAs are the lowest SERVERDE row of each vendored file.
  execute_process(
    COMMAND "${_REBREW_SERVERDE_BIN}" build order-sources ${SERVERDE_SOURCES}
      --target server_de.dll --module SERVERDE
      --first-va adler32.c=0x10001000
      --first-va crc32.c=0x100011d0
      --first-va deflate.c=0x10001310
      --first-va gzio.c=0x100034b0
      --first-va infblock.c=0x10003ae0
      --first-va infcodes.c=0x10004890
      --first-va inffast.c=0x10004ff0
      --first-va inflate.c=0x10005350
      --first-va inftrees.c=0x10005930
      --first-va infutil.c=0x10006050
      --first-va trees.c=0x10006930
      --first-va unzip.c=0x10008380
      --first-va zutil.c=0x10008c80
      --first-va bss_head.c=0x10001000
      --first-va net.c=0x1000692f
      --first-va bss_head2.c=0x10008c81
      --first-va spiel_data.c=0x100140ef
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE _SERVERDE_ORDERED
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _SERVERDE_ORDER_RC)
  if(NOT _SERVERDE_ORDER_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build order-sources failed for server_de.dll")
  endif()
  string(REPLACE "\n" ";" SERVERDE_SOURCES "${_SERVERDE_ORDERED}")

  # bss_late_de supplies this unit after the stock libraries.
  list(FILTER SERVERDE_SOURCES EXCLUDE REGEX "/bss_late\\.c$")
  add_library(server_de_dll SHARED ${SERVERDE_SOURCES})
  if(EXISTS "${_SERVERDE_PSDK}/kernel32.lib")
    target_link_directories(server_de_dll BEFORE PRIVATE "${_SERVERDE_PSDK}")
  endif()
  target_include_directories(server_de_dll PRIVATE
    "${PROJECT_SOURCE_DIR}/src/Develop"
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3")
  add_library(bss_late_de STATIC "${PROJECT_SOURCE_DIR}/src/bss_layout/bss_late.c")
  target_compile_definitions(bss_late_de PRIVATE REBREW_SERVERDE)
  target_link_libraries(server_de_dll PRIVATE ${SERVERDE_EXTERNAL_LIBS} bss_late_de)
  set_property(TARGET server_de_dll PROPERTY OUTPUT_NAME "server")
  set_property(TARGET server_de_dll PROPERTY PREFIX "")
  set_property(TARGET server_de_dll PROPERTY SUFFIX ".dll")
  list(LENGTH SERVERDE_SOURCES _SERVERDE_COUNT)
  message(STATUS "server_de.dll: ${_SERVERDE_COUNT} source files")
endif()

# ---------------------------------------------------------------------------
# Client comparison link helpers
# ---------------------------------------------------------------------------
# Reuse vendored zlib sources in client comparison builds.
# The helper omits minigzip; GoldTL adds it back below.

function(rebrew_append_client_zlib source_var)
  set(_sources ${${source_var}})
  set(_zlib_names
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
  foreach(_name IN LISTS _zlib_names)
    set(_path "${PROJECT_SOURCE_DIR}/references/zlib/${_name}")
    if(NOT _path IN_LIST _sources)
      list(APPEND _sources "${_path}")
    endif()
  endforeach()
  set(_unzip "${PROJECT_SOURCE_DIR}/references/minizip/unzip.c")
  if(NOT _unzip IN_LIST _sources)
    list(APPEND _sources "${_unzip}")
  endif()
  list(FILTER _sources EXCLUDE REGEX "/minigzip\\.c$")
  set(${source_var} ${_sources} PARENT_SCOPE)
endfunction()

# Apply reviewed comparison-build omissions by path.
# This helper does not validate replacement providers or change metadata.
function(rebrew_apply_scaffold_omits source_var omit_file)
  set(_sources ${${source_var}})
  set(REBREW_SCAFFOLD_OMITS "")
  file(GLOB _omit_presence CONFIGURE_DEPENDS "${omit_file}")
  if(EXISTS "${omit_file}")
    include("${omit_file}")
  endif()
  foreach(_omit IN LISTS REBREW_SCAFFOLD_OMITS)
    if(NOT IS_ABSOLUTE "${_omit}")
      set(_omit "${PROJECT_SOURCE_DIR}/${_omit}")
    endif()
    list(REMOVE_ITEM _sources "${_omit}")
  endforeach()
  set(${source_var} ${_sources} PARENT_SCOPE)
endfunction()

function(rebrew_append_scaffold source_var scaffold_path)
  set(_sources ${${source_var}})
  file(GLOB _scaffold_presence CONFIGURE_DEPENDS "${scaffold_path}")
  if(EXISTS "${scaffold_path}")
    list(APPEND _sources "${scaffold_path}")
  endif()
  set(${source_var} ${_sources} PARENT_SCOPE)
endfunction()

# ---------------------------------------------------------------------------
# Europa1400Gold.exe comparison target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_GOLD)
  # Same rule as server.dll: marker-selected, never globbed. The shared tree
  # holds SERVER/GOLDTL TUs that must not link into the GOLD client.
  if(EXISTS "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
    set(_REBREW_GOLD_BIN "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
  else()
    find_program(_REBREW_GOLD_BIN rebrew REQUIRED)
  endif()
  execute_process(
    COMMAND "${_REBREW_GOLD_BIN}" build cmake-sources --target "Europa1400Gold.exe"
            -o ${CMAKE_BINARY_DIR}/rebrew-sources-gold.cmake
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _REBREW_GOLD_RC)
  if(NOT _REBREW_GOLD_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build cmake-sources failed for Europa1400Gold.exe")
  endif()
  include(${CMAKE_BINARY_DIR}/rebrew-sources-gold.cmake)
  set(GOLD_SOURCES ${REBREW_SOURCES})
  rebrew_append_client_zlib(GOLD_SOURCES)
  rebrew_apply_scaffold_omits(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/omitted-sources.cmake")
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs.c")
  # Placeholders for the externals symbol_stubs.c did not cover (generated by
  # rebrew build symbol-stubs from the 2026-11-08 link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_extra.c")
  # Callees of the adopted shared bodies that Gold has no definition for
  # (generated from the 2026-11-09 link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_adopted.c")
  # The same for the 2026-11-11 adoptions: GoldTL names that Gold defines under
  # other names or not at all (generated from that day's link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_adopted2.c")
  # GoldTL global names that shared bodies adopted in the 2026-11-13 matching
  # lanes use and Gold does not define (generated from that day's link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_adopted3.c")
  # Functions the 2026-11-26 naming lanes renamed in shared callers whose Gold rows still have
  # no body under the new name (generated from that day's link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming.c")
  # The same for the 2026-11-27 naming batch n06 (generated from that day's link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming2.c")
  # Naming batch n07: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n07.c")
  # Naming batch n08: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n08.c")
  # Naming batch n09: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n09.c")
  # Naming batch n10: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n10.c")
  # Naming batch n11: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n11.c")
  # Naming batch n12: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n12.c")
  # Naming batch n13: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n13.c")
  # Naming batch n14: names shared callers use that no Gold body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n14.c")
  # Naming batch n15: names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n15.c")
  # Naming batch n16: names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n16.c")
  # Naming batch prs: names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_prs.c")
  # Naming batch n17: names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_n17.c")
  # Cross-import batch x01 (Gold rows rebound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x01.c")
  # Cross-import batch x02 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x02.c")
  # Cross-import batch x03 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x03.c")
  # Cross-import batch x04 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x04.c")
  # Cross-import batch x05 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x05.c")
  # Cross-import batch x06 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x06.c")
  # Cross-import batch x07 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x07.c")
  # Cross-import batch x08 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x08.c")
  # Cross-import batch x09 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x09.c")
  # Cross-import batch x11 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x11.c")
  # Cross-import batch x13 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x13.c")
  # Cross-import batch x15 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x15.c")
  # Cross-import batch x33 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x33.c")
  # Cross-import batch x36 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x36.c")
  # Cross-import batch x38 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x38.c")
  # Cross-import batch x39 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x39.c")
  # Cross-import batch x40 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x40.c")
  # Cross-import batch x41 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x41.c")
  # Cross-import batch x42 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x42.c")
  # Cross-import batch x43 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x43.c")
  # Cross-import batch merges (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_merges.c")
  # Cross-import batch x44 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x44.c")
  # Cross-import batch x48 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x48.c")
  # Cross-import batch x49 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x49.c")
  # Cross-import batch x50 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x50.c")
  # Cross-import batch x51 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x51.c")
  # Cross-import batch x52 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x52.c")
  # Cross-import batch x53 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x53.c")
  # Cross-import batch x54 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x54.c")
  # Cross-import batch x55 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x55.c")
  # Cross-import batch x56 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x56.c")
  # Cross-import batch x57 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x57.c")
  # Cross-import batch x58 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x58.c")
  # Cross-import batch x59 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x59.c")
  # Cross-import batch x60 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x60.c")
  # Cross-import batch rd1 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_rd1.c")
  # Cross-import batch x62 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x62.c")
  # Cross-import batch x64 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x64.c")
  # Cross-import batch x65 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x65.c")
  # Cross-import batch x67 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x67.c")
  # Cross-import batch rd3 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_rd3.c")
  # Cross-import batch names2 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_names2.c")
  # Cross-import batch rd4 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_rd4.c")
  # Cross-import batch x71 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x71.c")
  # Cross-import batch x73 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x73.c")
  # Cross-import batch x76 (rows bound onto shared bodies): names GOLD callers use that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_naming_x76.c")
  # Upstream-sync replay of swarm/wave-0 (2026-12-01): names the newly bound Gold bodies call
  # that no GOLD body defines yet (from its link log).
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_upsync.c")
  # Daily integration 2026-12-05: names the newly bound bodies call that no body defines yet.
  rebrew_append_scaffold(GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/gold/symbol_stubs_daily_20261205.c")

  # Preserve Gold contribution order for the two named D2 source files.
  set(_gold_init_controls "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/d2_InitScreenControls.c")
  list(REMOVE_ITEM GOLD_SOURCES "${_gold_init_controls}")
  list(FIND GOLD_SOURCES "${PROJECT_SOURCE_DIR}/src/Develop/Unassigned/GOLD.fcn_0052e080.c"
       _gold_init_controls_index)
  if(_gold_init_controls_index LESS 0)
    message(FATAL_ERROR "Gold screen-control contribution order anchor is missing")
  endif()
  list(INSERT GOLD_SOURCES ${_gold_init_controls_index} "${_gold_init_controls}")

  set(_gold_render_form "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/d2_RenderFormRecord.c")
  list(REMOVE_ITEM GOLD_SOURCES "${_gold_render_form}")
  list(FIND GOLD_SOURCES "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/GOLD.fcn_00585030.c"
       _gold_render_form_index)
  if(_gold_render_form_index LESS 0)
    message(FATAL_ERROR "Gold form-record contribution order anchor is missing")
  endif()
  list(INSERT GOLD_SOURCES ${_gold_render_form_index} "${_gold_render_form}")

  # Keep the reviewed Gold contribution order when naming the radio-image TU.
  # Gold otherwise uses path order; changing it moves unrelated compiled code.
  set(_gold_radio_images "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/d2_UpdateActiveSlotImages.c")
  list(FIND GOLD_SOURCES "${PROJECT_SOURCE_DIR}/src/Develop/Unassigned/GOLD.fcn_004c9400.c"
       _gold_radio_images_index)
  if(_gold_radio_images_index LESS 0)
    message(FATAL_ERROR "Gold radio-image contribution order anchor is missing")
  endif()
  list(REMOVE_ITEM GOLD_SOURCES "${_gold_radio_images}")
  list(INSERT GOLD_SOURCES ${_gold_radio_images_index} "${_gold_radio_images}")

  if(GOLD_SOURCES)
    add_executable(europa1400gold WIN32 ${GOLD_SOURCES})
    target_sources(europa1400gold PRIVATE src/Develop/DieGildeAddOn/game/client_tables.c)


    target_link_libraries(europa1400gold PRIVATE ${REBREW_EXTERNAL_LIBS})

    target_include_directories(europa1400gold PRIVATE
      "${PROJECT_SOURCE_DIR}/src"
    )

    set_property(TARGET europa1400gold PROPERTY OUTPUT_NAME "Europa1400Gold")
    set_property(TARGET europa1400gold PROPERTY SUFFIX ".exe")

  else()
    message(STATUS "Europa1400Gold: cmake-sources selected no TUs — skipping")
  endif()
endif()

# ---------------------------------------------------------------------------
# Europa1400Gold_TL.exe comparison target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_GOLDTL)
  # Same rule as server.dll: marker-selected, never globbed.
  if(EXISTS "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
    set(_REBREW_GOLDTL_BIN "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
  else()
    find_program(_REBREW_GOLDTL_BIN rebrew REQUIRED)
  endif()
  execute_process(
    COMMAND "${_REBREW_GOLDTL_BIN}" build cmake-sources --target "Europa1400Gold_TL.exe"
            -o ${CMAKE_BINARY_DIR}/rebrew-sources-goldtl.cmake
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    RESULT_VARIABLE _REBREW_GOLDTL_RC)
  if(NOT _REBREW_GOLDTL_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build cmake-sources failed for Europa1400Gold_TL.exe")
  endif()
  include(${CMAKE_BINARY_DIR}/rebrew-sources-goldtl.cmake)
  set(GOLDTL_SOURCES ${REBREW_SOURCES})
  # zlib is compiled here and the archive's zlib members stay out of
  # d3dx8-includes.rsp; minizip's unzip.c comes from this helper too.
  rebrew_append_client_zlib(GOLDTL_SOURCES)
  rebrew_apply_scaffold_omits(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/omitted-sources.cmake")
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs.c")
  # Placeholders for the externals symbol_stubs.c did not cover (generated by
  # rebrew build symbol-stubs from the 2026-11-08 link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_extra.c")
  # Conflicting fastcall signatures need distinct C translation units.
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/abi_stubs.c")
  # Zero-valued definitions for data symbols with a row but no owning TU yet.
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/data_scaffold.c")
  # Fastcall band placeholders that complete the comparison link.
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/link_scaffold.c")
  # Naming batch n13: Gold renames that GoldTL callers of Gold-address placeholders now use (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_n13.c")
  # Naming batch n15: names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_n15.c")
  # Naming batch n16: names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_n16.c")
  # Naming batch prs: names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_prs.c")
  # Naming batch n17: names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_n17.c")
  # Cross-import batch x09 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x09.c")
  # Cross-import batch x43 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x43.c")
  # Cross-import batch rd1 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_rd1.c")
  # Cross-import batch x66 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x66.c")
  # Cross-import batch x68 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x68.c")
  # Cross-import batch x69 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x69.c")
  # Cross-import batch rd3 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_rd3.c")
  # Cross-import batch names2 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_names2.c")
  # Cross-import batch rd4 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_rd4.c")
  # Cross-import batch x71 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x71.c")
  # Cross-import batch x73 (rows bound onto shared bodies): names GOLDTL callers use that no GOLDTL body defines yet (from its link log).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_naming_x73.c")
  # German twins: data globals that raw English addresses in shared bodies now name and no GOLDTL
  # body defines yet (rebrew build symbol-stubs from the GoldTL link log; placeholders link, they do not run).
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_de_twins.c")
  # Daily integration 2026-12-05: names the newly bound bodies call that no body defines yet.
  rebrew_append_scaffold(GOLDTL_SOURCES
    "${PROJECT_SOURCE_DIR}/stubs/goldtl/symbol_stubs_daily_20261205.c")
  # Two shim definitions call GOLD-side symbols; the callee bodies belong to
  # the other client and are not part of this image, so the symbols come from
  # link_scaffold.c instead of dragging that target's closures in.


  # The reference carries zlib's minigzip functions at 0x462500-0x462930
  # (error, gz_uncompress, file_compress, file_uncompress, main), so the TL
  # scaffold compiles minigzip.c even though the helper omits it for the
  # other targets.
  list(APPEND GOLDTL_SOURCES "${PROJECT_SOURCE_DIR}/references/zlib/minigzip.c")

  # The XP image member uses the plain-C JPEG/PNG objects selected below.
  set(_GOLDTL_XP_D3DX "${PROJECT_SOURCE_DIR}/references/dxsdk8/lib/d3dx8-xpsp1.lib")
  find_program(_GOLDTL_LLVM_AR NAMES llvm-ar REQUIRED)
  set(_GOLDTL_XP_IMAGE "${CMAKE_CURRENT_BINARY_DIR}/xp-cd3dximage.obj")
  set(_GOLDTL_XP_JERROR "${CMAKE_CURRENT_BINARY_DIR}/xp-jerror.obj")
  set(XP_ARCHIVE "${_GOLDTL_XP_D3DX}")
  set(XP_AR "${_GOLDTL_LLVM_AR}")
  set(XP_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}")
  include("${PROJECT_SOURCE_DIR}/cmake/extract-xp-objects.cmake")
  add_custom_command(
    OUTPUT "${_GOLDTL_XP_IMAGE}" "${_GOLDTL_XP_JERROR}"
    COMMAND "${CMAKE_COMMAND}"
      "-DXP_ARCHIVE=${_GOLDTL_XP_D3DX}" "-DXP_AR=${_GOLDTL_LLVM_AR}"
      "-DXP_OUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}"
      -P "${PROJECT_SOURCE_DIR}/cmake/extract-xp-objects.cmake"
    DEPENDS "${_GOLDTL_XP_D3DX}" "${PROJECT_SOURCE_DIR}/cmake/extract-xp-objects.cmake"
    COMMENT "Extract and verify XP SP1 D3DX8 objects"
    VERBATIM)
  set_source_files_properties("${_GOLDTL_XP_IMAGE}" "${_GOLDTL_XP_JERROR}"
    PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_GOLDTL_XP_D3DX}")
  list(APPEND GOLDTL_SOURCES "${_GOLDTL_XP_IMAGE}" "${_GOLDTL_XP_JERROR}")

  # Supplementary objects include code and PCH records.
  # First-VA overrides order selected code objects; unknown VAs sort last.
  file(GLOB GOLDTL_DX8_SUPP CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/references/dxsdk8/supp/*.obj")
  list(APPEND GOLDTL_SOURCES ${GOLDTL_DX8_SUPP})

  # Sort inputs by first-function VA using bindings and explicit overrides.
  # Verify actual linked placement after the link.
  execute_process(
    COMMAND "${_REBREW_GOLDTL_BIN}" build order-sources ${GOLDTL_SOURCES}
      --target "Europa1400Gold_TL.exe" --module GOLDTL
      --first-va adler32.c=0x45d3f0
      --first-va crc32.c=0x45d600
      --first-va deflate.c=0x45da70
      --first-va gzio.c=0x45ee00
      --first-va infblock.c=0x45fc50
      --first-va infcodes.c=0x460a50
      --first-va inffast.c=0x4611b0
      --first-va inflate.c=0x461560
      --first-va inftrees.c=0x462200
      --first-va trees.c=0x462da0
      --first-va unzip.c=0x4645a0
      --first-va minigzip.c=0x462500
      --first-va xp-cd3dximage.obj=0x0061e196
      --first-va xp-jerror.obj=0x0062ecc6
      --first-va jcomapi.obj=0x0063e84b
      --first-va jdmarker.obj=0x0062d5df
      --first-va png.obj=0x0062fcce
      --first-va pngget.obj=0x0062f9df
      --first-va pngread.obj=0x0062d059
      --first-va pngrtran.obj=0x0062fd99
      --first-va pngrutil.obj=0x0063f638
      --first-va pngset.obj=0x00631aa6
      --first-va pngtrans.obj=0x00630bfa
      --first-va pngwrite.obj=0x0062f059
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    OUTPUT_VARIABLE GOLDTL_ORDERED
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE GOLDTL_ORDER_RC)
  if(NOT GOLDTL_ORDER_RC EQUAL 0)
    message(FATAL_ERROR "rebrew build order-sources failed for Europa1400Gold_TL.exe")
  endif()
  string(REPLACE "\n" ";" GOLDTL_SOURCES "${GOLDTL_ORDERED}")

  if(GOLDTL_SOURCES)
    add_executable(europa1400gold_tl WIN32 ${GOLDTL_SOURCES})
    target_sources(europa1400gold_tl PRIVATE src/Develop/DieGildeAddOn/game/client_tables.c)


    # Move CTLFWR32 to the end: it sits before LIBCMT in the configured list and
    # its Util.Obj satisfies common CRT symbols for the C++ archive members,
    # which drags 14 imports the reference does not have.
    set(_GOLDTL_EXTERNAL_LIBS)
    set(_GOLDTL_CTL_LIBS)
    foreach(_lib IN LISTS REBREW_EXTERNAL_LIBS)
      if(_lib MATCHES "CTLFWR32")
        list(APPEND _GOLDTL_CTL_LIBS "${_lib}")
      else()
        list(APPEND _GOLDTL_EXTERNAL_LIBS "${_lib}")
      endif()
    endforeach()
    list(APPEND _GOLDTL_EXTERNAL_LIBS ${_GOLDTL_CTL_LIBS})
    target_link_libraries(europa1400gold_tl PRIVATE ${_GOLDTL_EXTERNAL_LIBS})
    # DirectX 8 import libraries the reference imports but the project does
    # not otherwise reference; see docs/directx-inputs.md for provenance.
    # Their import descriptors add DDRAW,
    # DINPUT8 and d3d8 entries to the import table when included.
    target_link_libraries(europa1400gold_tl PRIVATE
      "${PROJECT_SOURCE_DIR}/references/dxsdk8/lib/ddraw.lib"
      "${PROJECT_SOURCE_DIR}/references/dxsdk8/lib/dinput8.lib"
      "${PROJECT_SOURCE_DIR}/references/dxsdk8/lib/d3d8.lib")
    # Force the reference's import members; see layout/.../import-includes.rsp.
    target_link_options(europa1400gold_tl PRIVATE
      "@${PROJECT_SOURCE_DIR}/layout/Europa1400Gold_TL.exe/import-includes.rsp")
    # The old forced-member list was removed on 2026-10-30 and remains in
    # layout/Europa1400Gold_TL.exe/d3dx8-includes.rsp as historical evidence.
    # readd-symbols.rsp still forces archive symbols. The explicit member list
    # is currently empty; neither list proves original provider selection.
    target_include_directories(europa1400gold_tl PRIVATE
      "${PROJECT_SOURCE_DIR}/src"
    )

    # Compile the C++ CTL globals explicitly with /TP.
    # Link the resulting object after the archives; the member list is optional.
    set(_GOLDTL_CTL_STUB "${CMAKE_CURRENT_BINARY_DIR}/ctl_locale_stubs.obj")
    add_custom_command(
      OUTPUT "${_GOLDTL_CTL_STUB}"
      COMMAND "${_REBREW_GOLDTL_BIN}" build driver cl --
        /REBREW_TOOLCHAIN:msvc-6.0-sp5-pp /c /TP /MT
        "/Fo${_GOLDTL_CTL_STUB}"
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/ctl_locale_stubs.cpp"
      DEPENDS "${PROJECT_SOURCE_DIR}/stubs/goldtl/ctl_locale_stubs.cpp"
      COMMENT "Compile the C++ CTL locale-global displacement (TL only)"
      VERBATIM)
    add_custom_target(goldtl_ctl_locale DEPENDS "${_GOLDTL_CTL_STUB}")
    add_dependencies(europa1400gold_tl goldtl_ctl_locale)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
      "${PROJECT_SOURCE_DIR}/stubs/goldtl/readd-members.cmake")
    include("${PROJECT_SOURCE_DIR}/stubs/goldtl/readd-members.cmake")
    set(_GOLDTL_READD_OBJS "${_GOLDTL_CTL_STUB}")
    foreach(_member IN LISTS GOLDTL_READD_MEMBERS)
      list(APPEND _GOLDTL_READD_OBJS
        "${PROJECT_SOURCE_DIR}/.scratch/libs/d3dx8/${_member}")
    endforeach()
    target_link_libraries(europa1400gold_tl PRIVATE ${_GOLDTL_READD_OBJS})
    target_link_options(europa1400gold_tl PRIVATE
      "@${PROJECT_SOURCE_DIR}/stubs/goldtl/readd-symbols.rsp")
    set_property(TARGET europa1400gold_tl APPEND PROPERTY LINK_DEPENDS
      "${PROJECT_SOURCE_DIR}/layout/Europa1400Gold_TL.exe/import-includes.rsp"
      "${PROJECT_SOURCE_DIR}/stubs/goldtl/readd-symbols.rsp")


    # Resource section, TL only. The reference .rsrc holds RT_ICON ids 1 and 2
    # (32x32 and 16x16, 4bpp) under RT_GROUP_ICON id 101 in language 0x407.
    # Both images were extracted from original/Europa1400Gold_TL.exe; rc from
    # the msvc-6.0-sp5-pp image compiles them into a .res, and LINK builds the
    # .rsrc section from it.
    find_program(REBREW_DOCKER_BIN NAMES docker REQUIRED)
    set(_GOLDTL_RES_DIR "${CMAKE_CURRENT_BINARY_DIR}/goldtl-res")
    set(_GOLDTL_RES "${_GOLDTL_RES_DIR}/goldtl_app.res")
    add_custom_command(
      OUTPUT "${_GOLDTL_RES}"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${_GOLDTL_RES_DIR}"
      COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.ico"
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.rc"
        "${_GOLDTL_RES_DIR}"
      COMMAND "${REBREW_DOCKER_BIN}" run --rm --network=none --pull=never
        -v "${_GOLDTL_RES_DIR}:/work" -w /work
        --entrypoint wine "rebrew/msvc:6.0-sp5-pp-win32"
        /opt/msvc6.0-sp5-pp/Common/MSDev98/Bin/RC.EXE
        /fo goldtl_app.res goldtl_app.rc
      DEPENDS
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.ico"
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.rc"
      COMMENT "Compile Europa1400Gold_TL resources with rc (MSVC 6)"
      VERBATIM)
    add_custom_target(goldtl_resource DEPENDS "${_GOLDTL_RES}")
    add_dependencies(europa1400gold_tl goldtl_resource)
    target_link_libraries(europa1400gold_tl PRIVATE "${_GOLDTL_RES}")

    set_property(TARGET europa1400gold_tl PROPERTY OUTPUT_NAME "Europa1400Gold_TL")
    set_property(TARGET europa1400gold_tl PROPERTY SUFFIX ".exe")

  else()
    message(STATUS "Europa1400Gold_TL: cmake-sources selected no TUs — skipping")
  endif()
endif()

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

  set(CMAKE_C_FLAGS "/W3 /D \"WIN32\" /D \"_WINDOWS\" /D \"_WIN32_WINNT=0x0400\"")
  set(CMAKE_C_FLAGS_DEBUG "/Gm /Zi /Od /D \"_DEBUG\"")
  set(CMAKE_C_FLAGS_RELEASE "/D \"NDEBUG\"")
  set(CMAKE_C_FLAGS_RELWITHDEBINFO "/Zi /D \"NDEBUG\"")
  set(CMAKE_C_FLAGS_MINSIZEREL "/O1 /D \"NDEBUG\"")

  set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
  set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
  set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/incremental:no")
  set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
  set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "/incremental:no")

  set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

  set(CMAKE_SHARED_LINKER_FLAGS "/machine:I386")
  set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
  set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/incremental:no")
  set(CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
  set(CMAKE_SHARED_LINKER_FLAGS_MINSIZEREL "/incremental:no")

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
    execute_process(
      COMMAND "${_REBREW_SERVERDE_BIN}" binary pe --target server_de.dll --json
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
      RESULT_VARIABLE _SERVERDE_PE_RC OUTPUT_VARIABLE _SERVERDE_PE
      OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT _SERVERDE_PE_RC EQUAL 0)
      message(FATAL_ERROR "Cannot read native server_de.dll build timestamps")
    endif()
    string(JSON _SERVERDE_LINK_EPOCH GET "${_SERVERDE_PE}" timestamp)
    string(JSON _SERVERDE_EXPORT_EPOCH GET "${_SERVERDE_PE}" export_timestamp)
    set(_SERVERDE_EXPORT_DIR "${CMAKE_CURRENT_BINARY_DIR}/native-export-de")
    set(_SERVERDE_EXP "${_SERVERDE_EXPORT_DIR}/server.exp")
    set(_SERVERDE_ARCHIVE_COMMAND "${CMAKE_AR}")
    if(DEFINED REBREW_CMAKE_AR_COMMAND)
      set(_SERVERDE_ARCHIVE_COMMAND ${REBREW_CMAKE_AR_COMMAND})
    endif()
    add_custom_command(OUTPUT "${_SERVERDE_EXP}"
      BYPRODUCTS "${_SERVERDE_EXPORT_DIR}/server.lib"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${_SERVERDE_EXPORT_DIR}"
      COMMAND "${CMAKE_COMMAND}" -E env "SOURCE_DATE_EPOCH=${_SERVERDE_EXPORT_EPOCH}"
        ${_SERVERDE_ARCHIVE_COMMAND} /nologo /MACHINE:IX86
        "/DEF:${PROJECT_SOURCE_DIR}/src/server.def" "/OUT:${_SERVERDE_EXPORT_DIR}/server.lib"
      DEPENDS "${PROJECT_SOURCE_DIR}/src/server.def" "${PROJECT_SOURCE_DIR}/rebrew-project.toml"
      VERBATIM)
    set_source_files_properties("${_SERVERDE_EXP}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
    target_sources(server_de_dll PRIVATE "${_SERVERDE_EXP}")
    set_property(TARGET server_de_dll APPEND PROPERTY LINK_DEPENDS
      "${PROJECT_SOURCE_DIR}/layout/server_de.dll/native-archive-includes.rsp"
      "${PROJECT_SOURCE_DIR}/layout/server_de.dll/common-data-order.txt")
    set_property(TARGET server_de_dll PROPERTY RULE_LAUNCH_LINK
      "\"${CMAKE_COMMAND}\" -E env SOURCE_DATE_EPOCH=${_SERVERDE_LINK_EPOCH}")
    target_link_options(server_de_dll PRIVATE
      "/REBREW_TOOLCHAIN:msvc-6.0-sp5-crt"
      "/OPT:REF" "/NODEFAULTLIB:LIBCMTD"
      # Fold the two stock strncnt bodies at the native a_map.obj address.
      "/OPT:ICF"
      # LIBCMT objects in the reference's order, one /INCLUDE per object.
      "@${PROJECT_SOURCE_DIR}/layout/server_de.dll/native-archive-includes.rsp"
      # selectany and literal COMDATs in the German binary's order (O18; .scratch/de/r5/cdo_de.py).
      "/ORDER:@${PROJECT_SOURCE_DIR}/layout/server_de.dll/common-data-order.txt"
      "/MAP:${CMAKE_CURRENT_BINARY_DIR}/server.map")
  endif()
endif()

# The pinned SDK must be the selected input at configure time and at each link.
foreach(_client europa1400gold europa1400gold_tl)
  if(TARGET ${_client})
    get_target_property(_client_libs ${_client} LINK_LIBRARIES)
    list(FIND _client_libs "${MSS32_ARCHIVE}" _mss32_lib_index)
    if(_mss32_lib_index EQUAL -1)
      message(FATAL_ERROR "${_client} must select the pinned Miles archive in rebrew-project.toml")
    endif()
    set_property(TARGET ${_client} APPEND PROPERTY LINK_DEPENDS
      "${MSS32_ARCHIVE}" "${PROJECT_SOURCE_DIR}/cmake/verify-mss32.cmake")
    add_custom_command(TARGET ${_client} PRE_LINK
      COMMAND "${CMAKE_COMMAND}" "-DMSS32_ARCHIVE=${MSS32_ARCHIVE}"
              -P "${PROJECT_SOURCE_DIR}/cmake/verify-mss32.cmake"
      VERBATIM)

    # Client compilation uses each target's measured profile and runtime.
    if(MSVC_FOR_DECOMP)
      if(_client STREQUAL "europa1400gold")
        set(_client_reference_target "Europa1400Gold.exe")
        set(_client_rebrew_bin "${_REBREW_GOLD_BIN}")
      else()
        set(_client_reference_target "Europa1400Gold_TL.exe")
        set(_client_rebrew_bin "${_REBREW_GOLDTL_BIN}")
      endif()
      execute_process(
        COMMAND "${_client_rebrew_bin}" binary pe --target "${_client_reference_target}" --json
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        RESULT_VARIABLE _client_timestamp_rc OUTPUT_VARIABLE _client_timestamps
        OUTPUT_STRIP_TRAILING_WHITESPACE)
      if(NOT _client_timestamp_rc EQUAL 0)
        message(FATAL_ERROR "Cannot read native ${_client_reference_target} build timestamp")
      endif()
      string(JSON _client_link_epoch GET "${_client_timestamps}" timestamp)
      string(JSON _client_reference GET "${_client_timestamps}" binary)
      if(NOT "${_client_link_epoch}" MATCHES "^[0-9]+$" OR _client_link_epoch GREATER 2147483647)
        message(FATAL_ERROR "Native Wine clock requires client timestamp in 0..2147483647")
      endif()
      string(REPLACE ";" "\\;" _client_reference "${_client_reference}")
      set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/rebrew-project.toml" "${_client_reference}")
      set_property(TARGET ${_client} PROPERTY RULE_LAUNCH_LINK
        "\"${CMAKE_COMMAND}\" -E env SOURCE_DATE_EPOCH=${_client_link_epoch}")
      target_include_directories(${_client} PRIVATE
        "${PROJECT_SOURCE_DIR}/src/Develop"
        "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3")
      target_compile_options(${_client} PRIVATE
        "/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp")
      target_link_options(${_client} PRIVATE
        "/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp"
        # shortcut: retain the comparison graph until each target's native references are verified.
        # Gold's WinMain is still a stub; GoldTL has a reconstructed body.
        "/OPT:NOREF")
      if(_client STREQUAL "europa1400gold")
        set_property(TARGET ${_client} PROPERTY MSVC_RUNTIME_LIBRARY "")
        target_compile_options(${_client} PRIVATE "/ML")
      else()
        set_property(TARGET ${_client} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
      endif()
      if(REBREW_ALLOW_NAKED)
        target_compile_definitions(${_client} PRIVATE REBREW_ALLOW_NAKED=1)
      endif()
      target_link_options(${_client} PRIVATE
        "/MAP:$<TARGET_FILE_DIR:${_client}>/$<TARGET_FILE_BASE_NAME:${_client}>.map")
    endif()
  endif()
endforeach()

# ---------------------------------------------------------------------------
# Per-file CFLAGS come from rebrew-functions.toml, not from the sources
# ---------------------------------------------------------------------------
# `rebrew build cmake-flags` resolves each TU's effective flags from managed
# metadata and project defaults. Both TOML inputs are configure dependencies;
# the next build reconfigures. Source comments do not select compiler flags.
function(rebrew_apply_cflags target_name cmake_target source_list suffix)
  if(EXISTS "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
    set(REBREW_BIN "${PROJECT_SOURCE_DIR}/.venv/bin/rebrew")
  else()
    find_program(REBREW_BIN rebrew REQUIRED)
  endif()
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
    set(CLANGFORMAT_VERSION_REQUIRED "17.0")
    message(DEBUG "Found clang-format version ${CLANGFORMAT_VERSION} (needs ${CLANGFORMAT_VERSION_REQUIRED})")
    if(CLANGFORMAT_VERSION VERSION_GREATER_EQUAL "${CLANGFORMAT_VERSION_REQUIRED}")
      string(REPLACE ";" "\n" rebrew_sources_lines "${rebrew_sources}")
      file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/rebrew_sources.txt" "${rebrew_sources_lines}\n")
      add_custom_target(clang-format ${CLANGFORMAT_BIN} -i "--files=${CMAKE_CURRENT_BINARY_DIR}/rebrew_sources.txt")
    endif()
  endif()
endif()

# The deliverable is the raw toolchain output; verification reports remaining differences.
if(MSVC_FOR_DECOMP AND TARGET server_dll)
  add_custom_target(final
    COMMAND "${_REBREW_SRC_BIN}" verify --whole-binary --built "$<TARGET_FILE:server_dll>" --json --target server.dll
    DEPENDS server_dll
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    COMMENT "Verify raw server.dll against the reference"
    VERBATIM)
endif()
