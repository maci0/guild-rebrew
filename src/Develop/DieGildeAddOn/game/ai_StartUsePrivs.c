#include <string.h>

typedef struct Buf18 {
	char b0;
	int f4;
	int f8;
	int pad[3];
} Buf18;
/* SIZE 0x18 */

int ai_SelectPrivTarget(int, int, int, void*, void*);

/* ADDRESS: GOLD 0x0049d740 */
/* ADDRESS: GOLDTL 0x0049d180 */
/* ADDRESS: GOLDDE 0x0048bbc0 */
int ai_StartUsePrivs(int action_kind, int entity, int busy, void* firstOut, void* secondOut)
{
	Buf18 b1;
	Buf18 b2;

	if (action_kind != 0) {
		return 0;
	}
	if (busy != 0) {
		return 0;
	}
	b1.b0 = 0;
	b1.f4 = 0;
	b1.f8 = 0;
	if (ai_SelectPrivTarget(0, entity, 0, &b1, &b2) == 0) {
		return 0;
	}
	memcpy(firstOut, &b1, 0x18);
	memcpy(secondOut, &b2, 0x18);
	return 0x2d;
}
