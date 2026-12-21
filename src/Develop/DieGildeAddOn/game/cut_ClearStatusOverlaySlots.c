/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
struct CUT_STATUS_SLOT {
	int f0;
	char* obj;
	unsigned char flag;
	char pad9[0x213];
};
/* SIZE 0x21c */

extern struct CUT_STATUS_SLOT g_9b4bc0[32];

#if defined(REBREW_GOLD)
#define OVERLAY_TINT_OFF 0x212
#define OVERLAY_TINT_MASK 2
#else
#define OVERLAY_TINT_OFF 0x215
#define OVERLAY_TINT_MASK 0x80
#endif

/* ADDRESS: GOLD 0x004d08c0 */
/* ADDRESS: GOLDTL 0x004d1910 */
/* ADDRESS: GOLDDETL 0x004bec00 */
/* ADDRESS: GOLDDE 0x004d08c0 */
void cut_ClearStatusOverlaySlots(void)
{
	int i;

	for (i = 0; i < 32; i++) {
		if (g_9b4bc0[i].flag != 0) {
			g_9b4bc0[i].flag = 0;
		}
		if (g_9b4bc0[i].obj != 0 && (*(unsigned char*) (*(char**) (g_9b4bc0[i].obj + 0x34) + OVERLAY_TINT_OFF) &
									 OVERLAY_TINT_MASK) == OVERLAY_TINT_MASK) {
			d3_SetObjectColorRgb(*(char**) (g_9b4bc0[i].obj + 0x34), 0, 0, 0);
		}
	}
	ResetDisplayCounters();
	d2_CloseAllEntityStatusPopups();
	d2_DestroyHudForm();
}
