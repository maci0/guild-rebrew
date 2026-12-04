

#include <string.h>

// SIZE 0x10
#include "Develop/Units/d3/d3_object_view_tl.h"
struct vec4 {
	float x;
	float y;
	float z;
	float w;
};

extern float d3_ZeroVec4[4];

int __cdecl sprintf(char*, const char*, ...);
char* __cdecl d3_FindSceneObject(int, int, int, char*);
void __cdecl d3_TransformPoint(char*, char*, struct vec4*);
D3_OBJECT_VIEW_TL* __cdecl d3_CreateSceneModelObject(int, struct vec4*, struct vec4*, char*);
void __cdecl d3_ApplyObjectAnimation(char*, char*, int);

/* ADDRESS: GOLDDE 0x005252c0 */
char* __cdecl d3_SpawnCityMapMarker(char* name)
{
	struct vec4 v;
	char upper[0x100];
	char dummy[0x100];
	char* p;
	char* r;

	v.x = 0.0f;
	v.y = 0.0f;
	v.z = 0.0f;
	v.w = 0.0f;
	strcpy(upper, name);
	_strupr(upper);
	sprintf(dummy, "dummy_%s", upper);
	p = d3_FindSceneObject(0, 0x140, 0, dummy);
	if (p == 0) {
		return 0;
	}
	d3_TransformPoint(p, p + 0x4c, &v);
	r = d3_CreateSceneModelObject(0, &v, &(*(struct vec4*)d3_ZeroVec4), "sp_STADTPUNKT_K");
	r[0x215] |= 1;
	((D3_OBJECT_VIEW_TL*) r)->art_kopie = 4;
	r[0x216] = (r[0x216] & 0xfd) | 1;
	((D3_OBJECT_VIEW_TL*) r)->unbekannt_220.s32 = 1;
	d3_ApplyObjectAnimation(r, "sonstiges\\STADTPUNKT_ANM_K.baf", 1);
	return r;
}
