#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
#include "Develop/Units/d3/object_kinds.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
char __cdecl d3_FreeObjectLightNodes(char*, int);
char __cdecl d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (__cdecl*)(char*, void*), void*);

/* ADDRESS: GOLD 0x0043c670 */
void __cdecl d3_CleanupObjectResources(D3_OBJECT_VIEW_GOLD* o)
{
    char* scene;

    if (o == 0) {
        return;
    }
    scene = o->f_208;
    if (*(char**)0xfb9900 == ((char *) o)) {
        if (*(void**)0xfb9908 != 0) {
            m_FreeTracked(*(void**)0xfb9908);
            *(void**)0xfb9908 = 0;
        }
        *(char**)0xfb9900 = 0;
        *(int*)0xfb9904 = 0;
    }
    if (o->f_218.s32 == 1 && o->f_21c != 1) {
        o->f_218.s32 = o->f_21c;
    }
    if (o->f_1ec.p != 0 && *(int*)(o->f_1ec.p + 0x968) != 0) {
        if (*(void**)(o->f_1ec.p + 0x960) != 0) {
            m_FreeTracked(*(void**)(o->f_1ec.p + 0x960));
            *(void**)(o->f_1ec.p + 0x960) = 0;
        }
        if (*(void**)(o->f_1ec.p + 0x964) != 0) {
            m_FreeTracked(*(void**)(o->f_1ec.p + 0x964));
            *(void**)(o->f_1ec.p + 0x964) = 0;
        }
    }
    if (o->f_218.s32 == 6 || (o->f_218.s32 == 5 && o->f_0 == 'r')) {
        d3_FreeObjectLightNodes((char *) o, 0);
    }
    d3_VisitSceneObjectsUntilStopped(scene, 0, 7,
        (char (__cdecl*)(char*, void*))d3_FreeObjectLightNodes, o);
    if (o->f_218.s32 == 8) {
        d3_VisitSceneObjectsUntilStopped(scene, 0, 0x40, (char (__cdecl*)(char*, void*))0x45cd50, o);
    }
    if ((o->f_211.c & 4) != 0) {
        d3_CleanupObjectAuxSlots((D3_OBJECT*)o);
    }
    d3_CleanupObjectDrawData((D3_OBJECT*)o);
}
#else
#include "Develop/Units/d3/d3_object.h"


void __cdecl d3_VisitSceneObjects(int, int, int, void*, char*);
void __cdecl d3_ClearMatchingAuxSlot(void);



/* ADDRESS: GOLDDE 0x00432770 */
void __cdecl d3_CleanupObjectResources(D3_OBJECT_VIEW_TL* o)
{
	int h;

	if (o == 0) {
		return;
	}
	h = o->f_20c.s32;
	if (o->flags2.s32 == 1 && o->art != d3_OBJECT_HIDDEN) {
		o->flags2.s32 = o->art;
	}
	if (o->flags2.s32 == 8) {
		d3_VisitSceneObjects(h, 0, 0x40, d3_ClearMatchingAuxSlot, (char *) o);
	}
	if ((o->zusatz_flag.c & 1) != 0) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (o));
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) (o));
}

#endif
