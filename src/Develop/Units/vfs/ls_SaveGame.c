#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern char g_773d70[];
extern char ls_CurrentSaveTitle[];
extern int gm_NextEntityId;
extern int he_NextEventSerial;
extern char gm_GameTime[];
extern char gm_ActiveTownIndex[];
extern char gm_CityEntity[];
extern int g_773d68;
extern int gm_CurrentHumanFamilyCount;
extern int g_773d7c;
extern int ai_NextTurnEntityIndex;
#include <string.h>
#include "Develop/Units/vfs/vfs.h"

struct VFS_DIR;
extern struct VFS_DIR* vfs_RootDir;

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
unsigned int __cdecl vfs_fwrite(const void* data, int size, int count, void* stream);
int __cdecl ls_SaveFiguresAndAnimQueue(void* stream);
int __cdecl ls_SaveMarketsAndSeasons(void* stream);
int __cdecl ls_SaveAvatarStatesThunk(void* stream);
int __cdecl he_SaveEvents(void* stream);
int __cdecl amt_fio_SaveAemter(void* stream);
int __cdecl ls_SaveMissionJobs(void* stream);
int __cdecl ls_SaveSlot779d00(void* stream);
int __cdecl ls_SaveList774a78(void* stream);

/* Each failing step is written as if/else nesting, not a flat run of `if (x == 0) {cleanup; return 0;}`:
 * flat checks let MSVC6 merge the identical CloseVfsStream/ls_RebindSavedSceneRefs tails into one shared block,
 * while the original keeps one inline cleanup per check. The last check carries the success tail in its else. */
/* ADDRESS: GOLDTL 0x0051e080 */
/* ADDRESS: GOLDDE 0x00507350 */
int __cdecl ls_SaveGame(char* name, char* slot, int flags)
{
	void* stream;

	stream = vfs_Tfopen(name, "wb", vfs_RootDir);
	if (stream == 0)
		return 0;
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
	vfs_fwrite((void*) &g_773d68, 4, 1, stream);
	vfs_fwrite((void*) &gm_CurrentHumanFamilyCount, 4, 1, stream);
	vfs_fwrite((void*) &g_773d70, 4, 1, stream);
	vfs_fwrite((void*) &g_773d7c, 4, 1, stream);
	vfs_fwrite((void*) &ai_NextTurnEntityIndex, 0x18, 1, stream);
	vfs_fwrite((void*) &cut_NextCutsceneId, 4, 1, stream);
	vfs_fwrite((void*) &cm_LastCrimeId, 4, 1, stream);
	if (ls_fio_SaveObjekteINST(stream) == 0) {
		CloseVfsStream(stream);
		ls_RebindSavedSceneRefs();
		return 0;
	} else {
		if (ls_WriteBuildingEntityState(stream) == 0) {
			CloseVfsStream(stream);
			ls_RebindSavedSceneRefs();
			return 0;
		} else {
			if (ls_SaveDynamicEntities(stream) == 0) {
				CloseVfsStream(stream);
				ls_RebindSavedSceneRefs();
				return 0;
			} else {
				if (ls_SaveEntities(stream) == 0) {
					CloseVfsStream(stream);
					ls_RebindSavedSceneRefs();
					return 0;
				} else {
					if (ls_SaveMarketsAndSeasons(stream) == 0) {
						CloseVfsStream(stream);
						ls_RebindSavedSceneRefs();
						return 0;
					} else {
						if (amt_fio_SaveAemter(stream) == 0) {
							CloseVfsStream(stream);
							ls_RebindSavedSceneRefs();
							return 0;
						} else {
							if (gm_SaveSceneSnapshot(stream) == 0) {
								CloseVfsStream(stream);
								ls_RebindSavedSceneRefs();
								return 0;
							}
	if (!(flags & 2)) {
		if (ls_SaveCrimeRecords(stream) == 0) {
			CloseVfsStream(stream);
			ls_RebindSavedSceneRefs();
			return 0;
		} else {
			if (ls_SaveRelationMatrices(stream) == 0) {
				CloseVfsStream(stream);
				ls_RebindSavedSceneRefs();
				return 0;
			} else {
				if (ls_SaveCityStatsAndCrimeGrid(stream) == 0) {
					CloseVfsStream(stream);
					ls_RebindSavedSceneRefs();
					return 0;
				} else {
					if (ls_SaveAvatarStatesThunk(stream) == 0) {
						CloseVfsStream(stream);
						ls_RebindSavedSceneRefs();
						return 0;
					} else {
						if (he_SaveEvents(stream) == 0) {
							CloseVfsStream(stream);
							ls_RebindSavedSceneRefs();
							return 0;
						} else {
							if (ls_SaveCutscenes(stream) == 0) {
								CloseVfsStream(stream);
								ls_RebindSavedSceneRefs();
								return 0;
							} else {
								if (ls_SaveHistoryState(stream) == 0) {
									CloseVfsStream(stream);
									ls_RebindSavedSceneRefs();
									return 0;
								} else {
									if (ls_SaveNodePools(stream) == 0) {
										CloseVfsStream(stream);
										ls_RebindSavedSceneRefs();
										return 0;
									} else {
										if (ls_SaveWeatherAndSlots(stream) == 0) {
											CloseVfsStream(stream);
											ls_RebindSavedSceneRefs();
											return 0;
										} else {
											if (ls_SaveFiguresAndAnimQueue(stream) == 0) {
												CloseVfsStream(stream);
												ls_RebindSavedSceneRefs();
												return 0;
											} else {
												if (ls_SaveMissionJobs(stream) == 0) {
													CloseVfsStream(stream);
													ls_RebindSavedSceneRefs();
													return 0;
												} else {
													if (ls_SaveSlot779d00(stream) == 0) {
														CloseVfsStream(stream);
														ls_RebindSavedSceneRefs();
														return 0;
													} else {
														if (ls_SaveList774a78(stream) == 0) {
															CloseVfsStream(stream);
															ls_RebindSavedSceneRefs();
															return 0;
														} else {
															if (ls_SaveAlchemyDrawSlots(stream) == 0) {
																CloseVfsStream(stream);
																ls_RebindSavedSceneRefs();
																return 0;
															} else {
																if (ls_SaveHighOfficeTargets(stream) == 0) {
																	CloseVfsStream(stream);
																	ls_RebindSavedSceneRefs();
																	return 0;
																} else {
		if (ls_SaveRoutes(stream) == 0) {
			CloseVfsStream(stream);
			ls_RebindSavedSceneRefs();
			return 0;
		} else {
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
