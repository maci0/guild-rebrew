#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/vfs.h"
extern char str_rb[3];

/* Loads the network savegame header and publishes the net slot record (GOLD). */

#include <stdio.h>
#include <string.h>

/* SIZE 0x6a */
struct NT_SESSION_INFO {
	short a;
	short b;
	short record_size;
	char player_name[0x20];
	char player_count;
	char pad;
	short server_port;
	char rest[0x40];
};

/* SIZE 0x70 */
struct NT_PUBLISHED_SESSION_SLOT {
	struct NT_SESSION_INFO info;
	int slot_state;
};

extern struct NT_SESSION_INFO nt_LocalSessionInfo;
extern struct NT_PUBLISHED_SESSION_SLOT nt_PublishedSessionSlot;

extern char ls_NetworkSavePath[];
extern char nt_IniHostName[];
extern char str_gamedata_network_s_SAV[];
extern char str_127_0_0_1[];
extern char lb_SavedPlayerFirstName[];
extern char lb_SavedPlayerLastName[];
extern int gm_ClientModeFlags;
extern unsigned char gm_PlayerCount;
extern short nt_ServerPort;
extern int lb_NetSessionFlags;
extern int lb_NetSessionDifficulty;
extern int lb_NetSessionMapOrSpeed;
extern int lb_NetSessionStartYear;

/* ADDRESS: GOLD 0x00532ae0 */
/* ADDRESS: GOLDTL 0x00539600 */
/* ADDRESS: GOLDDETL 0x00520e00 */
int ls_LoadNetworkSaveHeader(void)
{
	char saveHeader[0xfc];
	char networkSavePath[0x104];
	void* saveStream;
	unsigned int stringIndex;
	char copiedCharacter;

	if (d2_RunLoadNetworkGameDialog()) {
		sprintf(networkSavePath, str_gamedata_network_s_SAV, ls_NetworkSavePath);
		saveStream = vfs_Tfopen(networkSavePath, str_rb, vfs_RootDir);
		if (saveStream != 0) {
			ls_LoadSavegameHeader(saveStream, saveHeader);
			gm_PlayerCount = saveHeader[0x31];
			memcpy(nt_IniHostName, str_127_0_0_1, 10);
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
			nt_PublishedSessionSlot.info = nt_LocalSessionInfo;
			memset(lb_SavedPlayerFirstName, 0, 0x30);
			nt_PublishedSessionSlot.slot_state = 0x7f;
			lb_NetSessionFlags = *(int*) (saveHeader + 0x60) & 0xff;
			lb_NetSessionDifficulty = *(int*) (saveHeader + 0x6c) & 0xff;
			stringIndex = 0;
			do {
				copiedCharacter = saveHeader[0x40 + stringIndex];
				lb_SavedPlayerFirstName[stringIndex] = copiedCharacter;
				stringIndex++;
			} while (copiedCharacter != 0);
			if (*(int*) saveHeader >= 0x10054) {
				stringIndex = 0;
				do {
					copiedCharacter = saveHeader[0x50 + stringIndex];
					lb_SavedPlayerLastName[stringIndex] = copiedCharacter;
					stringIndex++;
				} while (copiedCharacter != 0);
				lb_NetSessionMapOrSpeed = *(int*) (saveHeader + 0x63) & 0xff;
				lb_NetSessionStartYear = *(int*) (saveHeader + 0x64);
			}
			CloseVfsStream(saveStream);
			return 1;
		}
	}
	return 0;
}
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
unsigned char _dpad_7e258a[374];
#elif defined(REBREW_GOLD)
unsigned char _dpad_75e74a[374];
#endif
