#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	char p0[0x18];
	float a;
	float b;
	float c;
	float d;
	float e;
	char p2c[0xc];
} Slot;

typedef struct {
	char p0[0x1e8];
	Slot* slots;
	char p1ec[0x2c];
	int kind;
} Obj;

extern char d3_ObjectHasActiveSlotFound;

char __cdecl d3_CheckObjectHasActiveSlot(void* p, int arg);
void __cdecl d3_VisitSceneObjects(int list, int a, int mask, char(__cdecl* fn)(void*, int), int arg);

/* ADDRESS: GOLDTL 0x004462b0 */
char __cdecl d3_CheckObjectHasActiveSlot(Obj* o, int i)
{
	Slot* s;

	switch (o->kind) {
	case 5:
	case 6:
		s = o->slots;
		if (s[i].a > 0.0f || s[i].b != 0.0f || s[i].c != 0.0f) {
			if (s[i].d > 0.0f || s[i].e > 0.0f) {
				d3_ObjectHasActiveSlotFound = 1;
				return 0;
			}
		}
		break;
	case 7:
		s = o->slots;
		if (s[i].a > 0.0f || s[i].b != 0.0f || s[i].c != 0.0f) {
			if (s[i].d > 0.0f) {
				d3_ObjectHasActiveSlotFound = 1;
				return 0;
			}
		}
		break;
	case 8:
		return 1;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004463b0 */
char __cdecl d3_HasAnySceneObjectSlot(unsigned int n)
{
	d3_ObjectHasActiveSlotFound = 0;
	if (n < 7) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1e, d3_CheckObjectHasActiveSlot, n);
		return d3_ObjectHasActiveSlotFound;
	}
	return 0;
}
