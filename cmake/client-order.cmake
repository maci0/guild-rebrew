# Gold and GoldDETL start in path order. Keep the former sort keys for
# relocated client objects without adding providers to either edition.
macro(REBREW_CLIENT_SLOTS old_dir new_dir)
  foreach(name ${ARGN})
    string(CONCAT "slot_${new_dir}/${name}" "${old_dir}/${name}")
  endforeach()
endmacro()

# Sort selected inputs before applying edition-specific anchors.
function(rebrew_client_path_order sources)
  REBREW_CLIENT_SLOTS(DieGildeAddOn/game Units/d2.v1
    d2_OpenMeisterbriefDialog.c
    d2_ShowMedicusDialog.c
    lc_location.c
  )
  REBREW_CLIENT_SLOTS(Unassigned Units/d2.v1
    d2_BlitSurfaceClipped.c
    d2_ClearSurfaceClippedRect.c
    d2_CreateInfoPanelChild.c
    d2_NoOp.c
    d2_PopulateSubformListA.c
    d2_PopulateSubformListB.c
    d2_RunAbductionDialog.c
    d2_RunAmtChamberMenuEntry.c
    d2_RunChooseMissionDialogGold.c
    d2_RunIntroCutsceneGate.c
    d2_RunMissionAssignmentDialog.c
    d2_RunOfficeCandidateElection.c
    d2_RunTownViewFadeIn.c
    d2_RunTownViewReturn.c
    d2_SetControlTextByIndex.c
    d2_ShowTutorialOptionsDialog.c
  )
  REBREW_CLIENT_SLOTS(Units/d2.v1 Units/Msx
    msx_StartMusicIfAllowed.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 Units/d2.v1
    shp_CreateShapeFromSurface.c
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
  REBREW_CLIENT_SLOTS(Units/m_alloc Units/d2.v1
    d2_BuildShapeBank.c
    d2_CreateTutorialChapter1.c
    d2_CreateTutorialChapter2.c
    d2_CreateTutorialChapter3.c
    d2_CreateTutorialChapter4.c
    d2_CreateTutorialChapter5.c
    d2_DestroyAllHudPanels.c
    d2_DestroyElement.c
    d2_DispatchDebugHotkey.c
    d2_FreeAnimTrackList.c
    d2_FreeTutorialNodes.c
    d2_GetBMPData.c
    d2_GrabBit8.c
    d2_InitHudPanels.c
    d2_InitTutorialMainIntro.c
    d2_InitTutorialMainOutro.c
    d2_LoadBitmap8.c
    d2_LoadBmpToSurface.c
    d2_LoadCityMapImage.c
    d2_LoadObj.c
    d2_LoadShapeBank.c
    d2_OpenJournalBook.c
    d2_ReadBmp24Pixels.c
    d2_RefreshTownView.c
    d2_ReleaseOverlaySprite.c
    d2_ReleaseSurfaceGroup.c
    d2_Show.c
    d2_StartScreenFade.c
    d2_UpdateFloatingStatTexts.c
    gfx_UnpackPixelRgb.c
    shp_Convert8To16.c
    shp_CreateSpriteFromSurface.c
    shp_EncodeSpriteBlock.c
    shp_SaveShapeFile.c
    shp_grab.c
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
