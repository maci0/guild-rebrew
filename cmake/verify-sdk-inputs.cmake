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

# DirectX 8.1 SDK archive of the T&L clients, XP SP1 DDK archive of the Gold pair.
_rebrew_verify_sdk_file("references/dxsdk8/lib/d3dx8.lib"
  "39a8e21889a7c1f0b966f04a9e7d392de14ddebb3e091dfa1e5ce3e19564fc28" 2150226)
_rebrew_verify_sdk_file("references/dxsdk8/lib/ddraw.lib"
  "372bffe705284588bf27eeec4a09eb541336e4c1ca2c78f0ec413f509b05c43f" 4540)

# DirectInput import library of the DirectX 7.0 SDK (original of German Gold).
_rebrew_verify_sdk_file("references/dxsdk7/lib/dinput.lib"
  "ede4f49490d0b3569fb70be3efc967e82b71ad3e03548649f41792cde82c3332" 19022)

# Visual Studio .NET 2003 Platform SDK libraries: the T&L clients need them all, server_de.dll
# uses the import libraries when present.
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
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/winspool.lib"
  "fbcda33ae99535827373ea8d384e541233a0b1a3e2d982b133be7544d244490e" 46702)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/comdlg32.lib"
  "e3011fee53038cf3eed973c9fa86c0ed87e85a58694d982c87266b7c7062a0ce" 7220)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/shell32.lib"
  "79c02c68b7315f5ece8bebcdde88155b448f940f396e3dd9fd031078d8eb78cc" 116044)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/oleaut32.lib"
  "3dde229ef75816c1b83a8e664dc50afbec091d766374c754c59db4f023231e8c" 84486)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/uuid.lib"
  "91e2caa3832f1574ee317ca53fe3db8b389856d2da5e138a20805ac1399b4bab" 1371486)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/d3d8.lib"
  "5f410143bdc4fd43a2de62f03837aae135009952c08a1dfef19dcf2d898e75f7" 2466)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/dxguid.lib"
  "73a147b9ff6e4527e543e9a436cb244adcdae4ad89b89df51a0634f9a8c13682" 104752)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/ddraw.lib"
  "6e9e94271645a16f5dee111cf380eaea1dd03bafcfab676d4198cfd7900de036" 4540)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/strmiids.lib"
  "7026a267078cf2a4b98f6b0abaff33cb9a0f2a65a65f98dcbc829dcd2dc74e55" 262536)
_rebrew_verify_sdk_file("references/vs2003-psdk/lib/dinput8.lib"
  "1aefd62d9df8a26aa312817bd98b2fc3340477b238c918fc9edc04f7498a5b34" 19978)
