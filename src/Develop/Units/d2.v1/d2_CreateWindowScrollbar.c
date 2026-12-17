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
