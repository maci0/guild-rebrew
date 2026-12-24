/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void* gm_SearchTable67(int id);
void io_FormatTextBuffer(char* buf, int id, void* a3, int a4);
ENTITY_SLOT* gm_LookupEntityRecordById(int a1);
void he_SendCmdMessage(int* a1, char* a2, char* text, char* extra);

#include "Develop/Units/vfs/txt_text_ids.h"
extern char str_empty[];

/* ADDRESS: GOLDTL 0x004e32c0 */
/* ADDRESS: GOLDDETL 0x004cfcd0 */
/* ADDRESS: GOLDDE 0x004e19a0 */
/* ADDRESS: GOLD 0x004e19a0 */
int cut_BroadcastCutsceneNotice(char* cutscene)
{
	char buf[0x200];
	void* info;
	ENTITY_SLOT* player;
	int i;

	info = gm_SearchTable67(*(int*) (cutscene + 0x7c));
	if (info == 0) {
		return 0;
	}
	io_FormatTextBuffer(buf, 0x3fd9, info, *(int*) (cutscene + 0x80));
	if ((gm_ClientModeFlags & 4)) {
		strcat(buf, txt_TextEntries[4544]);
	}
	else {
		strcat(buf, txt_TextEntries[4543]);
	}
	for (i = 0; i < *(unsigned char*) (cutscene + 0x30); i++) {
		player = gm_LookupEntityRecordById(*(int*) (cutscene + 0x34 + i * 4));
		if (player != 0 && (player->entity_state.u8 == 6 || player->entity_state.u8 == 7)) {
			he_SendCmdMessage((int*) player, cutscene, buf, str_empty);
		}
	}
	return 1;
}
