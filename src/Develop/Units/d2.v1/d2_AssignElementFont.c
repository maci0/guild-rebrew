#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
extern int g_fa6158[];

/* ADDRESS: GOLD 0x004760a0 */
void __cdecl d2_AssignElementFont(int id, int value)
{
	GuiEnt* s;

	s = &d2_Controls[id];
	s->font = value;
	switch (s->kind) {
	case 0x40:
		d2_Windows[s->bild_offset].font = value;
		break;
	case 0x41:
		g_fa6158[s->bild_offset * 0x58] = value;
		break;
	}
}
