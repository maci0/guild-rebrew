# Client comparison targets, included from CMakeLists.txt.

# ---------------------------------------------------------------------------
# Client comparison link helpers
# ---------------------------------------------------------------------------

# Clients link the shared table definitions after their selected sources: tables, the
# constants and tables they share with the server, and the start values of variables.
function(rebrew_add_client target output source_var)
  add_executable(${target} WIN32 ${${source_var}})
  target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
  set_target_properties(${target} PROPERTIES OUTPUT_NAME "${output}" SUFFIX ".exe")
endfunction()

# Link a client against LIBRARIES in this order. LINK searches SEARCH, then the
# Visual Studio .NET 2003 directory, then VC6's. Libraries there go by name: under a
# second spelling of its path LINK would take the default library that CMake appends
# for another one and load its members too late. docs/directx-inputs.md#library-order
function(rebrew_client_libraries target)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "SEARCH;LIBRARIES")
  set(_dirs ${arg_SEARCH} "${PROJECT_SOURCE_DIR}/references/vs2003-psdk/lib")
  set(_libs)
  foreach(_lib IN LISTS arg_LIBRARIES)
    get_filename_component(_dir "${_lib}" DIRECTORY)
    if(_dir AND NOT EXISTS "${_lib}")
      message(FATAL_ERROR "${target} links ${_lib}, which is missing. "
        "Extract it as described in docs/platform-sdk-inputs.md and docs/directx-inputs.md.")
    elseif(_dir IN_LIST _dirs)
      get_filename_component(_lib "${_lib}" NAME)
    endif()
    list(APPEND _libs "${_lib}")
  endforeach()
  target_link_directories(${target} BEFORE PRIVATE ${_dirs})
  target_link_libraries(${target} PRIVATE ${_libs})
endfunction()

# Prefer VS .NET 2003 Platform SDK libraries when present for Gold/GoldDE,
# keeping configured explicit archive paths and falling back to VC6 libs
# (e.g. DINPUT.lib, LIBC.lib) when absent.
function(rebrew_gold_libraries target)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "LIBRARIES")
  set(_psdk_dir "${PROJECT_SOURCE_DIR}/references/vs2003-psdk/lib")
  set(_use_psdk FALSE)
  set(_libs)
  foreach(_lib IN LISTS arg_LIBRARIES)
    get_filename_component(_dir "${_lib}" DIRECTORY)
    if(NOT _dir)
      string(TOLOWER "${_lib}" _lower)
      if(EXISTS "${_psdk_dir}/${_lower}")
        set(_use_psdk TRUE)
        set(_lib "${_lower}")
      endif()
    endif()
    list(APPEND _libs "${_lib}")
  endforeach()
  if(_use_psdk)
    target_link_directories(${target} BEFORE PRIVATE "${_psdk_dir}")
  endif()
  if(EXISTS "${_psdk_dir}/dxguid.lib")
    target_compile_definitions(${target} PRIVATE REBREW_GOLD_PSDK_DXGUID)
  endif()
  target_link_libraries(${target} PRIVATE ${_libs})
endfunction()

# Reuse vendored zlib sources (including minigzip.c) in all client builds.
function(rebrew_append_client_zlib source_var)
  set(_sources ${${source_var}})
  foreach(_path IN LISTS REBREW_ZLIB_SOURCES)
    if(NOT _path IN_LIST _sources)
      list(APPEND _sources "${_path}")
    endif()
  endforeach()
  set(_minigzip "${PROJECT_SOURCE_DIR}/references/zlib/minigzip.c")
  if(NOT _minigzip IN_LIST _sources)
    list(APPEND _sources "${_minigzip}")
  endif()
  # Prefer the zlib copy when both vendor paths provide the same file.
  foreach(_zl IN LISTS _sources)
    if(_zl MATCHES "(^|/)references/zlib-1\\.1\\.3/([^/]+\\.c)$")
      set(_zname "${CMAKE_MATCH_2}")
      set(_ztwin "")
      foreach(_zo IN LISTS _sources)
        if(_zo MATCHES "(^|/)references/zlib/${_zname}$")
          set(_ztwin "${_zo}")
        endif()
      endforeach()
      if(_ztwin)
        list(REMOVE_ITEM _sources "${_zl}")
      endif()
    endif()
  endforeach()
  set(${source_var} ${_sources} PARENT_SCOPE)
endfunction()

# Apply reviewed omissions, then append optional scaffolds in link order.
function(rebrew_add_client_scaffolds source_var edition)
  set(_sources ${${source_var}})
  set(_scaffold_dir "${PROJECT_SOURCE_DIR}/stubs/${edition}")
  set(_omit_file "${_scaffold_dir}/omitted-sources.cmake")
  set(REBREW_SCAFFOLD_OMITS "")
  file(GLOB _omit_presence CONFIGURE_DEPENDS "${_omit_file}")
  if(EXISTS "${_omit_file}")
    include("${_omit_file}")
  endif()
  foreach(_omit IN LISTS REBREW_SCAFFOLD_OMITS)
    if(NOT IS_ABSOLUTE "${_omit}")
      set(_omit "${PROJECT_SOURCE_DIR}/${_omit}")
    endif()
    list(REMOVE_ITEM _sources "${_omit}")
  endforeach()
  foreach(_name IN LISTS ARGN)
    set(_path "${_scaffold_dir}/${_name}")
    file(GLOB _scaffold_presence CONFIGURE_DEPENDS "${_path}")
    if(EXISTS "${_path}")
      list(APPEND _sources "${_path}")
    endif()
  endforeach()
  set(${source_var} ${_sources} PARENT_SCOPE)
endfunction()

# ---------------------------------------------------------------------------
# Europa1400Gold.exe comparison target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_GOLD)
  # Same rule as server.dll: marker-selected, never globbed. The shared tree
  # holds SERVER/GOLDTL TUs that must not link into the GOLD client.
  rebrew_load_target_inputs("Europa1400Gold.exe" GOLD)
  list(FILTER GOLD_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLD_SOURCES)
  rebrew_add_client_scaffolds(GOLD_SOURCES gold)
  # Include the 5 /OPT:REF-stripped shared client TUs present in the original
  # VC6 project so Rich 48/9044 moves closer to the original 157 C TUs.
  list(APPEND GOLD_SOURCES
    "${PROJECT_SOURCE_DIR}/src/Develop/DieGildeAddOn/windows/debug.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/cmd/cmd_a_math.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/shp_surface.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d3/d3_memory.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/evt/evt_world.c")

  # LINK writes the objects in the order of its command line.
  rebrew_order_sources(GOLD_SOURCES "Europa1400Gold.exe" GOLD
    --first-va adler32.c=0x004616c0
    --first-va compress.c=0x004617e0
    --first-va crc32.c=0x004617f0
    --first-va deflate.c=0x00461930
    --first-va gzio.c=0x00462c40
    --first-va infblock.c=0x00463740
    --first-va infcodes.c=0x004644f0
    --first-va inffast.c=0x00464c50
    --first-va inflate.c=0x00464fb0
    --first-va inftrees.c=0x00465590
    --first-va infutil.c=0x00465cb0
    --first-va minigzip.c=0x00465de0
    --first-va trees.c=0x00465df0
    --first-va uncompr.c=0x00467820
    --first-va unzip.c=0x00467830
    --first-va zutil.c=0x00468760
    --first-va cmd_a_math.c=0x0040b500
    --first-va evt_world.c=0x00422000
    --first-va d3_memory.c=0x00451000
    --first-va shp_surface.c=0x0047cc00
    --first-va debug.c=0x00581000
    --first-va useobject.c=0x005cf970)

  if(GOLD_SOURCES)
    rebrew_add_client(europa1400gold Europa1400Gold GOLD_SOURCES)
    rebrew_gold_libraries(europa1400gold LIBRARIES ${GOLD_EXTERNAL_LIBS})
    target_link_options(europa1400gold PRIVATE "/OPT:REF" "/OPT:ICF")
  else()
    message(STATUS "Europa1400Gold: cmake-sources selected no TUs -- skipping")
  endif()
endif()

# ---------------------------------------------------------------------------
# Europa1400Gold_TL.exe comparison target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_GOLDTL)
  # Same rule as server.dll: marker-selected, never globbed.
  rebrew_load_target_inputs("Europa1400Gold_TL.exe" GOLDTL)
  list(FILTER GOLDTL_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLDTL_SOURCES)
  rebrew_add_client_scaffolds(GOLDTL_SOURCES goldtl)

  # Sort inputs by first-function VA using bindings and explicit overrides.
  # Verify actual linked placement after the link.
  rebrew_order_sources(GOLDTL_SOURCES "Europa1400Gold_TL.exe" GOLDTL
    --first-va adler32.c=0x0045d3f0
    --first-va compress.c=0x0045d520
    --first-va crc32.c=0x0045d5f0
    --first-va deflate.c=0x0045d740
    --first-va gzio.c=0x0045ee00
    --first-va infblock.c=0x0045fc50
    --first-va infcodes.c=0x00460a50
    --first-va inffast.c=0x004611b0
    --first-va inflate.c=0x00461510
    --first-va inftrees.c=0x00461ca0
    --first-va infutil.c=0x004623c0
    --first-va minigzip.c=0x00462500
    --first-va trees.c=0x00462a00
    --first-va uncompr.c=0x00464500
    --first-va unzip.c=0x004645a0
    --first-va zutil.c=0x004657f0)

  if(GOLDTL_SOURCES)
    rebrew_add_client(europa1400gold_tl Europa1400Gold_TL GOLDTL_SOURCES)

    rebrew_client_libraries(europa1400gold_tl LIBRARIES ${GOLDTL_EXTERNAL_LIBS})
    # The original was linked with /DEBUG (which implies /OPT:NOREF and emits
    # the 0x1c-byte PE DEBUG directory shifting .rdata by +0x20).
    target_link_options(europa1400gold_tl PRIVATE "/DEBUG")
  else()
    message(STATUS "Europa1400Gold_TL: cmake-sources selected no TUs -- skipping")
  endif()
endif()

if(REBREW_BUILD_GOLDDETL)
  rebrew_load_target_inputs("GildeGold_TL.exe" GOLDDETL)
  list(FILTER GOLDDETL_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLDDETL_SOURCES)
  rebrew_add_client_scaffolds(GOLDDETL_SOURCES golddetl)
  # Include the 5 /OPT:REF-stripped shared client TUs present in the original
  # VC6 project so LINK 6.0 matches the original 153-C-TU Rich count and
  # pre-/OPT:REF library resolution naturally.
  list(APPEND GOLDDETL_SOURCES
    "${PROJECT_SOURCE_DIR}/src/Develop/DieGildeAddOn/windows/debug.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/cmd/cmd_a_math.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/shp_blit.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d3/d3_memory.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/evt/evt_world.c")
  rebrew_order_sources(GOLDDETL_SOURCES "GildeGold_TL.exe" GOLDDETL
    --first-va adler32.c=0x004523a0
    --first-va compress.c=0x004524c0
    --first-va crc32.c=0x004524d0
    --first-va deflate.c=0x00452610
    --first-va gzio.c=0x00453920
    --first-va infblock.c=0x00454430
    --first-va infcodes.c=0x004551e0
    --first-va inffast.c=0x00455940
    --first-va inflate.c=0x00455ca0
    --first-va inftrees.c=0x00456280
    --first-va infutil.c=0x004569a0
    --first-va minigzip.c=0x00456ad0
    --first-va trees.c=0x00456ae0
    --first-va uncompr.c=0x00458510
    --first-va unzip.c=0x00458520
    --first-va zutil.c=0x00459450
    --first-va cmd_a_math.c=0x0040b290
    --first-va evt_world.c=0x0041b630
    --first-va d3_memory.c=0x0044f380
    --first-va shp_blit.c=0x00469550
    --first-va he_core.c=0x005570b0
    --first-va debug.c=0x00597e50)
  rebrew_add_client(gildegold_tl GildeGold_TL GOLDDETL_SOURCES)
  rebrew_client_libraries(gildegold_tl LIBRARIES ${GOLDDETL_EXTERNAL_LIBS})
  target_link_options(gildegold_tl PRIVATE "/OPT:REF" "/OPT:ICF")
endif()

if(REBREW_BUILD_GOLDDE)
  rebrew_load_target_inputs("GildeGold.exe" GOLDDE)
  list(FILTER GOLDDE_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLDDE_SOURCES)
  rebrew_add_client_scaffolds(GOLDDE_SOURCES goldde)
  # Include the 5 /OPT:REF-stripped shared client TUs present in the original
  # VC6 project so Rich 48/9044 moves closer to the original 157 C TUs.
  list(APPEND GOLDDE_SOURCES
    "${PROJECT_SOURCE_DIR}/src/Develop/DieGildeAddOn/windows/debug.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/cmd/cmd_a_math.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/shp_surface.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d3/d3_memory.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/evt/evt_world.c")
  rebrew_order_sources(GOLDDE_SOURCES "GildeGold.exe" GOLDDE
    --first-va adler32.c=0x004616d0
    --first-va compress.c=0x004617f0
    --first-va crc32.c=0x00461800
    --first-va deflate.c=0x00461940
    --first-va gzio.c=0x00462c50
    --first-va infblock.c=0x00463750
    --first-va infcodes.c=0x00464500
    --first-va inffast.c=0x00464c60
    --first-va inflate.c=0x00464fc0
    --first-va inftrees.c=0x004655a0
    --first-va infutil.c=0x00465cc0
    --first-va minigzip.c=0x00465df0
    --first-va trees.c=0x00465e00
    --first-va uncompr.c=0x00467830
    --first-va unzip.c=0x00467840
    --first-va zutil.c=0x00468770
    --first-va cmd_a_math.c=0x0040b500
    --first-va evt_world.c=0x00422000
    --first-va d3_memory.c=0x00451000
    --first-va shp_surface.c=0x0047cc00
    --first-va he_events.c=0x00541280
    --first-va debug.c=0x00581000
    --first-va useobject.c=0x005cf820)
  rebrew_add_client(gildegold GildeGold GOLDDE_SOURCES)
  rebrew_gold_libraries(gildegold LIBRARIES ${GOLDDE_EXTERNAL_LIBS})
  target_link_options(gildegold PRIVATE "/OPT:REF" "/OPT:ICF")
endif()

# All four originals carry the same resources. LINK gets the .res itself and runs
# CVTRES 5.00 on it, which the Rich header records.
if(REBREW_BUILD_GOLD OR REBREW_BUILD_GOLDTL OR REBREW_BUILD_GOLDDE OR REBREW_BUILD_GOLDDETL)
  set(_client_rc_dir "${PROJECT_SOURCE_DIR}/stubs/res")
  set(_client_res "${CMAKE_CURRENT_BINARY_DIR}/client.res")
  add_custom_command(OUTPUT "${_client_res}"
    # RC.EXE aborts under wibo.
    COMMAND "${CMAKE_COMMAND}" -E env --unset=SOURCE_DATE_EPOCH ${REBREW_CMAKE_ENV} REBREW_RUNNER=wine
      "${REBREW_BIN}" build driver rc --
      /REBREW_TOOLCHAIN:msvc-6.0-sp5-pp /fo "${_client_res}" client.rc
    WORKING_DIRECTORY "${_client_rc_dir}"
    DEPENDS "${_client_rc_dir}/client.rc" "${_client_rc_dir}/client.ico" "${REBREW_BIN}"
    DEPENDS_EXPLICIT_ONLY
    COMMENT "Compile the client resources"
    VERBATIM)
  add_custom_target(client_resource DEPENDS "${_client_res}"
    COMMENT "Build the client resource file")
endif()

# The pinned SDK must be the selected input at configure time and at each link.
foreach(_client europa1400gold europa1400gold_tl gildegold gildegold_tl)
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
      COMMENT "Verify the pinned Miles archive is the selected input"
      VERBATIM)

    # Client compilation uses each target's measured profile and runtime.
    if(MSVC_FOR_DECOMP)
      if(_client STREQUAL "europa1400gold")
        set(_client_reference_target "Europa1400Gold.exe")
        set(_client_stub_dir gold)
      elseif(_client STREQUAL "europa1400gold_tl")
        set(_client_reference_target "Europa1400Gold_TL.exe")
        set(_client_stub_dir goldtl)
      elseif(_client STREQUAL "gildegold")
        set(_client_reference_target "GildeGold.exe")
        set(_client_stub_dir goldde)
      else()
        set(_client_reference_target "GildeGold_TL.exe")
        set(_client_stub_dir golddetl)
      endif()
      rebrew_use_native_link_time(${_client} "${_client_reference_target}" wine)
      if(_client STREQUAL "europa1400gold_tl")
        # Two-pass link against a private D: Wine mapping reproduces the exact
        # NB10 record (signature 0x3ffd22bc, age 2, D:\develop\...\Europa1400Exp_TL.pdb)
        # and PE timestamp 0x3ffed232 purely via LINK.EXE.
        get_filename_component(_rebrew_venv_bin "${REBREW_BIN}" DIRECTORY)
        set(_goldtl_link_launcher
          " \"${REBREW_BIN}\" build warm-sessions --workers 1 --"
          " \"${_rebrew_venv_bin}/python\""
          " \"${PROJECT_SOURCE_DIR}/scripts/goldtl_link.py\""
          " \"${PROJECT_SOURCE_DIR}\"")
        string(JOIN "" _goldtl_link_launcher ${_goldtl_link_launcher})
        set_property(TARGET ${_client} APPEND_STRING PROPERTY RULE_LAUNCH_LINK
          "${_goldtl_link_launcher}")
        set_property(TARGET ${_client} APPEND PROPERTY LINK_DEPENDS
          "${PROJECT_SOURCE_DIR}/scripts/goldtl_link.py")
      endif()
      add_dependencies(${_client} client_resource)
      set_property(TARGET ${_client} APPEND PROPERTY LINK_DEPENDS "${_client_res}")
      target_include_directories(${_client} PRIVATE
        "${PROJECT_SOURCE_DIR}/src/Develop"
        "${PROJECT_SOURCE_DIR}/references/zlib-1.1.3")
      target_compile_options(${_client} PRIVATE
        "/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp")
      # LINK sorts the import names and equal functions with its C runtime's qsort;
      # this image has Microsoft's.
      target_link_options(${_client} PRIVATE
        "/REBREW_TOOLCHAIN:msvc-6.0-sp5-crt" "${_client_res}")
      if(_client STREQUAL "europa1400gold" OR _client STREQUAL "gildegold")
        set_property(TARGET ${_client} PROPERTY MSVC_RUNTIME_LIBRARY "")
        target_compile_options(${_client} PRIVATE "/ML")
      else()
        set_property(TARGET ${_client} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
      endif()
      target_link_options(${_client} PRIVATE
        "/MAP:$<TARGET_FILE_DIR:${_client}>/$<TARGET_FILE_BASE_NAME:${_client}>.map")
    endif()
  endif()
endforeach()
