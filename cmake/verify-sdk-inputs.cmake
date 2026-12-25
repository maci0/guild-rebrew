# Verify pinned SDK inputs (docs/directx-inputs.md, docs/platform-sdk-inputs.md)
# at configure time. Runs in script mode (-P) and as include() from
# CMakeLists.txt (PROJECT_SOURCE_DIR set). Missing optional archives are OK
# only where the link already tolerates their absence; a present-but-wrong
# archive always fails. Hashes are the documented SHA-256 pins.
if(NOT DEFINED PROJECT_SOURCE_DIR OR NOT PROJECT_SOURCE_DIR)
  set(PROJECT_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/..")
  get_filename_component(PROJECT_SOURCE_DIR "${PROJECT_SOURCE_DIR}" ABSOLUTE)
endif()

# Fail configure if a present SDK archive mismatches its pinned hash/size.
function(_rebrew_verify_sdk_file relpath expected_sha expected_bytes)
  set(_path "${PROJECT_SOURCE_DIR}/${relpath}")
  if(NOT EXISTS "${_path}")
    return()
  endif()
  file(SHA256 "${_path}" _actual_sha)
  if(NOT _actual_sha STREQUAL "${expected_sha}")
    message(FATAL_ERROR
      "SDK input hash mismatch: ${relpath} (expected SHA-256 ${expected_sha}, "
      "got ${_actual_sha}). See docs/directx-inputs.md / docs/platform-sdk-inputs.md.")
  endif()
  file(SIZE "${_path}" _actual_size)
  if(expected_bytes AND NOT _actual_size EQUAL expected_bytes)
    message(FATAL_ERROR
      "SDK input size mismatch: ${relpath} (expected ${expected_bytes}, got ${_actual_size})")
  endif()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_path}")
endfunction()

# DirectX 8.1 SDK / XP SP1 DDK archives linked by GoldTL (clients.cmake).
_rebrew_verify_sdk_file("references/dxsdk8/lib/d3dx8.lib"
  "39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28" 2150226)
_rebrew_verify_sdk_file("references/dxsdk8/lib/d3dx8-xpsp1.lib"
  "c02e4fedf3e2e0964a1eed98ca02b28d68a0a7ac184594b04212216253bfbd9d" 3844186)
_rebrew_verify_sdk_file("references/dxsdk8/lib/ddraw.lib"
  "372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f" 4540)
_rebrew_verify_sdk_file("references/dxsdk8/lib/dinput8.lib"
  "8492ccaf3e8fdee6777aa21a6b693b3389450c290e3ae1de525956811614c97d" 19928)
_rebrew_verify_sdk_file("references/dxsdk8/lib/d3d8.lib"
  "90c3a046e41deef54eb8a68b01b527d1b2639dccee30135f1c7c72b835bc96a4" 2466)

# DirectInput import library of the DirectX 7.0 SDK (German Gold only).
_rebrew_verify_sdk_file("references/dxsdk7/lib/dinput.lib"
  "ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332" 19022)

# GoldTL supplementary objects: clients.cmake links every .obj in supp/, so
# a stray or missing member silently changes the image. Fail when the
# directory is present but its member set differs from the documented 23
# (docs/directx-inputs.md#supplementary-objects). Absent dir stays OK:
# extract-xp-objects.cmake already fails GoldTL configure when the XP
# archive is missing, and fresh clones without SDK inputs configure the server.
if(IS_DIRECTORY "${PROJECT_SOURCE_DIR}/references/dxsdk8/supp")
  # CONFIGURE_DEPENDS is invalid in -P script mode; the include() path
  # (normal configure) gets the re-glob, script mode gets the check only.
  if(CMAKE_SCRIPT_MODE_FILE)
    file(GLOB _rebrew_supp_actual
      "${PROJECT_SOURCE_DIR}/references/dxsdk8/supp/*.obj")
  else()
    file(GLOB _rebrew_supp_actual CONFIGURE_DEPENDS
      "${PROJECT_SOURCE_DIR}/references/dxsdk8/supp/*.obj")
  endif()
  list(SORT _rebrew_supp_actual)
  set(_rebrew_supp_expected "")
  foreach(_rebrew_supp_name IN ITEMS
      jcomapi jdapimin jdapistd jdmarker jdmaster jdtrans
      png pngerror pngget pngmem pngread pngrio pngrtran pngrutil
      pngset pngtrans pngwio pngwrite pngwtran pngwutil
      pchamd pchintel pchintel-2)
    list(APPEND _rebrew_supp_expected
      "${PROJECT_SOURCE_DIR}/references/dxsdk8/supp/${_rebrew_supp_name}.obj")
  endforeach()
  list(SORT _rebrew_supp_expected)
  if(NOT _rebrew_supp_actual STREQUAL _rebrew_supp_expected)
    message(FATAL_ERROR
      "DX8 supplementary object set mismatch in references/dxsdk8/supp/ "
      "(expected the 23 documented members, got ${_rebrew_supp_actual}). "
      "Re-extract per docs/directx-inputs.md#supplementary-objects.")
  endif()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${_rebrew_supp_expected})
endif()

# VS.NET 2003 Platform SDK import libraries (server_de only when present).
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/kernel32.lib"
  "4c6f8667c02e990c496b1054429e01f3d7d1160323ac46b7771013ceaa4cb389" 191866)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/user32.lib"
  "8096fb794ee3a86d690f400d9ac7a043a3a047421e46b45bc069efc325473593" 141666)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/winmm.lib"
  "fcee69d2bdcb20e77a88ad30fb73eeda4c08982ca8b3ba857313ec77a1000044" 46562)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/ws2_32.lib"
  "cc8b3c9a60650011c037a38fdafed1d42e52d87e6bf7b53e7ffb78ac6bb77650" 40366)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/advapi32.lib"
  "faf95352b1d6070d22334384f7b3be9c5499d8095e00fa9dd9c956f6e019ae6d" 150732)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/gdi32.lib"
  "52afc34ebfb1ee7b699cf3f36da11b963db1a754a725437c48c4c1f082b5041b" 80910)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/ole32.lib"
  "83795e2baf174b00420286efeed81cc775f0305dabbf51f591c43ebcdd420301" 73416)
