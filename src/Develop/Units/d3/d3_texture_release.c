#ifdef REBREW_GOLD
/* clang-format off */
#include "Develop/Units/d3/client_scene_resources.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0045cc80 */
/* ADDRESS: GOLDDE 0x0045cc90 */
void d3_ReleaseMeshSlotTextures(int* holder)
{
	int* p;

	if (*holder == 0) {
		return;
	}
	p = (int*) holder[2];
	if (p != 0) {
		p[1] = 0;
		p[0] = 0;
		p[3] = 0;
	}
	d3_ReleaseTexture((SCENE_RESOURCE*) *holder);
	holder[0] = 0;
	holder[2] = 0;
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
typedef struct IUnk IUnk;
typedef struct IUnkVtbl {
	long(__stdcall* QueryInterface)(IUnk*, void*, void**);
	unsigned long(__stdcall* AddRef)(IUnk*);
	unsigned long(__stdcall* Release)(IUnk*);
} IUnkVtbl;
struct IUnk {
	IUnkVtbl* v;
};

extern unsigned long d3_LastReleaseRefCount;

typedef int(__stdcall* Fn1)(void* self);

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00456b10 */
/* ADDRESS: GOLDDETL 0x0044c2d0 */
void d3_ReleaseMeshSlotTextures(char* s)
{
	int* p;

	if (*(int*) s != 0) {
		p = *(int**) (s + 0xc);
		if (p != 0) {
			p[1] = 0;
			p[0] = 0;
			p[3] = 0;
		}
		d3_ReleaseTexture(*(int*) s);
		*(int*) s = 0;
		*(int**) (s + 0xc) = 0;
	}
	if (*(IUnk**) (s + 0x80) != 0) {
		d3_LastReleaseRefCount = (*(IUnk**) (s + 0x80))->v->Release(*(IUnk**) (s + 0x80));
		*(IUnk**) (s + 0x80) = 0;
	}
	if (*(IUnk**) (s + 0x84) != 0) {
		d3_LastReleaseRefCount = (*(IUnk**) (s + 0x84))->v->Release(*(IUnk**) (s + 0x84));
		*(IUnk**) (s + 0x84) = 0;
	}
	*(int*) (s + 0x8c) = 0;
	*(int*) (s + 0x88) = 0;
}

/* ADDRESS: GOLDTL 0x00456c10 */
/* ADDRESS: GOLDDETL 0x0044c3d0 */
void d3_ReleaseAllShadowTextures(void)
{
	unsigned int i;
	unsigned int s;

	for (i = 0, s = d3_ShadowTextureSize; s <= d3_ShadowMaxTextureSize && i <= 2; i++, s += s) {
		if (d3_ShadowRenderToSurfaces[i] != 0) {
			(*(int*) &d3_LastReleaseRefCount) =
				((Fn1) ((void**) *d3_ShadowRenderToSurfaces[i])[2])(d3_ShadowRenderToSurfaces[i]);
			d3_ShadowRenderToSurfaces[i] = 0;
		}
	}
}
#endif
