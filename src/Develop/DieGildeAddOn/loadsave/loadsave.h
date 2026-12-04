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

#endif /* LOADSAVE_H */
