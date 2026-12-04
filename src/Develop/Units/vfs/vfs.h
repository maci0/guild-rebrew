#ifndef VFS_H
#define VFS_H

#include "../../game_common.h"

/* VFS Functions */
extern int CloseVfsStream(void* stream);
extern void* vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags);
struct VFS_DIR;
extern void* vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root);

/* Text bank buffer size in bytes, summed while parsing (inferred role). */
extern int g_6b7fa4;

/* Low-level Stream Functions */
extern int vfs_GetByte(void* stream);

#ifndef REBREW_SERVER
void txt_ReleaseTextBank(int bankName);
char d3_WriteSceneObjectCallback(void* node, void* stream);
int ls_SaveRelationMatrices(int x);
unsigned int txt_loadTextFile(char* name);
int vfs_WriteArray(int stream, int size, int count, int buffer);
#endif

#ifndef REBREW_SERVER
int gm_SaveSceneSnapshot(int a);
#endif

#ifndef REBREW_SERVER
int ls_SaveCutscenes(int f);
#endif

#ifndef REBREW_SERVER
int ls_SaveWeatherAndSlots(int stream);
#endif

#ifndef REBREW_SERVER
int ls_WriteBuildingEntityState(char* file);
int txt_GetCitySelectInfo(char* key, char* out);
#endif

#ifndef REBREW_SERVER
struct Node;
void d3_WriteSceneNodeTree(int stream, struct Node* n);
#endif

#endif /* VFS_H */
