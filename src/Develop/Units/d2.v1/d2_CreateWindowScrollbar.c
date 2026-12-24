#ifdef REBREW_GOLD
/* SIZE 0x3c4 */
/* clang-format off */
#include "Develop/Units/d2.v1/gold_window.h"
/* clang-format on */

/* SIZE 0x3c4 */

/* SIZE 0x2ec */
typedef struct {
	char pad0[0x14];
	short f14;
	char pad16[0x4c - 0x16];
	int f4c;
	char pad50[0x5c - 0x50];
	int f5c;
	char pad60[0x74 - 0x60];
	short f74;
	char pad76[0x1c0 - 0x76];
	int f1c0;
	char pad1c4[0x1e0 - 0x1c4];
	int f1e0;
	char pad1e4[0x2ec - 0x1e4];
} Ent;

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern char str_empty[];

int d2_AddElementToWindow(int x, int y, int kind, int owner);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x0052e860 */
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3)
{
	GOLD_GUI_WINDOW* s;

	s = &d2_Windows[other];
	*id1 = d2_AddElementToWindow(x, y, 3, owner);
	d2_Windows[owner].child[0] = *id1;
	((Ent*) d2_Controls)[*id1].f4c = 1;
	((Ent*) d2_Controls)[*id1].f1c0 = 3;
	*id2 = d2_AddElementToWindow(x, y + 0x2a, 4, owner);
	d2_Windows[owner].child[1] = *id2;
	((Ent*) d2_Controls)[*id2].f4c = 1;
	((Ent*) d2_Controls)[*id2].f1c0 = 3;
	((Ent*) d2_Controls)[*id2].f1e0 = other;
	((Ent*) d2_Controls)[*id1].f1e0 = other;
	*id3 = d2_ShowTxt(x - 0x13, y + 0x19, str_empty, owner);
	d2_Windows[owner].child[2] = *id3;
	((Ent*) d2_Controls)[*id3].f74 = 0x54;
	((Ent*) d2_Controls)[*id3].f5c = 1;
	((Ent*) d2_Controls)[*id3].f14 = 0x30;
	s->scroll = 0;
	s->step = arg5;
	return 1;
}
#else
/* SIZE 0x3cc */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1c[0x5c - 0x1c];
	int f5c;
	char pad60[0x6c - 0x60];
	int f6c;
	char pad70[0x84 - 0x70];
	int f84;
	char pad88[0x1d0 - 0x88];
	int f1d0;
	char pad1d4[0x1f0 - 0x1d4];
	int f1f0;
	char pad1f4[0x2f4 - 0x1f4];
} Ent;

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
extern char str_empty[];

int d2_AddElementToWindow(int x, int y, int kind, int owner);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0051c830 */
int d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5, int* id2, int* id1, int* id3)
{
	D2_WIN* s;

	s = &((D2_WIN*) d2_Windows)[other];
	*id1 = d2_AddElementToWindow(x, y, 3, owner);
	*(int*) &((D2_WIN*) d2_Windows)[owner].pad3a8[0x10] = *id1;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id1].value_05c) = 1;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id1].flags_1d0) = 3;
	*id2 = d2_AddElementToWindow(x, y + 0x2a, 4, owner);
	*(int*) &((D2_WIN*) d2_Windows)[owner].pad3a8[0x14] = *id2;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id2].value_05c) = 1;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id2].flags_1d0) = 3;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id2].value_1f0) = other;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id1].value_1f0) = other;
	*id3 = d2_ShowTxt(x - 0x13, y + 0x19, str_empty, owner);
	*(int*) &((D2_WIN*) d2_Windows)[owner].pad3a8[0x18] = *id3;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id3].font) = 0x54;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id3].value_06c) = 1;
	(*&((D2_CONTROL_TL*) d2_Controls)[*id3].width) = 0x30;
	*(int*) &s->pad3c[0x21c] = 0;
	*(int*) &s->pad3c[0x238] = arg5;
	return 1;
}
#endif
