#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern int gm_ActiveCharacterCount;
extern char ls_CurrentSaveTitle[];
extern int gm_NextEntityId;
extern int he_NextEventSerial;
extern char gm_GameTime[];
extern char gm_ActiveTownIndex[];
extern char gm_CityEntity[];
extern int gm_DynastySequenceCounter;
extern int gm_CurrentHumanFamilyCount;
extern int g_773d7c;
extern int ai_NextTurnEntityIndex;
#include "Develop/Units/vfs/vfs.h"

#include <string.h>

struct VFS_DIR;

int ls_SaveFiguresAndAnimQueue(unsigned int handle);
int ls_SaveMarketsAndSeasons(void* stream);
int ls_SaveAvatarStatesThunk(void* stream);
int he_SaveEvents(void* stream);
int amt_fio_SaveAemter(void* stream);
int ls_SaveMissionJobs(void* stream);
int ls_SaveCameraBookmarks(void* stream);
int ls_SaveProdSettings(void* stream);

/* Each failing step is written as if/else nesting, not a flat run of `if (x == 0) {cleanup; return 0;}`:
 * flat checks let MSVC6 merge the identical CloseVfsStream/ls_RebindSavedSceneRefs tails into one shared block,
 * while the original keeps one inline cleanup per check. The last check carries the success tail in its else. */
/* ADDRESS: GOLDTL 0x0051e080 */
/* ADDRESS: GOLDDETL 0x00507350 */
int ls_SaveGame(char* name, char* slot, int flags)
{
	void* stream;

	stream = vfs_Tfopen(name, "wb", vfs_RootDir);
	if (stream == 0) {
		return 0;
	}
	strcpy((char*) &ls_CurrentSaveTitle, slot);
	ls_PrepareSavedSceneRefs();
	if (ls_WriteSaveHeader(stream, flags) == 0) {
		goto failure;
	}
	vfs_fwrite((void*) &gm_NextEntityId, 4, 1, stream);
	vfs_fwrite((void*) &he_NextEventSerial, 4, 1, stream);
	vfs_fwrite((void*) &gm_GameTime, 0xe, 1, stream);
	vfs_fwrite((void*) &gm_ActiveTownIndex, 1, 1, stream);
	vfs_fwrite(*(char**) &gm_CityEntity + 4, 4, 1, stream);
	vfs_fwrite((void*) &gm_DynastySequenceCounter, 4, 1, stream);
	vfs_fwrite((void*) &gm_CurrentHumanFamilyCount, 4, 1, stream);
	vfs_fwrite((void*) &gm_ActiveCharacterCount, 4, 1, stream);
	vfs_fwrite((void*) &g_773d7c, 4, 1, stream);
	vfs_fwrite((void*) &ai_NextTurnEntityIndex, 0x18, 1, stream);
	vfs_fwrite((void*) &cut_NextCutsceneId, 4, 1, stream);
	vfs_fwrite((void*) &cm_LastCrimeId, 4, 1, stream);
	if (ls_fio_SaveObjekteINST(stream) == 0) {
		CloseVfsStream(stream);
		ls_RebindSavedSceneRefs();
		return 0;
	}
	else {
		if (ls_WriteBuildingEntityState(stream) == 0) {
			CloseVfsStream(stream);
			ls_RebindSavedSceneRefs();
			return 0;
		}
		else {
			if (ls_SaveDynamicEntities(stream) == 0) {
				CloseVfsStream(stream);
				ls_RebindSavedSceneRefs();
				return 0;
			}
			else {
				if (ls_SaveEntities(stream) == 0) {
					CloseVfsStream(stream);
					ls_RebindSavedSceneRefs();
					return 0;
				}
				else {
					if (ls_SaveMarketsAndSeasons(stream) == 0) {
						CloseVfsStream(stream);
						ls_RebindSavedSceneRefs();
						return 0;
					}
					else {
						if (amt_fio_SaveAemter(stream) == 0) {
							CloseVfsStream(stream);
							ls_RebindSavedSceneRefs();
							return 0;
						}
						else {
							if (gm_SaveSceneSnapshot((int) stream) == 0) {
								CloseVfsStream(stream);
								ls_RebindSavedSceneRefs();
								return 0;
							}
							if (!(flags & 2)) {
								if (ls_SaveCrimeRecords((int) stream) == 0) {
									CloseVfsStream(stream);
									ls_RebindSavedSceneRefs();
									return 0;
								}
								else {
									if (ls_SaveRelationMatrices((int) stream) == 0) {
										CloseVfsStream(stream);
										ls_RebindSavedSceneRefs();
										return 0;
									}
									else {
										if (ls_SaveCityStatsAndCrimeGrid(stream) == 0) {
											CloseVfsStream(stream);
											ls_RebindSavedSceneRefs();
											return 0;
										}
										else {
											if (ls_SaveAvatarStatesThunk(stream) == 0) {
												CloseVfsStream(stream);
												ls_RebindSavedSceneRefs();
												return 0;
											}
											else {
												if (he_SaveEvents(stream) == 0) {
													CloseVfsStream(stream);
													ls_RebindSavedSceneRefs();
													return 0;
												}
												else {
													if (ls_SaveCutscenes((int) stream) == 0) {
														CloseVfsStream(stream);
														ls_RebindSavedSceneRefs();
														return 0;
													}
													else {
														if (ls_SaveHistoryState(stream) == 0) {
															CloseVfsStream(stream);
															ls_RebindSavedSceneRefs();
															return 0;
														}
														else {
															if (ls_SaveNodePools(stream) == 0) {
																CloseVfsStream(stream);
																ls_RebindSavedSceneRefs();
																return 0;
															}
															else {
																if (ls_SaveWeatherAndSlots((int) stream) == 0) {
																	CloseVfsStream(stream);
																	ls_RebindSavedSceneRefs();
																	return 0;
																}
																else {
																	if (ls_SaveFiguresAndAnimQueue(
																			(unsigned int) stream
																		) == 0) {
																		CloseVfsStream(stream);
																		ls_RebindSavedSceneRefs();
																		return 0;
																	}
																	else {
																		if (ls_SaveMissionJobs(stream) == 0) {
																			CloseVfsStream(stream);
																			ls_RebindSavedSceneRefs();
																			return 0;
																		}
																		else {
																			if (ls_SaveCameraBookmarks(stream) == 0) {
																				CloseVfsStream(stream);
																				ls_RebindSavedSceneRefs();
																				return 0;
																			}
																			else {
																				if (ls_SaveProdSettings(stream) == 0) {
																					CloseVfsStream(stream);
																					ls_RebindSavedSceneRefs();
																					return 0;
																				}
																				else {
																					if (ls_SaveAlchemyDrawSlots(
																							stream
																						) == 0) {
																						CloseVfsStream(stream);
																						ls_RebindSavedSceneRefs();
																						return 0;
																					}
																					else {
																						if (ls_SaveHighOfficeTargets(
																								stream
																							) == 0) {
																							CloseVfsStream(stream);
																							ls_RebindSavedSceneRefs();
																							return 0;
																						}
																						else {
																							if (ls_SaveRoutes(stream) ==
																								0) {
																								CloseVfsStream(stream);
																								ls_RebindSavedSceneRefs();
																								return 0;
																							}
																							else {
																								CloseVfsStream(stream);
																								ls_RebindSavedSceneRefs();
																								return 1;
																							}
																						}
																					}
																				}
																			}
																		}
																	}
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
							CloseVfsStream(stream);
							ls_RebindSavedSceneRefs();
							return 1;
						}
					}
				}
			}
		}
	}
failure:
	CloseVfsStream(stream);
	ls_RebindSavedSceneRefs();
	return 0;
}
