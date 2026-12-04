#include "Develop/Units/d2.v1/d2_gui.h"

#include "Develop/Units/d2.v1/d2_shape_entry.h"
#include "Develop/Units/m_alloc/shp_shape_header.h"
#include "Develop/Units/d2.v1/control_kinds.h"
#if defined(REBREW_GOLD)
int __cdecl d2_GetResourceBankEntry(int, unsigned int);
int __cdecl d2_CalcTextWidth(const char*, int);
int __cdecl d2_QueryElementResourceSize(int, int*, int*);
#include <string.h>

/* ADDRESS: GOLD 0x00473530 */
void __cdecl d2_SetControlText(int id, char* text)
{
    GuiEnt* entry;
    char* left;
    char* right;
    int idx;
    int unused;
    int data;

    idx = id;
    entry = &d2_Controls[idx];
    if (entry->kind == d2_CONTROL_TEXT_BUTTON) {
        data = (int) entry->data;
        left = (char*) d2_GetResourceBankEntry(data, 0);
        right = (char*) d2_GetResourceBankEntry(data, 1);
        id = d2_CalcTextWidth(text, d2_DefaultFontId)
            + ((SHP_SHAPE_HEADER*) right)->f_6.u16 + 4
            + ((SHP_SHAPE_HEADER*) left)->f_6.u16;
        strncpy((char*) entry + 0x7c, text, 0x3f);
        d2_Controls[idx].w = id;
        return;
    }
    if (!d2_QueryElementResourceSize(id, &id, &unused))
        id = 0x18;
    strncpy((char*) &d2_Controls[idx] + 0x7c, text, 0x3f);
    entry = &d2_Controls[idx];
    if (*(int*) ((char*) entry + 0x5c) == 0) {
        d2_Controls[idx].w = (d2_CalcTextWidth(text, entry->font) + id + 6);
    } else {
        entry->w = id;
    }
}
#else
typedef struct
{
	int i[0x2f4 / 4];
} D2_CTRL_TEXT_ENT;
// SIZE 0x2f4

extern char* d2_Controls;
#include "Develop/DieGildeAddOn/game/game_data.h"

D2_SHAPE_ENTRY* __cdecl d2_GetBankEntry(int p, int i);
int __cdecl d2_MeasureTextWidth(char* s, int font);
int __cdecl d2_GetElementResourceSize(int slot, int* w, int* h);
/* ADDRESS: GOLDTL 0x0046f9b0 */
/* ADDRESS: GOLDDE 0x00462f10 */
void __cdecl d2_SetControlText(int idx, char* text)
{
	D2_CTRL_TEXT_ENT* e;
	int w;
	int h;
	int c;
	D2_SHAPE_ENTRY* p0;
	D2_SHAPE_ENTRY* p1;

	e = (D2_CTRL_TEXT_ENT*) &((D2_CONTROL_TL*) d2_Controls)[idx];
	if (((D2_CONTROL_TL*) e)->kind == d2_CONTROL_TEXT_BUTTON) {
		c = *(int*) &((D2_CONTROL_TL*) e)->data;
		p0 = d2_GetBankEntry(c, 0);
		p1 = d2_GetBankEntry(c, 1);
		w = d2_MeasureTextWidth(text, d2_DefaultFont) + p1->f_2.u16 + p0->f_2.u16 + 4;
		strncpy((char*) e + 0x8c, text, 0x3f);
		((D2_CONTROL_TL*) d2_Controls)[idx].width = w;
		return;
	}
	if (d2_GetElementResourceSize(idx, &w, &h) == 0) {
		w = 0x18;
	}
	strncpy((char*) (D2_CTRL_TEXT_ENT*) &((D2_CONTROL_TL*) d2_Controls)[idx] + 0x8c, text, 0x3f);
	if (((D2_CONTROL_TL*) d2_Controls)[idx].value_06c == 0) {
		((D2_CONTROL_TL*) d2_Controls)[idx].width = d2_MeasureTextWidth(text, ((D2_CONTROL_TL*) d2_Controls)[idx].font) + w + 6;
	} else {
		((D2_CONTROL_TL*) d2_Controls)[idx].width = w;
	}
}
#endif
