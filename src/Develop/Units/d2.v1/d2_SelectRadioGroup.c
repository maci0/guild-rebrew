/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

extern D2_RADIO_GROUP g_102cbc4[8];

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0046c620 */
/* ADDRESS: GOLDTL 0x004695a0 */
/* ADDRESS: GOLDDETL 0x0045cec0 */
/* ADDRESS: GOLDDE 0x0046c630 */
void d2_SelectRadioGroup(int g, int sel)
{
	int i;

	for (i = 0; i < g_102cbc4[g].count; i++) {
		if (i != sel) {
			d2_SetElementValue(g_102cbc4[g].ids[i], 0);
		}
		else {
			d2_SetElementValue(g_102cbc4[g].ids[i], 1);
		}
	}
	g_102cbc4[g].sel = sel;
}
