# Fleet cleanup review

Compared shard patches/local edits against `main` (`e36002040`, Rebrew 6.156.0) by function and target. Equal scores did not replace existing names/definitions; variants causing regressions or build/link errors were rejected unless repaired and reverified. Legend: `in main (exact/patch)` = already on main; `integrated (merged)` = merged with main decls/non-overlapping edits; `integrated (stronger)` = superseded by stronger variant from another input; `rejected` = dropped with cause.

## fleet100c/shard-01 (`87be23f9e9`)

- `src/Develop/Units/d2.v1/d2_RenderWrappedText.c` in main (exact)
- `src/Develop/Units/d3/d3_ComputeObjectFootprintCorners.c` rejected (2 fell, incl. GOLDDETL d3_ComputeObjectFootprintCorners 65.24%->65.03%)
- `src/Develop/Units/d3/d3_shadow_textures.c` in main (exact)
- `src/Develop/Units/d3/d3d_SelectDepthPixelFormat.c` rejected (1 fell, incl. GOLD d3d_SelectDepthPixelFormat 46.75%->44.16%)

## measure-recovery

- `src/Develop/Units/d2.v1/d2_RenderWrappedText.c` in main (exact)
- `src/Develop/Units/d3/d3_ComputeObjectFootprintCorners.c` rejected (2 fell, incl. GOLDDETL d3_ComputeObjectFootprintCorners 65.24%->65.03%)
- `src/Develop/Units/d3/d3_shadow_textures.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/he_fn_Handlung.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_QueueScaledQuad.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_RunCardGameDialog.c` rejected (2 fell, incl. GOLDDETL d2_RunCardGameDialog 85.60%->81.08%)
- `src/Develop/Units/d3/d3_CreateHardwareTexture.c` in main (exact)
- `src/Develop/Units/d3/d3_view_frustum.c` integrated (merged)
- `src/Develop/Units/d3/d3snd_PlayNamedSceneSound.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/aemter.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/he_RunRohstoffsuchen.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ProcessMouseInput.c` rejected (3 fell, incl. GOLD d2_ProcessMouseInput 82.48%->61.10%)
- `src/Develop/DieGildeAddOn/game/sim.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ReadSurfacePixel.c` rejected (3 fell, incl. GOLD d2_ReadSurfacePixel 39.77%->23.08%)
- `src/Develop/Units/d3/d3_BuildFloorTileAtlasCoordinates.c` integrated (stronger)
- `src/Develop/Units/d3/d3_BuildFloorTileTextures.c` in main (exact)
- `src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/he_RunTitleGrantEvent.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_RenderAllElements.c` rejected (2 fell, incl. GOLDDETL d2_RenderAllElements 76.97%->74.56%)
- `src/Develop/Units/d3/d3_CollectPolyScreenCorners.c` rejected (1 fell, incl. GOLD d3_PickTextureCoordinates 65.66%->63.77%)
- `src/Develop/DieGildeAddOn/game/he_RunTransport.c` integrated (merged)
- `src/Develop/Units/d3/d3_InitSurfaceCache.c` rejected (2 fell, incl. GOLD d3_AllocTextureSurface 100.00%->89.41%)
- `src/Develop/Units/d3/d3_UpdateSunRays.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/he_RunUmlandPatrol.c` rejected (2 fell, incl. GOLDDETL he_RunUmlandPatrol 88.42%->88.42%)
- `src/Develop/Units/d3/d3_ResetSelectionBox.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c` rejected (2 fell, incl. GOLDDETL d2_RenderHoverTooltips 81.01%->78.26%)
- `src/Develop/Units/d3/d3d_DrawTriangleList.c` rejected (2 fell, incl. GOLD d3d_ApplyRenderOptions 94.66%->89.38%)
- `src/Develop/Units/d2.v1/d2_RenderMarkupLine.c` in main (exact)
- `src/Develop/Units/d3/d3_CollectObjectPointLighting.c` in main (exact)
- `src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c` rejected (2 fell, incl. GOLD dd_EnumDriversCallback 42.55%->42.47%)
- `src/Develop/Units/d3/d3_CollectObjectScreenCorners.c` in main (exact)
- `src/Develop/Units/d3/d3d_CreateRenderDevice.c` integrated (merged)
- `src/Develop/DieGildeAddOn/command/cm_ExUpdateRelationMatrix.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/evt_InitScriptEngine.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/hst_ParseTextPasses.c` rejected (no improvement)
- `src/Develop/Units/d3/d3snd_PrepareVoiceSample.c` rejected (3 fell, incl. GOLD d3snd_PrepareVoiceSample 91.09%->90.08%)
- `src/Develop/DieGildeAddOn/command/command_c/cm_ExChrGotoBuilding.c` rejected (3 fell, incl. GOLD cm_ExChrGotoBuilding 90.58%->0.00%)
- `src/Develop/Units/d2.v1/d2_RunChooseCityDialog.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_RunChooseHistoryDialog.c` rejected (1 fell, incl. GOLD d2_RunChooseHistoryDialog 79.15%->76.74%)
- `src/Develop/DieGildeAddOn/game/GOLD.ch_ExecuteTurn90.c` rejected (1 fell, incl. GOLD ch_ExecuteTurn90 65.22%->61.72%)
- `src/Develop/DieGildeAddOn/game/io_AppendText.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_RunChoosePlayerDialog.c` integrated (stronger)
- `src/Develop/Units/m_alloc/d2_BuildShapeBank.c` rejected (2 fell, incl. GOLDDETL d2_BuildShapeBank 68.53%->0.00%)
- `src/Develop/Units/d2.v1/d2_RunChooseTalentDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_CreateSceneTexture.c` rejected (1 fell, incl. GOLD d3_CreateSceneTexture 58.99%->55.60%)
- `src/Develop/Units/m_alloc/d2_DispatchDebugHotkey.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c` rejected (2 fell, incl. GOLDDETL d2_RunFireExtinguishDialog 90.16%->0.00%)
- `src/Develop/Units/d3/d3_DisplaySetupDlgProc.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/GOLD.he_RunTransport.c` rejected (1 fell, incl. GOLD he_RunTransport 54.72%->45.91%)
- `src/Develop/DieGildeAddOn/game/gm_CalcBuildingProductivity.c` rejected (3 fell, incl. GOLD gm_CalcBuildingProductivity 88.63%->0.00%)
- `src/Develop/DieGildeAddOn/game/WinMain.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/gm_CollectGroupedEntityCrimes.c` rejected (1 fell, incl. GOLD gm_CollectGroupedEntityCrimes 88.31%->47.90%)
- `src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/aemter_c/amt_ExecGebaeudeBauen.c` integrated (merged)
- `src/Develop/Units/d3/d3_FindAnimByName.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/ai_CalcAngriff.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_CollectTopStraftaten.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowHandelSearch.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_RunParentProfessionSelection.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/ai_CanProduceGood.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_CreateBuildingEntity.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ShowNewCartDialog.c` rejected (no improvement)
- `src/Develop/Units/d3/d3_GetFloorHeight.c` rejected (2 fell, incl. GOLDDETL d3_GetFloorHeight 100.00%->63.78%)
- `src/Develop/Units/d2.v1/d2_RunProductionTradeDialog.c` rejected (2 fell, incl. GOLDDETL d2_RunProductionTradeDialog 91.86%->75.45%)
- `src/Develop/Units/d3/d3_GetMaxVertexDistance.c` in main (patch)
- `src/Develop/Units/d3/d3_GetShadowPlaneHeight.c` rejected (no improvement)
- `src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_GetTerrainSurfaceType.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_RunRoundSummaryDialog.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/gm_FindRichestEntity.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_SyncProduktionSlotGrid.c` rejected (2 fell, incl. GOLDDETL d2_SyncProduktionSlotGrid 86.50%->85.20%)
- `src/Develop/Units/d3/d3_InitFloorTileCache.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/gm_FormatEntityName.c` rejected (1 fell, incl. GOLD gm_FormatEntityName 87.44%->0.00%)
- `src/Develop/Units/Msx/msx_UpdateTracks.c` integrated (stronger)
- `src/Develop/Units/m_alloc/shp_EncodeSpriteBlock.c` rejected (2 fell, incl. GOLD shp_EncodeSpriteBlock 53.97%->53.16%)
- `src/Develop/DieGildeAddOn/game/ai_MatchesBuildingFilter.c` in main (exact)
- `src/Develop/Units/d2.v1/OpenVideo.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c` rejected (3 fell, incl. GOLD ai_MeisterTrade 53.91%->51.43%)
- `src/Develop/Units/d2.v1/cut_RunOfficeSessions.c` in main (exact)
- `src/Develop/Units/vfs/main_ShutdownClientSubsystems.c` rejected (1 fell, incl. GOLD main_InitGraphicsAndUi 69.88%->66.28%)
- `src/Develop/DieGildeAddOn/game/gm_InitStartingEntitiesAndRelations.c` rejected (3 fell, incl. GOLD gm_InitStartingEntitiesAndRelations 91.24%->89.80%)
- `src/Develop/Units/d2.v1/d2_AddStatusTextButton.c` rejected (1 fell, incl. GOLD main_Menue 66.89%->65.89%)
- `src/Develop/Units/d2.v1/d2_RunStammbaumDialog.c` rejected (2 fell, incl. GOLD d2_RunStammbaumDialog 56.19%->55.32%)
- `src/Develop/Units/vfs/txt_CompileTextResources.c` rejected (1 fell, incl. GOLD txt_CompileTextResources 72.46%->0.00%)
- `src/Develop/DieGildeAddOn/game/ai_MeisterTradeFernEinkauf.c` rejected (2 fell, incl. GOLDDETL ai_MeisterTradeFernEinkauf 91.55%->0.00%)
- `src/Develop/Units/d2.v1/d2_AppendPlaceholderMarkup.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_BlitRawShape16.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c` rejected (3 fell, incl. GOLD ai_RollWirtshausDice 94.52%->87.52%)
- `src/Develop/Units/d2.v1/d2_BlitRleShape16.c` rejected (1 fell, incl. GOLD d2_BlitRleShape16 24.73%->17.21%)
- `src/Develop/Units/d2.v1/d2_ScrollWindow.c` in main (patch)
- `src/Develop/Units/d3/d3_PanCameraFromInput.c` rejected (3 fell, incl. GOLD d3_PanCameraFromInput 89.27%->79.72%)
- `src/Develop/DieGildeAddOn/game/gm_ObjInflictTargetAffliction.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_SelectControl.c` rejected (1 fell, incl. GOLD d2_SelectControl 91.95%->81.06%)
- `src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c` rejected (1 fell, incl. GOLD d2_BlitRleShapePal16 19.26%->18.45%)
- `src/Develop/Units/d2.v1/d2_ShowBuildingMenu.c` in main (patch)
- `src/Develop/Units/d3/d3_RadixSortRenderEntries.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/ai_SendAction0x8f.c` rejected (3 fell, incl. GOLD ai_SendAction0x8f 92.20%->89.05%)
- `src/Develop/Units/d2.v1/d2_BlitSurface.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ShowCabinetSpyDialog.c` Kept main. After restoring the missing declaration, the candidate tied its measurements.
- `src/Develop/Units/d3/d3_RasterizeHeightRows.c` integrated (stronger)
- `src/Develop/DieGildeAddOn/game/gm_RebuildCrimeGrid.c` in main (exact)
- `src/Develop/Units/d3/d3_RasterizeHeightTriangle.c` integrated (stronger)
- `src/Develop/DieGildeAddOn/game/gm_RebuildLoadedReferences.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_BuildCityScrollMap.c` rejected (3 fell, incl. GOLD d2_BuildCityScrollMap 60.48%->54.55%)
- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` rejected (1 fell, incl. GOLD d3_RasterizeShadowTriangle 68.11%->54.25%)
- `src/Develop/DieGildeAddOn/game/ai_StartBildungBeruf.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/he_RunChildBirth.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowGesetzDialog.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c` integrated (stronger)
- `src/Develop/DieGildeAddOn/game/gm_RefreshEntityChainStats.c` rejected (2 fell, incl. GOLDDETL gm_RefreshEntityChainStats 100.00%->90.00%)
- `src/Develop/Units/d2.v1/d2_ShowGiftDialog.c` in main (exact)
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` rejected (1 fell, incl. GOLD d3_RebuildFloorLightMask 37.83%->36.51%)
- `src/Develop/DieGildeAddOn/game/gm_SelectAvailableResidence.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowLagerOptions.c` rejected (2 fell, incl. GOLDDETL d2_ShowLagerOptions 78.86%->69.37%)
- `src/Develop/Units/d3/d3_RebuildSkyDomeMesh.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ConvertShapeBankTo16.c` rejected (2 fell, incl. GOLD d2_ConvertShapeBankTo16 98.34%->97.24%)
- `src/Develop/Units/d2.v1/d2_ShowLoanDialog.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/ai_StartMeisterProduction.c` rejected (3 fell, incl. GOLD ai_StartMeisterProduction 69.96%->66.54%)
- `src/Develop/Units/d2.v1/d2_ShowMoneyExchangeDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_ReleaseAllRenderTextures.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_TransferEntityBuildings.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_CreateElementCore.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ShowObjectTooltip.c` rejected (3 fell, incl. GOLD d2_ShowObjectTooltip 60.92%->0.00%)
- `src/Develop/Units/d3/d3_RenderFloor.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowPersonalbuch.c` in main (exact)
- `src/Develop/Units/d3/d3_RenderFloorCellWater.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c` integrated (merged)
- `src/Develop/Units/d3/d3_RenderMirroredObject.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c` Kept main. Preserving its named buffers and slot table removed the measured gain.
- `src/Develop/Units/d3/d3_RenderScene.c` Kept main. The combined variant failed to compile and the older variant used the 1024.0 literal in place of the fog calculation’s 1.0.
- `src/Develop/Units/d3/d3_RenderSceneObject.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/amt_CollectRankedOffices.c` rejected (1 fell, incl. GOLD amt_CollectRankedOffices 51.77%->49.00%)
- `src/Develop/Units/d2.v1/d2_DrawField.c` integrated (merged)
- `src/Develop/Units/d3/d3_SampleHeightmap.c` rejected (1 fell, incl. GOLD d3_PickSupermapCell 44.68%->42.28%)
- `src/Develop/DieGildeAddOn/game/ch_BuildWalkPathBuffer.c` rejected (2 fell, incl. GOLDDETL ch_BuildWalkPathBuffer 82.08%->82.08%)
- `src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c` rejected (3 fell, incl. GOLD gm_UpdateOwnerBuildings 84.30%->70.54%)
- `src/Develop/Units/d2.v1/d2_DrawOfficeCandidateGrid.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c` in main (patch)
- `src/Develop/Units/d3/d3_ScaleSurface.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_UpdateTownSeasonPrices.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_DrawPersonCard.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_UpdateBuildingCameraAndUi.c` rejected (3 fell, incl. GOLD d2_UpdateBuildingCameraAndUi 89.42%->79.92%)
- `src/Develop/Units/d3/d3_ScanMapRowMinMax.c` rejected (3 fell, incl. GOLD d3_ComputeTriangleHeightRange 68.81%->68.91%)
- `src/Develop/DieGildeAddOn/game/ch_Move2Universe.c` rejected (2 fell, incl. GOLDDETL ch_Move2Universe 94.29%->87.29%)
- `src/Develop/Units/d2.v1/d2_DrawScaledRemappedRleSprite.c` rejected (1 fell, incl. GOLD d2_DrawScaledRemappedRleSprite 91.24%->81.14%)
- `src/Develop/Units/d2.v1/d2_DrawScaledRleSprite.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateBuildingWorkerSlots.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/main_RunGameLoop.c` rejected (2 fell, incl. GOLDDETL main_RunGameLoop 91.39%->89.64%)
- `src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c` rejected (1 fell, incl. GOLDTL ch_StartTurn90Animation 51.82%->50.91%)
- `src/Develop/Units/d3/d3_Shutdown.c` rejected (1 fell, incl. GOLD d3_Shutdown 100.00%->85.79%)
- `src/Develop/DieGildeAddOn/game/he_AssignActionSlot.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c` rejected (3 fell, incl. GOLD ch_WalkOnPath58 85.60%->70.50%)
- `src/Develop/Units/d2.v1/d2_DrawWindow.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c` rejected (3 fell, incl. GOLD d2_UpdateKanoneCamera 85.10%->79.07%)
- `src/Develop/DieGildeAddOn/game/cut_ExecuteCombatAttack.c` rejected (3 fell, incl. GOLD cut_ExecuteCombatAttack 74.69%->0.00%)
- `src/Develop/Units/d2.v1/d2_UpdateRadioGroup.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/he_RunAngriff.c` integrated (merged)
- `src/Develop/Units/Msx/sb_InitializeVoicePlayback.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_FireKanone.c` rejected (3 fell, incl. GOLD d2_FireKanone 53.17%->53.17%)
- `src/Develop/Units/d2.v1/d2_GetResourceKind.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c` rejected (3 fell, incl. GOLD d2_UpdateSelectedControl 64.75%->60.03%)
- `src/Develop/Units/d2.v1/d2_UpdateSelectionPanel.c` rejected (3 fell, incl. GOLD d2_UpdateSelectionPanel 90.62%->0.00%)
- `src/Develop/Units/d3/d3_UpdateCameraFromMouse.c` rejected (3 fell, incl. GOLD d3_UpdateCameraFromMouse 89.05%->87.19%)
- `src/Develop/DieGildeAddOn/game/he_RunEinbruch.c` in main (patch)
- `src/Develop/Units/d3/d3_UpdateConquerFlag.c` integrated (stronger)
- `src/Develop/Units/d2.v1/d2_LayoutEntityList.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/cut_UpdateCombatTeamOrders.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_EstimateActionCompletion.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_LoadBuildingGroundplan.c` in main (patch)
- `src/Develop/Units/d3/d3_AddRefTexture.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c` rejected (2 fell, incl. GOLDDETL evt_AllocScriptEngineBuffers 87.20%->65.05%)
- `src/Develop/Units/d2.v1/d2_LoadForm.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/he_RunKraeuter.c` rejected (3 fell, incl. GOLD he_RunKraeuter 86.21%->0.00%)
- `src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c` in main (exact)
- `src/Develop/Units/d3/d3_BlendObjectMorphVertices.c` rejected (1 fell, incl. GOLD d3_BlendObjectMorphVertices 66.95%->61.96%)
- `src/Develop/DieGildeAddOn/game/ai_ComputeActionScore.c` rejected (3 fell, incl. GOLD ai_ComputeActionScore 100.00%->97.06%)
- `src/Develop/Units/d3/d3_BlitWeightedFloorRows16.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/FindStraftatIndexById.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/ReversePathLinks.c` rejected (3 fell, incl. GOLD ReversePathLinks 91.59%->0.00%)
- `src/Develop/DieGildeAddOn/game/ai_StartWohnsitzBauen.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/cut_PlayDeathCutscene.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/cut_RunProzess.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/evt_BindScriptCallArguments.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/he_RunTaschendieb.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/init_LoadObjektScene.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_FitWindowHeightToContents.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_Open.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_PopulateBuildingSlotList.c` rejected (1 fell, incl. GOLD d2_PopulateBuildingSlotList 54.90%->54.55%)
- `src/Develop/Units/d3/d3_EvalAnimSlotPosition.c` in main (patch)
- `src/Develop/Units/d3/d3_IsFloorBlockUniform.c` in main (patch)
- `src/Develop/Units/m_alloc/PrepareFloorWater.c` in main (exact)
- `src/Develop/Units/m_alloc/shp_Convert24To16.c` in main (exact)

## fleet100c/shard-04 (`fc903f111f`)

- `src/Develop/DieGildeAddOn/game/he_fn_Handlung.c` in main (patch)
- `src/Develop/Units/d3/d3_CreateConfiguredParticleEmitter.c` rejected (1 fell, incl. GOLD d3_CreateConfiguredParticleEmitter 46.91%->37.78%)
- `src/Develop/Units/d3/d3_RebuildFloorTextureLayer.c` rejected (2 fell, incl. GOLD d3_LoadFloorPatchFromSpec 63.27%->62.24%)

## fleet100c/shard-06 (`a132a620bd`)

- `src/Develop/Units/d2.v1/d2_ProjectMapCoordToScreen.c` integrated (merged)

## fleet100c/shard-07 (`bd0291504e`)

- `src/Develop/Units/d2.v1/d2_QueueScaledQuad.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_RunCardGameDialog.c` rejected (2 fell, incl. GOLDDETL d2_RunCardGameDialog 85.60%->81.08%)
- `src/Develop/Units/d3/d3_CreateHardwareTexture.c` in main (patch)
- `src/Develop/Units/d3/d3_view_frustum.c` integrated (merged)
- `src/Develop/Units/d3/d3snd_PlayNamedSceneSound.c` rejected (no improvement)

## measure-first-fleet-replay

- `src/Develop/Units/d2.v1/d2_RunCardGameDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_BuildFloorTileAtlasCoordinates.c` integrated (merged)
- `src/Develop/Units/d3/d3_InitSurfaceCache.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c` rejected (2 fell, incl. GOLDDETL d2_RenderHoverTooltips 81.01%->78.26%)
- `src/Develop/Units/d3/d3d_DrawTriangleList.c` in main (patch)
- `src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c` rejected (1 fell, incl. GOLD dd_ExtractDeviceCaps 74.86%->67.18%)
- `src/Develop/Units/d3/d3_CollectObjectScreenCorners.c` rejected (2 fell, incl. GOLDDETL d3_CollectObjectScreenCorners 58.02%->56.95%)
- `src/Develop/Units/d3/d3snd_PrepareVoiceSample.c` in main (patch)
- `src/Develop/Units/d3/d3_CreateSceneTexture.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/aemter_c/amt_ExecGebaeudeBauen.c` integrated (stronger)
- `src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c` in main (exact)
- `src/Develop/Units/d3/d3_PanCameraFromInput.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c` rejected (1 fell, incl. GOLD d2_BlitRleShape16Clipped 19.41%->18.98%)
- `src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c` integrated (merged)
- `src/Develop/Units/d3/d3_RasterizeHeightRows.c` integrated (merged)
- `src/Develop/Units/d3/d3_RasterizeHeightTriangle.c` integrated (merged)
- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` rejected (1 fell, incl. GOLD d3_RasterizeShadowTriangle 68.11%->62.77%)
- `src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c` integrated (merged)
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/gm_SelectAvailableResidence.c` rejected (1 fell, incl. GOLD gm_SelectAvailableResidence 90.62%->84.38%)
- `src/Develop/Units/d2.v1/d2_ShowLagerOptions.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_CreateElementCore.c` rejected (2 fell, incl. GOLDDETL d2_CreateElementCore 92.14%->91.60%)
- `src/Develop/Units/d3/d3_RenderFloor.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c` integrated (stronger)
- `src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c` Kept main. Preserving its named buffers and slot table removed the measured gain.
- `src/Develop/DieGildeAddOn/game/amt_CollectRankedOffices.c` rejected (no improvement)
- `src/Develop/Units/d3/d3_SampleHeightmap.c` in main (patch)
- `src/Develop/Units/d3/d3_ScaleSurface.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/ch_Move2Universe.c` rejected (2 fell, incl. GOLDDETL ch_Move2Universe 94.29%->92.86%)
- `src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c` integrated (merged)
- `src/Develop/Units/d3/d3_UpdateCameraFromMouse.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/gm_EstimateActionCompletion.c` rejected (1 fell, incl. GOLD gm_EstimateActionCompletion 91.98%->90.37%)
- `src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c` rejected (2 fell, incl. GOLDDETL evt_AllocScriptEngineBuffers 87.20%->63.83%)
- `src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c` rejected (1 fell, incl. GOLD d2_OpenWorkerRosterBook 24.39%->24.06%)
- `src/Develop/Units/d3/d3_BlendObjectMorphVertices.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/ai_ComputeActionScore.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/gm_CollectEntityCrimesByGroup.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/gm_CollectItemSuppliers.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/gm_ObjLowerMutualAffinity.c` rejected (3 fell, incl. GOLD gm_ObjLowerMutualAffinity 100.00%->98.18%)
- `src/Develop/DieGildeAddOn/game/gm_UpdateMarketStockSlots.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/he_ProcessTradeCartRoute.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/he_RunDailyRoutine.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/sv_HandleObjects.c` rejected (3 fell, incl. GOLD sv_HandleObjects 67.12%->66.78%)
- `src/Develop/DieGildeAddOn/loadsave/ls_LoadSavegame.c` rejected (1 fell, incl. GOLD ls_LoadSavegame 100.00%->88.50%)
- `src/Develop/Units/d2.v1/d2_ChooseCharacterModel.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_RunBuildingUpgradeDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_BlitWeightedFloorRows16.c` rejected (1 fell, incl. GOLD d3_BlitWeightedFloorRows16 19.24%->16.49%)
- `src/Develop/Units/d3/d3_CreateSceneResource.c` integrated (merged)
- `src/Develop/Units/d3/d3_UpdateFreeCameraInput.c` rejected (1 fell, incl. GOLDTL d3_UpdateFreeCameraInput 79.87%->78.93%)
- `src/Develop/Units/net/nt_ReceivePacketFragments.c` integrated (merged)

## fleet100c/shard-09 (`963bb3cb22`)

- `src/Develop/DieGildeAddOn/game/aemter.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/he_RunRohstoffsuchen.c` rejected (2 fell, incl. GOLDDETL he_RunRohstoffsuchen 88.24%->81.32%)
- `src/Develop/Units/d2.v1/d2_ProcessMouseInput.c` rejected (3 fell, incl. GOLD d2_ProcessMouseInput 82.48%->61.10%)
- `src/Develop/Units/d3/d3_BuildFloorGeometry.c` Exact function body already in d3_IsFloorBlockUniform.c

## fleet100c/shard-10 (`dfe44cbf52`)

- `src/Develop/DieGildeAddOn/game/sim.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ReadSurfacePixel.c` rejected (3 fell, incl. GOLD d2_ReadSurfacePixel 39.77%->23.08%)
- `src/Develop/Units/d3/d3_BuildFloorTileAtlasCoordinates.c` integrated (stronger)
- `src/Develop/Units/d3/d3_UpdateSceneObjectAnimCallback.c` rejected (2 fell, incl. GOLDDETL d3_UpdateSceneObjectAnimCallback 51.99%->37.46%)

## fleet100c/shard-11 (`4df010afa5`)

- `src/Develop/Units/d3/d3_BuildFloorTileTextures.c` in main (exact)
- `src/Develop/Units/d3/d3_ClearSoftwareViewport.c` rejected (1 fell, incl. GOLD dd_PresentDrawingBuffer 65.86%->64.10%)
- `src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c` integrated (merged)

## fleet100c/shard-12 (`e828dff8bc`)

- `src/Develop/DieGildeAddOn/game/he_RunTitleGrantEvent.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_RenderAllElements.c` rejected (2 fell, incl. GOLDDETL d2_RenderAllElements 76.97%->74.56%)
- `src/Develop/Units/d3/d3_CollectPolyScreenCorners.c` rejected (1 fell, incl. GOLD d3_PickTextureCoordinates 65.66%->64.33%)

## fleet100c/shard-13 (`8988a8dd38`)

- `src/Develop/DieGildeAddOn/game/he_RunTransport.c` integrated (stronger)
- `src/Develop/Units/d3/d3_InitSurfaceCache.c` rejected (2 fell, incl. GOLD d3_AllocTextureSurface 100.00%->89.41%)
- `src/Develop/Units/d3/d3_UpdateSunRays.c` in main (exact)

## fleet100c/shard-15 (`0fdabaacfa`)

- `src/Develop/DieGildeAddOn/game/he_RunUmlandPatrol.c` rejected (2 fell, incl. GOLDDETL he_RunUmlandPatrol 88.42%->88.42%)
- `src/Develop/Units/d3/d3_ResetSelectionBox.c` in main (exact)

## fleet100c/shard-16 (`e9bd47e162`)

- `src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c` rejected (2 fell, incl. GOLDDETL d2_RenderHoverTooltips 81.01%->78.26%)
- `src/Develop/Units/d3/d3d_DrawTriangleList.c` rejected (2 fell, incl. GOLD d3d_ApplyRenderOptions 94.66%->89.38%)

## fleet100c/shard-17 (`ff7ca21b9c`)

- `src/Develop/Units/d2.v1/d2_RenderMarkupLine.c` in main (exact)
- `src/Develop/Units/d3/d3_CollectObjectPointLighting.c` in main (exact)
- `src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c` rejected (2 fell, incl. GOLD dd_EnumDriversCallback 42.55%->42.47%)

## fleet100c/shard-18 (`a6e1a5f753`)

- `src/Develop/Units/d3/d3_CollectObjectScreenCorners.c` in main (exact)
- `src/Develop/Units/d3/d3d_CreateRenderDevice.c` integrated (merged)

## fleet100c/shard-20 (`73c1e25330`)

- `src/Develop/DieGildeAddOn/command/cm_ExUpdateRelationMatrix.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/evt_InitScriptEngine.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/hst_ParseTextPasses.c` rejected (no improvement)
- `src/Develop/Units/d3/d3snd_PrepareVoiceSample.c` rejected (3 fell, incl. GOLD d3snd_PrepareVoiceSample 91.09%->90.08%)

## fleet100c/shard-21 (`0aa0d4b650`)

- `src/Develop/DieGildeAddOn/command/command_c/cm_ExChrGotoBuilding.c` rejected (3 fell, incl. GOLD cm_ExChrGotoBuilding 90.58%->90.00%)
- `src/Develop/Units/d2.v1/d2_RunChooseCityDialog.c` in main (patch)

## fleet100c/shard-22 (`1edce4d05c`)

- `src/Develop/Units/d2.v1/d2_RunChooseHistoryDialog.c` rejected (1 fell, incl. GOLD d2_RunChooseHistoryDialog 79.15%->76.74%)

## fleet100c/shard-24 (`14429bd464`)

- `src/Develop/DieGildeAddOn/game/GOLD.ch_ExecuteTurn90.c` rejected (1 fell, incl. GOLD ch_ExecuteTurn90 65.22%->53.65%)
- `src/Develop/DieGildeAddOn/game/gm_ApplyCannonImpact.c` rejected (3 fell, incl. GOLD gm_ApplyCannonImpact 65.04%->62.78%)
- `src/Develop/DieGildeAddOn/game/io_AppendText.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_RunChoosePlayerDialog.c` integrated (merged)
- `src/Develop/Units/m_alloc/d2_BuildShapeBank.c` rejected (2 fell, incl. GOLDDETL d2_BuildShapeBank 68.53%->64.23%)

## fleet100c/shard-25 (`8bde3a59de`)

- `src/Develop/Units/d2.v1/d2_RunChooseTalentDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_CreateSceneTexture.c` rejected (1 fell, incl. GOLD d3_CreateSceneTexture 58.99%->55.60%)
- `src/Develop/Units/m_alloc/d2_DispatchDebugHotkey.c` integrated (stronger)

## fleet100c/shard-27 (`f9ef31f373`)

- `src/Develop/DieGildeAddOn/game/io_UpdateMouseClickState.c` rejected (3 fell, incl. GOLD io_UpdateMouseClickState 63.42%->58.44%)
- `src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c` rejected (2 fell, incl. GOLDDETL d2_RunFireExtinguishDialog 90.16%->86.35%)
- `src/Develop/Units/d3/d3_DisplaySetupDlgProc.c` in main (patch)

## fleet100c/shard-28 (`13abd48603`)

- `src/Develop/DieGildeAddOn/game/GOLD.he_RunTransport.c` rejected (1 fell, incl. GOLD he_RunTransport 54.72%->45.91%)
- `src/Develop/DieGildeAddOn/game/gm_CalcBuildingProductivity.c` rejected (no improvement)

## fleet100c/shard-31 (`ea2ca6375e`)

- `rebrew-functions.toml` Same GA blocker already recorded in main
- `src/Develop/DieGildeAddOn/game/WinMain.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/gm_CollectGroupedEntityCrimes.c` rejected (1 fell, incl. GOLD gm_CollectGroupedEntityCrimes 88.31%->63.02%)
- `src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c` rejected (1 fell, incl. GOLDTL d2_RunKerkerZelleMenu 82.73%->76.16%)

## fleet100c/shard-63 (`6411b90eaf`)

- `rebrew-functions.toml` Same GA blocker already recorded in main
- `src/Develop/Units/d2.v1/d2_ConvertShapeBankTo16.c` rejected (2 fell, incl. GOLD d2_ConvertShapeBankTo16 98.34%->97.24%)
- `src/Develop/Units/d2.v1/d2_ShowLoanDialog.c` in main (exact)

## fleet100c/shard-32 (`cacb65d719`)

- `src/Develop/DieGildeAddOn/game/aemter_c/amt_ExecGebaeudeBauen.c` integrated (merged)
- `src/Develop/Units/d3/d3_FindAnimByName.c` in main (exact)

## fleet100c/shard-34 (`9cf20670e5`)

- `src/Develop/DieGildeAddOn/game/ai_CalcAngriff.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_CollectTopStraftaten.c` rejected (no improvement)
- `src/Develop/Units/d2.v1/d2_ShowHandelSearch.c` in main (patch)

## fleet100c/shard-36 (`b5e26828d7`)

- `src/Develop/DieGildeAddOn/game/gm_ComputeWerbungSteps.c` rejected (1 fell, incl. GOLD gm_ComputeWerbungSteps 68.89%->56.55%)
- `src/Develop/Units/d2.v1/d2_RunParentProfessionSelection.c` in main (exact)
- `src/Develop/Units/d3/d3_GenerateEnvironmentTexCoords.c` rejected (1 fell, incl. GOLD d3_GenerateEnvironmentTexCoords 99.20%->72.29%)

## fleet100c/shard-37 (`982e2bdd55`)

- `src/Develop/DieGildeAddOn/game/ai_CanProduceGood.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/gm_CreateBuildingEntity.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ShowNewCartDialog.c` rejected (no improvement)
- `src/Develop/Units/d3/d3_GetFloorHeight.c` rejected (2 fell, incl. GOLDDETL d3_GetFloorHeight 100.00%->63.78%)

## fleet100c/shard-38 (`2d3e3e3ba5`)

- `src/Develop/DieGildeAddOn/game/gm_CreateCharacterEntity.c` rejected (1 fell, incl. GOLD gm_CreateCharacterEntity 88.21%->75.62%)
- `src/Develop/Units/d2.v1/d2_RunProductionTradeDialog.c` rejected (2 fell, incl. GOLDDETL d2_RunProductionTradeDialog 91.86%->90.00%)
- `src/Develop/Units/d3/d3_GetMaxVertexDistance.c` in main (patch)

## fleet100c/shard-39 (`0de089db7b`)

- `src/Develop/DieGildeAddOn/game/ai_DispatchMeisterAction.c` rejected (3 fell, incl. GOLD ai_DispatchMeisterAction 91.93%->90.95%)
- `src/Develop/Units/d3/d3_GetShadowPlaneHeight.c` rejected (no improvement)

## fleet100c/shard-40 (`9d2d007a27`)

- `src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c` rejected (no improvement)
- `src/Develop/Units/d3/d3_GetTerrainSurfaceType.c` in main (patch)

## fleet100c/shard-41 (`682fef25ca`)

- `src/Develop/DieGildeAddOn/game/gm_FindNextQueryItem.c` rejected (1 fell, incl. GOLDTL gm_FindNextQueryItem 76.92%->49.14%)
- `src/Develop/Units/d2.v1/d2_RunRoundSummaryDialog.c` in main (patch)

## fleet100c/shard-42 (`1e4cf6d304`)

- `src/Develop/DieGildeAddOn/game/gm_FindRichestEntity.c` integrated (stronger)
- `src/Develop/Units/d2.v1/d2_SyncProduktionSlotGrid.c` rejected (2 fell, incl. GOLDDETL d2_SyncProduktionSlotGrid 86.50%->85.20%)
- `src/Develop/Units/d3/d3_InitFloorTileCache.c` integrated (merged)

## fleet100c/shard-43 (`fb5fda0639`)

- `src/Develop/DieGildeAddOn/game/gm_FormatEntityName.c` rejected (no improvement)
- `src/Develop/Units/Msx/msx_UpdateTracks.c` integrated (merged)
- `src/Develop/Units/m_alloc/shp_EncodeSpriteBlock.c` rejected (2 fell, incl. GOLD shp_EncodeSpriteBlock 53.97%->53.16%)

## fleet100c/shard-46 (`e22c1cc2a2`)

- `src/Develop/DieGildeAddOn/game/ai_MatchesBuildingFilter.c` in main (exact)
- `src/Develop/Units/d2.v1/OpenVideo.c` integrated (merged)

## fleet100c/shard-47 (`c7edbb004a`)

- `src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c` rejected (3 fell, incl. GOLD ai_MeisterTrade 53.91%->50.36%)
- `src/Develop/Units/d2.v1/cut_RunOfficeSessions.c` in main (exact)
- `src/Develop/Units/vfs/main_ShutdownClientSubsystems.c` rejected (1 fell, incl. GOLD main_InitGraphicsAndUi 69.88%->66.28%)

## fleet100c/shard-48 (`ef1390398b`)

- `src/Develop/DieGildeAddOn/game/gm_InitStartingEntitiesAndRelations.c` rejected (3 fell, incl. GOLD gm_InitStartingEntitiesAndRelations 91.24%->83.47%)
- `src/Develop/Units/d2.v1/d2_AddStatusTextButton.c` rejected (1 fell, incl. GOLD main_Menue 66.89%->65.89%)
- `src/Develop/Units/d2.v1/d2_RunStammbaumDialog.c` rejected (3 fell, incl. GOLD d2_RunStammbaumDialog 56.19%->54.75%)
- `src/Develop/Units/vfs/txt_CompileTextResources.c` rejected (1 fell, incl. GOLD txt_CompileTextResources 72.46%->63.51%)

## fleet100c/shard-49 (`60fbeb3e6e`)

- `src/Develop/DieGildeAddOn/game/ai_MeisterTradeFernEinkauf.c` rejected (2 fell, incl. GOLDDETL ai_MeisterTradeFernEinkauf 91.55%->85.94%)

## fleet100c/shard-50 (`2efa6a0462`)

- `src/Develop/Units/d2.v1/d2_AppendPlaceholderMarkup.c` rejected (1 fell, incl. GOLDTL d2_AppendPlaceholderMarkup 77.35%->75.07%)

## fleet100c/shard-51 (`0a8760dd7a`)

- `src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c` rejected (3 fell, incl. GOLD ai_PlanMasterProduction 69.52%->58.67%)
- `src/Develop/DieGildeAddOn/game/gm_MaintainNpcPopulation.c` Kept main. Restoring the canonical pointer type and initialization left lower similarity on all three clients.
- `src/Develop/Units/d2.v1/d2_BlitRawShape16.c` in main (patch)

## fleet100c/shard-52 (`364686edfa`)

- `src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c` rejected (3 fell, incl. GOLD ai_RollWirtshausDice 94.52%->87.52%)
- `src/Develop/DieGildeAddOn/game/gm_MatchesTargetFilter.c` rejected (2 fell, incl. GOLDDETL gm_MatchesTargetFilter 84.42%->84.06%)
- `src/Develop/Units/d2.v1/d2_BlitRleShape16.c` rejected (1 fell, incl. GOLD d2_BlitRleShape16 24.73%->19.78%)
- `src/Develop/Units/d2.v1/d2_ScrollWindow.c` in main (patch)
- `src/Develop/Units/d3/d3_PanCameraFromInput.c` rejected (3 fell, incl. GOLD d3_PanCameraFromInput 89.27%->79.72%)

## fleet100c/shard-53 (`982c5b431f`)

- `src/Develop/DieGildeAddOn/game/gm_ObjInflictTargetAffliction.c` Kept main. The incoming version mistyped the packet base and game hour. The version with main’s definitions tied.
- `src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c` integrated (merged)
- `src/Develop/Units/d2.v1/d2_SelectControl.c` rejected (1 fell, incl. GOLD d2_SelectControl 91.95%->81.06%)

## fleet100c/shard-55 (`81f0eaaaa7`)

- `src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c` rejected (1 fell, incl. GOLD d2_BlitRleShapePal16 19.26%->18.45%)
- `src/Develop/Units/d2.v1/d2_ShowBuildingMenu.c` rejected (3 fell, incl. GOLD d2_ShowBuildingMenu 92.68%->85.07%)
- `src/Develop/Units/d3/d3_RadixSortRenderEntries.c` rejected (1 fell, incl. GOLD d3_RadixSortRenderEntries 29.24%->28.39%)

## fleet100c/shard-56 (`92980507d0`)

- `src/Develop/DieGildeAddOn/game/ai_SendAction0x8f.c` rejected (3 fell, incl. GOLD ai_SendAction0x8f 92.20%->89.05%)
- `src/Develop/Units/d2.v1/d2_BlitSurface.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ShowCabinetSpyDialog.c` Kept main. After restoring the missing declaration, the candidate tied its measurements.
- `src/Develop/Units/d3/d3_RasterizeHeightRows.c` integrated (stronger)

## fleet100c/shard-57 (`7b73c5168d`)

- `src/Develop/DieGildeAddOn/game/gm_RebuildCrimeGrid.c` in main (exact)
- `src/Develop/Units/d3/d3_RasterizeHeightTriangle.c` integrated (stronger)

## fleet100c/shard-58 (`98d92ba926`)

- `src/Develop/DieGildeAddOn/game/gm_RebuildLoadedReferences.c` rejected (3 fell, incl. GOLD gm_RebuildLoadedReferences 90.94%->92.23%)
- `src/Develop/Units/d2.v1/d2_BuildCityScrollMap.c` rejected (3 fell, incl. GOLD d2_BuildCityScrollMap 60.48%->54.55%)
- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` rejected (1 fell, incl. GOLD d3_RasterizeShadowTriangle 68.11%->54.25%)

## climb/fleet100d-leftout (`618c8c202d`)

- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` in main (exact)
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` in main (exact)
- `src/Develop/DieGildeAddOn/command/command.c` in main (patch)
- `src/Develop/DieGildeAddOn/game/alchemistry_logic.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c` Rejected after Gold link showed 42 missing call and data providers
- `src/Develop/DieGildeAddOn/loadsave/loadsave.c` rejected (no improvement)

## measure-fleet100d-leftout

- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` in main (exact)
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` in main (exact)
- `src/Develop/DieGildeAddOn/command/command.c` in main (exact)
- `src/Develop/DieGildeAddOn/game/alchemistry_logic.c` rejected (no improvement)
- `src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c` Rejected after Gold link showed 42 missing call and data providers
- `src/Develop/DieGildeAddOn/loadsave/loadsave.c` rejected (no improvement)

## fleet100c/shard-59 (`703e04e6d2`)

- `src/Develop/DieGildeAddOn/game/ai_StartBildungBeruf.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/he_RunChildBirth.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowGesetzDialog.c` in main (exact)

## fleet100c/shard-60 (`5fc9990eaf`)

- `src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c` integrated (stronger)
- `src/Develop/DieGildeAddOn/game/gm_RefreshEntityChainStats.c` rejected (2 fell, incl. GOLDDETL gm_RefreshEntityChainStats 100.00%->90.00%)
- `src/Develop/Units/d2.v1/d2_ShowGiftDialog.c` rejected (3 fell, incl. GOLD d2_ShowGiftDialog 84.01%->91.39%)

## fleet100c/shard-61 (`1bc8d754f6`)

- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` rejected (1 fell, incl. GOLD d3_RebuildFloorLightMask 37.83%->36.51%)

## fleet100c/shard-62 (`0704b5a314`)

- `src/Develop/DieGildeAddOn/game/gm_SelectAvailableResidence.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowLagerOptions.c` rejected (2 fell, incl. GOLDDETL d2_ShowLagerOptions 78.86%->69.37%)
- `src/Develop/Units/d3/d3_RebuildSkyDomeMesh.c` in main (exact)

## fleet100c/shard-64 (`267c6e47ed`)

- `src/Develop/DieGildeAddOn/game/ai_StartMeisterProduction.c` rejected (3 fell, incl. GOLD ai_StartMeisterProduction 69.96%->57.88%)
- `src/Develop/Units/d2.v1/d2_ShowMoneyExchangeDialog.c` in main (patch)
- `src/Develop/Units/d3/d3_ReleaseAllRenderTextures.c` in main (exact)

## fleet100c/shard-65 (`b02b1885a2`)

- `src/Develop/DieGildeAddOn/game/gm_TransferEntityBuildings.c` rejected (no improvement)
- `src/Develop/Units/d2.v1/d2_CreateElementCore.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_ShowObjectTooltip.c` rejected (3 fell, incl. GOLD d2_ShowObjectTooltip 60.92%->60.83%)
- `src/Develop/Units/d3/d3_RenderFloor.c` in main (exact)

## fleet100c/shard-66 (`d5e3dc7468`)

- `src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_ShowPersonalbuch.c` in main (exact)
- `src/Develop/Units/d3/d3_RenderFloorCellWater.c` rejected (2 fell, incl. GOLDDETL d3_RenderFloorCellWater 47.43%->41.61%)

## fleet100c/shard-67 (`d8ac06a20f`)

- `src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c` integrated (merged)
- `src/Develop/DieGildeAddOn/game/gm_UnpackEconomyStats.c` integrated (merged)
- `src/Develop/Units/d3/d3_RenderMirroredObject.c` rejected (1 fell, incl. GOLD d3_RenderMirroredObject 35.23%->26.18%)

## fleet100c/shard-69 (`ed0e182ee4`)

- `src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c` Kept main. Preserving its named buffers and slot table removed the measured gain.
- `src/Develop/Units/d3/d3_RenderScene.c` Kept main. The combined variant failed to compile and the older variant used the 1024.0 literal in place of the fog calculation’s 1.0.

## fleet100c/shard-70 (`b8e85a3e3e`)

- `src/Develop/Units/d3/d3_RenderSceneObject.c` rejected (1 fell, incl. GOLD d3_RenderSceneObject 73.62%->58.86%)

## fleet100c/shard-71 (`21b6172142`)

- `src/Develop/DieGildeAddOn/game/amt_CollectRankedOffices.c` rejected (1 fell, incl. GOLD amt_CollectRankedOffices 51.77%->49.00%)
- `src/Develop/Units/d2.v1/d2_DrawField.c` integrated (merged)

## fleet100c/shard-72 (`76eed0a3b8`)

- `src/Develop/DieGildeAddOn/game/gm_UpdateDisasterState.c` rejected (3 fell, incl. GOLD gm_UpdateDisasterState 87.09%->81.20%)
- `src/Develop/Units/d2.v1/d2_ShowTechTreeEffects.c` rejected (2 fell, incl. GOLDDETL d2_ShowTechTreeEffects 78.60%->71.10%)
- `src/Develop/Units/d3/d3_ResampleHeightMapRegion.c` rejected (1 fell, incl. GOLDTL d3_ResampleHeightMapRegion 73.29%->68.33%)

## fleet100c/shard-73 (`e8d786bd50`)

- `src/Develop/Units/d2.v1/d2_SwitchKanoneMode.c` rejected (3 fell, incl. GOLD d2_SwitchKanoneMode 85.29%->83.19%)
- `src/Develop/Units/d3/d3_SampleHeightmap.c` rejected (1 fell, incl. GOLD d3_PickSupermapCell 44.68%->42.28%)

## fleet100c/shard-74 (`ea8d6614d8`)

- `src/Develop/DieGildeAddOn/game/ch_BuildWalkPathBuffer.c` rejected (2 fell, incl. GOLDDETL ch_BuildWalkPathBuffer 82.08%->82.08%)
- `src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c` rejected (3 fell, incl. GOLD gm_UpdateOwnerBuildings 84.30%->80.61%)
- `src/Develop/Units/d2.v1/d2_DrawOfficeCandidateGrid.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c` in main (patch)
- `src/Develop/Units/d3/d3_ScaleSurface.c` in main (exact)

## fleet100c/shard-75 (`2330d1d9c0`)

- `src/Develop/DieGildeAddOn/game/gm_UpdateTownSeasonPrices.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_DrawPersonCard.c` in main (patch)
- `src/Develop/Units/d2.v1/d2_UpdateBuildingCameraAndUi.c` rejected (3 fell, incl. GOLD d2_UpdateBuildingCameraAndUi 89.42%->87.20%)
- `src/Develop/Units/d3/d3_ScanMapRowMinMax.c` rejected (3 fell, incl. GOLD d3_ComputeTriangleHeightRange 68.81%->68.91%)

## fleet100c/shard-76 (`a3c55ac209`)

- `src/Develop/DieGildeAddOn/game/ch_Move2Universe.c` rejected (2 fell, incl. GOLDDETL ch_Move2Universe 94.29%->87.29%)
- `src/Develop/Units/d2.v1/d2_DrawScaledRemappedRleSprite.c` rejected (1 fell, incl. GOLD d2_DrawScaledRemappedRleSprite 91.24%->81.14%)

## fleet100c/shard-77 (`731fa3d22a`)

- `src/Develop/Units/d2.v1/d2_DrawScaledRleSprite.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateBuildingWorkerSlots.c` rejected (3 fell, incl. GOLD d2_UpdateBuildingWorkerSlots 72.46%->61.88%)

## fleet100c/shard-78 (`456860baeb`)

- `src/Develop/DieGildeAddOn/game/main_RunGameLoop.c` rejected (no improvement)

## fleet100c/shard-79 (`e955c86b6e`)

- `src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c` in main (patch)
- `src/Develop/Units/d3/d3_Shutdown.c` rejected (1 fell, incl. GOLD d3_Shutdown 100.00%->85.79%)

## fleet100c/shard-80 (`54f1a63b37`)

- `src/Develop/DieGildeAddOn/game/he_AssignActionSlot.c` integrated (merged)

## fleet100c/shard-81 (`df308b8cc5`)

- `src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c` rejected (1 fell, incl. GOLD ch_WalkOnPath58 85.60%->85.58%)
- `src/Develop/Units/d2.v1/d2_DrawWindow.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c` rejected (3 fell, incl. GOLD d2_UpdateKanoneCamera 85.10%->79.07%)

## fleet100c/shard-84 (`0e4bc5be61`)

- `src/Develop/DieGildeAddOn/game/cut_ExecuteCombatAttack.c` rejected (3 fell, incl. GOLD cut_ExecuteCombatAttack 74.69%->68.94%)
- `src/Develop/Units/d2.v1/d2_UpdateRadioGroup.c` integrated (merged)

## fleet100c/shard-85 (`431e9f8ce7`)

- `src/Develop/DieGildeAddOn/game/he_RunAngriff.c` rejected (no improvement)
- `src/Develop/Units/Msx/sb_InitializeVoicePlayback.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_FireKanone.c` rejected (3 fell, incl. GOLD d2_FireKanone 53.17%->53.17%)

## fleet100c/shard-86 (`de315b9173`)

- `src/Develop/Units/d2.v1/d2_GetResourceKind.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c` rejected (5 fell, incl. GOLD CountDisplayCounters 100.00%->0.00%)

## fleet100c/shard-87 (`de60e92331`)

- `src/Develop/Units/d2.v1/d2_UpdateSelectionPanel.c` rejected (3 fell, incl. GOLD d2_UpdateSelectionPanel 90.62%->84.06%)

## fleet100c/shard-90 (`251ea7ee95`)

- `src/Develop/Units/d3/d3_UpdateCameraFromMouse.c` rejected (3 fell, incl. GOLD d3_UpdateCameraFromMouse 89.05%->87.90%)

## fleet100c/shard-92 (`ecdc186e68`)

- `src/Develop/DieGildeAddOn/game/he_RunEinbruch.c` in main (patch)
- `src/Develop/Units/d3/d3_UpdateConquerFlag.c` integrated (merged)

## fleet100c/shard-93 (`12bb3bc74e`)

- `src/Develop/Units/d2.v1/d2_LayoutEntityList.c` in main (patch)
- `src/Develop/Units/d3/d3_UpdateFloorChunkLods.c` rejected (1 fell, incl. GOLD d3_UpdateFloorChunkLods 75.66%->46.95%)

## fleet100c/shard-94 (`3c95dcd0e3`)

- `src/Develop/DieGildeAddOn/game/cut_UpdateCombatTeamOrders.c` rejected (1 fell, incl. GOLDTL cut_UpdateCombatTeamOrders 84.92%->69.84%)
- `src/Develop/DieGildeAddOn/game/gm_EstimateActionCompletion.c` in main (exact)
- `src/Develop/Units/d2.v1/d2_LoadBuildingGroundplan.c` in main (patch)
- `src/Develop/Units/d3/d3_AddRefTexture.c` rejected (1 fell, incl. GOLD d3_LoadTexturePaletteBmp 100.00%->94.92%)

## fleet100c/shard-95 (`c8876f645c`)

- `src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c` rejected (2 fell, incl. GOLDDETL evt_AllocScriptEngineBuffers 87.20%->65.05%)
- `src/Develop/Units/d2.v1/d2_LoadForm.c` rejected (2 fell, incl. GOLDDETL d2_LoadForm 74.80%->70.63%)

## fleet100c/shard-99 (`1d3793ce32`)

- `src/Develop/DieGildeAddOn/game/he_RunKraeuter.c` rejected (3 fell, incl. GOLD he_RunKraeuter 86.21%->81.97%)
- `src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c` in main (exact)
- `src/Develop/Units/d3/d3_BlendObjectMorphVertices.c` rejected (1 fell, incl. GOLD d3_BlendObjectMorphVertices 66.95%->61.96%)

## guild-pr27-resolution

- `pyproject.toml` Superseded by Rebrew 6.156.0
- `uv.lock` Superseded by Rebrew 6.156.0

## measure-first-moved

- `src/Develop/DieGildeAddOn/game/FindStraftatIndexById.c` rejected (2 fell, incl. GOLDDETL gm_CollectFrequentCrimeTargets 92.73%->98.63%)
- `src/Develop/DieGildeAddOn/game/ahm_FindRecipePrototypeByKey.c` rejected (3 fell, incl. GOLD ahm_CalcWorkshopOutputScore 100.00%->99.31%)
- `src/Develop/DieGildeAddOn/game/evt_ReadToken.c` rejected (no improvement)
- `src/Develop/Units/d3/d3_NormalizeVector.c` rejected (1 fell, incl. GOLDTL d3_ExtractBoxCenterAndAngles 100.00%->62.58%)

## wip/rebrew-6.154.0

- `pyproject.toml and uv.lock` Superseded by the Rebrew 6.156.0 pin.
- `docs/provenance.md` Preserved the 6.154.3 verification history.
