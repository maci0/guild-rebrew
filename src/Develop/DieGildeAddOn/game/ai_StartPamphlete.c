#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

typedef struct Msg {
	unsigned char type;
	char pad1[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

unsigned short gm_RandomMod(int n);
char* gm_QueryEntities(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/client_method_selector.h"

/* ADDRESS: GOLDTL 0x0049cb20 */
/* ADDRESS: GOLDDETL 0x0048b560 */
/* ADDRESS: GOLDDE 0x0049d0f0 */
int ai_StartPamphlete(int unused_method, char* e, int busy, Msg* out1, Msg* out2)
{
	Msg a;
	Msg b;
	Msg c;
	Msg d;
	int r;

	if (busy != 0) {
		return 0;
	}
	if (*(int*) (e + 0x1e8) & 0x100) {
		if (gm_RandomMod(4) != 0) {
			return 0;
		}
	}
	if (*(int*) (e + 0x170) == 0 && e[2] != 3) {
		a.type = 5;
		a.a = 4;
		a.b = 1;
		b.type = 0;
		b.a = 0;
		b.b = 0;
		r = ai_SelectBestMethod(0x28, *(unsigned short*) e, 1, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	if (e[2] == 3) {
		if ((e[0x1e8] & 4) == 0) {
			return 0;
		}
	}
	else if (gm_QueryEntities(*(int*) (*(int*) (e + 0x170) + 0x5d), 2, 6, 0, 0x15) == 0) {
		a.type = 2;
		a.a = 0x15;
		a.b = 1;
		a.f = 0.44f;
		b.type = 4;
		b.a = *(int*) (*(int*) (e + 0x170) + 1);
		b.b = 1;
		r = ai_SelectBestMethod(0x29, *(unsigned short*) e, 1, &a, &b);
		if (r != 0) {
			*out1 = a;
			*out2 = b;
		}
		return r;
	}
	memset(&c, 0, sizeof(c));
	memset(&d, 0, sizeof(d));
	if (ai_SelectPamphletTarget(e, (char*) &c, (char*) &d) != 0) {
		*out1 = c;
		*out2 = d;
		return 0x29;
	}
	return 0;
}
