typedef struct Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} Slot;
/* SIZE 0x2f4 */
#include "Develop/Units/d2.v1/d2_window_view.h"












/* SIZE 0x3cc */
#include "Develop/client_types.h"
typedef D2_FORM_RECORD Obj;
/* SIZE 0x2bc */

#include "Develop/Units/d2.v1/d2_gui.h"

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x00472100 */
char* d2_GetFieldData(int slot_idx, int win_idx)
{
	D2_WIN* w;
	D2_CONTROL_TL* s;

	w = &((D2_WIN*)d2_Windows)[d2_Forms[d2_CurrentFormIndex].wins[win_idx]];
	if (slot_idx > w->count) {
		return 0;
	}
	s = &((D2_CONTROL_TL*)d2_Controls)[w->children[slot_idx]];
	if (s->kind == 0x41) {
		return *(char**)&s->data;
	}
	return 0;
}
