/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Tex_102d278 g_102d278[];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00472900 */
/* ADDRESS: GOLDDETL 0x00465ac0 */
void d2_SetElementFont(int i, int v)
{
	D2_CONTROL_TL* e;

	e = &((D2_CONTROL_TL*) d2_Controls)[i];
	*(int*) &e->font = v;
	switch (*&e->kind) {
	case 0x40:
		*(int*) (((int) &d2_Controls + 0x32c) + *&e->value_088 * 0x3cc) = v;
		break;
	case 0x41:
		*(int*) ((int) &g_102d278 + *(int*) &e->value_088 * 0x160) = v;
		break;
	}
}
