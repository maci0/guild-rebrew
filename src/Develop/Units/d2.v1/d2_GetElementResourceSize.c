/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct Slot {
	int id;
	int used;
	int value;
	char* data;
	int x;
	int y;
	int w;
	int h;
	int type;
	char pad24[0x38 - 0x24];
	int text;
	char pad3c[0x48 - 0x3c];
	int hidden;
	char pad4c[0x58 - 0x4c];
	int dirty;
	char pad5c[0x88 - 0x5c];
	int result;
	char* buf;
	char pad90[0x2f4 - 0x90];
} Slot;
/* SIZE 0x2f4 */

char* d2_GetResourceData(int idx);

/* ADDRESS: GOLDTL 0x00472050 */
/* ADDRESS: GOLDDETL 0x00465450 */
int d2_GetElementResourceSize(int slot, int* w, int* h)
{
	Slot* s;
	char* f;
	char* g;

	if (slot != -1) {
		s = &((Slot*) d2_Controls)[slot];
		if (s->type == 1 || s->type == 8 || s->type == 5) {
			f = d2_GetResourceData(s->value);
			if (f) {
				if (s->type != 8 && s->type != 5) {
					*w = *(unsigned short*) (f + 6);
					*h = *(unsigned short*) (f + 8);
					return 1;
				}
				g = ((char**) *(char**) (f + 0x18))[s->result];
				if (g) {
					*w = *(unsigned short*) (g + 2);
					*h = *(unsigned short*) (g + 6);
				}
				return 1;
			}
		}
	}
	return 0;
}
