extern char g_773d70[];
extern char g_7e2480[];
extern char gm_NextEntityId[];
extern char g_7749d0[];
extern char gm_GameTime[];
extern char gm_ActiveTownIndex[];
extern char gm_CityEntity[];
extern char g_773d68[];
extern char g_773d6c[];
extern char g_773d7c[];
extern char g_100dc00[];
extern char cut_NextCutsceneId[];
extern char cm_LastCrimeId[];
#include <string.h>

struct VFS_DIR;
extern struct VFS_DIR* vfs_RootDir;
extern int __cdecl CloseVfsStream(void* stream);

void* __cdecl vfs_Tfopen(const char* name, const char* mode, struct VFS_DIR* root);
unsigned int __cdecl vfs_fwrite(const void* data, int size, int count, void* stream);
void __cdecl ls_PrepareSavedSceneRefs(void);
void __cdecl ls_RebindSavedSceneRefs(void);
int __cdecl ls_WriteSaveHeader(void* stream, int flags);
int __cdecl gm_SaveSceneSnapshot(void* stream);
int __cdecl ls_fio_SaveObjekteINST(void* stream);
int __cdecl ls_WriteBuildingEntityState(void* stream);
int __cdecl ls_SaveDynamicEntities(void* stream);
int __cdecl ls_SaveEntities(void* stream);
int __cdecl ls_SaveFiguresAndAnimQueue(void* stream);
int __cdecl ls_SaveMarketsAndSeasons(void* stream);
int __cdecl ls_SaveRelationMatrices(void* stream);
int __cdecl ls_SaveCityStatsAndCrimeGrid(void* stream);
int __cdecl ls_SaveAvatarStatesThunk(void* stream);
int __cdecl he_SaveEvents(void* stream);
int __cdecl ls_SaveCutscenes(void* stream);
int __cdecl ls_SaveHistoryState(void* stream);
int __cdecl ls_SaveNodePools(void* stream);
int __cdecl ls_SaveWeatherAndSlots(void* stream);
int __cdecl amt_fio_SaveAemter(void* stream);
int __cdecl ls_SaveCrimeRecords(void* stream);
int __cdecl ls_SaveMissionJobs(void* stream);
int __cdecl ls_SaveAlchemyDrawSlots(void* stream);
int __cdecl ls_SaveHighOfficeTargets(void* stream);
int __cdecl ls_SaveRoutes(void* stream);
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
	strcpy((char*) &g_7e2480, slot);
	ls_PrepareSavedSceneRefs();
	if (ls_WriteSaveHeader(stream, flags) == 0) {
		goto failure;
	}
	vfs_fwrite((void*) &gm_NextEntityId, 4, 1, stream);
	vfs_fwrite((void*) &g_7749d0, 4, 1, stream);
	vfs_fwrite((void*) &gm_GameTime, 0xe, 1, stream);
	vfs_fwrite((void*) &gm_ActiveTownIndex, 1, 1, stream);
	vfs_fwrite(*(char**) &gm_CityEntity + 4, 4, 1, stream);
	vfs_fwrite((void*) &g_773d68, 4, 1, stream);
	vfs_fwrite((void*) &g_773d6c, 4, 1, stream);
	vfs_fwrite((void*) &g_773d70, 4, 1, stream);
	vfs_fwrite((void*) &g_773d7c, 4, 1, stream);
	vfs_fwrite((void*) &g_100dc00, 0x18, 1, stream);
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
