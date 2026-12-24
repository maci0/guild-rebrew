#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include "Develop/Units/d3/object_kinds.h"

#include <stdio.h>
typedef void (*dispose_fn_4398d0)(char* obj);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d3_SceneResourceCount;
extern void* d3_SceneResourceTable;
extern char d3_Universes[];
extern char g_fb9900[];

void d3_SelectSceneContext(int a, int b);
void d3_FreeObjectAnimation(char* obj);
void d3_ClearMatchingAuxSlot(void);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void (*cb)(void), char* obj);
#endif

void d3snd_StopSourceVoiceSafe(int a);

#if defined(REBREW_GOLD)
char d3_FreeObjectLightNodes(char* obj, int id);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx);

/* ADDRESS: GOLD 0x0043c7a0 */
/* ADDRESS: GOLDDE 0x0043c7a0 */
void d3_DisposeObject(D3_OBJECT_VIEW_GOLD* obj)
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
	saved = d3_CurrentContextIndex;
	u = obj->f_208;
	idx = -1;
	if (*(char**) &d3_ActiveScene != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - d3_Universes) / 0x3e0;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char*) obj) + 0x1ec))((char*) obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->f_218.s32 == 1 && obj->f_21c != 1) {
		obj->f_218.s32 = obj->f_21c;
	}
	if (*(char**) g_fb9900 == ((char*) obj)) {
		p = *(char**) &d3_SceneResourceTable;
		if (p != 0) {
			m_FreeTracked(p);
			d3_SceneResourceTable = 0;
		}
		*(void**) g_fb9900 = 0;
		*(void**) &d3_SceneResourceCount = 0;
	}
	for (p = *(char**) (u + 0xa4); p != (char*) d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e0) == ((char*) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0 != 0) {
		d3_FreeObjectAnimation((char*) obj);
	}
	if (obj->f_210.u8 & 2) {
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
		d3_FreeObjectLightNodes((char*) obj, 0);
	}
	d3_VisitSceneObjects(u, 0, 0x87, (char (*)(char*, void*)) d3_FreeObjectLightNodes, obj);
	if (obj->f_218.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, (char (*)(char*, void*)) d3_ClearMatchingAuxSlot, obj);
	}
	if (obj->f_211.u8 & 4) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) obj);
	}
	if (obj->f_1e8.vp != 0) {
		m_FreeTracked(obj->f_1e8.vp);
		obj->f_1e8.vp = 0;
	}
	if (obj->f_1fc.p != 0) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) obj->f_1fc.p);
	}
	if (obj->f_1f0.p != 0 && !(*(unsigned char*) (obj->f_1f0.p + 0x210) & 1)) {
		d3_DisposeObject((D3_OBJECT_VIEW_GOLD*) obj->f_1f0.p);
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
/* ADDRESS: GOLDDETL 0x004327e0 */
void d3_DisposeObject(D3_OBJECT_VIEW_TL* obj)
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
	if (((char*) d3_ActiveScene) != u) {
		sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
		idx = (unsigned int) (u - d3_Universes) / 0x3dc;
		d3_SelectSceneContext(idx, 1);
	}
	if (*(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0 && **(dispose_fn_4398d0**) (((char*) obj) + 0x1ec) != 0) {
		(**(dispose_fn_4398d0**) (((char*) obj) + 0x1ec))((char*) obj);
	}
	if (obj->f_1d4.vp != 0) {
		m_FreeTracked(obj->f_1d4.vp);
		obj->f_1d4.vp = 0;
	}
	if (obj->flags2.s32 == 1 && obj->art != d3_OBJECT_HIDDEN) {
		obj->flags2.s32 = obj->art;
	}
	for (p = *(char**) (u + 0xa4); p != d3_SceneRenderListTailSentinel; p = next) {
		next = *(char**) (p + 0x314);
		if (*(char**) (p + 0x2e4) == ((char*) obj)) {
			d3_FreeMeshObject(p);
		}
	}
	if (obj->f_1d0.s32 != 0) {
		d3_FreeObjectAnimation((char*) obj);
	}
	if (obj->flags0.u8 & 2) {
		d3_RemoveObjectFromList((D3_OBJECT*) obj);
	}
	if (obj->flags2.s32 == 8) {
		d3_VisitSceneObjects(u, 0, 0xc0, d3_ClearMatchingAuxSlot, (char*) obj);
	}
	if (obj->zusatz_flag.u8 & 1) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (obj));
	}
	if (obj->f_1e8.vp != 0) {
		m_FreeTracked(obj->f_1e8.vp);
		obj->f_1e8.vp = 0;
	}
	if (obj->kinder.p != 0) {
		d3_DisposeObject((D3_OBJECT_VIEW_TL*) obj->kinder.p);
	}
	if (obj->naechstes.p != 0 && !(*(unsigned char*) (obj->naechstes.p + 0x214) & 1)) {
		d3_DisposeObject((D3_OBJECT_VIEW_TL*) obj->naechstes.p);
	}
	d3snd_StopSourceVoiceSafe(obj->f_210.s32);
	d3_CleanupObjectDrawData((D3_OBJECT*) (obj));
	m_FreeTracked(obj);
	if (idx != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
#endif
