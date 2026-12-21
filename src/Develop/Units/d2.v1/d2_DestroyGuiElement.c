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
void d2_FreeAnimationSlot(int);
void d2_DestroyElementWindow(int);
void d2_DecrementRefcount(int);
int d2_DestroySurface(char*);
void d2_QueueDirtyRect(int, int, int, int, Window*);
void d2_AddDirtyRect(int, int, int, int);
void m_FreeTracked(void*);

/* ADDRESS: GOLD 0x0046e700 */
/* ADDRESS: GOLDDE 0x0046e710 */
void d2_DestroyGuiElement(int slot)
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
		d2_FreeAnimationSlot(element->data);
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
			d2_DecrementRefcount(field->def);
		}
		memset(&d2_UiFields[field_index], 0, sizeof(UI_FIELD));
		break;
	case 0x45:
		d2_DestroySurface(element->surface);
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
		d2_DecrementRefcount(element->resource);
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
