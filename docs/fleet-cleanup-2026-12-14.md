# Fleet cleanup review

The review compared shard patches and local edits with main at `e36002040` using Rebrew 6.156.0. It tested available source variants by native function and target. Equal measurements alone did not justify replacing current names or definitions. Whole-file variants that lowered a match or introduced a compile or link problem were rejected unless the issue could be repaired and the improvement reverified.

## fleet100c/shard-01 (`87be23f9e9`)

- `src/Develop/Units/d2.v1/d2_RenderWrappedText.c` Exact file already in main
- `src/Develop/Units/d3/d3_ComputeObjectFootprintCorners.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_ComputeObjectFootprintCorners (65.24% to 65.03%).
- `src/Develop/Units/d3/d3_shadow_textures.c` Exact file already in main
- `src/Develop/Units/d3/d3d_SelectDepthPixelFormat.c` Rejected this variant. 1 measured rows fell, including GOLD d3d_SelectDepthPixelFormat (46.75% to 44.16%).

## measure-recovery

- `src/Develop/Units/d2.v1/d2_RenderWrappedText.c` Exact file already in main
- `src/Develop/Units/d3/d3_ComputeObjectFootprintCorners.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_ComputeObjectFootprintCorners (65.24% to 65.03%).
- `src/Develop/Units/d3/d3_shadow_textures.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/he_fn_Handlung.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_QueueScaledQuad.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_RunCardGameDialog.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RunCardGameDialog (85.60% to 81.08%).
- `src/Develop/Units/d3/d3_CreateHardwareTexture.c` Exact file already in main
- `src/Develop/Units/d3/d3_view_frustum.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3snd_PlayNamedSceneSound.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/aemter.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/he_RunRohstoffsuchen.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ProcessMouseInput.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ProcessMouseInput (82.48% to 61.10%).
- `src/Develop/DieGildeAddOn/game/sim.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ReadSurfacePixel.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ReadSurfacePixel (39.77% to 23.08%).
- `src/Develop/Units/d3/d3_BuildFloorTileAtlasCoordinates.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/d3/d3_BuildFloorTileTextures.c` Exact file already in main
- `src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/he_RunTitleGrantEvent.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_RenderAllElements.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RenderAllElements (76.97% to 74.56%).
- `src/Develop/Units/d3/d3_CollectPolyScreenCorners.c` Rejected this variant. 1 measured rows fell, including GOLD d3_PickTextureCoordinates (65.66% to 63.77%).
- `src/Develop/DieGildeAddOn/game/he_RunTransport.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_InitSurfaceCache.c` Rejected this variant. 2 measured rows fell, including GOLD d3_AllocTextureSurface (100.00% to 89.41%).
- `src/Develop/Units/d3/d3_UpdateSunRays.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/he_RunUmlandPatrol.c` Rejected this variant. 2 measured rows fell, including GOLDDETL he_RunUmlandPatrol (88.42% to 88.42%).
- `src/Develop/Units/d3/d3_ResetSelectionBox.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RenderHoverTooltips (81.01% to 78.26%).
- `src/Develop/Units/d3/d3d_DrawTriangleList.c` Rejected this variant. 2 measured rows fell, including GOLD d3d_ApplyRenderOptions (94.66% to 89.38%).
- `src/Develop/Units/d2.v1/d2_RenderMarkupLine.c` Exact file already in main
- `src/Develop/Units/d3/d3_CollectObjectPointLighting.c` Exact file already in main
- `src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c` Rejected this variant. 2 measured rows fell, including GOLD dd_EnumDriversCallback (42.55% to 42.47%).
- `src/Develop/Units/d3/d3_CollectObjectScreenCorners.c` Exact file already in main
- `src/Develop/Units/d3/d3d_CreateRenderDevice.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/command/cm_ExUpdateRelationMatrix.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/evt_InitScriptEngine.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/hst_ParseTextPasses.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3snd_PrepareVoiceSample.c` Rejected this variant. 3 measured rows fell, including GOLD d3snd_PrepareVoiceSample (91.09% to 90.08%).
- `src/Develop/DieGildeAddOn/command/command_c/cm_ExChrGotoBuilding.c` Rejected this variant. 3 measured rows fell, including GOLD cm_ExChrGotoBuilding (90.58% to 0.00%).
- `src/Develop/Units/d2.v1/d2_RunChooseCityDialog.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_RunChooseHistoryDialog.c` Rejected this variant. 1 measured rows fell, including GOLD d2_RunChooseHistoryDialog (79.15% to 76.74%).
- `src/Develop/DieGildeAddOn/game/GOLD.ch_ExecuteTurn90.c` Rejected this variant. 1 measured rows fell, including GOLD ch_ExecuteTurn90 (65.22% to 61.72%).
- `src/Develop/DieGildeAddOn/game/io_AppendText.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_RunChoosePlayerDialog.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/m_alloc/d2_BuildShapeBank.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_BuildShapeBank (68.53% to 0.00%).
- `src/Develop/Units/d2.v1/d2_RunChooseTalentDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_CreateSceneTexture.c` Rejected this variant. 1 measured rows fell, including GOLD d3_CreateSceneTexture (58.99% to 55.60%).
- `src/Develop/Units/m_alloc/d2_DispatchDebugHotkey.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RunFireExtinguishDialog (90.16% to 0.00%).
- `src/Develop/Units/d3/d3_DisplaySetupDlgProc.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/GOLD.he_RunTransport.c` Rejected this variant. 1 measured rows fell, including GOLD he_RunTransport (54.72% to 45.91%).
- `src/Develop/DieGildeAddOn/game/gm_CalcBuildingProductivity.c` Rejected this variant. 3 measured rows fell, including GOLD gm_CalcBuildingProductivity (88.63% to 0.00%).
- `src/Develop/DieGildeAddOn/game/WinMain.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/gm_CollectGroupedEntityCrimes.c` Rejected this variant. 1 measured rows fell, including GOLD gm_CollectGroupedEntityCrimes (88.31% to 47.90%).
- `src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/aemter_c/amt_ExecGebaeudeBauen.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_FindAnimByName.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/ai_CalcAngriff.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_CollectTopStraftaten.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowHandelSearch.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_RunParentProfessionSelection.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/ai_CanProduceGood.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_CreateBuildingEntity.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ShowNewCartDialog.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3_GetFloorHeight.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_GetFloorHeight (100.00% to 63.78%).
- `src/Develop/Units/d2.v1/d2_RunProductionTradeDialog.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RunProductionTradeDialog (91.86% to 75.45%).
- `src/Develop/Units/d3/d3_GetMaxVertexDistance.c` Original patch already present in main
- `src/Develop/Units/d3/d3_GetShadowPlaneHeight.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_GetTerrainSurfaceType.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_RunRoundSummaryDialog.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/gm_FindRichestEntity.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_SyncProduktionSlotGrid.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_SyncProduktionSlotGrid (86.50% to 85.20%).
- `src/Develop/Units/d3/d3_InitFloorTileCache.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/gm_FormatEntityName.c` Rejected this variant. 1 measured rows fell, including GOLD gm_FormatEntityName (87.44% to 0.00%).
- `src/Develop/Units/Msx/msx_UpdateTracks.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/m_alloc/shp_EncodeSpriteBlock.c` Rejected this variant. 2 measured rows fell, including GOLD shp_EncodeSpriteBlock (53.97% to 53.16%).
- `src/Develop/DieGildeAddOn/game/ai_MatchesBuildingFilter.c` Exact file already in main
- `src/Develop/Units/d2.v1/OpenVideo.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c` Rejected this variant. 3 measured rows fell, including GOLD ai_MeisterTrade (53.91% to 51.43%).
- `src/Develop/Units/d2.v1/cut_RunOfficeSessions.c` Exact file already in main
- `src/Develop/Units/vfs/main_ShutdownClientSubsystems.c` Rejected this variant. 1 measured rows fell, including GOLD main_InitGraphicsAndUi (69.88% to 66.28%).
- `src/Develop/DieGildeAddOn/game/gm_InitStartingEntitiesAndRelations.c` Rejected this variant. 3 measured rows fell, including GOLD gm_InitStartingEntitiesAndRelations (91.24% to 89.80%).
- `src/Develop/Units/d2.v1/d2_AddStatusTextButton.c` Rejected this variant. 1 measured rows fell, including GOLD main_Menue (66.89% to 65.89%).
- `src/Develop/Units/d2.v1/d2_RunStammbaumDialog.c` Rejected this variant. 2 measured rows fell, including GOLD d2_RunStammbaumDialog (56.19% to 55.32%).
- `src/Develop/Units/vfs/txt_CompileTextResources.c` Rejected this variant. 1 measured rows fell, including GOLD txt_CompileTextResources (72.46% to 0.00%).
- `src/Develop/DieGildeAddOn/game/ai_MeisterTradeFernEinkauf.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ai_MeisterTradeFernEinkauf (91.55% to 0.00%).
- `src/Develop/Units/d2.v1/d2_AppendPlaceholderMarkup.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_BlitRawShape16.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c` Rejected this variant. 3 measured rows fell, including GOLD ai_RollWirtshausDice (94.52% to 87.52%).
- `src/Develop/Units/d2.v1/d2_BlitRleShape16.c` Rejected this variant. 1 measured rows fell, including GOLD d2_BlitRleShape16 (24.73% to 17.21%).
- `src/Develop/Units/d2.v1/d2_ScrollWindow.c` Original patch already present in main
- `src/Develop/Units/d3/d3_PanCameraFromInput.c` Rejected this variant. 3 measured rows fell, including GOLD d3_PanCameraFromInput (89.27% to 79.72%).
- `src/Develop/DieGildeAddOn/game/gm_ObjInflictTargetAffliction.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_SelectControl.c` Rejected this variant. 1 measured rows fell, including GOLD d2_SelectControl (91.95% to 81.06%).
- `src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c` Rejected this variant. 1 measured rows fell, including GOLD d2_BlitRleShapePal16 (19.26% to 18.45%).
- `src/Develop/Units/d2.v1/d2_ShowBuildingMenu.c` Original patch already present in main
- `src/Develop/Units/d3/d3_RadixSortRenderEntries.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/ai_SendAction0x8f.c` Rejected this variant. 3 measured rows fell, including GOLD ai_SendAction0x8f (92.20% to 89.05%).
- `src/Develop/Units/d2.v1/d2_BlitSurface.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ShowCabinetSpyDialog.c` Kept main. After restoring the missing declaration, the candidate tied its measurements.
- `src/Develop/Units/d3/d3_RasterizeHeightRows.c` Integrated the stronger variant for this path from another input.
- `src/Develop/DieGildeAddOn/game/gm_RebuildCrimeGrid.c` Exact file already in main
- `src/Develop/Units/d3/d3_RasterizeHeightTriangle.c` Integrated the stronger variant for this path from another input.
- `src/Develop/DieGildeAddOn/game/gm_RebuildLoadedReferences.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_BuildCityScrollMap.c` Rejected this variant. 3 measured rows fell, including GOLD d2_BuildCityScrollMap (60.48% to 54.55%).
- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RasterizeShadowTriangle (68.11% to 54.25%).
- `src/Develop/DieGildeAddOn/game/ai_StartBildungBeruf.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/he_RunChildBirth.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowGesetzDialog.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c` Integrated the stronger variant for this path from another input.
- `src/Develop/DieGildeAddOn/game/gm_RefreshEntityChainStats.c` Rejected this variant. 2 measured rows fell, including GOLDDETL gm_RefreshEntityChainStats (100.00% to 90.00%).
- `src/Develop/Units/d2.v1/d2_ShowGiftDialog.c` Exact file already in main
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RebuildFloorLightMask (37.83% to 36.51%).
- `src/Develop/DieGildeAddOn/game/gm_SelectAvailableResidence.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowLagerOptions.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_ShowLagerOptions (78.86% to 69.37%).
- `src/Develop/Units/d3/d3_RebuildSkyDomeMesh.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ConvertShapeBankTo16.c` Rejected this variant. 2 measured rows fell, including GOLD d2_ConvertShapeBankTo16 (98.34% to 97.24%).
- `src/Develop/Units/d2.v1/d2_ShowLoanDialog.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/ai_StartMeisterProduction.c` Rejected this variant. 3 measured rows fell, including GOLD ai_StartMeisterProduction (69.96% to 66.54%).
- `src/Develop/Units/d2.v1/d2_ShowMoneyExchangeDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_ReleaseAllRenderTextures.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_TransferEntityBuildings.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_CreateElementCore.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ShowObjectTooltip.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ShowObjectTooltip (60.92% to 0.00%).
- `src/Develop/Units/d3/d3_RenderFloor.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowPersonalbuch.c` Exact file already in main
- `src/Develop/Units/d3/d3_RenderFloorCellWater.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_RenderMirroredObject.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c` Kept main. Preserving its named buffers and slot table removed the measured gain.
- `src/Develop/Units/d3/d3_RenderScene.c` Kept main. The combined variant failed to compile and the older variant used the 1024.0 literal in place of the fog calculation’s 1.0.
- `src/Develop/Units/d3/d3_RenderSceneObject.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/amt_CollectRankedOffices.c` Rejected this variant. 1 measured rows fell, including GOLD amt_CollectRankedOffices (51.77% to 49.00%).
- `src/Develop/Units/d2.v1/d2_DrawField.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_SampleHeightmap.c` Rejected this variant. 1 measured rows fell, including GOLD d3_PickSupermapCell (44.68% to 42.28%).
- `src/Develop/DieGildeAddOn/game/ch_BuildWalkPathBuffer.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ch_BuildWalkPathBuffer (82.08% to 82.08%).
- `src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c` Rejected this variant. 3 measured rows fell, including GOLD gm_UpdateOwnerBuildings (84.30% to 70.54%).
- `src/Develop/Units/d2.v1/d2_DrawOfficeCandidateGrid.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c` Original patch already present in main
- `src/Develop/Units/d3/d3_ScaleSurface.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_UpdateTownSeasonPrices.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_DrawPersonCard.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_UpdateBuildingCameraAndUi.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateBuildingCameraAndUi (89.42% to 79.92%).
- `src/Develop/Units/d3/d3_ScanMapRowMinMax.c` Rejected this variant. 3 measured rows fell, including GOLD d3_ComputeTriangleHeightRange (68.81% to 68.91%).
- `src/Develop/DieGildeAddOn/game/ch_Move2Universe.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ch_Move2Universe (94.29% to 87.29%).
- `src/Develop/Units/d2.v1/d2_DrawScaledRemappedRleSprite.c` Rejected this variant. 1 measured rows fell, including GOLD d2_DrawScaledRemappedRleSprite (91.24% to 81.14%).
- `src/Develop/Units/d2.v1/d2_DrawScaledRleSprite.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateBuildingWorkerSlots.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/main_RunGameLoop.c` Rejected this variant. 2 measured rows fell, including GOLDDETL main_RunGameLoop (91.39% to 89.64%).
- `src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c` Rejected this variant. 1 measured rows fell, including GOLDTL ch_StartTurn90Animation (51.82% to 50.91%).
- `src/Develop/Units/d3/d3_Shutdown.c` Rejected this variant. 1 measured rows fell, including GOLD d3_Shutdown (100.00% to 85.79%).
- `src/Develop/DieGildeAddOn/game/he_AssignActionSlot.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c` Rejected this variant. 3 measured rows fell, including GOLD ch_WalkOnPath58 (85.60% to 70.50%).
- `src/Develop/Units/d2.v1/d2_DrawWindow.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateKanoneCamera (85.10% to 79.07%).
- `src/Develop/DieGildeAddOn/game/cut_ExecuteCombatAttack.c` Rejected this variant. 3 measured rows fell, including GOLD cut_ExecuteCombatAttack (74.69% to 0.00%).
- `src/Develop/Units/d2.v1/d2_UpdateRadioGroup.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/he_RunAngriff.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/Msx/sb_InitializeVoicePlayback.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_FireKanone.c` Rejected this variant. 3 measured rows fell, including GOLD d2_FireKanone (53.17% to 53.17%).
- `src/Develop/Units/d2.v1/d2_GetResourceKind.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateSelectedControl (64.75% to 60.03%).
- `src/Develop/Units/d2.v1/d2_UpdateSelectionPanel.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateSelectionPanel (90.62% to 0.00%).
- `src/Develop/Units/d3/d3_UpdateCameraFromMouse.c` Rejected this variant. 3 measured rows fell, including GOLD d3_UpdateCameraFromMouse (89.05% to 87.19%).
- `src/Develop/DieGildeAddOn/game/he_RunEinbruch.c` Original patch already present in main
- `src/Develop/Units/d3/d3_UpdateConquerFlag.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/d2.v1/d2_LayoutEntityList.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/cut_UpdateCombatTeamOrders.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_EstimateActionCompletion.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_LoadBuildingGroundplan.c` Original patch already present in main
- `src/Develop/Units/d3/d3_AddRefTexture.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c` Rejected this variant. 2 measured rows fell, including GOLDDETL evt_AllocScriptEngineBuffers (87.20% to 65.05%).
- `src/Develop/Units/d2.v1/d2_LoadForm.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/he_RunKraeuter.c` Rejected this variant. 3 measured rows fell, including GOLD he_RunKraeuter (86.21% to 0.00%).
- `src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c` Exact file already in main
- `src/Develop/Units/d3/d3_BlendObjectMorphVertices.c` Rejected this variant. 1 measured rows fell, including GOLD d3_BlendObjectMorphVertices (66.95% to 61.96%).
- `src/Develop/DieGildeAddOn/game/ai_ComputeActionScore.c` Rejected this variant. 3 measured rows fell, including GOLD ai_ComputeActionScore (100.00% to 97.06%).
- `src/Develop/Units/d3/d3_BlitWeightedFloorRows16.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/FindStraftatIndexById.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/ReversePathLinks.c` Rejected this variant. 3 measured rows fell, including GOLD ReversePathLinks (91.59% to 0.00%).
- `src/Develop/DieGildeAddOn/game/ai_StartWohnsitzBauen.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/cut_PlayDeathCutscene.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/cut_RunProzess.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/evt_BindScriptCallArguments.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/he_RunTaschendieb.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/init_LoadObjektScene.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_FitWindowHeightToContents.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_Open.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_PopulateBuildingSlotList.c` Rejected this variant. 1 measured rows fell, including GOLD d2_PopulateBuildingSlotList (54.90% to 54.55%).
- `src/Develop/Units/d3/d3_EvalAnimSlotPosition.c` Original patch already present in main
- `src/Develop/Units/d3/d3_IsFloorBlockUniform.c` Original patch already present in main
- `src/Develop/Units/m_alloc/PrepareFloorWater.c` Exact file already in main
- `src/Develop/Units/m_alloc/shp_Convert24To16.c` Exact file already in main

## fleet100c/shard-04 (`fc903f111f`)

- `src/Develop/DieGildeAddOn/game/he_fn_Handlung.c` Original patch already present in main
- `src/Develop/Units/d3/d3_CreateConfiguredParticleEmitter.c` Rejected this variant. 1 measured rows fell, including GOLD d3_CreateConfiguredParticleEmitter (46.91% to 37.78%).
- `src/Develop/Units/d3/d3_RebuildFloorTextureLayer.c` Rejected this variant. 2 measured rows fell, including GOLD d3_LoadFloorPatchFromSpec (63.27% to 62.24%).

## fleet100c/shard-06 (`a132a620bd`)

- `src/Develop/Units/d2.v1/d2_ProjectMapCoordToScreen.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-07 (`bd0291504e`)

- `src/Develop/Units/d2.v1/d2_QueueScaledQuad.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_RunCardGameDialog.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RunCardGameDialog (85.60% to 81.08%).
- `src/Develop/Units/d3/d3_CreateHardwareTexture.c` Original patch already present in main
- `src/Develop/Units/d3/d3_view_frustum.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3snd_PlayNamedSceneSound.c` Rejected this variant. The candidate did not improve a measured row.

## measure-first-fleet-replay

- `src/Develop/Units/d2.v1/d2_RunCardGameDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_BuildFloorTileAtlasCoordinates.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_InitSurfaceCache.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RenderHoverTooltips (81.01% to 78.26%).
- `src/Develop/Units/d3/d3d_DrawTriangleList.c` Original patch already present in main
- `src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c` Rejected this variant. 1 measured rows fell, including GOLD dd_ExtractDeviceCaps (74.86% to 67.18%).
- `src/Develop/Units/d3/d3_CollectObjectScreenCorners.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_CollectObjectScreenCorners (58.02% to 56.95%).
- `src/Develop/Units/d3/d3snd_PrepareVoiceSample.c` Original patch already present in main
- `src/Develop/Units/d3/d3_CreateSceneTexture.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/aemter_c/amt_ExecGebaeudeBauen.c` Integrated the stronger variant for this path from another input.
- `src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c` Exact file already in main
- `src/Develop/Units/d3/d3_PanCameraFromInput.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c` Rejected this variant. 1 measured rows fell, including GOLD d2_BlitRleShape16Clipped (19.41% to 18.98%).
- `src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_RasterizeHeightRows.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_RasterizeHeightTriangle.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RasterizeShadowTriangle (68.11% to 62.77%).
- `src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/gm_SelectAvailableResidence.c` Rejected this variant. 1 measured rows fell, including GOLD gm_SelectAvailableResidence (90.62% to 84.38%).
- `src/Develop/Units/d2.v1/d2_ShowLagerOptions.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_CreateElementCore.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_CreateElementCore (92.14% to 91.60%).
- `src/Develop/Units/d3/d3_RenderFloor.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c` Integrated the stronger variant for this path from another input.
- `src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c` Kept main. Preserving its named buffers and slot table removed the measured gain.
- `src/Develop/DieGildeAddOn/game/amt_CollectRankedOffices.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3_SampleHeightmap.c` Original patch already present in main
- `src/Develop/Units/d3/d3_ScaleSurface.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/ch_Move2Universe.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ch_Move2Universe (94.29% to 92.86%).
- `src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_UpdateCameraFromMouse.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/gm_EstimateActionCompletion.c` Rejected this variant. 1 measured rows fell, including GOLD gm_EstimateActionCompletion (91.98% to 90.37%).
- `src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c` Rejected this variant. 2 measured rows fell, including GOLDDETL evt_AllocScriptEngineBuffers (87.20% to 63.83%).
- `src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c` Rejected this variant. 1 measured rows fell, including GOLD d2_OpenWorkerRosterBook (24.39% to 24.06%).
- `src/Develop/Units/d3/d3_BlendObjectMorphVertices.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/ai_ComputeActionScore.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/gm_CollectEntityCrimesByGroup.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/gm_CollectItemSuppliers.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/gm_ObjLowerMutualAffinity.c` Rejected this variant. 3 measured rows fell, including GOLD gm_ObjLowerMutualAffinity (100.00% to 98.18%).
- `src/Develop/DieGildeAddOn/game/gm_UpdateMarketStockSlots.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/he_ProcessTradeCartRoute.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/he_RunDailyRoutine.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/sv_HandleObjects.c` Rejected this variant. 3 measured rows fell, including GOLD sv_HandleObjects (67.12% to 66.78%).
- `src/Develop/DieGildeAddOn/loadsave/ls_LoadSavegame.c` Rejected this variant. 1 measured rows fell, including GOLD ls_LoadSavegame (100.00% to 88.50%).
- `src/Develop/Units/d2.v1/d2_ChooseCharacterModel.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_RunBuildingUpgradeDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_BlitWeightedFloorRows16.c` Rejected this variant. 1 measured rows fell, including GOLD d3_BlitWeightedFloorRows16 (19.24% to 16.49%).
- `src/Develop/Units/d3/d3_CreateSceneResource.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_UpdateFreeCameraInput.c` Rejected this variant. 1 measured rows fell, including GOLDTL d3_UpdateFreeCameraInput (79.87% to 78.93%).
- `src/Develop/Units/net/nt_ReceivePacketFragments.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-09 (`963bb3cb22`)

- `src/Develop/DieGildeAddOn/game/aemter.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/he_RunRohstoffsuchen.c` Rejected this variant. 2 measured rows fell, including GOLDDETL he_RunRohstoffsuchen (88.24% to 81.32%).
- `src/Develop/Units/d2.v1/d2_ProcessMouseInput.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ProcessMouseInput (82.48% to 61.10%).
- `src/Develop/Units/d3/d3_BuildFloorGeometry.c` Exact function body already in d3_IsFloorBlockUniform.c

## fleet100c/shard-10 (`dfe44cbf52`)

- `src/Develop/DieGildeAddOn/game/sim.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ReadSurfacePixel.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ReadSurfacePixel (39.77% to 23.08%).
- `src/Develop/Units/d3/d3_BuildFloorTileAtlasCoordinates.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/d3/d3_UpdateSceneObjectAnimCallback.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_UpdateSceneObjectAnimCallback (51.99% to 37.46%).

## fleet100c/shard-11 (`4df010afa5`)

- `src/Develop/Units/d3/d3_BuildFloorTileTextures.c` Exact file already in main
- `src/Develop/Units/d3/d3_ClearSoftwareViewport.c` Rejected this variant. 1 measured rows fell, including GOLD dd_PresentDrawingBuffer (65.86% to 64.10%).
- `src/Develop/Units/d3/d3_UpdateSceneObjectLodAndBounds.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-12 (`e828dff8bc`)

- `src/Develop/DieGildeAddOn/game/he_RunTitleGrantEvent.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_RenderAllElements.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RenderAllElements (76.97% to 74.56%).
- `src/Develop/Units/d3/d3_CollectPolyScreenCorners.c` Rejected this variant. 1 measured rows fell, including GOLD d3_PickTextureCoordinates (65.66% to 64.33%).

## fleet100c/shard-13 (`8988a8dd38`)

- `src/Develop/DieGildeAddOn/game/he_RunTransport.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/d3/d3_InitSurfaceCache.c` Rejected this variant. 2 measured rows fell, including GOLD d3_AllocTextureSurface (100.00% to 89.41%).
- `src/Develop/Units/d3/d3_UpdateSunRays.c` Exact file already in main

## fleet100c/shard-15 (`0fdabaacfa`)

- `src/Develop/DieGildeAddOn/game/he_RunUmlandPatrol.c` Rejected this variant. 2 measured rows fell, including GOLDDETL he_RunUmlandPatrol (88.42% to 88.42%).
- `src/Develop/Units/d3/d3_ResetSelectionBox.c` Exact file already in main

## fleet100c/shard-16 (`e9bd47e162`)

- `src/Develop/Units/d2.v1/d2_RenderHoverTooltips.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RenderHoverTooltips (81.01% to 78.26%).
- `src/Develop/Units/d3/d3d_DrawTriangleList.c` Rejected this variant. 2 measured rows fell, including GOLD d3d_ApplyRenderOptions (94.66% to 89.38%).

## fleet100c/shard-17 (`ff7ca21b9c`)

- `src/Develop/Units/d2.v1/d2_RenderMarkupLine.c` Exact file already in main
- `src/Develop/Units/d3/d3_CollectObjectPointLighting.c` Exact file already in main
- `src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c` Rejected this variant. 2 measured rows fell, including GOLD dd_EnumDriversCallback (42.55% to 42.47%).

## fleet100c/shard-18 (`a6e1a5f753`)

- `src/Develop/Units/d3/d3_CollectObjectScreenCorners.c` Exact file already in main
- `src/Develop/Units/d3/d3d_CreateRenderDevice.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-20 (`73c1e25330`)

- `src/Develop/DieGildeAddOn/command/cm_ExUpdateRelationMatrix.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/evt_InitScriptEngine.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/hst_ParseTextPasses.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3snd_PrepareVoiceSample.c` Rejected this variant. 3 measured rows fell, including GOLD d3snd_PrepareVoiceSample (91.09% to 90.08%).

## fleet100c/shard-21 (`0aa0d4b650`)

- `src/Develop/DieGildeAddOn/command/command_c/cm_ExChrGotoBuilding.c` Rejected this variant. 3 measured rows fell, including GOLD cm_ExChrGotoBuilding (90.58% to 90.00%).
- `src/Develop/Units/d2.v1/d2_RunChooseCityDialog.c` Original patch already present in main

## fleet100c/shard-22 (`1edce4d05c`)

- `src/Develop/Units/d2.v1/d2_RunChooseHistoryDialog.c` Rejected this variant. 1 measured rows fell, including GOLD d2_RunChooseHistoryDialog (79.15% to 76.74%).

## fleet100c/shard-24 (`14429bd464`)

- `src/Develop/DieGildeAddOn/game/GOLD.ch_ExecuteTurn90.c` Rejected this variant. 1 measured rows fell, including GOLD ch_ExecuteTurn90 (65.22% to 53.65%).
- `src/Develop/DieGildeAddOn/game/gm_ApplyCannonImpact.c` Rejected this variant. 3 measured rows fell, including GOLD gm_ApplyCannonImpact (65.04% to 62.78%).
- `src/Develop/DieGildeAddOn/game/io_AppendText.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_RunChoosePlayerDialog.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/m_alloc/d2_BuildShapeBank.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_BuildShapeBank (68.53% to 64.23%).

## fleet100c/shard-25 (`8bde3a59de`)

- `src/Develop/Units/d2.v1/d2_RunChooseTalentDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_CreateSceneTexture.c` Rejected this variant. 1 measured rows fell, including GOLD d3_CreateSceneTexture (58.99% to 55.60%).
- `src/Develop/Units/m_alloc/d2_DispatchDebugHotkey.c` Integrated the stronger variant for this path from another input.

## fleet100c/shard-27 (`f9ef31f373`)

- `src/Develop/DieGildeAddOn/game/io_UpdateMouseClickState.c` Rejected this variant. 3 measured rows fell, including GOLD io_UpdateMouseClickState (63.42% to 58.44%).
- `src/Develop/Units/d2.v1/d2_RunFireExtinguishDialog.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RunFireExtinguishDialog (90.16% to 86.35%).
- `src/Develop/Units/d3/d3_DisplaySetupDlgProc.c` Original patch already present in main

## fleet100c/shard-28 (`13abd48603`)

- `src/Develop/DieGildeAddOn/game/GOLD.he_RunTransport.c` Rejected this variant. 1 measured rows fell, including GOLD he_RunTransport (54.72% to 45.91%).
- `src/Develop/DieGildeAddOn/game/gm_CalcBuildingProductivity.c` Rejected this variant. The candidate did not improve a measured row.

## fleet100c/shard-31 (`ea2ca6375e`)

- `rebrew-functions.toml` Same GA blocker already recorded in main
- `src/Develop/DieGildeAddOn/game/WinMain.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/gm_CollectGroupedEntityCrimes.c` Rejected this variant. 1 measured rows fell, including GOLD gm_CollectGroupedEntityCrimes (88.31% to 63.02%).
- `src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c` Rejected this variant. 1 measured rows fell, including GOLDTL d2_RunKerkerZelleMenu (82.73% to 76.16%).

## fleet100c/shard-63 (`6411b90eaf`)

- `rebrew-functions.toml` Same GA blocker already recorded in main
- `src/Develop/Units/d2.v1/d2_ConvertShapeBankTo16.c` Rejected this variant. 2 measured rows fell, including GOLD d2_ConvertShapeBankTo16 (98.34% to 97.24%).
- `src/Develop/Units/d2.v1/d2_ShowLoanDialog.c` Exact file already in main

## fleet100c/shard-32 (`cacb65d719`)

- `src/Develop/DieGildeAddOn/game/aemter_c/amt_ExecGebaeudeBauen.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_FindAnimByName.c` Exact file already in main

## fleet100c/shard-34 (`9cf20670e5`)

- `src/Develop/DieGildeAddOn/game/ai_CalcAngriff.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_CollectTopStraftaten.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d2.v1/d2_ShowHandelSearch.c` Original patch already present in main

## fleet100c/shard-36 (`b5e26828d7`)

- `src/Develop/DieGildeAddOn/game/gm_ComputeWerbungSteps.c` Rejected this variant. 1 measured rows fell, including GOLD gm_ComputeWerbungSteps (68.89% to 56.55%).
- `src/Develop/Units/d2.v1/d2_RunParentProfessionSelection.c` Exact file already in main
- `src/Develop/Units/d3/d3_GenerateEnvironmentTexCoords.c` Rejected this variant. 1 measured rows fell, including GOLD d3_GenerateEnvironmentTexCoords (99.20% to 72.29%).

## fleet100c/shard-37 (`982e2bdd55`)

- `src/Develop/DieGildeAddOn/game/ai_CanProduceGood.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/gm_CreateBuildingEntity.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ShowNewCartDialog.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3_GetFloorHeight.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_GetFloorHeight (100.00% to 63.78%).

## fleet100c/shard-38 (`2d3e3e3ba5`)

- `src/Develop/DieGildeAddOn/game/gm_CreateCharacterEntity.c` Rejected this variant. 1 measured rows fell, including GOLD gm_CreateCharacterEntity (88.21% to 75.62%).
- `src/Develop/Units/d2.v1/d2_RunProductionTradeDialog.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_RunProductionTradeDialog (91.86% to 90.00%).
- `src/Develop/Units/d3/d3_GetMaxVertexDistance.c` Original patch already present in main

## fleet100c/shard-39 (`0de089db7b`)

- `src/Develop/DieGildeAddOn/game/ai_DispatchMeisterAction.c` Rejected this variant. 3 measured rows fell, including GOLD ai_DispatchMeisterAction (91.93% to 90.95%).
- `src/Develop/Units/d3/d3_GetShadowPlaneHeight.c` Rejected this variant. The candidate did not improve a measured row.

## fleet100c/shard-40 (`9d2d007a27`)

- `src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3_GetTerrainSurfaceType.c` Original patch already present in main

## fleet100c/shard-41 (`682fef25ca`)

- `src/Develop/DieGildeAddOn/game/gm_FindNextQueryItem.c` Rejected this variant. 1 measured rows fell, including GOLDTL gm_FindNextQueryItem (76.92% to 49.14%).
- `src/Develop/Units/d2.v1/d2_RunRoundSummaryDialog.c` Original patch already present in main

## fleet100c/shard-42 (`1e4cf6d304`)

- `src/Develop/DieGildeAddOn/game/gm_FindRichestEntity.c` Integrated the stronger variant for this path from another input.
- `src/Develop/Units/d2.v1/d2_SyncProduktionSlotGrid.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_SyncProduktionSlotGrid (86.50% to 85.20%).
- `src/Develop/Units/d3/d3_InitFloorTileCache.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-43 (`fb5fda0639`)

- `src/Develop/DieGildeAddOn/game/gm_FormatEntityName.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/Msx/msx_UpdateTracks.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/m_alloc/shp_EncodeSpriteBlock.c` Rejected this variant. 2 measured rows fell, including GOLD shp_EncodeSpriteBlock (53.97% to 53.16%).

## fleet100c/shard-46 (`e22c1cc2a2`)

- `src/Develop/DieGildeAddOn/game/ai_MatchesBuildingFilter.c` Exact file already in main
- `src/Develop/Units/d2.v1/OpenVideo.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-47 (`c7edbb004a`)

- `src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c` Rejected this variant. 3 measured rows fell, including GOLD ai_MeisterTrade (53.91% to 50.36%).
- `src/Develop/Units/d2.v1/cut_RunOfficeSessions.c` Exact file already in main
- `src/Develop/Units/vfs/main_ShutdownClientSubsystems.c` Rejected this variant. 1 measured rows fell, including GOLD main_InitGraphicsAndUi (69.88% to 66.28%).

## fleet100c/shard-48 (`ef1390398b`)

- `src/Develop/DieGildeAddOn/game/gm_InitStartingEntitiesAndRelations.c` Rejected this variant. 3 measured rows fell, including GOLD gm_InitStartingEntitiesAndRelations (91.24% to 83.47%).
- `src/Develop/Units/d2.v1/d2_AddStatusTextButton.c` Rejected this variant. 1 measured rows fell, including GOLD main_Menue (66.89% to 65.89%).
- `src/Develop/Units/d2.v1/d2_RunStammbaumDialog.c` Rejected this variant. 3 measured rows fell, including GOLD d2_RunStammbaumDialog (56.19% to 54.75%).
- `src/Develop/Units/vfs/txt_CompileTextResources.c` Rejected this variant. 1 measured rows fell, including GOLD txt_CompileTextResources (72.46% to 63.51%).

## fleet100c/shard-49 (`60fbeb3e6e`)

- `src/Develop/DieGildeAddOn/game/ai_MeisterTradeFernEinkauf.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ai_MeisterTradeFernEinkauf (91.55% to 85.94%).

## fleet100c/shard-50 (`2efa6a0462`)

- `src/Develop/Units/d2.v1/d2_AppendPlaceholderMarkup.c` Rejected this variant. 1 measured rows fell, including GOLDTL d2_AppendPlaceholderMarkup (77.35% to 75.07%).

## fleet100c/shard-51 (`0a8760dd7a`)

- `src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c` Rejected this variant. 3 measured rows fell, including GOLD ai_PlanMasterProduction (69.52% to 58.67%).
- `src/Develop/DieGildeAddOn/game/gm_MaintainNpcPopulation.c` Kept main. Restoring the canonical pointer type and initialization left lower similarity on all three clients.
- `src/Develop/Units/d2.v1/d2_BlitRawShape16.c` Original patch already present in main

## fleet100c/shard-52 (`364686edfa`)

- `src/Develop/DieGildeAddOn/game/ai_RollWirtshausDice.c` Rejected this variant. 3 measured rows fell, including GOLD ai_RollWirtshausDice (94.52% to 87.52%).
- `src/Develop/DieGildeAddOn/game/gm_MatchesTargetFilter.c` Rejected this variant. 2 measured rows fell, including GOLDDETL gm_MatchesTargetFilter (84.42% to 84.06%).
- `src/Develop/Units/d2.v1/d2_BlitRleShape16.c` Rejected this variant. 1 measured rows fell, including GOLD d2_BlitRleShape16 (24.73% to 19.78%).
- `src/Develop/Units/d2.v1/d2_ScrollWindow.c` Original patch already present in main
- `src/Develop/Units/d3/d3_PanCameraFromInput.c` Rejected this variant. 3 measured rows fell, including GOLD d3_PanCameraFromInput (89.27% to 79.72%).

## fleet100c/shard-53 (`982c5b431f`)

- `src/Develop/DieGildeAddOn/game/gm_ObjInflictTargetAffliction.c` Kept main. The incoming version mistyped the packet base and game hour. The version with main’s definitions tied.
- `src/Develop/Units/d2.v1/d2_BlitRleShape16Clipped.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d2.v1/d2_SelectControl.c` Rejected this variant. 1 measured rows fell, including GOLD d2_SelectControl (91.95% to 81.06%).

## fleet100c/shard-55 (`81f0eaaaa7`)

- `src/Develop/Units/d2.v1/d2_BlitRleShapePal16.c` Rejected this variant. 1 measured rows fell, including GOLD d2_BlitRleShapePal16 (19.26% to 18.45%).
- `src/Develop/Units/d2.v1/d2_ShowBuildingMenu.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ShowBuildingMenu (92.68% to 85.07%).
- `src/Develop/Units/d3/d3_RadixSortRenderEntries.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RadixSortRenderEntries (29.24% to 28.39%).

## fleet100c/shard-56 (`92980507d0`)

- `src/Develop/DieGildeAddOn/game/ai_SendAction0x8f.c` Rejected this variant. 3 measured rows fell, including GOLD ai_SendAction0x8f (92.20% to 89.05%).
- `src/Develop/Units/d2.v1/d2_BlitSurface.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ShowCabinetSpyDialog.c` Kept main. After restoring the missing declaration, the candidate tied its measurements.
- `src/Develop/Units/d3/d3_RasterizeHeightRows.c` Integrated the stronger variant for this path from another input.

## fleet100c/shard-57 (`7b73c5168d`)

- `src/Develop/DieGildeAddOn/game/gm_RebuildCrimeGrid.c` Exact file already in main
- `src/Develop/Units/d3/d3_RasterizeHeightTriangle.c` Integrated the stronger variant for this path from another input.

## fleet100c/shard-58 (`98d92ba926`)

- `src/Develop/DieGildeAddOn/game/gm_RebuildLoadedReferences.c` Rejected this variant. 3 measured rows fell, including GOLD gm_RebuildLoadedReferences (90.94% to 92.23%).
- `src/Develop/Units/d2.v1/d2_BuildCityScrollMap.c` Rejected this variant. 3 measured rows fell, including GOLD d2_BuildCityScrollMap (60.48% to 54.55%).
- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RasterizeShadowTriangle (68.11% to 54.25%).

## climb/fleet100d-leftout (`618c8c202d`)

- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` Exact file already in main
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` Exact file already in main
- `src/Develop/DieGildeAddOn/command/command.c` Original patch already present in main
- `src/Develop/DieGildeAddOn/game/alchemistry_logic.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c` Rejected after Gold link showed 42 missing call and data providers
- `src/Develop/DieGildeAddOn/loadsave/loadsave.c` Rejected this variant. The candidate did not improve a measured row.

## measure-fleet100d-leftout

- `src/Develop/Units/d3/d3_RasterizeShadowTriangle.c` Exact file already in main
- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` Exact file already in main
- `src/Develop/DieGildeAddOn/command/command.c` Exact file already in main
- `src/Develop/DieGildeAddOn/game/alchemistry_logic.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c` Rejected after Gold link showed 42 missing call and data providers
- `src/Develop/DieGildeAddOn/loadsave/loadsave.c` Rejected this variant. The candidate did not improve a measured row.

## fleet100c/shard-59 (`703e04e6d2`)

- `src/Develop/DieGildeAddOn/game/ai_StartBildungBeruf.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/he_RunChildBirth.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowGesetzDialog.c` Exact file already in main

## fleet100c/shard-60 (`5fc9990eaf`)

- `src/Develop/DieGildeAddOn/game/ai_StartBuergermeister.c` Integrated the stronger variant for this path from another input.
- `src/Develop/DieGildeAddOn/game/gm_RefreshEntityChainStats.c` Rejected this variant. 2 measured rows fell, including GOLDDETL gm_RefreshEntityChainStats (100.00% to 90.00%).
- `src/Develop/Units/d2.v1/d2_ShowGiftDialog.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ShowGiftDialog (84.01% to 91.39%).

## fleet100c/shard-61 (`1bc8d754f6`)

- `src/Develop/Units/d3/d3_RebuildFloorLightMask.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RebuildFloorLightMask (37.83% to 36.51%).

## fleet100c/shard-62 (`0704b5a314`)

- `src/Develop/DieGildeAddOn/game/gm_SelectAvailableResidence.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowLagerOptions.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_ShowLagerOptions (78.86% to 69.37%).
- `src/Develop/Units/d3/d3_RebuildSkyDomeMesh.c` Exact file already in main

## fleet100c/shard-64 (`267c6e47ed`)

- `src/Develop/DieGildeAddOn/game/ai_StartMeisterProduction.c` Rejected this variant. 3 measured rows fell, including GOLD ai_StartMeisterProduction (69.96% to 57.88%).
- `src/Develop/Units/d2.v1/d2_ShowMoneyExchangeDialog.c` Original patch already present in main
- `src/Develop/Units/d3/d3_ReleaseAllRenderTextures.c` Exact file already in main

## fleet100c/shard-65 (`b02b1885a2`)

- `src/Develop/DieGildeAddOn/game/gm_TransferEntityBuildings.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d2.v1/d2_CreateElementCore.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_ShowObjectTooltip.c` Rejected this variant. 3 measured rows fell, including GOLD d2_ShowObjectTooltip (60.92% to 60.83%).
- `src/Develop/Units/d3/d3_RenderFloor.c` Exact file already in main

## fleet100c/shard-66 (`d5e3dc7468`)

- `src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_ShowPersonalbuch.c` Exact file already in main
- `src/Develop/Units/d3/d3_RenderFloorCellWater.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d3_RenderFloorCellWater (47.43% to 41.61%).

## fleet100c/shard-67 (`d8ac06a20f`)

- `src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/DieGildeAddOn/game/gm_UnpackEconomyStats.c` Integrated the selected variant with main’s declarations and non-overlapping edits.
- `src/Develop/Units/d3/d3_RenderMirroredObject.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RenderMirroredObject (35.23% to 26.18%).

## fleet100c/shard-69 (`ed0e182ee4`)

- `src/Develop/DieGildeAddOn/game/gm_UpdateCityEconomyStats.c` Kept main. Preserving its named buffers and slot table removed the measured gain.
- `src/Develop/Units/d3/d3_RenderScene.c` Kept main. The combined variant failed to compile and the older variant used the 1024.0 literal in place of the fog calculation’s 1.0.

## fleet100c/shard-70 (`b8e85a3e3e`)

- `src/Develop/Units/d3/d3_RenderSceneObject.c` Rejected this variant. 1 measured rows fell, including GOLD d3_RenderSceneObject (73.62% to 58.86%).

## fleet100c/shard-71 (`21b6172142`)

- `src/Develop/DieGildeAddOn/game/amt_CollectRankedOffices.c` Rejected this variant. 1 measured rows fell, including GOLD amt_CollectRankedOffices (51.77% to 49.00%).
- `src/Develop/Units/d2.v1/d2_DrawField.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-72 (`76eed0a3b8`)

- `src/Develop/DieGildeAddOn/game/gm_UpdateDisasterState.c` Rejected this variant. 3 measured rows fell, including GOLD gm_UpdateDisasterState (87.09% to 81.20%).
- `src/Develop/Units/d2.v1/d2_ShowTechTreeEffects.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_ShowTechTreeEffects (78.60% to 71.10%).
- `src/Develop/Units/d3/d3_ResampleHeightMapRegion.c` Rejected this variant. 1 measured rows fell, including GOLDTL d3_ResampleHeightMapRegion (73.29% to 68.33%).

## fleet100c/shard-73 (`e8d786bd50`)

- `src/Develop/Units/d2.v1/d2_SwitchKanoneMode.c` Rejected this variant. 3 measured rows fell, including GOLD d2_SwitchKanoneMode (85.29% to 83.19%).
- `src/Develop/Units/d3/d3_SampleHeightmap.c` Rejected this variant. 1 measured rows fell, including GOLD d3_PickSupermapCell (44.68% to 42.28%).

## fleet100c/shard-74 (`ea8d6614d8`)

- `src/Develop/DieGildeAddOn/game/ch_BuildWalkPathBuffer.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ch_BuildWalkPathBuffer (82.08% to 82.08%).
- `src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c` Rejected this variant. 3 measured rows fell, including GOLD gm_UpdateOwnerBuildings (84.30% to 80.61%).
- `src/Develop/Units/d2.v1/d2_DrawOfficeCandidateGrid.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateActiveItemSlots.c` Original patch already present in main
- `src/Develop/Units/d3/d3_ScaleSurface.c` Exact file already in main

## fleet100c/shard-75 (`2330d1d9c0`)

- `src/Develop/DieGildeAddOn/game/gm_UpdateTownSeasonPrices.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_DrawPersonCard.c` Original patch already present in main
- `src/Develop/Units/d2.v1/d2_UpdateBuildingCameraAndUi.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateBuildingCameraAndUi (89.42% to 87.20%).
- `src/Develop/Units/d3/d3_ScanMapRowMinMax.c` Rejected this variant. 3 measured rows fell, including GOLD d3_ComputeTriangleHeightRange (68.81% to 68.91%).

## fleet100c/shard-76 (`a3c55ac209`)

- `src/Develop/DieGildeAddOn/game/ch_Move2Universe.c` Rejected this variant. 2 measured rows fell, including GOLDDETL ch_Move2Universe (94.29% to 87.29%).
- `src/Develop/Units/d2.v1/d2_DrawScaledRemappedRleSprite.c` Rejected this variant. 1 measured rows fell, including GOLD d2_DrawScaledRemappedRleSprite (91.24% to 81.14%).

## fleet100c/shard-77 (`731fa3d22a`)

- `src/Develop/Units/d2.v1/d2_DrawScaledRleSprite.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateBuildingWorkerSlots.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateBuildingWorkerSlots (72.46% to 61.88%).

## fleet100c/shard-78 (`456860baeb`)

- `src/Develop/DieGildeAddOn/game/main_RunGameLoop.c` Rejected this variant. The candidate did not improve a measured row.

## fleet100c/shard-79 (`e955c86b6e`)

- `src/Develop/DieGildeAddOn/game/ch_StartTurn90Animation.c` Original patch already present in main
- `src/Develop/Units/d3/d3_Shutdown.c` Rejected this variant. 1 measured rows fell, including GOLD d3_Shutdown (100.00% to 85.79%).

## fleet100c/shard-80 (`54f1a63b37`)

- `src/Develop/DieGildeAddOn/game/he_AssignActionSlot.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-81 (`df308b8cc5`)

- `src/Develop/DieGildeAddOn/game/ch_WalkOnPath58.c` Rejected this variant. 1 measured rows fell, including GOLD ch_WalkOnPath58 (85.60% to 85.58%).
- `src/Develop/Units/d2.v1/d2_DrawWindow.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateKanoneCamera (85.10% to 79.07%).

## fleet100c/shard-84 (`0e4bc5be61`)

- `src/Develop/DieGildeAddOn/game/cut_ExecuteCombatAttack.c` Rejected this variant. 3 measured rows fell, including GOLD cut_ExecuteCombatAttack (74.69% to 68.94%).
- `src/Develop/Units/d2.v1/d2_UpdateRadioGroup.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-85 (`431e9f8ce7`)

- `src/Develop/DieGildeAddOn/game/he_RunAngriff.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/Msx/sb_InitializeVoicePlayback.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_FireKanone.c` Rejected this variant. 3 measured rows fell, including GOLD d2_FireKanone (53.17% to 53.17%).

## fleet100c/shard-86 (`de315b9173`)

- `src/Develop/Units/d2.v1/d2_GetResourceKind.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c` Rejected this variant. 5 measured rows fell, including GOLD CountDisplayCounters (100.00% to 0.00%).

## fleet100c/shard-87 (`de60e92331`)

- `src/Develop/Units/d2.v1/d2_UpdateSelectionPanel.c` Rejected this variant. 3 measured rows fell, including GOLD d2_UpdateSelectionPanel (90.62% to 84.06%).

## fleet100c/shard-90 (`251ea7ee95`)

- `src/Develop/Units/d3/d3_UpdateCameraFromMouse.c` Rejected this variant. 3 measured rows fell, including GOLD d3_UpdateCameraFromMouse (89.05% to 87.90%).

## fleet100c/shard-92 (`ecdc186e68`)

- `src/Develop/DieGildeAddOn/game/he_RunEinbruch.c` Original patch already present in main
- `src/Develop/Units/d3/d3_UpdateConquerFlag.c` Integrated the selected variant with main’s declarations and non-overlapping edits.

## fleet100c/shard-93 (`12bb3bc74e`)

- `src/Develop/Units/d2.v1/d2_LayoutEntityList.c` Original patch already present in main
- `src/Develop/Units/d3/d3_UpdateFloorChunkLods.c` Rejected this variant. 1 measured rows fell, including GOLD d3_UpdateFloorChunkLods (75.66% to 46.95%).

## fleet100c/shard-94 (`3c95dcd0e3`)

- `src/Develop/DieGildeAddOn/game/cut_UpdateCombatTeamOrders.c` Rejected this variant. 1 measured rows fell, including GOLDTL cut_UpdateCombatTeamOrders (84.92% to 69.84%).
- `src/Develop/DieGildeAddOn/game/gm_EstimateActionCompletion.c` Exact file already in main
- `src/Develop/Units/d2.v1/d2_LoadBuildingGroundplan.c` Original patch already present in main
- `src/Develop/Units/d3/d3_AddRefTexture.c` Rejected this variant. 1 measured rows fell, including GOLD d3_LoadTexturePaletteBmp (100.00% to 94.92%).

## fleet100c/shard-95 (`c8876f645c`)

- `src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c` Rejected this variant. 2 measured rows fell, including GOLDDETL evt_AllocScriptEngineBuffers (87.20% to 65.05%).
- `src/Develop/Units/d2.v1/d2_LoadForm.c` Rejected this variant. 2 measured rows fell, including GOLDDETL d2_LoadForm (74.80% to 70.63%).

## fleet100c/shard-99 (`1d3793ce32`)

- `src/Develop/DieGildeAddOn/game/he_RunKraeuter.c` Rejected this variant. 3 measured rows fell, including GOLD he_RunKraeuter (86.21% to 81.97%).
- `src/Develop/Units/d2.v1/d2_OpenWorkerRosterBook.c` Exact file already in main
- `src/Develop/Units/d3/d3_BlendObjectMorphVertices.c` Rejected this variant. 1 measured rows fell, including GOLD d3_BlendObjectMorphVertices (66.95% to 61.96%).

## guild-pr27-resolution

- `pyproject.toml` Superseded by Rebrew 6.156.0
- `uv.lock` Superseded by Rebrew 6.156.0

## measure-first-moved

- `src/Develop/DieGildeAddOn/game/FindStraftatIndexById.c` Rejected this variant. 2 measured rows fell, including GOLDDETL gm_CollectFrequentCrimeTargets (92.73% to 98.63%).
- `src/Develop/DieGildeAddOn/game/ahm_FindRecipePrototypeByKey.c` Rejected this variant. 3 measured rows fell, including GOLD ahm_CalcWorkshopOutputScore (100.00% to 99.31%).
- `src/Develop/DieGildeAddOn/game/evt_ReadToken.c` Rejected this variant. The candidate did not improve a measured row.
- `src/Develop/Units/d3/d3_NormalizeVector.c` Rejected this variant. 1 measured rows fell, including GOLDTL d3_ExtractBoxCenterAndAngles (100.00% to 62.58%).

## wip/rebrew-6.154.0

- `pyproject.toml and uv.lock` Superseded by the Rebrew 6.156.0 pin.
- `docs/provenance.md` Preserved the 6.154.3 verification history.
