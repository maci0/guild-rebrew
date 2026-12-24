/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/plant_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
#pragma intrinsic(memset)

/* SIZE 0xe */

typedef struct {
	int pad0;
	int f4;
	char pad8[0x180];
	char active;
	char pad189[0x93];
} ENTITY_SLOT_VIEW;
/* SIZE 0x21c */

typedef struct {
	char* name;
	int pad;
} OBJEKT_NAME_ENTRY;
/* SIZE 0x8 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
#include "Develop/Units/vfs/txt_text_ids.h"

PLANT_RECORD* plt_FindRecordByOwner(int, int);
void cm_SendCopyEntityData(char*);
void d2_SetMouseTooltip(char*);

/* ADDRESS: GOLDDETL 0x005a7c10 */
/* ADDRESS: GOLDDE 0x005b9db0 */
void d2_HandleErnten(char* building, int plant_table)
{
	PLANT_RECORD* entry;
	int i;

	if ((*(int*) &d2_HoveredSceneObject) == 0) {
		return;
	}
	entry = plt_FindRecordByOwner(plant_table, (*(int*) &d2_HoveredSceneObject));
	if (sv_SelectedPersonCount != 0) {
		if (entry == 0) {
			return;
		}
		if ((entry->f_d.c > 1 || gm_AllEntitiesControllable != 0) && io_LeftButtonClicked != 0) {
			for (i = 0; i < 768; i++) {
				if ((*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected)) {
					char msg[0xf8];

					memset(msg, 0, sizeof(msg));
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
						(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id);
					msg[4] = 0x28;
					((HE_MESSAGE_HEADER*) msg)->f_10 = 1;
					((HE_MESSAGE_HEADER*) msg)->f_14 = 0;
					msg[0x36] = 1;
					((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (building + 1);
					*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
					*(int*) (msg + 0x64) = entry->f_0;
					*(int*) (msg + 0x5c) = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id);
					*(int*) (msg + 0x58) = *(int*) (building + 1);
					cm_SendCopyEntityData(msg);
					d3snd_PlayWorkerOrderVoice();
				}
			}
			return;
		}
	}
	if (entry == 0) {
		return;
	}
	if (entry->f_d.c > 1) {
		char text[0xf8];

		sprintf(
			text,
			txt_TextEntries[143],
			((OBJEKT_NAME_ENTRY*) &txt_TextEntries[TXT_OBJEKT_NAMES])[entry->f_a.u16].name
		);
		d2_SetMouseTooltip(text);
	}
	else {
		d2_SetMouseTooltip(txt_TextEntries[142]);
	}
}
