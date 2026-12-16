/* SIZE 0x10 */
#include "Develop/Units/d3/d3_object_view_tl.h"
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
char* d3_CreateSceneModelObject(int, struct vec4*, char*, char*);
void d3_ApplyObjectAnimation(char*, char*, int);

char* d3_CreateMapTableTowerMarker(float tx, float tz)
{
	struct vec4 v;
	D3_OBJECT_VIEW_TL* p;
	D3_OBJECT_VIEW_TL* q;
	char* r;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	p = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_LINKS_OBEN");
	q = (D3_OBJECT_VIEW_TL*) d3_FindSceneObject(0, 0x140, 0, "dummy_Kartentisch_RECHTS_UNTEN");
	if (p == 0 || q == 0) {
		return 0;
	}
	{
		double dx;
		double dz;
		double pz;

		dx = q->positionX.f32 - p->positionX.f32;
		dz = q->positionZ.f32 - p->positionZ.f32;
		v.x = 0.0f;
		v.y = 0.0f;
		v.z = 0.0f;
		v.w = 0.0f;
		v.x = p->positionX.f32;
		v.y = p->positionY.f32;
		pz = p->positionZ.f32;
		v.x = (v.x + tx * (1.0f / 700.0f) * dx);
		v.z = (tz * (1.0f / 750.0f) * dz + pz);
	}
	r = d3_CreateSceneModelObject(0, &v, ((char*) p) + 0x84, "sp_STADTTURM");
	r[0x215] |= 1;
	((D3_OBJECT_VIEW_TL*) r)->scene_kind = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->pick_mask.s32 = 1;
	d3_ApplyObjectAnimation(r, "sonstiges\\wimpel_STADTTURM.baf", 1);
	return r;
}
