/* SIZE 0x38 */
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef struct Rec {
	int v[14];
} Rec;

char d3_SaveObjectKeyframe(char* o, int i)
{
	if (i >= 0 && i < 7 && *(Rec**) (o + 0x1e8) != 0) {
		(*(Rec**) (o + 0x1e8))[i].v[10] = ((D3_OBJECT_VIEW_TL*) o)->lightRange.s32;
		(*(Rec**) (o + 0x1e8))[i].v[9] = ((D3_OBJECT_VIEW_TL*) o)->lightIntensity.s32;
		(*(Rec**) (o + 0x1e8))[i].v[11] = ((D3_OBJECT_VIEW_TL*) o)->lightAttenuationScale.s32;
		(*(Rec**) (o + 0x1e8))[i].v[0] = ((D3_OBJECT_VIEW_TL*) o)->positionX.s32;
		(*(Rec**) (o + 0x1e8))[i].v[1] = ((D3_OBJECT_VIEW_TL*) o)->positionY.s32;
		(*(Rec**) (o + 0x1e8))[i].v[2] = ((D3_OBJECT_VIEW_TL*) o)->positionZ.s32;
		(*(Rec**) (o + 0x1e8))[i].v[6] = ((D3_OBJECT_VIEW_TL*) o)->lightColorRed.s32;
		(*(Rec**) (o + 0x1e8))[i].v[7] = ((D3_OBJECT_VIEW_TL*) o)->lightColorGreen.s32;
		(*(Rec**) (o + 0x1e8))[i].v[8] = ((D3_OBJECT_VIEW_TL*) o)->lightColorBlue.s32;
		(*(Rec**) (o + 0x1e8))[i].v[3] = ((D3_OBJECT_VIEW_TL*) o)->rotationX.s32;
		(*(Rec**) (o + 0x1e8))[i].v[4] = ((D3_OBJECT_VIEW_TL*) o)->rotationY.s32;
		(*(Rec**) (o + 0x1e8))[i].v[5] = ((D3_OBJECT_VIEW_TL*) o)->rotationZ.s32;
	}
	return 1;
}
