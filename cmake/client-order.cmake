# Gold and GoldDETL start in path order. Keep the former sort keys for
# relocated client objects without adding providers to either edition.
macro(REBREW_CLIENT_SLOTS old_dir new_dir)
  foreach(name ${ARGN})
    string(CONCAT "slot_${new_dir}/${name}" "${old_dir}/${name}")
  endforeach()
endmacro()

# Sort selected inputs before applying edition-specific anchors.
function(rebrew_client_path_order sources)
  REBREW_CLIENT_SLOTS(DieGildeAddOn/auxillary DieGildeAddOn/game
    init_SetPflanzenMap.c
  )
  REBREW_CLIENT_SLOTS(DieGildeAddOn/command/command_c DieGildeAddOn/game
    ecmd_KillParticle.c
  )
  REBREW_CLIENT_SLOTS(DieGildeAddOn/game Unassigned
    rt_CloneRoutePoints.c
    rt_FreeRoutePoints.c
    tb_CloseFunction.c
    tb_SetCallbackPaused.c
  )
  REBREW_CLIENT_SLOTS(DieGildeAddOn/game Units/d2.v1
    d2_OpenMeisterbriefDialog.c
    d2_ShowMedicusDialog.c
    lc_location.c
  )
  REBREW_CLIENT_SLOTS(DieGildeAddOn/game Units/d3
    UpdateSceneLighting.c
    d3s_ReleaseCache.c
  )
  REBREW_CLIENT_SLOTS(Unassigned DieGildeAddOn/game
    ahm_SaveAlchemyData.c
    amt_GetOfficeScore.c
    he_GetPoemValue51.c
    main_GetLanguageId.c
  )
  REBREW_CLIENT_SLOTS(Unassigned Units/d2.v1
    d2_BlitSurfaceClipped.c
    d2_ClearSurfaceClippedRect.c
    d2_CreateInfoPanelChild.c
    d2_NoOp.c
    d2_PopulateSubformListA.c
    d2_PopulateSubformListB.c
    d2_RunKerkerZelleMenu.c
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
  REBREW_CLIENT_SLOTS(Unassigned Units/d3
    d3_CollectHullEdges.c
    d3_GetSceneById.c
    d3_ProjectPointsToScreen.c
    d3_RefreshObjectMesh.c
    d3_RefreshSceneForFlags.c
    d3_ReleaseSceneTexturesAndFree.c
    d3_ReloadObjectModel.c
    d3_RestoreItemStates.c
    d3_SetSceneVisitFlags.c
    d3_SetViewportProjectionParams.c
    d3_VisitBuildingScene651c0.c
  )
  REBREW_CLIENT_SLOTS(Unassigned Units/m_alloc
    m_FreeTrackedGold.c
  )
  REBREW_CLIENT_SLOTS(Units/d2.v1 DieGildeAddOn/game
    cut_RunAuctionBidDialog.c
    cut_RunOfficeSessions.c
    cut_ShowSessionDialog.c
    gm_HandleErpressung.c
    gm_HandleVerhoerMode2.c
    hst_ShowDueHistoryScroll.c
    main_FrameLoopNoop.c
  )
  REBREW_CLIENT_SLOTS(Units/d2.v1 Units/Msx
    msx_StartMusicIfAllowed.c
  )
  REBREW_CLIENT_SLOTS(Units/d2.v1 Units/d3
    d3snd_PlaySoundEffectIfAllowed.c
  )
  REBREW_CLIENT_SLOTS(Units/d2.v1 Units/vfs
    vfs_ResourceShutdownNoop.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 DieGildeAddOn/auxillary
    plt_ExecutePlantSlotCommand.c
    plt_UpdatePlantStages.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 DieGildeAddOn/command
    cm_ExSwapEntityModel.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 DieGildeAddOn/game
    ch_DestroyCharacter.c
    ch_SetLowPolyMode.c
    cut_StartSceneCutscene.c
    cut_UpdateActiveBombs.c
    ecmd_KillObject.c
    gm_LoadCityMap.c
    main_ReleasePreloadedSampleBanks.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 Unassigned
    wr_object.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 Units/d2.v1
    shp_CreateShapeFromSurface.c
  )
  REBREW_CLIENT_SLOTS(Units/d3 Units/d3_tools
    d3_InitSnowMipMaps.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc DieGildeAddOn/command
    cm_SendRawEntityPacket.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc DieGildeAddOn/game
    CreateEmitter.c
    KillEmitter.c
    SetEmitterAmplitude.c
    SetEmitterColor.c
    SetEmitterDirection.c
    SetEmitterFlags.c
    SetEmitterInitFill.c
    SetEmitterIsTrigger.c
    SetEmitterMaxTrigger.c
    SetEmitterPhasespeed.c
    SetEmitterRebirthFill.c
    SetEmitterSize.c
    SetEmitterTextureMode.c
    SetEmitterTimeAndAlpha.c
    SetEmitterTriggerOnce.c
    SetEmitterVelocity.c
    SetParticlePos.c
    TriggerEmitter.c
    ahm_FreeAlchemyPrototypes.c
    ahm_LoadAlchemyDataIni.c
    ch_AllocMap.c
    ch_AllocateCharacterSlot.c
    ch_AttachTransport.c
    ch_Create.c
    ch_FreeAuxData.c
    ch_FreeMap.c
    ch_ValidateActorPtrs.c
    ecmd_SetPos.c
    evt_AllocVariable.c
    evt_ParseVarDecl.c
    evt_SetEmitterColor.c
    evt_SetEmitterDirection.c
    evt_SetEmitterFlags.c
    evt_SetEmitterRebirthFill.c
    evt_SetEmitterSize.c
    gm_AllocAmbientAnimals.c
    gm_FreeAmbientAnimalSlots.c
    main_CreateGameWindowAndDevice.c
    main_InitRuntime.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc DieGildeAddOn/loadsave
    ls_CaptureSavePreview.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc Unassigned
    rt_AllocRoutePoint.c
    tb_IsCallbackPaused.c
    tb_OpenFunction.c
    tb_ShutdownTimer.c
    tb_StartTimer.c
    tb_TimerCallback.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc Units/Error
    tr_AllocTraceBuffer.c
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
  REBREW_CLIENT_SLOTS(Units/m_alloc Units/d3
    GetRndSubObjectHandle.c
    PrepareFloorWater.c
    SelectTextureSet.c
    d3_AttachCachedModelParts.c
    d3_BuildSceneQuadtree.c
    d3_BuildTerrainTileMeshes.c
    d3_CalculateAnimNormals.c
    d3_CollectActiveMeshObjects.c
    d3_CollectQuadtreeNode.c
    d3_CreateFloor.c
    d3_CreateParticleEmitter.c
    d3_CreateParticleSystem.c
    d3_CreateRain.c
    d3_CreateSky.c
    d3_CreateSkyLayer.c
    d3_CreateSnowEffect.c
    d3_DestroyRain.c
    d3_DestroySnowEffect.c
    d3_EnumerateDisplayAdapters.c
    d3_FinalizeStockObjectMesh.c
    d3_FreeMeshObject.c
    d3_FreeQuadtreeNode.c
    d3_FreeSkyDome.c
    d3_GenerateVertexExpandedMesh.c
    d3_InitAGIPolyBuffer.c
    d3_InitLightBuffers.c
    d3_LoadAGF.c
    d3_LoadFastChunk.c
    d3_LoadFloorTexture.c
    d3_LoadTextureSet.c
    d3_RebuildSceneQuadtree.c
    d3_ReleaseAGFMesh.c
    d3_RemoveDisplayAdapter.c
    d3_RemoveSkyLayer.c
    d3_ResetLightBuffers.c
    d3_SaveFloor.c
    d3_SetObjectEvent.c
    d3_SetRainEffectOptions.c
    d3_SetSnowEffectOptions.c
    d3_UpdateParticleTimeAndAlpha.c
    d3_int_io_LoadFloor.c
    d3_quadtree.c
    d3_scene_helpers.c
    d3e_ReadSceneEvents.c
    d3e_RegisterSceneEvent.c
    d3s_AllocCache.c
    d3s_CreateCache.c
    d3s_FreeCache.c
    d3sm_CreateMap.c
    d3snd_FreeSoundSources.c
    d3snd_InitSources.c
    d3snd_RemoveActiveVoice.c
    d3snd_Shutdown.c
    d3snd_StopTrackedVoices.c
    d3sndw_Init.c
    d3sndw_Shutdown.c
  )
  REBREW_CLIENT_SLOTS(Units/m_alloc Units/vfs
    bio_rd_array_debug.c
    bio_rd_array_quick.c
    bio_rd_block_quick.c
    bio_rd_buffer.c
    vfs_CalcBmpAverageColor.c
    vfs_ShutdownResources.c
  )
  REBREW_CLIENT_SLOTS(Units/vfs DieGildeAddOn/game
    ahm_LoadAlchemyData.c
    gm_SaveSceneSnapshot.c
    gv_SaveGraveyardField.c
    main_ShutdownClientSubsystems.c
  )
  REBREW_CLIENT_SLOTS(Units/vfs DieGildeAddOn/loadsave
    ls_SaveAlchemyDrawSlots.c
    ls_SaveAvatarStates.c
    ls_SaveAvatarStatesThunk.c
    ls_SaveCameraBookmarks.c
    ls_SaveCityStatsAndCrimeGrid.c
    ls_SaveCrimeRecords.c
    ls_SaveCutscenes.c
    ls_SaveDynamicEntities.c
    ls_SaveGame.c
    ls_SaveHighOfficeTargets.c
    ls_SaveHistoryState.c
    ls_SaveMarketsAndSeasons.c
    ls_SaveMissionJobs.c
    ls_SaveNetworkGame.c
    ls_SaveNodePools.c
    ls_SaveRelationMatrices.c
    ls_SaveRoutes.c
    ls_SaveWeatherAndSlots.c
    ls_SaveWeatherState.c
    ls_WaitAndLoadNetSave.c
    ls_WriteBuildingEntityState.c
    ls_WriteSaveHeader.c
    ls_fio_SaveObjekteINST.c
  )
  REBREW_CLIENT_SLOTS(Units/vfs Units/d3
    d3_CheckVfsHeaderFlag.c
    d3_LoadSceneHeaderAndObjects.c
    d3_SaveScene.c
    d3_SaveSceneFile.c
    d3_WriteEventTable.c
    d3_WriteSceneNodeTree.c
    d3_WriteSceneObjectCallback.c
    d3_WriteTxsFile.c
  )
  string(CONCAT "slot_Units/d3/GOLDTL.d3_SelectSceneContext.c" "DieGildeAddOn/game/d3_SelectSceneContext.c")
  string(CONCAT "slot_Units/d3/d3_floor_grid.c" "Units/m_alloc/d3_floor.c")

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
