#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLD 0x004790d0 */
/* ADDRESS: GOLDDE 0x004790e0 */
int d2_UnlockSurface(void* obj)
{
	if (*(int*) ((char*) obj + 0x34) == 0) {
		return 0;
	}
	if (*(void**) ((char*) obj + 0x20) != 0) {
		d3_UnlockSurface(*(void**) ((char*) obj + 0x20));
		*(int*) ((char*) obj + 0x1c) = 0;
	}
	*(int*) ((char*) obj + 0x34) = 0;
	return 1;
}
#else
typedef struct d2_UnlockSurface_com d2_UnlockSurface_com;
typedef struct {
	char pad0[0x28];
	int(__stdcall* f28)(d2_UnlockSurface_com*);
	char pad2c[0x18];
	int(__stdcall* f44)(d2_UnlockSurface_com*, int);
} d2_UnlockSurface_vtbl;
/* SIZE 0x48 */
struct d2_UnlockSurface_com {
	d2_UnlockSurface_vtbl* vtbl;
};

typedef struct {
	char pad0[0xc];
	int fc;
	int f10;
	char pad14[0x8];
	int f1c;
	d2_UnlockSurface_com* f20;
	d2_UnlockSurface_com* f24;
	char pad28[0x14];
	int f3c;
} d2_UnlockSurface_obj;

/* ADDRESS: GOLDTL 0x00476060 */
/* ADDRESS: GOLDDETL 0x00468410 */
int d2_UnlockSurface(d2_UnlockSurface_obj* o)
{
	if (o->f3c == 0) {
		return 0;
	}
	if (o->f20 != 0) {
		o->f20->vtbl->f44(o->f20, 0);
		o->f1c = 0;
		o->fc = 0;
		o->f10 = 0;
	}
	else if (o->f24 != 0) {
		o->f24->vtbl->f28(o->f24);
		o->f1c = 0;
		o->fc = 0;
		o->f10 = 0;
	}
	o->f3c = 0;
	return 1;
}
#endif
