#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"

/* Loads the network savegame header and publishes the net slot record (GOLD). */

#include <stdio.h>
#include <string.h>

extern struct NT_SESSION_INFO nt_LocalSessionInfo;

extern char nt_IniHostName[];
extern int gm_ClientModeFlags;
extern unsigned char gm_PlayerCount;
extern short nt_ServerPort;

/* ADDRESS: GOLD 0x00532ae0 */
/* ADDRESS: GOLDTL 0x00539600 */
/* ADDRESS: GOLDDETL 0x00520e00 */
/* ADDRESS: GOLDDE 0x00532a70 */
int ls_LoadNetworkSaveHeader(void)
{
	char saveHeader[0xfc];
	char networkSavePath[0x104];
	void* saveStream;
	unsigned int stringIndex;
	char copiedCharacter;

	if (d2_RunLoadNetworkGameDialog()) {
		sprintf(networkSavePath, "gamedata/network/%s.SAV", ls_NetworkSavePath);
		saveStream = vfs_Tfopen(networkSavePath, "rb", vfs_RootDir);
		if (saveStream != 0) {
			ls_LoadSavegameHeader(saveStream, saveHeader);
			gm_PlayerCount = saveHeader[0x31];
			memcpy(nt_IniHostName, "127.0.0.1", 10);
			gm_ClientModeFlags |= 0x50;
			nt_LocalSessionInfo.player_count = gm_PlayerCount;
			nt_LocalSessionInfo.record_size = 0x6a;
			nt_LocalSessionInfo.a = 1;
			nt_LocalSessionInfo.b = 4;
			nt_LocalSessionInfo.server_port = nt_ServerPort;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[5 + stringIndex];
				nt_LocalSessionInfo.player_name[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			stringIndex = 0;
			do {
				copiedCharacter = ls_NetworkSavePath[stringIndex];
				nt_LocalSessionInfo.rest[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			memcpy(nt_LocalSessionInfo.rest + 0x20, saveHeader + 0x78, 0x20);
			d2_BrowserSelectedHost.info = nt_LocalSessionInfo;
			memset(&lb_SavedPlayerConfig, 0, sizeof(lb_SavedPlayerConfig));
			d2_BrowserSelectedHost.slot_state = 0x7f;
			lb_SavedPlayerConfig.flags = *(int*) (saveHeader + 0x60) & 0xff;
			lb_SavedPlayerConfig.difficulty = *(int*) (saveHeader + 0x6c) & 0xff;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[0x40 + stringIndex];
				lb_SavedPlayerConfig.first_name[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			if (*(int*) saveHeader >= 0x10054) {
				stringIndex = 0;
				do {
					copiedCharacter = saveHeader[0x50 + stringIndex];
					lb_SavedPlayerConfig.last_name[stringIndex] = copiedCharacter;
					stringIndex++;
				} while (copiedCharacter != 0);
				lb_SavedPlayerConfig.map_or_speed = *(int*) (saveHeader + 0x63) & 0xff;
				lb_SavedPlayerConfig.start_year = *(int*) (saveHeader + 0x64);
			}
			CloseVfsStream(saveStream);
			return 1;
		}
	}
	return 0;
}
