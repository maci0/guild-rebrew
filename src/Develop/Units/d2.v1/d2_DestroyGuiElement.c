#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern GuiEnt** d2_ZOrderStack;
extern void* tp_d2_SelectedControl;
void __cdecl d2_DestroyElementWindow(int);
void __cdecl d2_DestroySurface(int);
void __cdecl d2_QueueDirtyRect(int, int, int, int, void*);

/* ADDRESS: GOLD 0x0046e700 */
void __cdecl d2_DestroyGuiElement(int index)
{
    GuiEnt* element;
    GuiWin* parent;
    char* object;
    int offset;
    int i;
    offset = index * 0x2ec;
    element = (GuiEnt*) ((char*) d2_Controls + offset);
    if (*(int*) ((char*) element + 4) == 0) return;
    switch (element->kind) {
    case 0x43:
        if (element->bild_offset) m_FreeTracked((void*) element->bild_offset);
        break;
    case 4:
        d2_FreeAnimationSlot(element->bild_offset);
        break;
    case 0x40:
        d2_DestroyElementWindow(element->bild_offset);
        break;
    case 0x41:
        object = (char*) 0xfa6020 + element->bild_offset * 0x160;
        if (tp_d2_SelectedControl == object) tp_d2_SelectedControl = 0;
        if (*(int*) (object + 0x13c) != -1) d2_DecrementRefcount(*(int*) (object + 0x13c));
        memset(object, 0, 0x160);
        break;
    case 0x45:
        d2_DestroySurface(*(int*) ((char*) element + 0x98));
        break;
    case 9:
        if (element->parent) *(int*) ((char*) element->parent + 0x3b4) = 0;
        break;
    case 0x47:
        if (element->buf) {
            m_FreeTracked(element->buf);
            element->buf = 0;
        }
        break;
    }
    if (element->kind < 0x40) d2_DecrementRefcount(element->f08);
    parent = element->parent;
    if (parent) {
        int count = parent->count;
        i = 0;
        while (i < count && parent->list[i++] != index) {
        }
        --i;
        if (i != count) {
            memmove(parent->list + i, parent->list + i + 1, (count - i) * 4);
        }
        --parent->count;
    }
    object = (char*) element->f40;
    if (object) {
        if (*(int*) (object + 0x198)) {
            d2_QueueDirtyRect(element->x, element->y, element->w, element->f16, object);
        } else {
            d2_AddSlotDirtyRect(element->x, element->y, element->w, element->f16);
        }
    } else {
        d2_AddSlotDirtyRect(element->x, element->y, element->w, element->f16);
    }
    for (i = 0; i < 0x2ff; i++) {
        if (d2_ZOrderStack[i] == element) {
            if (i == 0x2ff) d2_ZOrderStack[0x2ff] = 0;
            else memmove(d2_ZOrderStack + i, d2_ZOrderStack + i + 1, 0xbf8 - i * 4);
            break;
        }
    }
    if (index == *(int*) 0x6ed94c) *(int*) 0x6ed94c = index - 1;
    memset((char*) d2_Controls + offset, 0, 0x2ec);
    ((GuiEnt*) ((char*) d2_Controls + offset))->id = index;
}
