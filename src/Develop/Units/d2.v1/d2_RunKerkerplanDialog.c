#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned char g_slot_table[];

int gm_QueryEntities(int container_id, int arg_count, ...);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

extern unsigned char g_entity_base[];
#define KERKERPLAN_END ((int) g_entity_base)
#if defined(REBREW_GOLD)
#define KERKERPLAN_FORM ((char*) "locations\\kerker\\kerkerplan")
#define KERKERPLAN_TABLE ((char*) g_slot_table)
#else
#define KERKERPLAN_FORM "locations\\kerker\\kerkerplan"
#define KERKERPLAN_TABLE gm_EntitySlotTable
#endif
/* ADDRESS: GOLDTL 0x005aceb0 */
/* ADDRESS: GOLDDETL 0x005919c0 */
/* ADDRESS: GOLD 0x005a3b90 */
/* ADDRESS: GOLDDE 0x005a3a40 */
void d2_RunKerkerplanDialog(int obj)
{
	char* entry;
	int h;
	int count;

	count = 0;
	if (gm_QueryEntities(((BUILDING_RECORD*) obj)->object_list_head.s32, 1, 0, 0xba) == 0) {
		return;
	}
	h = d2_LoadForm(0, 0, KERKERPLAN_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x19ad));
	d2_SetForm(h, 1);
	entry = KERKERPLAN_TABLE;
	do {
		if (gm_IsActiveWithoutThievesGuild(entry) != 0) {
			io_AppendText((char*) (0x19ae), count++ + 1, ((ENTITY_SLOT*) entry)->entity_index.u16);
		}
		entry += 0x21c;
	} while ((int) entry < KERKERPLAN_END);
	if (count == 0) {
		io_AppendText((char*) (0x19af));
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunKerkerplanDialog, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(h);
}
