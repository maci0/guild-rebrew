/* SIZE 0x38 */
typedef struct {
	unsigned short* who;
	int f4;
	int h;
	int pad[11];
} Match;

float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDDETL 0x005ae690 */
/* ADDRESS: GOLDDE 0x005c08d0 */
void d2_UpdateMatchAttitudeBars(unsigned short* self, unsigned int n, Match* arr)
{
	unsigned int i;
	unsigned short* other;

	if (self != 0 && *self != 0xffff && n > 0) {
		for (i = 0; i < n; i++, arr++) {
			other = arr->who;
			if (other != 0 && *other != 0xffff && arr->h != -1) {
				if ((((char*) self)[2] == 6 || ((char*) self)[2] == 7) &&
					(((char*) other)[2] == 6 || ((char*) other)[2] == 7)) {
					d2_SetElementValue(arr->h, 0, 100, 0);
				}
				else {
					d2_SetElementValue(arr->h, 0, 100, (int) gm_CalcEntityFavor(*self, *other, 1));
				}
			}
		}
	}
}
