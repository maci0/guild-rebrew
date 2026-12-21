/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
/* clang-format on */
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

unsigned int ai_FindMissingBuildingUpgrade(unsigned int* outItem, unsigned int* outContainer, unsigned char* building);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
/* clang-format on */

/* ADDRESS: GOLD 0x00498b70 */
/* ADDRESS: GOLDTL 0x00498570 */
/* ADDRESS: GOLDDETL 0x00486ff0 */
/* ADDRESS: GOLDDE 0x00498b80 */
int ai_StartWohnsitzUpgraden(int unused, char* e, int y, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;
	int x;
	int r;

	if (e[2] != 3 && (y || out1->type == 0) && *(char**) (e + 0x170) && out1->type == 0 &&
		((int (*)(int* x, int* y, void* home, int a4))
			 ai_FindMissingBuildingUpgrade)(&x, &y, *(char**) (e + 0x170), 0)) {
		b.type = 2;
		b.a = x;
		b.b = 1;
		if (y != -1) {
			a.type = 1;
			a.a = y;
		}
		else {
			a.type = 4;
			a.a = *(int*) (*(char**) (e + 0x170) + 1);
		}
		a.b = 1;
		a.f = 0.44f;
		r = ai_SelectBestMethod(0x15, *(unsigned short*) e, 1, &b, &a);
		if (r) {
			*out1 = b;
			*out2 = a;
			return r;
		}
	}
	return 0;
}
