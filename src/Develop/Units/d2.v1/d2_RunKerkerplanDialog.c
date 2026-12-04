#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern unsigned char g_slot_table[414720];

int __cdecl gm_QueryEntities(int container_id, int arg_count, ...);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
#define KERKERPLAN_FORM ((char*)0x62bffc)
#define KERKERPLAN_TABLE ((char*) g_slot_table)
#define KERKERPLAN_END 0x7d5f80
#else
#define KERKERPLAN_FORM "locations\\kerker\\kerkerplan"
#define KERKERPLAN_TABLE gm_EntitySlotTable
#if defined(REBREW_GOLDDE)
#define KERKERPLAN_END 0x802140
#else
#define KERKERPLAN_END 0x85a0a0
#endif
#endif
/* ADDRESS: GOLD 0x005a3b90 */
/* ADDRESS: GOLDTL 0x005aceb0 */
/* ADDRESS: GOLDDE 0x005919c0 */
void __cdecl d2_RunKerkerplanDialog(int obj)
{
	char* entry;
	int h;
	int count;
	int next;

	count = 0;
	if (gm_QueryEntities(((BUILDING_RECORD*)obj)->f_5d.s32, 1, 0, 0xba) == 0) {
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
			io_AppendText((char*) (0x19ae), count + 1, ((ENTITY_SLOT*)entry)->entity_index.u16);
			count++;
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
