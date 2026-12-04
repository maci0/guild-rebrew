#include "Develop/Units/d2.v1/d2_capacity.h"
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include "Develop/Units/d2.v1/control_kinds.h"
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
extern void** d2_ZOrderStack;
extern int d2_MaxAllocatedElementId;
extern UI_FIELD* tp_d2_SelectedControl;
extern UI_FIELD g_102d140[];

void __cdecl d2_ReleaseSurface(void* surf);
void __cdecl d2_ClearAnimationSlot(int h);
int __cdecl d2_DestroyWindow(int win);
void __cdecl d2_SubRefcount(int i);
void __cdecl d2_AddDirtyRect(int x, int y, int w, int h, void* owner);

#include "Develop/Units/d2.v1/d2_gui.h"
/* Releases one entity slot: runs the state-specific teardown, detaches it from
 * its window list and panel, then clears the slot record. */
/* ADDRESS: GOLDTL 0x0046b2b0 */
/* ADDRESS: GOLDDE 0x0045e930 */
void __cdecl d2_DestroyElement(int id)
{
	char* e;
	char* list;
	UI_FIELD* f;
	int n;
	int i;
	int state;

	e = (char*) &((D2_CONTROL_TL*) d2_Controls)[id];
	if ((*(D2_CONTROL_TL*) e).value_004 == 0) {
		return;
	}
	state = (*(D2_CONTROL_TL*) e).kind;
	switch (state) {
	case 0x43:
		if ((*(D2_CONTROL_TL*) e).value_088 != 0) {
			m_FreeTracked((void*) (*(D2_CONTROL_TL*) e).value_088);
		}
		break;
	case 4:
		d2_ClearAnimationSlot((*(D2_CONTROL_TL*) e).value_088);
		break;
	case 0x40:
		d2_DestroyWindow((*(D2_CONTROL_TL*) e).value_088);
		break;
	case 0x41:
		n = (*(D2_CONTROL_TL*) e).value_088;
		if (tp_d2_SelectedControl == &g_102d140[n]) {
			tp_d2_SelectedControl = 0;
		}
		f = &g_102d140[n];
		if (f->def != -1) {
			d2_SubRefcount(f->def);
		}
		memset(f, 0, sizeof(UI_FIELD));
		break;
	case 9:
		list = *(char**) (&(*(D2_CONTROL_TL*) e).parent);
		if (list != 0) {
			*(int*) (list + 0x3c4) = 0;
		}
		break;
	case 0x47:
		if ((*(D2_CONTROL_TL*) e).payload.fields.value_08c != 0) {
			d2_ReleaseSurface((void*) (*(D2_CONTROL_TL*) e).payload.fields.value_08c);
		}
		break;
	default:
		break;
	}
	if ((*(D2_CONTROL_TL*) e).kind < d2_CONTROL_WINDOW) {
		d2_SubRefcount((*(D2_CONTROL_TL*) e).value_008);
	}
	list = *(char**) (&(*(D2_CONTROL_TL*) e).parent);
	if (list != 0) {
		n = *(int*) (list + 0x2c);
		i = 0;
		while (i < n && *(int*) (*(int*) (list + 0x28) + i++ * 4) != id) {
		}
		i--;
		if (i != n) {
			memmove((char*) *(int*) (list + 0x28) + i * 4,
			    (char*) *(int*) (list + 0x28) + i * 4 + 4,
			    (n - i) * 4);
		}
		(*(int*) (list + 0x2c))--;
	}
	list = *(char**) (&(*(D2_CONTROL_TL*) e).value_050);
	if (list != 0 && *(int*) (list + 0x198) != 0) {
		d2_AddDirtyRect((*(D2_CONTROL_TL*) e).x, (*(D2_CONTROL_TL*) e).y, (*(D2_CONTROL_TL*) e).width, (*(D2_CONTROL_TL*) e).height, list);
	}
	for (i = 0; i < d2_ELEMENT_CAPACITY - 1; i++) {
		if (d2_ZOrderStack[i] == (void*) e) {
			if (i == d2_ELEMENT_CAPACITY - 1) {
				d2_ZOrderStack[d2_ELEMENT_CAPACITY - 1] = 0;
			} else {
				memmove(&d2_ZOrderStack[i], &d2_ZOrderStack[i + 1], (d2_ELEMENT_CAPACITY - 2 - i) * 4);
			}
			break;
		}
	}
	if (id == d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = id - 1;
	}
	memset((char*) &((D2_CONTROL_TL*) d2_Controls)[id], 0, 0x2f4);
	*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[id]) = id;
}
