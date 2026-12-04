#ifndef VFS_H
#define VFS_H

#include "../../game_common.h"

/* VFS Functions */
extern int __cdecl CloseVfsStream(void* stream);
extern void* __cdecl vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags);
struct VFS_DIR;
extern void* __cdecl vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root);

/* Text bank buffer size in bytes, summed while parsing (inferred role). */
extern int txt_TextBufferSize;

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


int __cdecl vfs_CompareNames(const char* a, const char* b);
void __cdecl vfs_ToSlashes(char* p);
void __cdecl vfs_exit(char verbose);

#ifndef REBREW_SERVER
void __cdecl SetSoundControlValue(int stream, unsigned int value);
char* __cdecl StripPathAndExt(char* path);
int __cdecl ahm_LoadAlchemyData(void);
char __cdecl d3_CheckVfsHeaderFlag(char* name);
long __cdecl fcn_00430c50(char* a);
int __cdecl ls_SaveAlchemyDrawSlots(void* file);
int __cdecl ls_SaveAvatarStates(int stream);
int __cdecl ls_SaveCityStatsAndCrimeGrid(char* fp);
int __cdecl ls_SaveCrimeRecords(int fp);
int __cdecl ls_SaveGame(char* name, char* slot, int flags);
int __cdecl ls_SaveHighOfficeTargets(void* stream);
int __cdecl ls_SaveHistoryState(void* file);
int __cdecl ls_SaveNodePools(void* fp);
int __cdecl ls_SaveRoutes(void* stream);
int __cdecl ls_SaveWeatherState(int fh);
int __cdecl ls_WaitAndLoadNetSave(void);
int __cdecl ls_WriteSaveHeader(void* outputStream, int a1);
int __cdecl ls_fio_SaveObjekteINST(void* file);
void __cdecl main_ShutdownClientSubsystems(void);
extern int txt_EntryCount;
int __cdecl txt_FindTextBank(const char* name);
extern char * txt_HoverEnterBuildingHint;
int __cdecl txt_LoadTextFileDefinition(char* path);
extern int txt_NoWorkerSelectedMsg;
void __cdecl txt_ParseRandomText(char* s);
int __cdecl txt_ParseTextVariants(char* text, int index);
void __cdecl txt_ReleaseTextBanks(void);
int __cdecl txt_ReloadTextFile(const char* name);
void __cdecl txt_ResetHistoryTextBanks(void);
char* __cdecl txt_SkipLeadingSpaces(char* s);
extern char txt_TextBanks[][0x74];
extern char txt_TextRecords[][0x50];
void __cdecl txt_TrimTrailingSpaces(char* s);
unsigned int __cdecl vfs_CalcCrc32(unsigned char* buf, unsigned int n);
extern char vfs_CaseSensitive;
int __cdecl vfs_FileExists(int a);
char __cdecl vfs_LoadBmpBuffer(const char* name, char* buf, char* palbuf, int flags);
char __cdecl vfs_ReadBmpInfo(const char* name, int* width, int* height, int* bpp);
int __cdecl vfs_ReadByte(void* a, void* b);
void __cdecl vfs_ReadCString(void* a0, char* text);
char* __cdecl vfs_ReadConfigLine(void* stream);
int __cdecl vfs_ReadDword(void* a, void* b);
int __cdecl vfs_ReadStreamToken(void* h);
void __cdecl vfs_ReadVec3(void* stream, void* dst);
extern char vfs_StreamPool[];
#endif

#endif /* VFS_H */
