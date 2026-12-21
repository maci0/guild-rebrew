/* clang-format off */
#include "Develop/Units/d2.v1/d2_route_state.h"
#include <stddef.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* clang-format on */

enum {
	d2_CONTROL_WORD_STRIDE = sizeof(D2_GUI_ITEM) / sizeof(int),
	d2_CONTROL_IMAGE_WORD = offsetof(D2_GUI_ITEM, f08) / sizeof(int),
	d2_ROUTE_POINT_IMAGE_BASE = 0x7bb
};

/* ADDRESS: GOLDTL 0x004bfbc0 */
/* ADDRESS: GOLDDETL 0x004ad740 */
/* ADDRESS: GOLDDE 0x004bf360 */
void d2_UpdateRoutePointImage(D2_RADIO_SLOT* slot)
{
	int* control_words;
	int image;
	int point_index;
	int element;

	point_index = d2_FindLinkedRecordIndex((char*) d2_ActiveRouteListHead, (char*) slot->b);
	element = slot->id;
	image = point_index + d2_ROUTE_POINT_IMAGE_BASE;

	/* Preserve the native word-scaled control-table access. */
	control_words = (int*) d2_Controls;
	if (control_words[element * d2_CONTROL_WORD_STRIDE + d2_CONTROL_IMAGE_WORD] != image) {
		d2_SetElementImage(element, image);
	}
}
