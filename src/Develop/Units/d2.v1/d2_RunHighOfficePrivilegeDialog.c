/* clang-format off */
#include <string.h>
/* clang-format on */

typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
	int x14;
	int x18;
	char pad1c[0x34];
} Query;
/* SIZE 0x50 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int amt_CheckHighOfficeEligibility(char*);
void d2_ShowModalMessageBox(int, int);
void d2_CheckActionBlocker(char*, int);
void d2_OpenTargetPicker(Query*, int, int, void*);

/* ADDRESS: GOLDDETL 0x0058f730 */
/* ADDRESS: GOLDDE 0x005a17b0 */
void d2_RunHighOfficePrivilegeDialog(void)
{
	Query q;
	int r;
	char lvl;

	r = amt_CheckHighOfficeEligibility((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (r != 1) {
		if (r == -1) {
			d2_ShowModalMessageBox((int) txt_TextEntries[TXT_ACTION_FAILED_MESSAGE], 0);
			return;
		}
		d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 8);
		return;
	}
	lvl = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].role_flags[4];
	if (lvl == 0x1e) {
		memset(&q, 0, sizeof(q));
		q.x4 = 0xc00;
		q.x10 = 6;
		q.x18 = 1;
		d2_OpenTargetPicker(&q, (int) txt_TextEntries[5758], 0, (void*) d2_RunOfficeDismissalDialog);
	}
	else if (lvl == 0x1f || lvl == 0x21) {
		d2_RunAmtChamberMenu((void*) d2_RunOfficeDiscordDialog, (int) txt_TextEntries[5740], 0);
	}
	else if (lvl == 0x20) {
		d2_RunAmtChamberMenu((void*) d2_RunOfficeFeudDialog, (int) txt_TextEntries[5750], 0);
	}
	d3_EndCameraAndUiMode();
}
