#ifndef LOADSAVE_H
#define LOADSAVE_H

int __cdecl ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);
int __cdecl ls_LoadSavegameHeader(void* stream, char* dest);
int __cdecl ls_LoadExistingEntities(void* stream);
unsigned int __cdecl ls_LoadBuildingEntityState(void* stream);
int __cdecl ls_LoadDynamicEntities(void* stream);
int __cdecl ls_LoadEntities(void* stream);
int __cdecl ls_LoadTownData(void* stream);
int __cdecl ls_LoadRelationships(void* stream);
int __cdecl ls_LoadGraveyardData(void* stream, unsigned char* field);
#ifndef REBREW_SERVER
char __cdecl d3_ClearSceneObjectActiveFlag(unsigned char* obj);
int __cdecl ls_LoadHighOfficeTargets(void* stream);
int __cdecl ls_ReloadAvatarStatesWrapper(void);
int __cdecl ls_LoadSavegame(char* cpath);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
char __cdecl d3_BindBuildingSceneObjects(char* e);
#endif


void __cdecl InitNewDynastyEntity(int a, void* unused, unsigned short word_arg, void* entity);
extern int g_file_version;
int __cdecl ls_SaveDynamicEntities(void* f);
int __cdecl ls_SaveEntities(void* file);
int __cdecl srv_RecvGame(void);

#ifndef REBREW_SERVER
int __cdecl ls_CanSaveGame(void);
void __cdecl ls_FreeList774a78(void);
int __cdecl ls_LoadActionsAndEvents(void *S);
int __cdecl ls_LoadAlchemyDrawSlots(void* file);
int __cdecl ls_LoadCharacter(void* stream);
int __cdecl ls_LoadClientBuildingEntityState(void* stream);
int __cdecl ls_LoadCommandQueue(void* fp);
int __cdecl ls_LoadCrimeRecords(void* f);
int __cdecl ls_LoadCutscenes(void* fp);
int __cdecl ls_LoadGameMatrices(void* x);
int __cdecl ls_LoadHistoryState(void* file);
int __cdecl ls_LoadList774a78(void* fh);
int __cdecl ls_LoadMissionJobs(void* stream);
int __cdecl ls_LoadNetworkSaveHeader(void);
int __cdecl ls_LoadRenderSlots(void* file, int version);
int __cdecl ls_LoadRoutePoints(int n);
void __cdecl ls_LoadSavePreview(char* name);
int __cdecl ls_LoadSlot779d00(void* fh);
int __cdecl ls_LoadTabAndWeatherState(void* x);
int __cdecl ls_LoadWeatherState(void* fh);
extern int ls_LoadedDifficultyLevel;
void __cdecl ls_PrepareSavedSceneRefs(void);
void __cdecl ls_RebindSavedSceneRefs(void);
extern unsigned short ls_SavePreviewPixels[];
int __cdecl ls_SaveRenderSlots(int f);
extern int ls_SaveVersion;
int __cdecl ls_SendGame(char* path);
#endif

#endif /* LOADSAVE_H */
