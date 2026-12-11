# server.dll and German server_de.dll targets, included from CMakeLists.txt.

# LIB stamps the export directory separately from the PE header.
function(rebrew_server_exports target image subdir)
  rebrew_use_native_link_time(${target} "${image}" pe)
  string(JSON export_epoch GET "${pe}" export_timestamp)
  if(NOT "${export_epoch}" MATCHES "^[0-9]+$" OR export_epoch GREATER 2147483647)
    message(FATAL_ERROR "${image}: native Wine clock requires an export timestamp in 0..2147483647, got ${export_epoch}")
  endif()
  string(JSON reference GET "${pe}" binary)
  string(REPLACE ";" "\;" reference "${reference}")
  set(export_dir "${CMAKE_CURRENT_BINARY_DIR}/${subdir}")
  set(exp "${export_dir}/server.exp")
  # REBREW_CMAKE_AR_COMMAND carries its own wibo hermetic env (toolchain
  # file); the export stamp needs the wine clock + reference epoch, so run
  # the bare AR driver under the wine env instead of wrapping that command.
  set(archive_command "${CMAKE_AR}" build driver lib -- "/REBREW_TOOLCHAIN:${_rebrew_cmake_profile}")
  # DEPENDS_EXPLICIT_ONLY: the listed tools/inputs are the full dep set;
  # implicit deps (command outputs, CMAKE_COMMAND) must not retrigger
  # this stamp on every configure.
  add_custom_command(OUTPUT "${exp}" DEPENDS_EXPLICIT_ONLY
    BYPRODUCTS "${export_dir}/server.lib"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${export_dir}"
    # Full hermetic env: `cmake -E env` inherits the build shell's
    # LC_ALL/TZ/PYTHONHASHSEED, and the configure-time ENV pins do not
    # persist into the build shell that runs this custom command.
    COMMAND "${CMAKE_COMMAND}" -E env LC_ALL=C TZ=UTC PYTHONHASHSEED=0 REBREW_RUNNER=wine "SOURCE_DATE_EPOCH=${export_epoch}"
      ${archive_command} /nologo /MACHINE:IX86
      "/DEF:${PROJECT_SOURCE_DIR}/src/server.def" "/OUT:${export_dir}/server.lib"
    DEPENDS "${PROJECT_SOURCE_DIR}/src/server.def" "${reference}"
      "${PROJECT_SOURCE_DIR}/rebrew-project.toml" "${REBREW_BIN}"
    COMMENT "Build the server export library"
    VERBATIM)
  set_source_files_properties("${exp}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
  target_sources(${target} PRIVATE "${exp}")
endfunction()

# Link the late BSS archive after the stock libraries in both server editions.
function(rebrew_add_server target bss_target source_var)
  add_library(${target} SHARED ${${source_var}})
  add_library(${bss_target} STATIC "${PROJECT_SOURCE_DIR}/src/bss_layout/bss_late.c")
  target_include_directories(${target} PRIVATE
    # src/Develop mirrors the original source tree. src/ also holds build scaffolding.
    "${PROJECT_SOURCE_DIR}/src/Develop"
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3")
  target_link_libraries(${target} PRIVATE ${ARGN} ${bss_target})
  set_target_properties(${target} PROPERTIES OUTPUT_NAME server PREFIX "" SUFFIX ".dll")
endfunction()

# ---------------------------------------------------------------------------
# server.dll target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_SERVER)
  # Source metadata selects server TUs.
  # Unified tree: game logic shared by the targets lives once in
  # src/ (target identities live in the metadata stores). The source list is
  # metadata-selected (rebrew build cmake-sources), not globbed: a GOLD/GOLDTL-only
  # TU linked into server.dll is a composition break (foreign bytes at best,
  # duplicate symbols at worst).
  rebrew_load_target_inputs("server.dll" SERVER)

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

  # Order objects by original function VA and omit zlib files absent from
  # the original. The --first-va table supplies the
  # vendored files' first-function VAs (pristine vendor C remains unchanged); the
  # --exclude list drops files absent from the original server.dll.
  list(APPEND SERVER_SOURCES ${REBREW_ZLIB_SOURCES})
  list(REMOVE_DUPLICATES SERVER_SOURCES)
  rebrew_order_sources(SERVER_SOURCES server.dll SERVER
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
    --exclude compress.c --exclude uncompr.c)

  # Early BSS owners are ordinary objects. The bss_late static archive follows
  # the stock libraries to place its retained BSS later.
  list(FILTER SERVER_SOURCES EXCLUDE REGEX "/bss_late\\.c$")
  rebrew_add_server(server_dll bss_late SERVER_SOURCES ${SERVER_EXTERNAL_LIBS})

  if(MSVC_FOR_DECOMP)
    rebrew_server_exports(server_dll server.dll native-export)
    if(IS_DIRECTORY "${PROJECT_SOURCE_DIR}/cmake/toolchain-overlays")
      set_property(TARGET server_dll APPEND_STRING PROPERTY RULE_LAUNCH_LINK
        " \"REBREW_TOOLCHAIN_OVERLAY_DIR=${PROJECT_SOURCE_DIR}/cmake/toolchain-overlays\"")
    endif()
  else()
    target_sources(server_dll PRIVATE "${PROJECT_SOURCE_DIR}/src/server.def")
  endif()

  # Plain VC6 SP5 preserves all game matches and supplies the matching stock CRT.
  # The server's x87 comparisons exclude the Processor Pack code generator.
  # Per-file optimization flags resolve from metadata (rebrew_apply_cflags).

  # Unified sources carry client-only branches guarded by target macros; the
  # server reference does not have the client's savegame compensation code.
  target_compile_definitions(server_dll PRIVATE REBREW_SERVER=1)

  if (MSVC)
    target_compile_options(server_dll PRIVATE /W3)

    if (CMAKE_C_COMPILER_VERSION VERSION_GREATER_EQUAL "15")
      target_compile_definitions(server_dll PRIVATE "_CRT_SECURE_NO_WARNINGS")
    endif()
  endif()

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
  rebrew_load_target_inputs("server_de.dll" SERVERDE)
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
      src/Develop/Units/net/net.c
      src/Develop/DieGildeAddOn/game/spiel_data.c src/Develop/DieGildeAddOn/game/game_float_constants.c
      src/Develop/DieGildeAddOn/game/type_adjustments.c)
    list(APPEND SERVERDE_SOURCES "${PROJECT_SOURCE_DIR}/${_data_tu}")
  endforeach()

  # First VAs are the lowest SERVERDE row of each vendored file.
  rebrew_order_sources(SERVERDE_SOURCES server_de.dll SERVERDE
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
    --first-va spiel_data.c=0x100140ef)

  # bss_late_de supplies this unit after the stock libraries.
  list(FILTER SERVERDE_SOURCES EXCLUDE REGEX "/bss_late\\.c$")
  # The first zlib version literal comes from the discarded compression API.
  list(FILTER SERVERDE_SOURCES EXCLUDE REGEX "/(compress|readonly_strings)\\.c$")
  list(FIND SERVERDE_SOURCES "${PROJECT_SOURCE_DIR}/references/zlib/crc32.c" _crc32_index)
  list(INSERT SERVERDE_SOURCES ${_crc32_index} "${PROJECT_SOURCE_DIR}/references/zlib/compress.c")
  rebrew_add_server(server_de_dll bss_late_de SERVERDE_SOURCES ${SERVERDE_EXTERNAL_LIBS})
  if(EXISTS "${_SERVERDE_PSDK}/kernel32.lib")
    target_link_directories(server_de_dll BEFORE PRIVATE "${_SERVERDE_PSDK}")
  endif()
  target_compile_definitions(bss_late_de PRIVATE REBREW_SERVERDE)
  list(LENGTH SERVERDE_SOURCES _SERVERDE_COUNT)
  message(STATUS "server_de.dll: ${_SERVERDE_COUNT} source files")
endif()
