#include "Develop/Units/d3/d3_object.h"
#include <stdio.h>

#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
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
void __cdecl d3_DestroyEffect(char* object);
char __cdecl d3_FreeObjectLightNodes(char* obj, int id);
char __cdecl d3_VisitSceneObjectsUntilStopped(char* scene, char* node, unsigned int flags,
    char (__cdecl* cb)(char*, void*), void* ctx);

/* ADDRESS: GOLD 0x0043c7a0 */
void __cdecl d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj)
{
	char* u;
	char* p;
	char* next;
	int state;
	int saved;
	int idx;
	char msg[0x400];

	if (obj == 0) {
		return;
	}
	saved = *(int*) 0x633444;
	u = obj->f_208;
	idx = -1;
	if (*(char**) 0x5fb5b0 != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - d3_Universes) / 0x3e0;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char *) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char *) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char *) obj) + 0x1ec))(obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->f_218.s32 == 1 && obj->f_21c != 1) {
		obj->f_218.s32 = obj->f_21c;
	}
	if (*(char**) 0xfb9900 == ((char *) obj)) {
		p = *(char**) 0xfb9908;
		if (p != 0) {
			m_FreeTracked(p);
			*(void**) 0xfb9908 = 0;
		}
		*(void**) 0xfb9900 = 0;
		*(void**) 0xfb9904 = 0;
	}
	for (p = *(char**) (u + 0xa4); p != (char*) 0xfb9280; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e0) == ((char *) obj)) {
			d3_DestroyEffect(p);
		}
	}
	if (obj->f_1d0 != 0) {
		d3_FreeObjectAnimation((char *) obj);
	}
	if (obj->f_210 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->f_1ec.p != 0 && *(int*) (obj->f_1ec.p + 0x968) != 0) {
		if (*(void**) (obj->f_1ec.p + 0x960) != 0) {
			m_FreeTracked(*(void**) (obj->f_1ec.p + 0x960));
			*(void**) (obj->f_1ec.p + 0x960) = 0;
		}
		if (*(void**) (obj->f_1ec.p + 0x964) != 0) {
			m_FreeTracked(*(void**) (obj->f_1ec.p + 0x964));
			*(void**) (obj->f_1ec.p + 0x964) = 0;
		}
	}
	state = obj->f_218.s32;
	if (state == 6 || (state == 5 && obj->f_0 == 'r')) {
		d3_FreeObjectLightNodes((char *) obj, 0);
	}
	d3_VisitSceneObjectsUntilStopped(u, 0, 0x87,
	    (char (__cdecl*)(char*, void*)) d3_FreeObjectLightNodes, obj);
	if (obj->f_218.s32 == 8) {
		d3_VisitSceneObjectsUntilStopped(u, 0, 0xc0,
		    (char (__cdecl*)(char*, void*)) 0x45cd50, obj);
	}
	if (obj->f_211.u8 & 4) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) obj);
	}
	if (*(void**) (((char *) obj) + 0x1e8) != 0) {
		m_FreeTracked(*(void**) (((char *) obj) + 0x1e8));
		*(void**) (((char *) obj) + 0x1e8) = 0;
	}
	if (obj->f_1fc != 0) {
		d3_DisposeObject(obj->f_1fc);
	}
	if (obj->f_1f0.p != 0 && !(*(unsigned char*) (obj->f_1f0.p + 0x210) & 1)) {
		d3_DisposeObject(obj->f_1f0.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_20c);
	d3_CleanupObjectDrawData((D3_OBJECT*) obj);
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#else
/* Disposes a scene object and its children, switching to its universe first. */
/* ADDRESS: GOLDTL 0x004398d0 */
/* ADDRESS: GOLDDE 0x004327e0 */
void __cdecl d3_DisposeObject(D3_OBJECT_VIEW_TL* obj)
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
	u = obj->f_20c.p;
	idx = -1;
	if (((char*)d3_ActiveScene) != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - d3_Universes) / 0x3dc;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char *) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char *) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char *) obj) + 0x1ec))(obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->flags2.s32 == 1 && obj->art != 1) {
		obj->flags2.s32 = obj->art;
	}
	for (p = *(char**) (u + 0xa4); p != g_1040640; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == ((char *) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0.s32 != 0) {
		d3_FreeObjectAnimation((char *) obj);
	}
	if (obj->flags0.u8 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->flags2.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, d3_ClearMatchingAuxSlot, obj);
	}
	if (obj->zusatz_flag.u8 & 1) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (obj));
	}
	if (*(void**) (((char *) obj) + 0x1e8) != 0) {
		m_FreeTracked(*(void**) (((char *) obj) + 0x1e8));
		*(void**) (((char *) obj) + 0x1e8) = 0;
	}
	if (obj->kinder.p != 0) {
		d3_DisposeObject(obj->kinder.p);
	}
	if (obj->naechstes.p != 0 && !(*(unsigned char*) (obj->naechstes.p + 0x214) & 1)) {
		d3_DisposeObject(obj->naechstes.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_210.s32);
	d3_CleanupObjectDrawData((D3_OBJECT*) (obj));
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#endif
