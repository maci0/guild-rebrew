/* SIZE 0x84 */
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
typedef struct Event {
	int id;
	char name[0x80];
} Event;

void vfs_WriteInt(int, int);
void vfs_WriteCString(int, char*);

/* ADDRESS: GOLDDETL 0x004344f0 */
/* ADDRESS: GOLDDE 0x0043e900 */
void d3_WriteEventTable(int w, Event* ev)
{
	int n;
	int i;

	if (ev != 0) {
		n = 0;
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				n++;
			}
		}
		vfs_WriteInt(w, n);
		for (i = 0; i < 7; i++) {
			if (ev[i].id != 0) {
				vfs_WriteCString(w, d3_FindEventName(i));
				vfs_WriteCString(w, ev[i].name);
			}
		}
	}
	else {
		vfs_WriteInt(w, 0);
	}
}
