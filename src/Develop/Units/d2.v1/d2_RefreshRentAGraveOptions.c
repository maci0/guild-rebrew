#include "Develop/DieGildeAddOn/game/object_prototype.h"

// SIZE 0x2f4
struct gadget {
	char pad0[0x38];
	int focus;
	int hot;
	char pad40[0x1c];
	int visible;
	char pad60[0x170];
	int mode;
	char pad1d4[0x11c];
	char* image;
};

// SIZE 0x41
struct icon {
	char pad[0x41];
};

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char* lpObjektePROT;
extern int d2_GraveSlotIconIds[4];
extern int d2_GraveSlotObjektIds[4];
extern int d2_CurrentWindowId;
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
#if defined(REBREW_GOLD)
int __cdecl d2_AddElementToWindow(short, short, int, int);
#else
int __cdecl d2_AddElementToWindow(int, int, int, int);
#endif
void __cdecl d2_SetElementEnabled(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x28];
	int value_038;
	int value_03c;
	char pad30[0x4c - 0x30];
	int value_05c;
	char pad50[0x1c0 - 0x50];
	int flags_1d0;
	char pad1c4[0x2e8 - 0x1c4];
	void *associated_object;
} D2_CONTROL_TL;
#endif
/* ADDRESS: GOLDDE 0x005721b0 */
void __cdecl d2_RefreshRentAGraveOptions(char* a, int dlg, int mode, int* ids, int* sel)
{
	char* s;
	int i;

	s = *(char**) (a + 0x65);
	d2_SetForm(dlg, mode);
	io_AppendText((char*) ((int) str_dollar_C));
	for (i = 0; i < 4; i++) {
		ids[i] = d2_AddElementToWindow(6 + i * 0x6c, 0, d2_GraveSlotIconIds[i], d2_CurrentWindowId);
		((D2_CONTROL_TL*) d2_Controls)[ids[i]].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[ids[i]].flags_1d0 = 3;
		((D2_CONTROL_TL*) d2_Controls)[ids[i]].associated_object = (char*) &((OBJECT_PROTOTYPE*)lpObjektePROT)[d2_GraveSlotObjektIds[i]];
	}
	d2_SetElementEnabled(ids[1], (unsigned char) s[0x19]);
	d2_SetElementEnabled(ids[2], (unsigned char) s[0x1a]);
	d2_SetElementEnabled(ids[3], (unsigned char) s[0x1b]);
	if (*sel == 3 && s[0x1b] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[ids[3]].value_03c = 1;
	} else if (*sel == 2 && s[0x1a] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[ids[2]].value_03c = 1;
	} else if (*sel == 1 && s[0x19] == 1) {
		((D2_CONTROL_TL*) d2_Controls)[ids[1]].value_03c = 1;
	} else {
		((D2_CONTROL_TL*) d2_Controls)[ids[0]].value_03c = 1;
		*sel = 0;
	}
	((D2_CONTROL_TL*) d2_Controls)[ids[*sel]].value_038 = 1;
}
