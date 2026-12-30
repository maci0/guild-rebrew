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

# Search the .NET 2003 Platform SDK before VC6. Spell SDK archives by name
# so LINK recognizes the libraries CMake also lists. See docs/directx-inputs.md.
function(rebrew_client_libraries target)
  cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "LIBRARIES")
  set(_psdk_dir "${PROJECT_SOURCE_DIR}/references/vs2003-psdk/lib")
  set(_libs)
  foreach(_lib IN LISTS arg_LIBRARIES)
    get_filename_component(_name "${_lib}" NAME)
    # These archives contribute no members to the T&L links.
    if(_name MATCHES "^(winspool|comdlg32|shell32|oleaut32)\\.lib$")
      continue()
    endif()
    get_filename_component(_dir "${_lib}" DIRECTORY)
    if(_dir AND NOT EXISTS "${_lib}")
      message(FATAL_ERROR "${target} links ${_lib}, which is missing. "
        "Extract it as described in docs/platform-sdk-inputs.md and docs/directx-inputs.md.")
    elseif(_dir STREQUAL _psdk_dir)
      set(_lib "${_name}")
    endif()
    list(APPEND _libs "${_lib}")
  endforeach()
  target_link_directories(${target} BEFORE PRIVATE "${_psdk_dir}")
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
  set(${source_var} ${_sources} PARENT_SCOPE)
endfunction()

# ---------------------------------------------------------------------------
# Europa1400Gold.exe comparison target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_GOLD)
  # Same rule as server.dll: marker-selected, never globbed. The shared tree
  # holds SERVER/GOLDTL TUs that must not link into the GOLD client.
  rebrew_load_target_inputs("Europa1400Gold.exe" GOLD)
  rebrew_append_client_zlib(GOLD_SOURCES)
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
    --first-va compress.c=0x004617e0
    --first-va minigzip.c=0x00465de0
    --first-va uncompr.c=0x00467820
    --first-va cmd_a_math.c=0x0040b500
    --first-va evt_world.c=0x00422000
    --first-va d3_memory.c=0x00451000
    --first-va shp_surface.c=0x0047cc00
    --first-va debug.c=0x00581000
    --first-va useobject.c=0x005cf970)

  if(GOLD_SOURCES)
    rebrew_add_client(europa1400gold Europa1400Gold GOLD_SOURCES)
    rebrew_gold_libraries(europa1400gold LIBRARIES ${GOLD_EXTERNAL_LIBS})
    target_link_options(europa1400gold PRIVATE "/OPT:REF")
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
  rebrew_append_client_zlib(GOLDTL_SOURCES)

  # Sort inputs by first-function VA using bindings and explicit overrides.
  # Verify actual linked placement after the link.
  rebrew_order_sources(GOLDTL_SOURCES "Europa1400Gold_TL.exe" GOLDTL)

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
  rebrew_append_client_zlib(GOLDDETL_SOURCES)
  # Include the 5 /OPT:REF-stripped shared client TUs present in the original
  # VC6 project so LINK 6.0 matches the original 153-C-TU Rich count and
  # pre-/OPT:REF library resolution naturally.
  list(APPEND GOLDDETL_SOURCES
    "${PROJECT_SOURCE_DIR}/src/Develop/DieGildeAddOn/windows/debug.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/cmd/cmd_a_math.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/shp_blit.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d3/d3_memory.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/evt/evt_world.c")
  # Sort discarded debug.c just before useobject.c. Its position affects
  # LINK's ICF tie breaks in d3dx8.lib (e.g. sse_D3DXVec4Transform at 0x005ee490).
  rebrew_order_sources(GOLDDETL_SOURCES "GildeGold_TL.exe" GOLDDETL
    --first-va compress.c=0x004524c0
    --first-va minigzip.c=0x00456ad0
    --first-va uncompr.c=0x00458510
    --first-va cmd_a_math.c=0x0040b290
    --first-va evt_world.c=0x0041b630
    --first-va d3_memory.c=0x0044f380
    --first-va shp_blit.c=0x00469550
    --first-va he_core.c=0x005570b0
    --first-va debug.c=0x005bd42f)
  rebrew_add_client(gildegold_tl GildeGold_TL GOLDDETL_SOURCES)
  rebrew_client_libraries(gildegold_tl LIBRARIES ${GOLDDETL_EXTERNAL_LIBS})
  target_link_options(gildegold_tl PRIVATE "/OPT:REF")
endif()

if(REBREW_BUILD_GOLDDE)
  rebrew_load_target_inputs("GildeGold.exe" GOLDDE)
  rebrew_append_client_zlib(GOLDDE_SOURCES)
  # Include the 5 /OPT:REF-stripped shared client TUs present in the original
  # VC6 project so Rich 48/9044 moves closer to the original 157 C TUs.
  list(APPEND GOLDDE_SOURCES
    "${PROJECT_SOURCE_DIR}/src/Develop/DieGildeAddOn/windows/debug.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/cmd/cmd_a_math.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d2.v1/shp_surface.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/d3/d3_memory.c"
    "${PROJECT_SOURCE_DIR}/src/Develop/Units/evt/evt_world.c")
  rebrew_order_sources(GOLDDE_SOURCES "GildeGold.exe" GOLDDE
    --first-va compress.c=0x004617f0
    --first-va minigzip.c=0x00465df0
    --first-va uncompr.c=0x00467830
    --first-va cmd_a_math.c=0x0040b500
    --first-va evt_world.c=0x00422000
    --first-va d3_memory.c=0x00451000
    --first-va shp_surface.c=0x0047cc00
    --first-va debug.c=0x00581000
    --first-va useobject.c=0x005cf820)
  rebrew_add_client(gildegold GildeGold GOLDDE_SOURCES)
  rebrew_gold_libraries(gildegold LIBRARIES ${GOLDDE_EXTERNAL_LIBS})
  target_link_options(gildegold PRIVATE "/OPT:REF")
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
      elseif(_client STREQUAL "europa1400gold_tl")
        set(_client_reference_target "Europa1400Gold_TL.exe")
      elseif(_client STREQUAL "gildegold")
        set(_client_reference_target "GildeGold.exe")
      else()
        set(_client_reference_target "GildeGold_TL.exe")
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
