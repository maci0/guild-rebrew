include("${CMAKE_CURRENT_LIST_DIR}/client-order.cmake")

# Client comparison targets, included from CMakeLists.txt.

# ---------------------------------------------------------------------------
# Client comparison link helpers
# ---------------------------------------------------------------------------

# Clients link the shared table definitions after their selected sources.
function(rebrew_add_client target output source_var)
  add_executable(${target} WIN32 ${${source_var}})
  target_sources(${target} PRIVATE src/Develop/DieGildeAddOn/game/client_tables.c
                                    src/Develop/DieGildeAddOn/auxillary/plant_pairs.c)
  target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
  set_target_properties(${target} PROPERTIES OUTPUT_NAME "${output}" SUFFIX ".exe")
endfunction()

# Reuse vendored zlib sources in client comparison builds.
# The helper omits minigzip; GoldTL adds it back below.
function(rebrew_append_client_zlib source_var)
  set(_sources ${${source_var}})
  foreach(_path IN LISTS REBREW_ZLIB_SOURCES)
    if(NOT _path IN_LIST _sources)
      list(APPEND _sources "${_path}")
    endif()
  endforeach()
  list(FILTER _sources EXCLUDE REGEX "/minigzip\\.c$")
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

# Restore Gold's reviewed object order when a translation unit is renamed.
function(rebrew_gold_source_before source anchor)
  set(_sources ${GOLD_SOURCES})
  set(_source "${PROJECT_SOURCE_DIR}/${source}")
  list(REMOVE_ITEM _sources "${_source}")
  list(FIND _sources "${PROJECT_SOURCE_DIR}/${anchor}" _index)
  if(_index LESS 0)
    message(FATAL_ERROR "Gold contribution order anchor is missing: ${anchor}")
  endif()
  list(INSERT _sources ${_index} "${_source}")
  set(GOLD_SOURCES "${_sources}" PARENT_SCOPE)
endfunction()

# ---------------------------------------------------------------------------
# Europa1400Gold.exe comparison target
# ---------------------------------------------------------------------------

if(REBREW_BUILD_GOLD)
  # Same rule as server.dll: marker-selected, never globbed. The shared tree
  # holds SERVER/GOLDTL TUs that must not link into the GOLD client.
  rebrew_load_target_inputs("Europa1400Gold.exe" GOLD)
  rebrew_client_path_order(GOLD_SOURCES)
  list(FILTER GOLD_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLD_SOURCES)
  rebrew_add_client_scaffolds(GOLD_SOURCES gold symbol_stubs.c ../hourly_weather.c ../interface_ids.c)

  # Gold otherwise uses path order, which would move unrelated code after a rename.
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_InitHudPanels.c
    src/Develop/Units/d2.v1/d2_DrawHoverTooltip.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RenderFormRecord.c
    src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_UpdateActiveSlotImages.c
    src/Develop/DieGildeAddOn/command/cm_ExRemoveCutsceneParticipant.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_PropagateTextureAliasState.c
    src/Develop/Units/d3/d3_ReloadTextureSurfaces.c)
  # Keep the shared scene reader before the shadow map builder in Gold.
  rebrew_gold_source_before(src/Develop/Units/d3/d3e_ReadSceneEvents.c
    src/Develop/Units/d3/d3sm_Rebuild.c)
  # d2_ShowAlignedText merged the GOLD 0x5bd210..0x5bd340 trio from
  # Unassigned; keep it at the former slot before d3_GetSceneById.
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowCenteredText.c
    src/Develop/Units/d3/d3_GetSceneEntry.c)
  # d2_ShowSceneSelection merged GOLD 0x58ac10..0x58b070 from Unassigned;
  # keep it at the former slot.
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowSceneSelection.c
    src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c)
  # nt_packet_stats merged GOLD 0x4247e0..0x424810; keep it before FormatPacketStats.
  rebrew_gold_source_before(src/Develop/Units/net/nt_packet_stats.c
    src/Develop/Units/net/nt_FormatPacketStats.c)
  # Gold winsock reporter moved from nt_ReportWinsockError.c into net.c.
  rebrew_gold_source_before(src/Develop/Units/net/net.c
    src/Develop/Units/net/nt_SendBroadcast.c)
  # Gold history dialog left hst_ParseTextPasses.c; keep it after that TU.
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowHistoryScrollDialog.c
    src/Develop/DieGildeAddOn/game/hst_ParseText_Real.c)
  # Gold fake second pass left the commandline TU; keep it before parse passes.
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/hst_ParseText_Fake_2nd_Pass.c
    src/Develop/DieGildeAddOn/game/hst_ParseTextPasses.c)
  # d3_model_lifecycle merged GOLD 0x44c5d0, 0x44cbb0, 0x44cd40; keep it at
  # the former d3_FindModelByName slot.
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ReleaseStockModel.c
    src/Develop/Units/d3/d3_FindNearestConquerNode.c)
  # d3_sine_table merged GOLD 0x453910 and 0x453980; keep it at the former
  # d3_ResetGeometryScratchState slot.
  rebrew_gold_source_before(src/Develop/Units/d3/d3_sine_table.c
    src/Develop/Units/d3/d3_ResetObjectAnimationContext.c)
  # PrepareFloorWater merged GOLD 0x4402f0 and 0x440360 from
  # Units/d3/d3_InterpolateByteSpan.c; keep the merged TU at the former
  # d3 slot, before d3_InflateObject.c.
  rebrew_gold_source_before(src/Develop/Units/d3/PrepareFloorWater.c
    src/Develop/Units/d3/d3_InflateObject.c)
  # GOLD.* edition twins folded into shared files; keep each contribution
  # at the former GOLD.* slot (apply later slots first).
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_SaveSceneSnapshot.c
    src/Develop/DieGildeAddOn/loadsave/loadsave.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunCourtship.c
    src/Develop/DieGildeAddOn/game/he_StepSensenmannMove.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/loadsave/ls_RebindSavedSceneRefs.c
    src/Develop/DieGildeAddOn/game/gm_SaveSceneSnapshot.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_CollectBuildingObjectSlots.c
    src/Develop/DieGildeAddOn/game/GetCharacterHandle.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_AllocMissionJob.c
    src/Develop/DieGildeAddOn/game/gm_CollectBuildingObjectSlots.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ai_LoadHistoricalDfn.c
    src/Develop/DieGildeAddOn/game/gm_AllocMissionJob.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ai_FindEntityInFavorRange.c
    src/Develop/DieGildeAddOn/game/ai_LoadHistoricalDfn.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CreateParticleSystem.c
    src/Develop/Units/d3/GetRndSubObjectHandle.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/command/cm_SendRawEntityPacket.c
    src/Develop/Units/d3/d3_CreateParticleSystem.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunKreditGeberDialog.c
    src/Develop/Units/d2.v1/d2_RunMissionDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunKreditFreigabeDialog.c
    src/Develop/Units/d2.v1/d2_RunKreditGeberDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_OpenTaschendiebstahlDialog.c
    src/Develop/Units/d2.v1/d2_PopulateSaveSlotList.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_DrawCityCoatOfArms.c
    src/Develop/Units/d2.v1/d2_DrawProduktionSlotGrid.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CollectPromotionPeers.c
    src/Develop/Units/d2.v1/d2_CreateRadioGroup.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunHireWorkerJob.c
    src/Develop/DieGildeAddOn/game/he_RunSkillDuelEvent.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunHeimsuchung.c
    src/Develop/DieGildeAddOn/game/he_RunHireWorkerJob.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunBardeEvent.c
    src/Develop/DieGildeAddOn/game/he_RunCaptiveReleaseOffer.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_CanFireCannonShot.c
    src/Develop/DieGildeAddOn/game/gm_FindEntityCandidatesInRange.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ai_StartWohnsitzUpgraden.c
    src/Develop/DieGildeAddOn/game/ch_SpawnEntityCharacter.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ai_StartSabotieren.c
    src/Develop/DieGildeAddOn/game/ai_StartUseObjectMilitary.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/auxillary/plt_SetPlantMapSlot.c
    src/Develop/DieGildeAddOn/auxillary/plant.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ShowPflanzenMapEntries.c
    src/Develop/Units/d3/GetObjectHandle.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_Init.c
    src/Develop/Units/d3/d3_ShowPflanzenMapEntries.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ClearMatchingAuxSlot.c
    src/Develop/Units/d3/d3_Init.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_BuildBasisMatrixFromDir.c
    src/Develop/Units/d3/d3_ClearMatchingAuxSlot.c)
  rebrew_gold_source_before(src/Develop/Units/d3/UpdateSceneLighting.c
    src/Develop/DieGildeAddOn/game/ahm_SaveAlchemyData.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_AddDirtyRect.c
    src/Develop/Units/d3/UpdateSceneLighting.c)
  rebrew_gold_source_before(src/Develop/Units/d3_tools/d3_SetSnowEffectOptions.c
    src/Develop/Units/d3/GetRndSubObjectHandle.c)
  rebrew_gold_source_before(src/Develop/Units/d3_tools/d3_SetRainEffectOptions.c
    src/Develop/Units/d3_tools/d3_SetSnowEffectOptions.c)
  # d2 GOLD cluster, later slots first, ending at PlayVideo.
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_UpdateTrainingRows.c
    src/Develop/Units/d2.v1/PlayVideo.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c
    src/Develop/Units/d2.v1/d2_UpdateTrainingRows.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SyncWareProduktionSlotGrid.c
    src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SyncProduktionSlotGrid.c
    src/Develop/Units/d2.v1/d2_SyncWareProduktionSlotGrid.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowSellGebaeudeDialog.c
    src/Develop/Units/d2.v1/d2_SyncProduktionSlotGrid.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowPokerHandsDialog.c
    src/Develop/Units/d2.v1/d2_ShowSellGebaeudeDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunTagesordnungDialog.c
    src/Develop/Units/d2.v1/d2_ShowPokerHandsDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunStammtischDialog.c
    src/Develop/Units/d2.v1/d2_RunTagesordnungDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunPauseOptionsMenu.c
    src/Develop/Units/d2.v1/d2_RunStammtischDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunMissionDialog.c
    src/Develop/Units/d2.v1/d2_RunPauseOptionsMenu.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c
    src/Develop/Units/d2.v1/d2_RunMissionDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunEhrerbietungDialog.c
    src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunChooseHistoryLevelDialog.c
    src/Develop/Units/d2.v1/d2_RunEhrerbietungDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_PopulateSaveSlotList.c
    src/Develop/Units/d2.v1/d2_RunChooseHistoryLevelDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_DrawProduktionSlotGrid.c
    src/Develop/Units/d2.v1/d2_PopulateSaveSlotList.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CreateRadioGroup.c
    src/Develop/Units/d2.v1/d2_DrawProduktionSlotGrid.c)
  # game GOLD cluster, later slots first, ending at GetCharacterHandle.
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunTransport.c
    src/Develop/DieGildeAddOn/game/GetCharacterHandle.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunSkillDuelEvent.c
    src/Develop/DieGildeAddOn/game/he_RunTransport.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_RunCaptiveReleaseOffer.c
    src/Develop/DieGildeAddOn/game/he_RunSkillDuelEvent.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_AllocTalentBoost.c
    src/Develop/DieGildeAddOn/game/he_RunCaptiveReleaseOffer.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_RankPlayers.c
    src/Develop/DieGildeAddOn/game/he_AllocTalentBoost.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_HandleAllianceCommand.c
    src/Develop/DieGildeAddOn/game/gm_RankPlayers.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_FindMostWantedCrimeTarget.c
    src/Develop/DieGildeAddOn/game/gm_HandleAllianceCommand.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_FindEntityCandidatesInRange.c
    src/Develop/DieGildeAddOn/game/gm_FindMostWantedCrimeTarget.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ch_SpawnEntityCharacter.c
    src/Develop/DieGildeAddOn/game/gm_FindEntityCandidatesInRange.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ai_StartUseObjectMilitary.c
    src/Develop/DieGildeAddOn/game/ch_SpawnEntityCharacter.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ai_RunVerfluchen.c
    src/Develop/DieGildeAddOn/game/ai_StartUseObjectMilitary.c)
  # Gold Dd_vesa functions left Units/d3 fragments; keep the merged TU at the
  # former d3_ClearSoftwareViewport slot.
  rebrew_gold_source_before(src/Develop/Units/dd_vesa/dd_Dd_vesa.c
    src/Develop/Units/d3/d3_CloneObject.c)
  # Gold copies folded into the T&L files; each keeps the former Gold slot.
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/io_SelectDelimitedString.c
    src/Develop/Units/vfs/txt_LoadTextDefinitionList.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_CollectTransporterDummies.c
    src/Develop/Units/d3/d3_CollectUnusedSceneObjects.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/main_ClearStartupBuffer.c
    src/Develop/Units/d2.v1/d2_ClearOverlaySprites.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/main_GetLanguage.c
    src/Develop/Units/Error/Error.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ch_FreeMap.c
    src/Develop/DieGildeAddOn/game/main_GetLanguage.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_GetGedichtCount.c
    src/Develop/DieGildeAddOn/game/ch_FreeMap.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/main_PumpWindowMessages.c
    src/Develop/DieGildeAddOn/game/main_ExitToFrameHandler.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_StartLagerErweitern.c
    src/Develop/DieGildeAddOn/game/he_ScheduleDelayedAction.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/he_StartNecromancerFog.c
    src/Develop/DieGildeAddOn/game/he_ClearActivePlayerActions.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gv_FindEntityGraveSlot.c
    src/Develop/DieGildeAddOn/game/gv_FindLowestCostSlot.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c
    src/Develop/DieGildeAddOn/game/gm_UpdateActiveEntities.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_SelectEntityHeadSet.c
    src/Develop/DieGildeAddOn/game/gm_LookupSlot170ByKey.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_CalcEntityFlatDistance.c
    src/Develop/DieGildeAddOn/game/gm_GetCitySkillAverage.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_FreeAmbientAnimalSlots.c
    src/Develop/DieGildeAddOn/game/gm_FreeGebaeude.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/evt_EnterFunction.c
    src/Develop/DieGildeAddOn/game/evt_CallScriptFunction.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/KillSampleBank.c
    src/Develop/DieGildeAddOn/game/ecmd_LoadScene.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/StopScript.c
    src/Develop/DieGildeAddOn/game/ecmd_GetSubObjectHandle.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/cut_FadeToBlack.c
    src/Develop/DieGildeAddOn/game/cut_WaitForPendingScripts.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/cut_RefreshCombatContextCharacters.c
    src/Develop/DieGildeAddOn/game/ch_CopyMapBounds.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/amt_ApplyForOffice.c
    src/Develop/DieGildeAddOn/game/amt_TriggerOfficeActionByType.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/command/cm_EnqueueStagedPacket.c
    src/Develop/DieGildeAddOn/command/cm_SendAllocGraveyardWorker.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3sm_Destroy.c
    src/Develop/Units/d3/d3sm_FindNearestValidCell.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/cut_ShowSessionDialog.c
    src/Develop/Units/d2.v1/d2_EnterMenuScreen.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/lc_UpdateBuildingVegetation.c
    src/Develop/DieGildeAddOn/game/lc_SetVegetationVisible.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c
    src/Develop/DieGildeAddOn/game/gm_SumBuildingComponentValues.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/cut_InitShufflePool.c
    src/Develop/DieGildeAddOn/game/gm_InitStartingBuildingsAndWorkers.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/cut_UpdateCombatEffects.c
    src/Develop/DieGildeAddOn/game/ch_UpdateFade.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ch_QueueWalkToDummyRotate.c
    src/Develop/DieGildeAddOn/game/ch_QueuePlayAnimation.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/ch_CountCharacters.c
    src/Develop/DieGildeAddOn/game/ch_CreateAction.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/RunForwardPathSearch.c
    src/Develop/DieGildeAddOn/game/SetCharacterCamera.c)
  rebrew_gold_source_before(src/Develop/DieGildeAddOn/game/RunBidirectionalPathSearch.c
    src/Develop/DieGildeAddOn/game/RunForwardPathSearch.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3snd_SetSourceVolume.c
    src/Develop/Units/d3/d3_SetObjectGreyTint.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_DetachEntitySceneSubtree.c
    src/Develop/Units/d3/d3_ReleaseAnim.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_LoadCityScene.c
    src/Develop/Units/d3/d3_LoadOrReuseTexture.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CreateSceneRain.c
    src/Develop/Units/d3/d3_CreateSceneCameras.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CollectFackelObjects.c
    src/Develop/DieGildeAddOn/game/he_CollectTransporterDummies.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_BindAnimTrackNodes.c
    src/Develop/Units/d3/d3_BlendSceneLightingPreset.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_UpdateFloatingStatTexts.c
    src/Develop/Units/d2.v1/d2_SetFormTextures.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_OpenLagerTradeMode2.c
    src/Develop/Units/d2.v1/d2_ShowTutorialInlineForm.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ResumeTutorialUpdates.c
    src/Develop/Units/d2.v1/d2_SetForm.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CloseDependencyDiagram.c
    src/Develop/Units/d2.v1/d2_DestroyElementWindow.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_PauseTutorialUpdates.c
    src/Develop/Units/d2.v1/d2_ClearHoverTooltipSlot.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/sb_LoadSampleBank.c
    src/Develop/Units/Msx/sb_PlayPrioritizedVoice.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/sb_StartVoice.c
    src/Develop/Units/Msx/sb_IsSampleType2.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_ResumeSample.c
    src/Develop/Units/Msx/msx_UpdateTracks.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_DeinitUniverse.c
    src/Develop/Units/d3/d3_SetViewport.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_GetSceneEntry.c
    src/Develop/Units/d3/d3_ProjectPointsToScreen.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3sm_CreateMap.c
    src/Develop/Units/d3/d3sm_Destroy.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_UnlockSurface.c
    src/Develop/Units/d3/d3_UpdateAllObjectLods.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CreateSceneModelObject.c
    src/Develop/Units/d3/d3_SpawnObject.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_SetObjectColorRgb.c
    src/Develop/Units/d3/d3_SetObjectColorBytes.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_SetSkyLayerTexture.c
    src/Develop/Units/d3/d3_ResetActionTimers.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ReleaseTexture.c
    src/Develop/Units/d3/d3_ReleaseSceneSlotById.c)
  rebrew_gold_source_before(src/Develop/Units/d3/gv_SpawnIfPending.c
    src/Develop/Units/d3/d3_RegisterSceneObject.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_LoadFlInfoChunks.c
    src/Develop/Units/d3/d3_ReadBgiHeaderValue.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_PrecacheAllSceneTextures.c
    src/Develop/Units/d3/d3_PreloadLowPolyAnims.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ClassifyBuildingSceneObject.c
    src/Develop/Units/d3/d3_MarkSceneObjectForQuadtree.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_InitGateNodeFlags.c
    src/Develop/Units/d3/d3_ClassifyBuildingSceneObject.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_LoadScene.c
    src/Develop/Units/d3/d3_LoadCityScene.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_LoadCachedModel.c
    src/Develop/Units/d3/d3_LoadObjectAnimFromFile.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_GetContextIndex.c
    src/Develop/Units/d3/d3_GetScenePresetCount.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_FreeSkyDome.c
    src/Develop/Units/d3/d3_DestroySkyLayer.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_FreeMeshObject.c
    src/Develop/Units/d3/d3_DestroyEntityWimpelNodes.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CollectEnemyWareNode.c
    src/Develop/Units/d3/d3_CollectObjectCallback.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ClearAuxSlotState.c
    src/Develop/Units/d3/d3_ClearSceneObjectActiveFlag.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ComputeObjectBoundingSphere.c
    src/Develop/Units/d3/d3_CalcObjectWorldBounds.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ApplyObjectAnimation.c
    src/Develop/Units/d3/d3_AttachSceneNode.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_InitWindowBounds.c
    src/Develop/Units/d2.v1/d2_WaitHistoryMissionDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RenderAndPresentFrame.c
    src/Develop/Units/d2.v1/d2_UpdateViewportCenter.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_HandleMarketSquareObjects.c
    src/Develop/Units/d2.v1/d2_UpdateMatchAttitudeBars.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetFormTextures.c
    src/Develop/Units/d2.v1/d2_UpdateHoverSlotDialogs.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_IsPrivilegeMessageEnabled.c
    src/Develop/Units/d2.v1/d2_TickFadeOverlays.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RestoreHudPanels.c
    src/Develop/Units/d2.v1/d2_OpenLagerTradeMode2.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunSpecialMissionDialog.c
    src/Develop/Units/d2.v1/d2_ShowMissionDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowMissionSpecDialog.c
    src/Develop/Units/d2.v1/d2_RunSpecialMissionDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetActiveTextColor.c
    src/Develop/Units/d2.v1/d2_SetTextColor.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_UpdateHudVisibility.c
    src/Develop/Units/d2.v1/d2_SetMouseTooltip.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetValueGaugeFlags.c
    src/Develop/Units/d2.v1/d2_SetElementValue.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetValueGaugeStepLabels.c
    src/Develop/Units/d2.v1/d2_SetElementScale.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetValueGaugeLabel.c
    src/Develop/Units/d2.v1/d2_SetValueGaugeStepLabels.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetElementEnabled.c
    src/Develop/Units/d2.v1/d2_SetValueGaugeLabel.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SelectFont.c
    src/Develop/Units/d2.v1/d2_SetDisplayCounter.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunTradeInventoryPanel.c
    src/Develop/Units/d2.v1/d2_RunTutorialOfficeStep.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ResetUiInputAndBounds.c
    src/Develop/Units/d2.v1/d2_ResetSelectedControl.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ClearScreen.c
    src/Develop/Units/d2.v1/d2_ResetKanoneHitTable.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c
    src/Develop/Units/d2.v1/d2_OpenTransportPanel.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_InitPlayerBar.c
    src/Develop/Units/d2.v1/d2_OpenPlayerStats.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_PositionControl.c
    src/Develop/Units/d2.v1/d2_NextTextLogRecord.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetBackgroundTexture.c
    src/Develop/Units/d2.v1/d2_LoadBuildingGroundplan.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_StartLocalSessionSetup.c
    src/Develop/Units/d2.v1/d2_InitCombatHud.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_GetFormWindow.c
    src/Develop/Units/d2.v1/d2_GetWindowListItem.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_DestroyForm.c
    src/Develop/Units/d2.v1/d2_GetBardPoemTextId.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ReleaseOverlaySprite.c
    src/Develop/Units/d2.v1/d2_FreeSpriteRemapLut.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ClearAnimationSlot.c
    src/Develop/Units/d2.v1/d2_ReleaseOverlaySprite.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_DrawPanelFrame.c
    src/Develop/Units/d2.v1/d2_DrawWordWrappedText.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetBackdropResource.c
    src/Develop/Units/d2.v1/d2_DrawStatusBannerText.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_DrawSpriteFromSet.c
    src/Develop/Units/d2.v1/d2_DrawShapeFrameDispatch.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ReleaseSurface.c
    src/Develop/Units/d2.v1/d2_DispatchAlchemyOrder.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_DestroyElement.c
    src/Develop/Units/d2.v1/d2_DestroyHudForm.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_StartScreenFade.c
    src/Develop/Units/d2.v1/d2_CreatePersonTooltip.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CloseAllEntityStatusPopups.c
    src/Develop/DieGildeAddOn/game/main_ClearStartupBuffer.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CenterDialogWindows.c
    src/Develop/Units/d2.v1/d2_CenterWindowAxes.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_MeasureTextWidth.c
    src/Develop/Units/d2.v1/d2_CalcTradeCartCost.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_BlitRleSprite.c
    src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetElementFont.c
    src/Develop/Units/d2.v1/d2_AttemptThiefRescue.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetSlotVisibility.c
    src/Develop/Units/d2.v1/d2_SetElementFont.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_AddWindowValueGauge.c
    src/Develop/Units/d2.v1/d2_AddWindowTextButton.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CreateItemRowControls.c
    src/Develop/Units/d2.v1/d2_AddWindowChild.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CreateWindowScrollbar.c
    src/Develop/Units/d2.v1/d2_AddStatusTextButton.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_AddMenuOptionButton.c
    src/Develop/Units/d2.v1/d2_AddDisplayCounter.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_SetViewport.c
    src/Develop/Units/d3/d3_CreateEntityFlagPennant.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ReplaceObjectModel.c
    src/Develop/Units/d3/d3_RestoreItemStates.c)
  rebrew_gold_source_before(src/Develop/Units/d3_tools/d3_DestroySnowEffect.c
    src/Develop/Units/d3/d3_ReplaceObjectModel.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_InitUniverse.c
    src/Develop/Units/d3_tools/d3_DestroySnowEffect.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_SetLabelText.c
    src/Develop/Units/d2.v1/d2_ShowTutorialOptionsDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RestoreHudAfterPause.c
    src/Develop/Units/d2.v1/d2_SetLabelText.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_ShowMissionBriefingDialog.c
    src/Develop/DieGildeAddOn/game/cut_ShowSessionDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ApplyGraphicsOptions.c
    src/Develop/Units/d2.v1/d2_ShowSceneSelection.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_InflateObjectTree.c
    src/Develop/Units/d3/d3_InheritSceneNodeData.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c
    src/Develop/Units/d2.v1/d2_BlitShape.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_BlitRleShape8.c
    src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c
    src/Develop/Units/d2.v1/d2_BlitRleShape8.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_BlitRawShape16.c
    src/Develop/Units/d2.v1/d2_BlitRleSprite.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_FindStreamIndex.c
    src/Develop/Units/Msx/msx_sample_accessors.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_FindSampleHandleIndex.c
    src/Develop/Units/Msx/msx_FindStreamIndex.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_GetStreamLengthMs.c
    src/Develop/Units/Msx/msx_FindSampleHandleIndex.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_SetStreamMsPosition.c
    src/Develop/Units/Msx/msx_GetStreamLengthMs.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_SetStreamLoopCount.c
    src/Develop/Units/Msx/msx_SetStreamMsPosition.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_SetStreamVolume.c
    src/Develop/Units/Msx/msx_SetStreamLoopCount.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_PauseStream.c
    src/Develop/Units/Msx/msx_SetStreamVolume.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_StartStream.c
    src/Develop/Units/Msx/msx_PauseStream.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_EndSample.c
    src/Develop/Units/Msx/msx_StartStream.c)
  rebrew_gold_source_before(src/Develop/Units/Msx/msx_InitSample.c
    src/Develop/Units/Msx/msx_EndSample.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ProjectObjectVertices.c
    src/Develop/Units/d3/d3_VisitSceneObjects.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_TraverseSceneObjects.c
    src/Develop/Units/d3/d3_ProjectObjectVertices.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CreateSkyLayer.c
    src/Develop/Units/d2.v1/d2_UnlockSurface.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_RemoveSkyLayer.c
    src/Develop/Units/d3/d3_CreateSkyLayer.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3sm_RaycastScreenPoint.c
    src/Develop/Units/d3/d3_ScaleNodeIntensityCallback.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3sm_3D2SuperMap.c
    src/Develop/Units/d3/d3sm_RaycastScreenPoint.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_ClearSelectionBox.c
    src/Develop/Units/d3/d3_ResetSelectionBox.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_texture_release.c
    src/Develop/Units/d3/d3_ReleaseSceneResource.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CalculateAnimNormals.c
    src/Develop/Units/d3/d3_GetModelRadius.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_AttachCachedModelParts.c
    src/Develop/Units/d3/d3_ReleaseStockModel.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_FindCachedModel.c
    src/Develop/Units/d3/d3_AttachCachedModelParts.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_FindTextureVariant.c
    src/Develop/Units/d3/d3_EndCameraAndUiMode.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_RunAmtCandidatesMenu.c
    src/Develop/Units/d2.v1/d2_ShowAnschwaerzenDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CloseBookPagerDialog.c
    src/Develop/Units/d2.v1/d2_OpenBuildingInfoPanel.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_OpenJournalBook.c
    src/Develop/Units/d3/d3_CloseBookPagerDialog.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CreateRightAlignedText.c
    src/Develop/Units/d3/d3_GetSceneEntry.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3sm_Rebuild.c
    src/Develop/Units/d3/d3sm_CreateMap.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_QuantizeImagePixels.c
    src/Develop/Units/d3/d3_InitGateNodeFlags.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_LoadOrReuseTexture.c
    src/Develop/Units/d3/d3_LoadTextureSurface.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CreateParticleEmitter.c
    src/Develop/Units/d3_tools/d3_CreateExplosionEmitter.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_BlendSceneLightingPreset.c
    src/Develop/Units/d3/d3_BlendObjectMorphVertices.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CreateSurface.c
    src/Develop/DieGildeAddOn/game/gm_HandleErpressung.c)
  rebrew_gold_source_before(src/Develop/Units/d2.v1/d2_CreateWindow.c
    src/Develop/Units/d2.v1/d2_StartScreenFade.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_CreateEntityFlagPennant.c
    src/Develop/DieGildeAddOn/game/he_GetPoemValue51.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3e_ReadSceneEvents.c
    src/Develop/Units/d3/d3sm_Rebuild.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_LoadSceneAndTerrain.c
    src/Develop/Units/d3/d3_LoadScene.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_BindAnimTrackNodes.c
    src/Develop/Units/d3/d3_BlendSceneLightingPreset.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_SetViewport.c
    src/Develop/Units/d3/d3_CreateEntityFlagPennant.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_DeinitUniverse.c
    src/Develop/Units/d3/d3_SetViewport.c)
  rebrew_gold_source_before(src/Develop/Units/d3/d3_SelectSceneContext.c
    src/Develop/Units/d3/d3_SelectTavernCardTableCity.c)

  if(GOLD_SOURCES)
    rebrew_add_client(europa1400gold Europa1400Gold GOLD_SOURCES)
    target_link_libraries(europa1400gold PRIVATE ${GOLD_EXTERNAL_LIBS})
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
  # zlib is compiled here and the archive's zlib members stay out of
  # d3dx8-includes.rsp; minizip's unzip.c comes from this helper too.
  rebrew_append_client_zlib(GOLDTL_SOURCES)
  rebrew_add_client_scaffolds(GOLDTL_SOURCES goldtl symbol_stubs.c ../hourly_weather.c ../interface_ids.c)

  # The reference carries zlib's minigzip functions at 0x462500-0x462930
  # (error, gz_uncompress, file_compress, file_uncompress, main), so the TL
  # scaffold compiles minigzip.c even though the helper omits it for the
  # other targets.
  list(APPEND GOLDTL_SOURCES "${PROJECT_SOURCE_DIR}/references/zlib/minigzip.c")

  # The XP image member uses the plain-C JPEG/PNG objects selected below.
  set(_GOLDTL_XP_D3DX "${PROJECT_SOURCE_DIR}/references/dxsdk8/lib/d3dx8-xpsp1.lib")
  find_program(_GOLDTL_LLVM_AR NAMES llvm-ar)
  if(NOT _GOLDTL_LLVM_AR)
    message(FATAL_ERROR
      "llvm-ar not found (needed to extract d3dx8-xpsp1.lib objects for GoldTL). "
      "Install it (Debian/Ubuntu: sudo apt-get install llvm; see "
      "docs/build.md#prerequisites), then re-run cmake.")
  endif()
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
    DEPENDS "${_GOLDTL_XP_D3DX}" "${_GOLDTL_LLVM_AR}" "${PROJECT_SOURCE_DIR}/cmake/extract-xp-objects.cmake"
    COMMENT "Extract and verify XP SP1 D3DX8 objects"
    VERBATIM)
  set_source_files_properties("${_GOLDTL_XP_IMAGE}" "${_GOLDTL_XP_JERROR}"
    PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_GOLDTL_XP_D3DX}")
  list(APPEND GOLDTL_SOURCES "${_GOLDTL_XP_IMAGE}" "${_GOLDTL_XP_JERROR}")

  # Supplementary objects include code and PCH records.
  # First-VA overrides order selected code objects; unknown VAs sort last.
  file(GLOB GOLDTL_DX8_SUPP CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/references/dxsdk8/supp/*.obj")
  # Explicit sort: rebrew_order_sources keeps input order for equal/unknown
  # VAs, so an unsorted glob would leak readdir order into the link.
  list(SORT GOLDTL_DX8_SUPP)
  list(APPEND GOLDTL_SOURCES ${GOLDTL_DX8_SUPP})

  # Sort inputs by first-function VA using bindings and explicit overrides.
  # Verify actual linked placement after the link.
  rebrew_order_sources(GOLDTL_SOURCES "Europa1400Gold_TL.exe" GOLDTL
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
    --first-va pngwrite.obj=0x0062f059)

  if(GOLDTL_SOURCES)
    rebrew_add_client(europa1400gold_tl Europa1400Gold_TL GOLDTL_SOURCES)

    # Move CTLFWR32 to the end: it sits before LIBCMT in the configured list and
    # its Util.Obj satisfies common CRT symbols for the C++ archive members,
    # which drags 14 imports the reference does not have.
    set(_GOLDTL_EXTERNAL_LIBS)
    set(_GOLDTL_CTL_LIBS)
    foreach(_lib IN LISTS GOLDTL_EXTERNAL_LIBS)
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
    # layout/Europa1400Gold_TL.exe/d3dx8-includes.rsp (68 /INCLUDE lines) is
    # historical evidence for the forced-member list removed on 2026-10-30;
    # stubs/goldtl/readd-symbols.rsp (762 /INCLUDE lines) still forces archive
    # symbols. Neither list proves original provider selection.
    # Compile the C++ CTL globals explicitly with /TP.
    # Link the resulting object after the archives; the member list is optional.
    set(_GOLDTL_CTL_STUB "${CMAKE_CURRENT_BINARY_DIR}/ctl_locale_stubs.obj")
    add_custom_command(
      OUTPUT "${_GOLDTL_CTL_STUB}"
      COMMAND "${CMAKE_COMMAND}" -E env ${REBREW_CMAKE_UNTIMED_ENV}
        "${REBREW_BIN}" build driver cl --
        /REBREW_TOOLCHAIN:msvc-6.0-sp5-pp /c /TP /MT
        "/Fo${_GOLDTL_CTL_STUB}"
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/ctl_locale_stubs.cpp"
      DEPENDS "${PROJECT_SOURCE_DIR}/stubs/goldtl/ctl_locale_stubs.cpp" "${REBREW_BIN}"
      DEPENDS_EXPLICIT_ONLY
      COMMENT "Compile the C++ CTL locale-global displacement (TL only)"
      VERBATIM)
    add_custom_target(goldtl_ctl_locale DEPENDS "${_GOLDTL_CTL_STUB}"
      COMMENT "Build the C++ CTL locale-global displacement stub")
    add_dependencies(europa1400gold_tl goldtl_ctl_locale)
    target_link_libraries(europa1400gold_tl PRIVATE "${_GOLDTL_CTL_STUB}")
    target_link_options(europa1400gold_tl PRIVATE
      "@${PROJECT_SOURCE_DIR}/stubs/goldtl/readd-symbols.rsp")
    set_property(TARGET europa1400gold_tl APPEND PROPERTY LINK_DEPENDS
      "${PROJECT_SOURCE_DIR}/layout/Europa1400Gold_TL.exe/import-includes.rsp"
      "${PROJECT_SOURCE_DIR}/stubs/goldtl/readd-symbols.rsp")


    # Resource section, TL only. The reference .rsrc holds RT_ICON ids 1 and 2
    # (32x32 and 16x16, 4bpp) under RT_GROUP_ICON id 101 in language 0x407.
    # Compile the reference icons with the host resource compiler.
    find_program(_GOLDTL_LLVM_RC llvm-rc REQUIRED)
    find_program(_GOLDTL_LLVM_CVTRES llvm-cvtres REQUIRED)
    set(_GOLDTL_RES_DIR "${CMAKE_CURRENT_BINARY_DIR}/goldtl-res")
    set(_GOLDTL_RES "${_GOLDTL_RES_DIR}/goldtl_app.res")
    set(_GOLDTL_RES_OBJ "${_GOLDTL_RES_DIR}/goldtl_app.obj")
    add_custom_command(
      OUTPUT "${_GOLDTL_RES_OBJ}"
      BYPRODUCTS "${_GOLDTL_RES}"
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${_GOLDTL_RES_DIR}"
      COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.ico"
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.rc"
        "${_GOLDTL_RES_DIR}"
      COMMAND "${CMAKE_COMMAND}" -E chdir "${_GOLDTL_RES_DIR}"
        "${_GOLDTL_LLVM_RC}" /fo "${_GOLDTL_RES}" goldtl_app.rc
      COMMAND "${_GOLDTL_LLVM_CVTRES}" /machine:x86 "/out:${_GOLDTL_RES_OBJ}" "${_GOLDTL_RES}"
      DEPENDS
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.ico"
        "${PROJECT_SOURCE_DIR}/stubs/goldtl/res/goldtl_app.rc"
        "${_GOLDTL_LLVM_RC}" "${_GOLDTL_LLVM_CVTRES}"
      DEPENDS_EXPLICIT_ONLY
      COMMENT "Compile Europa1400Gold_TL resources with llvm-rc"
      VERBATIM)
    add_custom_target(goldtl_resource DEPENDS "${_GOLDTL_RES_OBJ}"
      COMMENT "Build the Europa1400Gold_TL resource file")
    add_dependencies(europa1400gold_tl goldtl_resource)
    # Convert .res ahead of LINK so it needs no temporary resource object.
    target_link_options(europa1400gold_tl PRIVATE "${_GOLDTL_RES_OBJ}")
    set_property(TARGET europa1400gold_tl APPEND PROPERTY LINK_DEPENDS "${_GOLDTL_RES_OBJ}")

  else()
    message(STATUS "Europa1400Gold_TL: cmake-sources selected no TUs -- skipping")
  endif()
endif()

if(REBREW_BUILD_GOLDDETL)
  rebrew_load_target_inputs("GildeGold_TL.exe" GOLDDETL)
  rebrew_client_path_order(GOLDDETL_SOURCES)
  list(FILTER GOLDDETL_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLDDETL_SOURCES)
  rebrew_add_client_scaffolds(GOLDDETL_SOURCES golddetl symbol_stubs.c ../interface_ids.c)
  rebrew_add_client(gildegold_tl GildeGold_TL GOLDDETL_SOURCES)
  target_link_libraries(gildegold_tl PRIVATE ${GOLDDETL_EXTERNAL_LIBS} DXGUID.lib)
endif()

if(REBREW_BUILD_GOLDDE)
  rebrew_load_target_inputs("GildeGold.exe" GOLDDE)
  list(FILTER GOLDDE_SOURCES EXCLUDE REGEX "/crt_region/")
  rebrew_append_client_zlib(GOLDDE_SOURCES)
  rebrew_add_client_scaffolds(GOLDDE_SOURCES goldde symbol_stubs.c ../hourly_weather.c ../interface_ids.c)
  rebrew_add_client(gildegold GildeGold GOLDDE_SOURCES)
  target_link_libraries(gildegold PRIVATE ${GOLDDE_EXTERNAL_LIBS})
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
      # One zero-filled block holds the variables no source file defines, at their native distances.
      find_program(_REBREW_LLVM_MC llvm-mc REQUIRED)
      set(_client_data_layout "${PROJECT_SOURCE_DIR}/stubs/${_client_stub_dir}/data-layout.s")
      set(_client_data_layout_obj "${CMAKE_CURRENT_BINARY_DIR}/${_client_stub_dir}-data-layout.obj")
      add_custom_command(OUTPUT "${_client_data_layout_obj}"
        COMMAND "${_REBREW_LLVM_MC}" -filetype=obj -triple i686-pc-windows-msvc
          "${_client_data_layout}" -o "${_client_data_layout_obj}"
        DEPENDS "${_client_data_layout}" "${_REBREW_LLVM_MC}"
        COMMENT "Lay out the ${_client_stub_dir} variables without a source definition"
        VERBATIM)
      set_source_files_properties("${_client_data_layout_obj}" PROPERTIES GENERATED TRUE EXTERNAL_OBJECT TRUE)
      target_sources(${_client} PRIVATE "${_client_data_layout_obj}")
      rebrew_use_native_link_time(${_client} "${_client_reference_target}" "${REBREW_PE_RUNNER}")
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
