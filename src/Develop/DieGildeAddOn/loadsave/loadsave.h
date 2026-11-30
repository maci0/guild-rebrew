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

#endif /* LOADSAVE_H */
