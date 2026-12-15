/* Network-session start: waits for the network state, validates the city path,
 * loads the network scene, writes the game.INI network entry, connects and
 * retries until the session exists, then hands the session to the game and
 * tears the scene down. Returns 1 when the city path check fails, 2 when the
 * network scene check fails, 0 after a completed startup. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/txt_text_entries.h"
extern signed char gm_SelectedMissionIndex;
extern unsigned char gm_PlayerCount;
#pragma intrinsic(strcpy)

int sprintf(char* buf, const char* fmt, ...);
char* strrchr(const char* s, int c);
char* strcpy(char* dst, const char* src);

__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void* module, char* name, unsigned long size);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(
	const char* sec,
	const char* key,
	const char* value,
	const char* file
);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);

void d2_ShowNetworkLoadStatus(unsigned int a0);
void gm_InitCityAndTradeState(char a0);
void gm_RestockTownMarket(char a0);
int ls_WaitAndLoadNetSave(void);
void main_PumpWindowMessages(void);
void cm_StepCommandQueue(void);
void sv_WaitForNetworkSync(int id);
void cm_SendRandomMarktSlotDelta(int i);
int gm_ConvertUnitsToAmount(int timeout, char who);
int d3_FindFreeSceneContext(void);
int d3_SelectSceneContext(int a0, int a1);
int d3_ClearSceneState(void);
int d3_LoadScene(char* name, int a1, int a2);
int d2_SetFormVisibility(int a0, int a1);
int d2_ClearSurface(int a0);
int gm_RandomMod(unsigned short a0);
int d2_SetBackdropResource(int a0);
int d2_RenderAndPresentFrame(void);
void cm_RequestSysMessage(char id, char* args);
int cm_SendAllocClientSpieler(int a0, int a1, short a2, char a3, int a4, char a5, char a6, char* a7, char* a8);
int cm_GetCommandStatus(int i);
int cm_GetCommandResult(int i);
int d2_ShowMissionForEntity(int a0);
int cm_RequestMoveCredits(int a0, int a1, char a2, int a3);
void cm_SetGameSpeedSetting(int a0);

extern int d2_LoadingScreenFormId;
extern char d2_MenuPlayerSetup[];

/* ADDRESS: GOLD 0x00510e80 */
/* ADDRESS: GOLDTL 0x005145a0 */
/* ADDRESS: GOLDDE 0x004ff040 */
int ls_StartNetworkGame(char* path)
{
	char text[512];
	char file[260];
	int msg[31];
	int flag;
	int session;
	int handle;
	int stamp;
	int result;
	int engine;
	int i;
	char* p;

	sprintf(text, txt_TextEntries[7352], *&gm_PlayerCount);
	d2_ShowNetworkLoadStatus((unsigned int) text);
	*&nt_NetSyncFlags = 0;
	do {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	} while (*&nt_NetSyncFlags == 0);
	if (*&nt_NetSyncFlags & 1) {
		if (*path == 0) {
			sprintf(path, "%s/AUGSBURG.NET", main_CitiesDataPath);
		}
		d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7348]);
		if (ls_SendGame(path) == 0) {
			return 1;
		}
	}
	flag = *&nt_NetSyncFlags & 1;
	d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7349]);
	if (ls_WaitAndLoadNetSave() == 0) {
		return 2;
	}
	GetModuleFileNameA(*(void**) main_AppInstance, file, 0x104);
	p = strrchr(file, '\\');
	*(int*) p = *(int*) "\\game.INI";
	*(int*) (p + 4) = *(int*) ((char*) "\\game.INI" + 4);
	*(short*) (p + 8) = *(short*) ((char*) "\\game.INI" + 8);
	engine = d3_CurrentContextIndex;
	d2_SuppressOverlay = 0;
	session = d3_FindFreeSceneContext();
	d3_SelectSceneContext(session, 0);
	d3_LoadScene("scenes/*network.ed3", 0, 0);
	d2_SetFormVisibility(d2_LoadingScreenFormId, 0);
	d2_SuppressOverlay = 1;
	d3_ClearSceneState();
	d3_SelectSceneContext(engine, 0);
	d2_SetFormVisibility(d2_LoadingScreenFormId, 1);
	WritePrivateProfileStringA("Network", "Name", d2_MenuPlayerSetup + 0x0a, file);
	WritePrivateProfileStringA("Network", "Familienname", d2_MenuPlayerSetup + 0x2a, file);
	d2_ClearSurface(*&d2_ScreenSurface);
	d2_SetBackdropResource(((unsigned short) gm_RandomMod(2) != 1) ? 0x791 : 0x78e);
	d2_RenderAndPresentFrame();
	if (*&nt_NetSyncFlags & 1) {
		msg[0] = *&gm_PlayerCount;
		cm_RequestSysMessage(6, (char*) msg);
	}
	session = cm_SendAllocClientSpieler(
		0xffff,
		0xffff,
		*(unsigned char*) (d2_MenuPlayerSetup + 2),
		*(unsigned char*) (d2_MenuPlayerSetup + 3),
		*(int*) (d2_MenuPlayerSetup + 4) + 0x59a,
		*(unsigned char*) (d2_MenuPlayerSetup + 8),
		*(unsigned char*) (d2_MenuPlayerSetup + 9),
		d2_MenuPlayerSetup + 0x0a,
		d2_MenuPlayerSetup + 0x2a
	);
	while (session == -1) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
		session = cm_SendAllocClientSpieler(
			0xffff,
			0xffff,
			*(unsigned char*) (d2_MenuPlayerSetup + 2),
			*(unsigned char*) (d2_MenuPlayerSetup + 3),
			*(int*) (d2_MenuPlayerSetup + 4) + 0x59a,
			*(unsigned char*) (d2_MenuPlayerSetup + 8),
			*(unsigned char*) (d2_MenuPlayerSetup + 9),
			d2_MenuPlayerSetup + 0x0a,
			d2_MenuPlayerSetup + 0x2a
		);
	}
	while (cm_GetCommandStatus(session) == 0) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	handle = cm_GetCommandResult(session);
	if (*&nt_NetSyncFlags & 1) {
		*(unsigned char*) &gm_SelectedMissionIndex = 0xff;
		msg[0] = -1;
		stamp = timeGetTime();
		gm_RandomSeed = stamp;
		msg[1] = stamp;
		cm_RequestSysMessage(9, (char*) msg);
	}
	while (*(unsigned char*) &gm_SelectedMissionIndex == 0xfe) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	if (*(unsigned char*) &gm_SelectedMissionIndex != 0xff) {
		if (*(unsigned char*) &gm_SelectedMissionIndex != 5) {
			gm_RandomSeed = timeGetTime();
		}
		gm_AllocRandomMissionJob(*(int*) (handle + 4), *&gm_SelectedMissionIndex, 1);
	}
	if (main_PostInitMenuFlag != 0) {
		cm_RequestMoveCredits(
			*(int*) (handle + 4),
			-1,
			*&gm_ActiveTownIndex,
			gm_ConvertUnitsToAmount(500000, *&gm_ActiveTownIndex)
		);
	}
	else {
		cm_RequestMoveCredits(
			*(int*) (handle + 4),
			-1,
			*&gm_ActiveTownIndex,
			gm_ConvertUnitsToAmount(2000, *&gm_ActiveTownIndex)
		);
	}
	while ((*&nt_NetSyncFlags & 4) == 0) {
		main_PumpWindowMessages();
		cm_StepCommandQueue();
	}
	if (flag != 0) {
		d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7350]);
		gm_InitCityAndTradeState(*&gm_ActiveTownIndex);
	}
	sv_WaitForNetworkSync(0x24087);
	d2_ShowNetworkLoadStatus((unsigned int) txt_TextEntries[7351]);
	init_LocalData();
	sv_WaitForNetworkSync(0x24087);
	if (flag != 0) {
		gm_RestockTownMarket(*&gm_ActiveTownIndex);
		i = 0;
		p = (char*) &gm_TownTable;
		do {
			if (*p == 0) {
				break;
			}
			gm_UpdateMarketStockSlots(i);
			cm_SendRandomMarktSlotDelta(i);
			p += 0x2f4;
			i++;
		} while ((int) p < 0x868c30);
		cm_SetGameSpeedSetting(2);
	}
	d2_SuppressOverlay = 0;
	if (*&gm_SelectedMissionIndex > -1 && *&gm_SelectedMissionIndex <= 5) {
		engine = d3_CurrentContextIndex;
		session = d3_FindFreeSceneContext();
		d3_SelectSceneContext(session, 0);
		d3_LoadScene("scenes/*network.ed3", 0, 0);
		d2_ShowMissionForEntity(*(int*) (handle + 4));
		d3_ClearSceneState();
		d3_SelectSceneContext(engine, 0);
	}
	return 0;
}
