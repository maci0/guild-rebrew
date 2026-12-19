#include <stdio.h>
#include <string.h>

/* SIZE 0x8 */
typedef struct {
	int id;
	int pad;
} Peer;

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_entries.h"

/* SIZE 0x7c */
typedef struct {
	int sender_entity_id;
	unsigned int save_header_crc;
	char pad[0x74];
} Hello;

extern Peer ls_NetSavePeerChecksums[8];

extern char ls_CurrentSaveTitle[];
extern char ls_SaveSlotIndex;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_empty[];

void cm_SaveGameAndWait(int, char*);
void ls_LoadSavePreview(char*);
int ls_WriteSaveHeader(void* stream, int flags);
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/Units/vfs/vfs.h"
int cm_RequestSysMessage(int, void*);
void cm_StepCommandQueue(void);
void d2_ShowStatusBanner(char*);

/* ADDRESS: GOLDDETL 0x005c55c0 */
void ls_SaveNetworkGame(char* saveName, char* saveTitle)
{
	unsigned int saveHeaderCrc;
	Hello saveHello;
	char networkSavePath[0x104];
	char saveHeader[0xfc];
	int peerIndex;
	void* saveStream;
	int receivedPeerCount;

	saveHeaderCrc = 0;
	main_LoopFlags |= 0x20000;
	for (peerIndex = 0; peerIndex < 8; peerIndex++) {
		ls_NetSavePeerChecksums[peerIndex].id = -1;
	}
	if (gm_ClientModeFlags & 4) {
		cm_SaveGameAndWait(main_LoopFlags, txt_TextEntries[7355]);
		gm_PlayerCount = 0;
		for (peerIndex = 0; peerIndex < 768; peerIndex++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[peerIndex].entity_index != 0xffff &&
				(((ENTITY_RECORD*) gm_EntitySlotTable)[peerIndex].entity_state == 6 ||
				 ((ENTITY_RECORD*) gm_EntitySlotTable)[peerIndex].entity_state == 7)) {
				gm_PlayerCount++;
			}
		}
		strcpy(ls_CurrentSaveTitle, saveTitle);
		ls_SaveSlotIndex = (*(char*) &cm_SaveRequestSlot);
		ls_LoadSavePreview("Gamedata/cities/standard.scr");
		sprintf(networkSavePath, "Gamedata\\network\\%s.SAV", saveName);
		saveStream = vfs_Tfopen(networkSavePath, "wb", vfs_RootDir);
		if (saveStream != 0) {
			ls_WriteSaveHeader(saveStream, 5);
			CloseVfsStream(saveStream);
		}
		saveStream = vfs_Tfopen(networkSavePath, "rb", vfs_RootDir);
		if (saveStream != 0) {
			ls_LoadSavegameHeader(saveStream, saveHeader);
			saveHeaderCrc = vfs_CalcCrc32((unsigned char*) saveHeader, 0x78);
			CloseVfsStream(saveStream);
		}
		memset(&saveHello, 0, sizeof(saveHello));
		saveHello.sender_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		saveHello.save_header_crc = saveHeaderCrc;
		cm_RequestSysMessage(0x10, &saveHello);
		receivedPeerCount = 0;
		while (receivedPeerCount < gm_PlayerCount) {
			receivedPeerCount = 0;
			for (peerIndex = 0; peerIndex < 8; peerIndex++) {
				if (ls_NetSavePeerChecksums[peerIndex].id != -1) {
					receivedPeerCount++;
				}
			}
			cm_StepCommandQueue();
		}
		cm_SaveGameAndWait(main_LoopFlags, txt_TextEntries[7355]);
		sprintf(networkSavePath, "Gamedata\\network\\%s.SRV", saveName);
		ls_SaveGame(networkSavePath, saveTitle, 6);
		sprintf(networkSavePath, "Gamedata\\network\\%s.SAV", saveName);
		ls_SaveGame(networkSavePath, saveTitle, 5);
		d2_ShowStatusBanner(str_empty);
	}
}
