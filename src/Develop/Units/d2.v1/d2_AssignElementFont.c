/* clang-format off */
#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"

#include "Develop/client_types.h"
/* clang-format on */
extern Tex_102d278 g_fa6158[];

/* ADDRESS: GOLD 0x004760a0 */
/* ADDRESS: GOLDDE 0x004760b0 */
void d2_AssignElementFont(int id, int value)
{
	GuiEnt* s;

	s = &d2_Controls[id];
	s->font = value;
	switch (s->kind) {
	case 0x40:
		d2_Windows[s->bild_offset].font = value;
		break;
	case 0x41:
		g_fa6158[s->bild_offset].i[0] = value;
		break;
	}
}
