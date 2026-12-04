#ifndef LOADSAVE_H
#define LOADSAVE_H

int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);
int ls_LoadSavegameHeader(void* stream, char* dest);
int ls_LoadExistingEntities(void* stream);
unsigned int ls_LoadBuildingEntityState(void* stream);
int ls_LoadDynamicEntities(void* stream);
int ls_LoadEntities(void* stream);
int ls_LoadTownData(void* stream);
int ls_LoadRelationships(void* stream);
int ls_LoadGraveyardData(void* stream, unsigned char* field);
#ifndef REBREW_SERVER
char d3_ClearSceneObjectActiveFlag(unsigned char* obj);
int ls_LoadHighOfficeTargets(void* stream);
int ls_ReloadAvatarStatesWrapper(void);
int ls_LoadSavegame(char* cpath);
#endif

/* Client-only callers; declared in server sources these move server code. */
#ifndef REBREW_SERVER
char d3_BindBuildingSceneObjects(char* e);
#endif


void InitNewDynastyEntity(int a, void* unused, unsigned short word_arg, void* entity);
extern int g_file_version;
int ls_SaveDynamicEntities(void* f);
int ls_SaveEntities(void* file);
int srv_RecvGame(void);

#ifndef REBREW_SERVER
int ls_CanSaveGame(void);
void ls_FreeList774a78(void);
int ls_LoadActionsAndEvents(void *S);
int ls_LoadAlchemyDrawSlots(void* file);
int ls_LoadCharacter(void* stream);
int ls_LoadClientBuildingEntityState(void* stream);
int ls_LoadCommandQueue(void* fp);
int ls_LoadCrimeRecords(void* f);
int ls_LoadCutscenes(void* fp);
int ls_LoadGameMatrices(void* x);
int ls_LoadHistoryState(void* file);
int ls_LoadList774a78(void* fh);
int ls_LoadMissionJobs(void* stream);
int ls_LoadNetworkSaveHeader(void);
int ls_LoadRenderSlots(void* file, int version);
int ls_LoadRoutePoints(int n);
void ls_LoadSavePreview(char* name);
int ls_LoadSlot779d00(void* fh);
int ls_LoadTabAndWeatherState(void* x);
int ls_LoadWeatherState(void* fh);
extern int ls_LoadedDifficultyLevel;
void ls_PrepareSavedSceneRefs(void);
void ls_RebindSavedSceneRefs(void);
extern unsigned short ls_SavePreviewPixels[];
int ls_SaveRenderSlots(int f);
extern int ls_SaveVersion;
int ls_SendGame(char* path);
#endif


void InitNewDynastyEntity(int a, void* unused, unsigned short word_arg, void* entity);
extern int g_file_version;
int ls_SaveDynamicEntities(void* f);
int ls_SaveEntities(void* file);
int srv_RecvGame(void);

#ifndef REBREW_SERVER
int ls_CanSaveGame(void);
void ls_FreeList774a78(void);
int ls_LoadActionsAndEvents(void *S);
int ls_LoadAlchemyDrawSlots(void* file);
int ls_LoadCharacter(void* stream);
int ls_LoadClientBuildingEntityState(void* stream);
int ls_LoadCommandQueue(void* fp);
int ls_LoadCrimeRecords(void* f);
int ls_LoadCutscenes(void* fp);
int ls_LoadGameMatrices(void* x);
int ls_LoadHistoryState(void* file);
int ls_LoadList774a78(void* fh);
int ls_LoadMissionJobs(void* stream);
int ls_LoadNetworkSaveHeader(void);
int ls_LoadRenderSlots(void* file, int version);
int ls_LoadRoutePoints(int n);
void ls_LoadSavePreview(char* name);
int ls_LoadSlot779d00(void* fh);
int ls_LoadTabAndWeatherState(void* x);
int ls_LoadWeatherState(void* fh);
extern int ls_LoadedDifficultyLevel;
void ls_PrepareSavedSceneRefs(void);
void ls_RebindSavedSceneRefs(void);
extern unsigned short ls_SavePreviewPixels[];
int ls_SaveRenderSlots(int f);
extern int ls_SaveVersion;
int ls_SendGame(char* path);
#endif

#endif /* LOADSAVE_H */
