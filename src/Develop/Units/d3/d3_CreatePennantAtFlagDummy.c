#include "Develop/Units/d3/d3_object.h"
extern char g_7f4cf4[];
int _strcmpi(const char*, const char*);
void d3_TransformPoint(char*, float*, float*);
int d3_CreateSceneModelObject(void*, void*, void*, const char*);
void d3_ApplyWorldTransformToObject(void*, void*, void*);
char SelectTextureSet(void*, int, unsigned char, char);
int d3_ApplyObjectAnimation(void*, const char*, int);

/* ADDRESS: GOLD 0x005281c0 */
/* ADDRESS: GOLDTL 0x0052d860 */
/* ADDRESS: GOLDDETL 0x005161f0 */
/* ADDRESS: GOLDDE 0x00528180 */
char d3_CreatePennantAtFlagDummy(char* e, char* o)
{
	float rot[3];
	char name[16];
	float m[16];
	void* obj;

	if (_strcmpi(e, "dummy_FAHNE") != 0) {
		return 1;
	}
	rot[0] = 0;
	rot[1] = 0;
	rot[2] = 0;
	d3_TransformPoint(e, (float*) (e + 0x4c), (float*) name);
	obj = (void*) d3_CreateSceneModelObject(*(void**) (o + 0x61), name, rot, "sp_WIMPEL");
	rot[0] = 0;
	rot[1] = 3.14159274f;
	rot[2] = 0;
	d3_BuildEulerRotationMatrix(rot, m);
	d3_ApplyWorldTransformToObject(obj, name, m);
	if (*(unsigned short*) (o + 0x27) != 0xffff) {
		SelectTextureSet(
			obj,
			*(int*) ((char*) obj + 0x1cc),
			(*(char*) (*(unsigned short*) (o + 0x27) * 0x21c + (int) &g_7f4cf4) + 0x66),
			1
		);
		((D3_OBJECT*) obj)->scene_kind = 4;
	}
	d3_ApplyObjectAnimation(obj, "sonstiges\\sp_WIMPEL.baf", 1);
#if defined(REBREW_GOLD)
	*((unsigned char*) obj + 0x212) = ((*((unsigned char*) obj + 0x212) & 0xf7) | 0x44);
	*((unsigned char*) obj + 0x211) &= 0xfd;
#else
	*((unsigned char*) obj + 0x216) = ((*((unsigned char*) obj + 0x216) & 0xfd) | 0x11);
	*((unsigned char*) obj + 0x214) &= 0x7f;
#endif
	return 1;
}
