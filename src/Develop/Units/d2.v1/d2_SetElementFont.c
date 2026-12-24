/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/client_types.h"
/* clang-format on */

/* Text box records and the offset of the font of a window. */
#ifdef REBREW_GOLD
#define TEXT_BOXES g_fa6158
#define WINDOW_FONT 0x27c
typedef short WINDOW_FONT_ID;
#else
#define TEXT_BOXES g_102d278
#define WINDOW_FONT 0x28c
typedef int WINDOW_FONT_ID;
#endif
extern Tex_102d278 TEXT_BOXES[];

/* ADDRESS: GOLD 0x004760a0 */
/* ADDRESS: GOLDTL 0x00472900 */
/* ADDRESS: GOLDDETL 0x00465ac0 */
/* ADDRESS: GOLDDE 0x004760b0 */
void d2_SetElementFont(int id, int font)
{
	D2_GUI_CONTROL* control;

	control = &((D2_GUI_CONTROL*) d2_Controls)[id];
	control->font = font;
	switch (control->kind) {
	case 0x40:
		*(WINDOW_FONT_ID*) ((char*) &d2_Windows[control->value_088] + WINDOW_FONT) = font;
		break;
	case 0x41:
		TEXT_BOXES[control->value_088].i[0] = font;
		break;
	}
}
