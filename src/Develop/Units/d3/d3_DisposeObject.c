#include "Develop/Units/d3/d3_object.h"
#include <stdio.h>

typedef void (__cdecl* dispose_fn_4398d0)(char* obj);

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ActiveScene;
extern char d3_Universes[];

void __cdecl d3_SelectSceneContext(int a, int b);
void __cdecl m_FreeTracked(void* p);
void __cdecl d3_FreeMeshObject(char* p);
void __cdecl d3_FreeObjectAnimation(char* obj);
void __cdecl d3_ClearMatchingAuxSlot(void);
void __cdecl d3_VisitSceneObjects(char* u, int b, int c, void (__cdecl* cb)(void), char* obj);

void __cdecl d3snd_StopSourceVoiceSafe(int a);



#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043c7a0 */
int __cdecl d3_DisposeObject(void)
{
	/* stub */
	return 0;
}
#else
/* Disposes a scene object and its children, switching to its universe first. */
/* ADDRESS: GOLDTL 0x004398d0 */
/* ADDRESS: GOLDDE 0x004327e0 */
void __cdecl d3_DisposeObject(char* obj)
{
	char* u;
	char* p;
	char* next;
	int saved;
	int idx;
	char msg[0x400];

	if (obj == 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	u = *(char**) (obj + 0x20c);
	idx = -1;
	if (((char*)d3_ActiveScene) != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - d3_Universes) / 0x3dc;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (obj + 0x1ec) != 0 && **(dispose_fn_4398d0**) (obj + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (obj + 0x1ec))(obj);
	}
	if (*(void**) (obj + 0x1d4) != 0) {
		m_FreeTracked(*(void**) (obj + 0x1d4));
		*(void**) (obj + 0x1d4) = 0;
	}
	if (*(int*) (obj + 0x218) == 1 && *(int*) (obj + 0x21c) != 1) {
		*(int*) (obj + 0x218) = *(int*) (obj + 0x21c);
	}
	for (p = *(char**) (u + 0xa4); p != g_1040640; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == obj) {
			d3_FreeMeshObject(p);
		}
	}
	if (*(int*) (obj + 0x1d0) != 0) {
		d3_FreeObjectAnimation(obj);
	}
	if (*(unsigned char*) (obj + 0x214) & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (*(int*) (obj + 0x218) == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, d3_ClearMatchingAuxSlot, obj);
	}
	if (*(unsigned char*) (obj + 0x215) & 1) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (obj));
	}
	if (*(void**) (obj + 0x1e8) != 0) {
		m_FreeTracked(*(void**) (obj + 0x1e8));
		*(void**) (obj + 0x1e8) = 0;
	}
	if (*(char**) (obj + 0x200) != 0) {
		d3_DisposeObject(*(char**) (obj + 0x200));
	}
	if (*(char**) (obj + 0x1f4) != 0 && !(*(unsigned char*) (*(char**) (obj + 0x1f4) + 0x214) & 1)) {
		d3_DisposeObject(*(char**) (obj + 0x1f4));
	}
	d3snd_StopSourceVoiceSafe(*(int*) (obj + 0x210));
	d3_CleanupObjectDrawData((D3_OBJECT*) (obj));
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#endif
