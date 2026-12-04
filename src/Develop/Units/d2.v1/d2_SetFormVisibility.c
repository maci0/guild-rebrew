#include "d2_capacity.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/d2_gui.h"

typedef struct Obj {
	int pad0;
	int wins[0x60];
	int count;
	char pad188[0x190 - 0x188];
	int used;
	char pad194[0x19c - 0x194];
	int shown;
	int active;
	char pad1a4[0x2bc - 0x1a4];
} Obj;
/* SIZE 0x2bc */

typedef struct Slot {
	char pad0[0x20];
	int type;
	char pad24[0x48 - 0x24];
	int hidden;
	int pad4c;
	Obj* owner;
	char pad54[0x2f4 - 0x54];
} Slot;
/* SIZE 0x2f4 */

#ifdef REBREW_GOLD
extern GuiObj d2_Forms[];
#endif
#ifdef REBREW_GOLD
extern GuiEnt* d2_Controls;
#endif

#ifndef REBREW_GOLD
extern D2_FORM_RECORD d2_Forms[];
#endif
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00475580 */
void __cdecl d2_SetFormVisibility(int index, int value)
{
    GuiObj* object;
    int i;

    object = &d2_Forms[index];
    if (object->used != 0) {
        for (i = 0; i < 0x300; i++) {
            if (d2_Controls[i].kind != 0 &&
                d2_Controls[i].f40 == (int) object) {
                d2_ApplyElementEnabled(i, value);
            }
        }
        *(int*) ((char*) object + 0x1a0) = value;
    }
}
#else
/* ADDRESS: GOLDTL 0x00471af0 */
/* ADDRESS: GOLDDE 0x00464ff0 */
void __cdecl d2_SetFormVisibility(int formId, int visible)
{
	Obj* form;
	int i;

	form = &((Obj*)d2_Forms)[formId];
	if (form->used) {
		for (i = 0; i < d2_ELEMENT_CAPACITY; i++) {
			if (((D2_CONTROL_TL*) d2_Controls)[i].kind && *(Obj**) &((D2_CONTROL_TL*) d2_Controls)[i].value_050 == form) {
				((D2_CONTROL_TL*) d2_Controls)[i].value_048 = (visible == 0);
			}
		}
		form->active = visible;
	}
}
#endif
