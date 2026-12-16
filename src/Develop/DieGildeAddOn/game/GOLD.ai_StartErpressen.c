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

int ai_SelectPrivTarget(int unused0, int entity, int unused2, Msg* request, Msg* result);

/* ADDRESS: GOLD 0x0049d690 */
int ai_StartErpressen(int parent_method, int entity, int k, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;

	if (!k) {
		memset(&a, 0, sizeof(a));
		memset(&b, 0, sizeof(b));
		a.type = 0x10;
		a.a = 4;
		a.b = 0;
		if (ai_SelectPrivTarget(parent_method, entity, 0, &a, &b)) {
			*out1 = a;
			*out2 = b;
			return 0x2c;
		}
	}
	return 0;
}
