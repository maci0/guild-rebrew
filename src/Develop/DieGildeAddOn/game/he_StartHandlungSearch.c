/* clang-format off */
#include <stdarg.h>

#include "Develop/DieGildeAddOn/game/he_action.h"


#include "Develop/client_types.h"
/* clang-format on */

extern HE_ACTION* he_HandlungSearchCursor;
extern char he_HandlungSearchInitFlag;
extern int he_HandlungSearchCounter;
extern unsigned char he_HandlungFilterKind[4];
extern int he_HandlungFilterId;
extern unsigned short he_HandlungFilterHouse;
extern int he_HandlungFilterTarget;

HE_ACTION* he_fn_Handlung(void);

/* ADDRESS: GOLDDETL 0x0052ca20 */
/* ADDRESS: GOLDDE 0x0053e400 */
HE_ACTION* he_StartHandlungSearch(int n, ...)
{
	va_list ap;
	int i;

	he_HandlungFilterKind[0] = 0xff;
	he_HandlungFilterId = -1;
	he_HandlungFilterHouse = 0xffff;
	he_HandlungFilterTarget = -1;
	he_HandlungSearchInitFlag = 1;
	he_HandlungSearchCounter = 0;
	va_start(ap, n);
	for (i = 0; i < n; i++) {
		switch (va_arg(ap, unsigned char)) {
		case 0:
			he_HandlungFilterKind[0] = va_arg(ap, unsigned char);
			break;
		case 1:
			he_HandlungFilterId = va_arg(ap, int);
			break;
		case 2:
			he_HandlungFilterHouse = va_arg(ap, unsigned short);
			break;
		case 3:
			he_HandlungFilterTarget = va_arg(ap, int);
			break;
		}
	}
	va_end(ap);
	he_HandlungSearchCursor = he_ActionSlots;
	i = 0;
	while (he_HandlungSearchCursor->kind == 0 && i < 0x400) {
		he_HandlungSearchCursor++;
		i++;
	}
	if (i >= 0x400) {
		he_HandlungSearchCursor = 0;
	}
	return he_fn_Handlung();
}
