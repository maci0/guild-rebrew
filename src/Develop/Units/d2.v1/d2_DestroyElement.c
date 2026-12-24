#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_ui_fields.h"

#include <string.h>

typedef struct Parent {
	char pad00[0x18];
	int* list;
	short count;
	char pad1e[0x396];
	int control;
} Parent;

typedef struct Window {
	char pad00[0x198];
	int active;
} Window;

typedef struct Control {
	int id;
	int used;
	int resource;
	char pad0c[4];
	short x, y, w, h;
	int kind;
	char pad1c[0x14];
	Parent* parent;
	char pad34[0xc];
	Window* window;
	char pad44[0x34];
	int data;
	void* buffer;
	char pad80[0x18];
	char* surface;
	char pad9c[0x250];
} Control;

extern Control* d2_GoldControlTable;
extern Control** d2_ZOrderStack;
extern int d2_MaxAllocatedElementId;
extern UI_FIELD* tp_d2_GoldSelectedControl;
void d2_ClearAnimationSlot(int);
void d2_DestroyElementWindow(int);
void d2_SubRefcount(int);
int d2_ReleaseSurface(char*);
void d2_QueueDirtyRect(int, int, int, int, Window*);
void d2_AddDirtyRect(int, int, int, int);
void m_FreeTracked(void*);

/* ADDRESS: GOLD 0x0046e700 */
/* ADDRESS: GOLDDE 0x0046e710 */
void d2_DestroyElement(int slot)
{
	Control* element;
	Parent* parent;
	Window* window;
	int field_index;
	UI_FIELD* field;
	Control** z_order;
	int i;
	int child_count;

	element = &d2_GoldControlTable[slot];
	if (!element->used) {
		return;
	}
	switch (element->kind) {
	case 0x43:
		if (element->data) {
			m_FreeTracked((void*) element->data);
		}
		break;
	case 4:
		d2_ClearAnimationSlot(element->data);
		break;
	case 0x40:
		d2_DestroyElementWindow(element->data);
		break;
	case 0x41:
		field_index = element->data;
		field = &d2_UiFields[field_index];
		if (tp_d2_GoldSelectedControl == field) {
			tp_d2_GoldSelectedControl = 0;
		}
		if (field->def != -1) {
			d2_SubRefcount(field->def);
		}
		memset(&d2_UiFields[field_index], 0, sizeof(UI_FIELD));
		break;
	case 0x45:
		d2_ReleaseSurface(element->surface);
		break;
	case 9:
		if (element->parent) {
			element->parent->control = 0;
		}
		break;
	case 0x47:
		if (element->buffer) {
			m_FreeTracked(element->buffer);
			element->buffer = 0;
		}
		break;
	}
	if (element->kind < 0x40) {
		d2_SubRefcount(element->resource);
	}
	parent = element->parent;
	if (parent) {
		child_count = parent->count;
		i = 0;
		while (i < child_count && parent->list[i++] != slot) {
		}
		--i;
		if (i != child_count) {
			memmove(parent->list + i, parent->list + i + 1, (child_count - i) * 4);
		}
		--parent->count;
	}
	window = element->window;
	if (window) {
		if (window->active) {
			d2_QueueDirtyRect(element->x, element->y, element->w, element->h, window);
		}
		else {
			d2_AddDirtyRect(element->x, element->y, element->w, element->h);
		}
	}
	else {
		d2_AddDirtyRect(element->x, element->y, element->w, element->h);
	}
	z_order = d2_ZOrderStack;
	i = 0;
	do {
		if (z_order[i] == element) {
			if (i == 0x2ff) {
				z_order[0x2ff] = 0;
			}
			else {
				memmove(z_order + i, z_order + i + 1, 0xbf8 - i * 4);
			}
			break;
		}
		++i;
	} while (i < 0x2ff);
	if (slot == d2_MaxAllocatedElementId) {
		d2_MaxAllocatedElementId = slot - 1;
	}
	memset(&d2_GoldControlTable[slot], 0, sizeof(*element));
	d2_GoldControlTable[slot].id = slot;
}
#else
/* clang-format off */
#include "Develop/Units/d2.v1/d2_capacity.h"
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
extern void** d2_ZOrderStack;
extern int d2_MaxAllocatedElementId;
extern int tp_d2_SelectedControl;
extern UI_FIELD d2_UiFields[];

void d2_ReleaseSurface(void* surf);
void d2_AddDirtyRect(int x, int y, int w, int h, void* owner);

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* Releases one entity slot: runs the state-specific teardown, detaches it from
 * its window list and panel, then clears the slot record. */
/* ADDRESS: GOLDTL 0x0046b2b0 */
/* ADDRESS: GOLDDETL 0x0045e930 */
void d2_DestroyElement(int id)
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
		if ((UI_FIELD*) tp_d2_SelectedControl == &d2_UiFields[n]) {
			tp_d2_SelectedControl = 0;
		}
		f = &d2_UiFields[n];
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
			memmove((char*) *(int*) (list + 0x28) + i * 4, (char*) *(int*) (list + 0x28) + i * 4 + 4, (n - i) * 4);
		}
		(*(int*) (list + 0x2c))--;
	}
	list = *(char**) (&(*(D2_CONTROL_TL*) e).value_050);
	if (list != 0 && *(int*) (list + 0x198) != 0) {
		d2_AddDirtyRect(
			(*(D2_CONTROL_TL*) e).x,
			(*(D2_CONTROL_TL*) e).y,
			(*(D2_CONTROL_TL*) e).width,
			(*(D2_CONTROL_TL*) e).height,
			list
		);
	}
	for (i = 0; i < d2_ELEMENT_CAPACITY - 1; i++) {
		if (d2_ZOrderStack[i] == (void*) e) {
			if (i == d2_ELEMENT_CAPACITY - 1) {
				d2_ZOrderStack[d2_ELEMENT_CAPACITY - 1] = 0;
			}
			else {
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
#endif
