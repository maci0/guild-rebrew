#include "Develop/DieGildeAddOn/command/command.h"

#include <string.h>
extern void* g_6333fc;
extern char g_5f1084[];
extern int g_61a634;
extern int g_6f2618;
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;
extern unsigned char g_6f1bc5;
extern int g_6f1bf8;
extern int g_6f1bb8;
extern int g_6f1bbc;
extern int g_6f1bc0;
extern int ls_SaveVersion;
extern int g_6f1bcc;
extern int g_f89580;
extern int g_75e130;
extern int g_75e134;
extern int g_75e138;
extern unsigned short g_75e13c;
extern unsigned char g_76f924;
extern int g_76f9b8;
extern int g_6f23fc;
extern int g_6f1b88;
extern int g_6f1bfc;
extern int g_6f1c00;
extern char* cm_LoadBuf;
extern char* g_633738;
extern int g_76f920;
extern char g_76f9bc[];
extern char g_75e640[];

void* vfs_Tfopen(char* path, char* mode, void* root);
void gm_KillAllSpieler(void);
void ch_ClearCharacters(void);
void d3_ClearAllSceneContexts(void);
int ls_LoadSavegameHeader(void* stream, char* dest);
int CloseVfsStream(void* stream);
int ls_ReadVfsDataChecked(void* outBuffer, int elementSize, int elementCount, void* streamCtx);
int ls_LoadExistingEntities(void* stream_ctx);
int ls_LoadClientBuildingEntityState(void* stream);
int ls_LoadDynamicEntities(void* file);
int ls_LoadEntities(void* ctx);
int ls_LoadTownData(void* stream);
int amt_fio_LoadAemter(void* file, int version);
int d3_LoadSceneAndTerrain(void* stream);
unsigned int gm_RebuildLoadedReferences(void);
int ls_LoadCrimeRecords(void* f);
int ls_LoadGameMatrices(void* x);
unsigned int ls_LoadStatsAndCrimeGrid(unsigned int stream);
int ls_ReloadAvatarStatesWrapper(void* stream_ctx);
int ls_LoadActionsAndEvents(void* S);
int ls_LoadCutscenes(void* fp);
int ls_LoadHistoryState(void* file);
int ls_LoadCommandQueue(void* fp);
int ls_LoadTabAndWeatherState(void* x);
char d3_SelectSceneContext(int index, char force);
void d3_RebuildWorldScene(void);
void d3_RebuildSceneQuadtree(void);
int ls_LoadCharacter(void* stream);
int gm_LookupEntityRecordById(int search_id);
int ls_LoadMissionJobs(void* stream);
int ls_LoadCameraBookmarks(void* fh);
int ls_LoadProdSettings(void* fh);
int ls_LoadAlchemyDrawSlots(void* file);
int ls_LoadHighOfficeTargets(void* stream, int version);
int ls_LoadRoutePoints(int n);
void d3_RefreshBuildingPennants(void);
void d3_ResetWorldSceneState(void);
void d3_UpdateSceneDetailLevel(char* scene, unsigned char force);
int m_FreeTracked(int ptr);
/* ADDRESS: GOLD 0x0051c980 */
/* ADDRESS: GOLDTL 0x00521920 */
/* ADDRESS: GOLDDETL 0x0050abf0 */
/* ADDRESS: GOLDDE 0x0051c950 */
int ls_LoadSavegame(char* savegamePath)
{
	void* stream;

	stream = vfs_Tfopen(savegamePath, g_5f1084, g_6333fc);
	if (stream == 0) {
		return 0;
	}
	gm_KillAllSpieler();
	ch_ClearCharacters();
	g_6f1bf8 = 0;
	g_6f1bfc = 0;
	g_6f1c00 = 0;
	d3_ClearAllSceneContexts();
	if (ls_LoadSavegameHeader(stream, (char*) &g_76f920) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (g_76f920 > 0x1005a || g_76f920 < 0x10026) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_ReadVfsDataChecked(&g_61a634, 4, 1, stream) == 0 || ls_ReadVfsDataChecked(&g_6f2618, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&g_770ae0, 0xe, 1, stream) == 0 || ls_ReadVfsDataChecked(&g_6f1bc5, 1, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&g_6f1bf8, 4, 1, stream) == 0 || ls_ReadVfsDataChecked(&g_6f1bb8, 4, 1, stream) == 0 ||
		ls_ReadVfsDataChecked(&g_6f1bbc, 4, 1, stream) == 0 || ls_ReadVfsDataChecked(&g_6f1bc0, 4, 1, stream) == 0) {
		CloseVfsStream(stream);
		return 0;
	}
	if (ls_SaveVersion >= 0x10022) {
		ls_ReadVfsDataChecked(&g_6f1bcc, 4, 1, stream);
	}
	ls_ReadVfsDataChecked(&g_f89580, 0x18, 1, stream);
	g_75e130 = g_770ae0;
	g_75e134 = g_770ae4;
	g_75e138 = g_770ae8;
	g_75e13c = g_770aec;
	if ((g_76f924 & 2) == 0) {
		g_6f23fc = g_76f9b8;
	}
	if (ls_SaveVersion >= 0x10030) {
		ls_ReadVfsDataChecked(&cut_NextCutsceneId, 4, 1, stream);
	}
	if (ls_SaveVersion >= 0x1003d) {
		ls_ReadVfsDataChecked(&g_6f1b88, 4, 1, stream);
	}
	else {
		g_6f1b88 = 1000000;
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
	if ((g_76f924 & 2) != 0) {
		CloseVfsStream(stream);
		g_6f1bfc = 0;
		g_6f1c00 = 0;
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
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	g_6f1bfc = gm_LookupEntityRecordById(g_6f1bfc);
	g_6f1c00 = gm_LookupEntityRecordById(g_6f1c00);
	if (ls_LoadMissionJobs(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10029 && ls_LoadCameraBookmarks(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10047 && ls_LoadProdSettings(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10049 && ls_LoadAlchemyDrawSlots(stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10052 && ls_LoadHighOfficeTargets(stream, ls_SaveVersion) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	if (ls_SaveVersion >= 0x10053 && ls_LoadRoutePoints((int) stream) == 0) {
		CloseVfsStream(stream);
		m_FreeTracked((int) cm_LoadBuf);
		cm_LoadBuf = 0;
		return 0;
	}
	CloseVfsStream(stream);
	d3_RefreshBuildingPennants();
	d3_RebuildWorldScene();
	d3_ResetWorldSceneState();
	d3_UpdateSceneDetailLevel(g_633738, 1);
	strcpy(g_75e640, g_76f9bc);
	return 1;
}
