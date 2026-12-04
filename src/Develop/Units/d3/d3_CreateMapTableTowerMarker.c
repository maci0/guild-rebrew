

// SIZE 0x10
#include "Develop/Units/d3/d3_object_view_tl.h"
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

D3_OBJECT_VIEW_TL* __cdecl d3_FindSceneObject(int, int, int, char*);
D3_OBJECT_VIEW_TL* __cdecl d3_CreateSceneModelObject(int, struct vec4*, char*, char*);
void __cdecl d3_ApplyObjectAnimation(char*, char*, int);

char* __cdecl d3_CreateMapTableTowerMarker(float tx, float tz)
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

		dx = q->f_4c.f32 - p->f_4c.f32;
		dz = q->f_54.f32 - p->f_54.f32;
		v.x = 0.0f;
		v.y = 0.0f;
		v.z = 0.0f;
		v.w = 0.0f;
		v.x = p->f_4c.f32;
		v.y = p->f_50.f32;
		pz = p->f_54.f32;
		v.x = (v.x + tx * (1.0f / 700.0f) * dx);
		v.z = (tz * (1.0f / 750.0f) * dz + pz);
	}
	r = d3_CreateSceneModelObject(0, &v, ((char *) p) + 0x84, "sp_STADTTURM");
	r[0x215] |= 1;
	((D3_OBJECT_VIEW_TL*) r)->art_kopie = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->unbekannt_220.s32 = 1;
	d3_ApplyObjectAnimation(r, "sonstiges\\wimpel_STADTTURM.baf", 1);
	return r;
}
