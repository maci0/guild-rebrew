#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <stdarg.h>
typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

typedef struct Slot {
	char pad0[0x58];
	int dirty;
	char pad5c[0x1d0 - 0x5c];
	int flags;
	char pad1d4[0x2f4 - 0x1d4];
} Slot;
/* SIZE 0x2f4 */

extern D2_RADIO_GROUP g_102cbc4[8];

#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* ADDRESS: GOLD 0x0046c480 */
/* ADDRESS: GOLDDE 0x0046c490 */
int d2_CreateRadioGroup(int n, ...)
{
	int i;
	int j;
	va_list ap;

	for (i = 0; i < 8; i++) {
		if (g_102cbc4[i].count == 0) {
			break;
		}
	}
	if (i >= 8) {
		return -1;
	}
	if (n > 0x20) {
		ReportMessage("d2_CreateRadioGroup: Too many objecthandles...");
		return -1;
	}
	g_102cbc4[i].count = n;
	g_102cbc4[i].sel = -1;
	va_start(ap, n);
	for (j = 0; j < n; j++) {
		g_102cbc4[i].ids[j] = va_arg(ap, int);
		((D2_CONTROL_GOLD*) d2_Controls)[g_102cbc4[i].ids[j]].value_048 = 1;
		((D2_CONTROL_GOLD*) d2_Controls)[g_102cbc4[i].ids[j]].flags_1c0 &= ~2;
	}
	va_end(ap);
	return i;
}
#else
/* clang-format off */
#include <stdarg.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef D2_RADIO_GROUP Group;
/* SIZE 0x8c */

typedef struct Slot {
	char pad0[0x58];
	int dirty;
	char pad5c[0x1d0 - 0x5c];
	int flags;
	char pad1d4[0x2f4 - 0x1d4];
} Slot;
/* SIZE 0x2f4 */

extern D2_RADIO_GROUP g_102cbc4[8];

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x004693b0 */
/* ADDRESS: GOLDDETL 0x0045cd30 */
int d2_CreateRadioGroup(int n, ...)
{
	int i;
	int j;
	va_list ap;

	for (i = 0; i < 8; i++) {
		if (g_102cbc4[i].count == 0) {
			break;
		}
	}
	if (i >= 8) {
		return -1;
	}
	if (n > 0x20) {
		ReportMessage("d2_CreateRadioGroup: Too many objecthandles...");
		return -1;
	}
	g_102cbc4[i].count = n;
	g_102cbc4[i].sel = -1;
	va_start(ap, n);
	for (j = 0; j < n; j++) {
		g_102cbc4[i].ids[j] = va_arg(ap, int);
		((D2_CONTROL_TL*) d2_Controls)[g_102cbc4[i].ids[j]].value_058 = 1;
		((D2_CONTROL_TL*) d2_Controls)[g_102cbc4[i].ids[j]].flags_1d0 &= ~2;
	}
	va_end(ap);
	return i;
}
#endif
