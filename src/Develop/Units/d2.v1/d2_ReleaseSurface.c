#ifdef REBREW_GOLD
#include "Develop/Units/dd_vesa/dd_vesa.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void d2_UnlockSurface(void* s);

/* ADDRESS: GOLD 0x00478fb0 */
/* ADDRESS: GOLDDE 0x00478fc0 */
int d2_ReleaseSurface(char* surface)
{
	if (surface == 0) {
		return 0;
	}
	if (*(int*) (surface + 0x34) != 0) {
		d2_UnlockSurface(surface);
	}
	if (*(int*) (surface + 0x38) == 0) {
		if (*(void**) (surface + 0x1c) != 0) {
			m_FreeTracked(*(void**) (surface + 0x1c));
			*(void**) (surface + 0x1c) = 0;
		}
		if (*(void**) (surface + 0x20) != 0) {
			dd_ReleaseSurface(*(void**) (surface + 0x20));
		}
	}
	m_FreeTracked(surface);
	return 1;
}
#else
/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
typedef struct D2_SURFACE_COM D2_SURFACE_COM;
typedef struct {
	char pad0[0x8];
	int(__stdcall* release)(D2_SURFACE_COM*);
} D2_SURFACE_COM_VTBL;
/* SIZE 0xc */
struct D2_SURFACE_COM {
	D2_SURFACE_COM_VTBL* vtbl;
};

typedef struct {
	char pad0[0x20];
	D2_SURFACE_COM* f20;
	D2_SURFACE_COM* f24;
	char pad28[0x14];
	int f3c;
	int f40;
} D2_SURFACE_REC;

int d2_UnlockSurface(D2_SURFACE_REC*);

/* ADDRESS: GOLDTL 0x00475f80 */
/* ADDRESS: GOLDDETL 0x00468330 */
int d2_ReleaseSurface(D2_SURFACE_REC* o)
{
	if (o == 0) {
		return 0;
	}
	if (o->f3c != 0) {
		d2_UnlockSurface(o);
	}
	if (o->f40 == 0) {
		if (o->f24 != 0) {
			o->f24->vtbl->release(o->f24);
		}
		if (o->f20 != 0) {
			o->f20->vtbl->release(o->f20);
		}
	}
	m_FreeTracked(o);
	return 1;
}
#endif
