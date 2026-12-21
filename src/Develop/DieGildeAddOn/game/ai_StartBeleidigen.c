#include "Develop/DieGildeAddOn/game/client_method_registry.h"

#include <string.h>

typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

int ai_SelectPrivTarget(int forwarded_arg, int entity, int unused, Msg* a, Msg* b);

/* ADDRESS: GOLDTL 0x0049cf80 */
/* ADDRESS: GOLD 0x0049d540 */
/* ADDRESS: GOLDDETL 0x0048b9c0 */
/* ADDRESS: GOLDDE 0x0049d550 */
int ai_StartBeleidigen(int parent_method, int entity, int k, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;

	if (!k) {
		memset(&a, 0, sizeof(a));
		memset(&b, 0, sizeof(b));
		a.type = 0x10;
		a.a = 8;
		a.b = 0;
		if (ai_SelectPrivTarget(parent_method, entity, 0, &a, &b)) {
			*out1 = a;
			*out2 = b;
			return 0x2b;
		}
	}
	return 0;
}
