/* gv_Free3Fields - proper C */

/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* Frees a 3-field slot: releases the two tracked pointers at
 * +0x24 and +0x28 (if set), then the slot itself. */

/* ADDRESS: GOLDDETL 0x00450850 */
void gv_Free3Fields(int* slot)
{
	if (slot == 0) {
		return;
	}
	if (slot[9] != 0) {
		m_FreeTracked((void*) slot[9]);
		slot[9] = 0;
	}
	if (slot[0xa] != 0) {
		m_FreeTracked((void*) slot[0xa]);
		slot[0xa] = 0;
	}
	m_FreeTracked(slot);
}
