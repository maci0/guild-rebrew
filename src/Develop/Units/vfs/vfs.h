#ifndef VFS_H
#define VFS_H

#include "../../game_common.h"

/* VFS Functions */
extern int __cdecl CloseVfsStream(void* stream);
extern void* __cdecl vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags);
struct VFS_DIR;
extern void* __cdecl vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root);

/* Text bank buffer size in bytes, summed while parsing (inferred role). */
extern int g_6b7fa4;

/* Low-level Stream Functions */
extern int __cdecl vfs_GetByte(void* stream);

#ifndef REBREW_SERVER
void __cdecl txt_ReleaseTextBank(int bankName);
char __cdecl d3_WriteSceneObjectCallback(void* node, void* stream);
int __cdecl ls_SaveRelationMatrices(int x);
unsigned int __cdecl txt_loadTextFile(char* name);
int __cdecl vfs_WriteArray(int stream, int size, int count, int buffer);
#endif

#ifndef REBREW_SERVER
int __cdecl gm_SaveSceneSnapshot(int a);
#endif

#ifndef REBREW_SERVER
int __cdecl ls_SaveCutscenes(int f);
#endif

#ifndef REBREW_SERVER
int __cdecl ls_SaveWeatherAndSlots(int stream);
#endif

#ifndef REBREW_SERVER
int __cdecl ls_WriteBuildingEntityState(char* file);
int __cdecl txt_GetCitySelectInfo(char* key, char* out);
#endif

#ifndef REBREW_SERVER
struct Node;
void __cdecl d3_WriteSceneNodeTree(int stream, struct Node* n);
#endif

#endif /* VFS_H */
