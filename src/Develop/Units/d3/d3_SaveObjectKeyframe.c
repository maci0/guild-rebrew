

// SIZE 0x38
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef struct Rec {
	int v[14];
} Rec;

char __cdecl d3_SaveObjectKeyframe(char* o, int i)
{
	if (i >= 0 && i < 7 && *(Rec**) (o + 0x1e8) != 0) {
		(*(Rec**) (o + 0x1e8))[i].v[10] = ((D3_OBJECT_VIEW_TL*) o)->f_90.s32;
		(*(Rec**) (o + 0x1e8))[i].v[9] = ((D3_OBJECT_VIEW_TL*) o)->f_94.s32;
		(*(Rec**) (o + 0x1e8))[i].v[11] = ((D3_OBJECT_VIEW_TL*) o)->f_98.s32;
		(*(Rec**) (o + 0x1e8))[i].v[0] = ((D3_OBJECT_VIEW_TL*) o)->f_4c.s32;
		(*(Rec**) (o + 0x1e8))[i].v[1] = ((D3_OBJECT_VIEW_TL*) o)->f_50.s32;
		(*(Rec**) (o + 0x1e8))[i].v[2] = ((D3_OBJECT_VIEW_TL*) o)->f_54.s32;
		(*(Rec**) (o + 0x1e8))[i].v[6] = ((D3_OBJECT_VIEW_TL*) o)->f_5c.s32;
		(*(Rec**) (o + 0x1e8))[i].v[7] = ((D3_OBJECT_VIEW_TL*) o)->f_60.s32;
		(*(Rec**) (o + 0x1e8))[i].v[8] = ((D3_OBJECT_VIEW_TL*) o)->f_64.s32;
		(*(Rec**) (o + 0x1e8))[i].v[3] = ((D3_OBJECT_VIEW_TL*) o)->f_84.s32;
		(*(Rec**) (o + 0x1e8))[i].v[4] = ((D3_OBJECT_VIEW_TL*) o)->f_88.s32;
		(*(Rec**) (o + 0x1e8))[i].v[5] = ((D3_OBJECT_VIEW_TL*) o)->f_8c.s32;
	}
	return 1;
}
