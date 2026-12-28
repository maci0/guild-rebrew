#ifndef VFS_H
#define VFS_H

#include "../../game_common.h"

/* VFS Functions */
extern int vfs_fclose(void* stream);
extern void* vfs_mopen(unsigned char* buf, unsigned int size, char* mode_flags);
struct VFS_DIR;
extern void* vfs_RootDir;
extern void* vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root);

/* Text bank buffer size in bytes, summed while parsing (inferred role). */
extern int txt_TextBufferSize;

/* Low-level Stream Functions */
extern int vfs_GetByte(void* stream);
extern unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

#ifndef REBREW_SERVER
void txt_ReleaseTextBank(int bankName);
char d3_WriteSceneObjectCallback(void* node, void* stream);
int ls_SaveRelationMatrices(int x);
unsigned int txt_loadTextFile(char* name);
int bio_wr_array(int stream, int size, int count, int buffer);
int gm_SaveSceneSnapshot(int a);
int ls_SaveCutscenes(int f);
int ls_SaveWeatherAndSlots(int stream);
int ls_WriteBuildingEntityState(char* file);
int txt_GetCitySelectInfo(char* key, char* out);
struct Node;
void d3_WriteSceneNodeTree(int stream, struct Node* n);
#endif

int vfs_CompareNames(const char* a, const char* b);
void vfs_ConvertSlashes(char* p);
void vfs_Done(char verbose);

#ifndef REBREW_SERVER
void d3snd_LockSample(int stream, unsigned int value);
char* bio_strip(char* path);
int ahm_LoadAlchemyData(void);
char d3_ShouldRemovePoints(char* name);
long vfs_ftell(char* a);
int ls_SaveAlchemyDrawSlots(void* file);
int ls_SaveAvatarStates(int stream);
int ls_SaveCityStatsAndCrimeGrid(char* fp);
int ls_SaveCrimeRecords(int fp);
int ls_SaveGame(char* name, char* slot, int flags);
int ls_SaveHighOfficeTargets(void* stream);
int ls_SaveHistoryState(void* file);
int ls_SaveNodePools(void* fp);
int ls_SaveRoutes(void* stream);
int ls_SaveWeatherState(int fh);
int ls_WaitAndLoadNetSave(void);
int ls_WriteSaveHeader(void* outputStream, int flags);
int ls_fio_SaveObjekteINST(void* file);
void main_ShutdownClientSubsystems(void);
extern int txt_EntryCount;
int txt_FindTextBank(const char* name);
int txt_LoadTextFileDefinition(char* path);
void txt_ParseRandomText(char* s);
int txt_ParseTextVariants(char* text, int index);
void txt_ReleaseTextBanks(void);
int txt_ReloadTextFile(const char* name);
void txt_ResetHistoryTextBanks(void);
char* txt_SkipLeadingSpaces(char* s);
void txt_TrimTrailingSpaces(char* s);
unsigned int bio_crc32(unsigned char* buf, unsigned int n);
extern char vfs_CaseSensitive;
int bio_fileexists(char* path);
char vfs_LoadBmpBuffer(const char* name, char* buf, char* palbuf, int flags);
char vfs_ReadBmpInfo(const char* name, int* width, int* height, int* bpp);
int bio_rd_byte(void* a, void* b);
void bio_rd_string(void* a0, char* text);
char* vfs_ReadConfigLine(void* stream);
int bio_rd_int(void* a, void* b);
int GetTag(void* h);
void bio_rd_vec(void* stream, void* dst);
extern void* vfs_StreamPool;
#endif

#endif /* VFS_H */
