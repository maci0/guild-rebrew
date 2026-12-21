# Gold and GoldDETL start in path order. Keep the former sort keys for
# relocated client objects without adding providers to either edition.
macro(REBREW_CLIENT_SLOTS old_dir new_dir)
  foreach(name ${ARGN})
    string(CONCAT "slot_${new_dir}/${name}" "${old_dir}/${name}")
  endforeach()
endmacro()

# Sort selected inputs before applying edition-specific anchors.
function(rebrew_client_path_order sources)
  REBREW_CLIENT_SLOTS(Units/d2.v1 Units/Msx
    msx_StartMusicIfAllowed.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc Units/Msx
    msx_OpenDigOutput.c
    msx_ReleaseWaveDriver.c
    sb_Init.c
    sb_LoadEntry.c
    sb_LoadSampleBank.c
    sbs_AddSample.c
    sbs_AddSampleToSet.c
    sbs_Compile.c
    sbs_CreateSet.c
    sbs_FreeSampleBank.c
    sbs_LoadSampleBanks.c
    sbs_RemoveSetSamples.c
    sbs_UnloadSoundBanks.c
  )

  set(ordered)
  foreach(source IN LISTS ${sources})
    file(RELATIVE_PATH relative "${PROJECT_SOURCE_DIR}/src/Develop" "${source}")
    if(DEFINED "slot_${relative}")
      set(key "${PROJECT_SOURCE_DIR}/src/Develop/${slot_${relative}}")
    else()
      set(key "${source}")
    endif()
    list(APPEND ordered "${key}|${source}")
  endforeach()
  list(SORT ordered)
  list(TRANSFORM ordered REPLACE "^[^|]*[|]" "")
  set(${sources} "${ordered}" PARENT_SCOPE)
endfunction()
