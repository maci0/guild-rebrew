/* clang-format off */
#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int d2_GetBankEntry(int, int);

typedef struct {
	char pad_00[0xc];
	int f0c;
	int f10;
	int f14;
	char pad_18[0x74];
	int f8c;
	int f90;
	int f94;
	char pad_98[4];
	int f9c;
	char pad_a0[0x254];
} SLIDER_THUMB_DEF;
/* SIZE 0x2f4 */
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00467870 */
int d2_ComputeSliderThumbPos(int idx, int* out1, int* out2)
{
	int e;
	D2_SHAPE_ENTRY* lo;
	D2_SHAPE_ENTRY* hi;
	int d;
	int q;
	int v;
	int r;

	e = *(int*) (&((D2_CONTROL_TL*) d2_Controls)[idx].data);
	lo = (D2_SHAPE_ENTRY*) d2_GetBankEntry(e, 0);
	d2_GetBankEntry(e, 1);
	hi = (D2_SHAPE_ENTRY*) d2_GetBankEntry(e, 3);
	d = ((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_094 -
		((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_090;
	q = ((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_08c -
		((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_090;
	v = ((float) ((D2_CONTROL_TL*) d2_Controls)[idx].payload.fields.value_09c / d * q);
	r = v - (((unsigned short) hi->f_2.s16) >> 1) + (unsigned short) lo->f_2.s16 +
		((D2_CONTROL_TL*) d2_Controls)[idx].x;
	*out1 = r;
	*out2 = ((D2_CONTROL_TL*) d2_Controls)[idx].y;
	return 1;
}
