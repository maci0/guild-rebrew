#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
char __cdecl d3_FreeObjectLightNodes(char*, int);
char __cdecl d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (__cdecl*)(char*, void*), void*);

/* ADDRESS: GOLD 0x0043c670 */
void __cdecl d3_CleanupObjectResources(char* o)
{
    char* scene;

    if (o == 0) {
        return;
    }
    scene = *(char**)(o + 0x208);
    if (*(char**)0xfb9900 == o) {
        if (*(void**)0xfb9908 != 0) {
            m_FreeTracked(*(void**)0xfb9908);
            *(void**)0xfb9908 = 0;
        }
        *(char**)0xfb9900 = 0;
        *(int*)0xfb9904 = 0;
    }
    if (*(int*)(o + 0x218) == 1 && *(int*)(o + 0x21c) != 1) {
        *(int*)(o + 0x218) = *(int*)(o + 0x21c);
    }
    if (*(char**)(o + 0x1ec) != 0 && *(int*)(*(char**)(o + 0x1ec) + 0x968) != 0) {
        if (*(void**)(*(char**)(o + 0x1ec) + 0x960) != 0) {
            m_FreeTracked(*(void**)(*(char**)(o + 0x1ec) + 0x960));
            *(void**)(*(char**)(o + 0x1ec) + 0x960) = 0;
        }
        if (*(void**)(*(char**)(o + 0x1ec) + 0x964) != 0) {
            m_FreeTracked(*(void**)(*(char**)(o + 0x1ec) + 0x964));
            *(void**)(*(char**)(o + 0x1ec) + 0x964) = 0;
        }
    }
    if (*(int*)(o + 0x218) == 6 || (*(int*)(o + 0x218) == 5 && o[0] == 'r')) {
        d3_FreeObjectLightNodes(o, 0);
    }
    d3_VisitSceneObjectsUntilStopped(scene, 0, 7,
        (char (__cdecl*)(char*, void*))d3_FreeObjectLightNodes, o);
    if (*(int*)(o + 0x218) == 8) {
        d3_VisitSceneObjectsUntilStopped(scene, 0, 0x40, (char (__cdecl*)(char*, void*))0x45cd50, o);
    }
    if ((o[0x211] & 4) != 0) {
        d3_CleanupObjectAuxSlots((D3_OBJECT*)o);
    }
    d3_CleanupObjectDrawData((D3_OBJECT*)o);
}
#else
#include "Develop/Units/d3/d3_object.h"


void __cdecl d3_VisitSceneObjects(int, int, int, void*, char*);
void __cdecl d3_ClearMatchingAuxSlot(void);



/* ADDRESS: GOLDDE 0x00432770 */
void __cdecl d3_CleanupObjectResources(char* o)
{
	int h;

	if (o == 0) {
		return;
	}
	h = *(int*) (o + 0x20c);
	if (*(int*) (o + 0x218) == 1 && *(int*) (o + 0x21c) != 1) {
		*(int*) (o + 0x218) = *(int*) (o + 0x21c);
	}
	if (*(int*) (o + 0x218) == 8) {
		d3_VisitSceneObjects(h, 0, 0x40, d3_ClearMatchingAuxSlot, o);
	}
	if ((o[0x215] & 1) != 0) {
		d3_CleanupObjectAuxSlots((D3_OBJECT*) (o));
	}
	d3_CleanupObjectDrawData((D3_OBJECT*) (o));
}

#endif
