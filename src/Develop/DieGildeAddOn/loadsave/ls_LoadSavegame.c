/* File-based savegame loader: opens the file, validates the savegame
 * header and version range, then walks the loader chain of the in-memory
 * counterpart (ls_WaitAndLoadNetSave) with the per-version steps. */

#include <string.h>
#include "Develop/client_types.h"

extern char* cm_LoadBuf;
extern int ls_SaveVersion;
extern int gm_NextEntityId;
extern int cut_NextCutsceneId;
extern int g_7749d0;
extern pos14_7f4c00 gm_GameTime;
extern pos14_7f4c00 gm_SyncGameTime;
extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
extern int g_773d68;
extern int g_773d6c;
extern int gm_EntityCount;
extern int g_773d7c;
extern int cm_LastCrimeId;
extern int g_100dc00;
extern char* gm_RichterKatholisch;
extern char* gm_RichterEvangelisch;
extern int gm_DifficultyLevel;
extern int d3_CurrentFloor;
extern char g_7e2480[];
extern char g_7f3a5c[];
extern char g_7f39c0[];

#include "Develop/Units/vfs/vfs.h"
extern struct VFS_DIR* vfs_RootDir;
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern int ls_LoadedDifficultyLevel;
extern char str_rb[3];

void* vfs_Tfopen(const char* cpath, const char* cmode, struct VFS_DIR* root);
void gm_KillAllSpieler(void);
void ch_ClearCharacters(void);
void d3_ClearAllSceneContexts(void);
int d3_LoadSceneAndTerrain(void* stream);
int ls_LoadTownData(void* stream);
int ls_LoadExistingEntities(void* stream);
int ls_LoadClientBuildingEntityState(void* stream);
void m_FreeTracked(char* p);
int amt_fio_LoadAemter(void* stream, int version);
int ls_LoadCrimeRecords(void* stream);
int ls_LoadGameMatrices(void* stream);
int ls_LoadStatsAndCrimeGrid(unsigned int stream);
int ls_LoadActionsAndEvents(void* stream);
int ls_LoadCutscenes(void* stream);
int ls_LoadHistoryState(void* stream);
int ls_LoadCommandQueue(void* stream);
int ls_LoadTabAndWeatherState(void* stream);
unsigned int gm_RebuildLoadedReferences(void);
int d3_SelectSceneContext(int a, int b);
void d3_RebuildWorldScene(void);
void d3_RebuildSceneQuadtree(void);
int ls_LoadCharacter(void* stream);
char* gm_LookupEntityRecordById(int handle);
int ls_LoadMissionJobs(void* stream);
int ls_LoadSlot779d00(void* stream);
int ls_LoadList774a78(void* stream);
int ls_LoadAlchemyDrawSlots(void* stream);
int ls_LoadRoutePoints(int stream);
void d3_RefreshBuildingPennants(void);
void d3_ResetWorldSceneState(void);
void d3_UpdateSceneDetailLevel(int a, char b);

#if defined(REBREW_GOLD)
/* Gold operands reviewed against the complete native loader at 0x51c980. */
void ch_DestroyAllCharacters(void);
#define ch_ClearCharacters ch_DestroyAllCharacters
#define d3_ClearAllSceneContexts ((void (*)(void))0x50d490)
#define d3_LoadSceneAndTerrain ((int (*)(void*))0x51d300)
#define gm_RebuildLoadedReferences ((unsigned int (*)(void))0x5206e0)
#define ls_ReloadAvatarStatesWrapper ((int (*)(void*))0x51fbb0)
#define ls_LoadActionsAndEvents ((int (*)(void*))0x51fbc0)
#define d3_RebuildWorldScene ((void (*)(void))0x5117c0)
#define ls_LoadCharacter ((int (*)(void*))0x51e930)
#define ls_LoadRoutePoints ((int (*)(int))0x4c0040)
#define d3_ResetWorldSceneState ((void (*)(void))0x513770)
#define d3_UpdateSceneDetailLevel ((void (*)(int, char))0x5135c0)
#define cm_LoadBuf (*(char**)0xf31140)
#define ls_SaveVersion (*(int*)0x623658)
#define gm_NextEntityId (*(int*)0x61a634)
#define cut_NextCutsceneId (*(int*)0x61a638)
#define g_7749d0 (*(int*)0x6f2618)
#define gm_GameTime (*(pos14_7f4c00*)0x770ae0)
#define gm_SyncGameTime (*(pos14_7f4c00*)0x75e130)
#define gm_ActiveTownIndex (*(unsigned char*)0x6f1bc5)
#define gm_CityEntity (*(char**)0x6f1bf8)
#define g_773d68 (*(int*)0x6f1bb8)
#define g_773d6c (*(int*)0x6f1bbc)
#define gm_EntityCount (*(int*)0x6f1bc0)
#define g_773d7c (*(int*)0x6f1bcc)
#define cm_LastCrimeId (*(int*)0x6f1b88)
#define g_100dc00 (*(int*)0xf89580)
#define gm_RichterKatholisch (*(char**)0x6f1bfc)
#define gm_RichterEvangelisch (*(char**)0x6f1c00)
#define gm_DifficultyLevel (*(int*)0x6f23fc)
#define d3_CurrentFloor (*(int*)0x633738)
#define g_7e2480 ((char*)0x75e640)
#define g_7f3a5c ((char*)0x76f9bc)
#define g_7f39c0 ((char*)0x76f920)
#define vfs_RootDir (*(struct VFS_DIR**)0x6333fc)
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x50abf0: addresses read from its body (D18) */
#else
#endif
/* ADDRESS: GOLD 0x0051c980 */
/* ADDRESS: GOLDTL 0x00521920 */
/* ADDRESS: GOLDDE 0x0050abf0 */
int ls_LoadSavegame(char* cpath)
{
	void* stream;
	int version;

	stream = vfs_Tfopen(cpath, str_rb, vfs_RootDir);
	if (stream == 0) {
		return 0;
	}
	gm_KillAllSpieler();
	ch_ClearCharacters();
	gm_CityEntity = 0;
	gm_RichterKatholisch = 0;
	gm_RichterEvangelisch = 0;
	d3_ClearAllSceneContexts();
	if (ls_LoadSavegameHeader(stream, g_7f39c0) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	version = *(int*) g_7f39c0;
	if (version > 0x1005a || version < 0x10026) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_ReadVfsDataChecked(&gm_NextEntityId, 4, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&g_7749d0, 4, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&gm_GameTime, 0xe, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&gm_ActiveTownIndex, 1, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&gm_CityEntity, 4, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&g_773d68, 4, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&g_773d6c, 4, 1, stream) == 0
	    || ls_ReadVfsDataChecked(&gm_EntityCount, 4, 1, stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_SaveVersion >= 0x10022) {
		ls_ReadVfsDataChecked(&g_773d7c, 4, 1, stream);
	}
	ls_ReadVfsDataChecked(&g_100dc00, 0x18, 1, stream);
	gm_SyncGameTime = gm_GameTime;
	if (!(g_7f39c0[4] & 2)) {
		gm_DifficultyLevel = ls_LoadedDifficultyLevel;
	}
	if (ls_SaveVersion >= 0x10030) {
		ls_ReadVfsDataChecked(&cut_NextCutsceneId, 4, 1, stream);
	}
	if (ls_SaveVersion >= 0x1003d) {
		ls_ReadVfsDataChecked(&cm_LastCrimeId, 4, 1, stream);
	} else {
		cm_LastCrimeId = 1000000;
	}
	if (ls_LoadExistingEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadClientBuildingEntityState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadDynamicEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadEntities(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadTownData(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_SaveVersion >= 0x10045 && amt_fio_LoadAemter(stream, ls_SaveVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (d3_LoadSceneAndTerrain(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (g_7f39c0[4] & 2) {
		CloseVfsStream(stream);
		gm_RichterKatholisch = 0;
		gm_RichterEvangelisch = 0;
		if (gm_RebuildLoadedReferences() == 0) {
			CloseVfsStream(stream);
			return 0;
		}
		return 1;
	}
	if (ls_SaveVersion < 0x10045 && amt_fio_LoadAemter(stream, ls_SaveVersion) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCrimeRecords(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_SaveVersion >= 0x10016 && ls_LoadGameMatrices(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadStatsAndCrimeGrid((unsigned int) stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_SaveVersion >= 0x1002a && ls_ReloadAvatarStatesWrapper(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadActionsAndEvents(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCutscenes(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadHistoryState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_LoadCommandQueue(stream) == 0) {
		CloseVfsStream(stream);
		gm_RebuildLoadedReferences();
		return 0;
	}
	if (ls_SaveVersion >= 0x1002e && ls_LoadTabAndWeatherState(stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (gm_RebuildLoadedReferences() == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	d3_SelectSceneContext(0, 1);
	d3_RebuildWorldScene();
	d3_RebuildSceneQuadtree();
	if (ls_LoadCharacter(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	gm_RichterKatholisch = gm_LookupEntityRecordById((int) gm_RichterKatholisch);
	gm_RichterEvangelisch = gm_LookupEntityRecordById((int) gm_RichterEvangelisch);
	if (ls_LoadMissionJobs(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10029 && ls_LoadSlot779d00(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10047 && ls_LoadList774a78(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10049 && ls_LoadAlchemyDrawSlots(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10052 && ls_LoadHighOfficeTargets(stream, ls_SaveVersion) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10053 && ls_LoadRoutePoints((int) stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked(cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	CloseVfsStream(stream);
	d3_RefreshBuildingPennants();
	d3_RebuildWorldScene();
	d3_ResetWorldSceneState();
	d3_UpdateSceneDetailLevel(d3_CurrentFloor, 1);
	strcpy(g_7e2480, g_7f3a5c);
	return 1;
}
