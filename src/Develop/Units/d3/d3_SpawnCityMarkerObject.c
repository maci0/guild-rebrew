typedef struct {
#if defined(REBREW_GOLD)
	char pad0[0x211];
	unsigned char flags_211;
	unsigned char flags_212;
	char pad213[0x0d];
#else
	char pad0[0x215];
	unsigned char a0 : 1;
	unsigned char a1 : 7;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 6;
	char pad217[9];
#endif
	int x220;
	int x224;
} Obj;
/* SIZE 0x228 */

extern float d3_ZeroVec4[4];
extern char str_dummy_s[9];

char* _strupr(char*);
int sprintf(char*, const char*, ...);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_TransformPoint(char* src, char* pos, float* out);
Obj* d3_CreateSceneModelObject(int, float*, float*, char*);
void d3_ApplyObjectAnimation(Obj*, char*, int);
#if defined(REBREW_GOLD)
char d3_UpdateObjectLighting(char*);
#define MARKER_FORMAT str_dummy_s
#define MARKER_MODEL "sp_STADTPUNKT_K"
#define MARKER_ANIMATION "sonstiges\\STADTPUNKT_ANM_K.baf"
#else
#define MARKER_FORMAT "dummy_%s"
#define MARKER_MODEL "sp_STADTPUNKT_K"
#define MARKER_ANIMATION "sonstiges\\STADTPUNKT_ANM_K.baf"
#endif

/* ADDRESS: GOLD 0x0059a3a0 */
/* ADDRESS: GOLDDE 0x0059a2c0 */
char* d3_SpawnCityMarkerObject(char* name)
{
	float pos[4];
	char low[0x100];
	char buf[0x100];
	char* e;
	char* d;
	char* s;
	Obj* o;

	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	pos[3] = 0.0f;
	s = name;
	d = low;
	while ((*d++ = *s++) != 0) {
	}
	_strupr(low);
	sprintf(buf, MARKER_FORMAT, low);
	e = d3_FindSceneObject(0, 0x140, 0, buf);
	if (e == 0) {
		return 0;
	}
	d3_TransformPoint(e, e + 0x4c, pos);
	o = d3_CreateSceneModelObject(0, pos, d3_ZeroVec4, MARKER_MODEL);
#if defined(REBREW_GOLD)
	o->flags_211 |= 4;
	o->x220 = 4;
	o->x224 = 1;
	o->flags_212 = (o->flags_212 & 0xf7) | 4;
	d3_UpdateObjectLighting((char*) o);
#else
	o->a0 = 1;
	o->x220 = 4;
	o->b1 = 0;
	o->x224 = 1;
	o->b0 = 1;
#endif
	d3_ApplyObjectAnimation(o, MARKER_ANIMATION, 1);
	return (char*) o;
}
