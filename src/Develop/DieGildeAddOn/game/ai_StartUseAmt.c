/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include <string.h>
/* clang-format on */

struct rec9c760 {
	unsigned char tag;
	int a;
	int b;
	int d[3];
};

extern int ai_SelectPrivilegeAction(int, int, int, void*, void*);

/* ADDRESS: GOLD 0x0049cd20 */
/* ADDRESS: GOLDTL 0x0049c760 */
/* ADDRESS: GOLDDETL 0x0048b1a0 */
/* ADDRESS: GOLDDE 0x0049cd30 */
int ai_StartUseAmt(int a, int b, int c, int* o1, int* o2)
{
	struct rec9c760 first;
	struct rec9c760 second;

	if (a != 0) {
		return 0;
	}
	if (c != 0) {
		return 0;
	}
	first.tag = 0;
	first.a = 0;
	first.b = 0;
	if (ai_SelectPrivilegeAction(0, b, 0, &first, &second) == 0) {
		return 0;
	}
	memcpy(o1, &first, sizeof(first));
	memcpy(o2, &second, sizeof(second));
	return 0x27;
}
