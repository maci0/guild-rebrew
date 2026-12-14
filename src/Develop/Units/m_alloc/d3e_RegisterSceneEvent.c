#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* SIZE 0x84 */
typedef struct Event {
	int id;
	char name[0x80];
} Event;

extern char str_d3e_RegisterSceneEvent_eventtable[35];

/* ADDRESS: GOLD 0x0043e820 */
/* ADDRESS: GOLDTL 0x0043b660 */
/* ADDRESS: GOLDDE 0x00434410 */
char d3e_RegisterSceneEvent(char* o, int idx, int id, char* name)
{
	Event* e;
	int i;

	if (o == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(Event**) (o + 0x3c8) == 0) {
				*(Event**) (o + 0x3c8) = m_alloc(0x39c, str_d3e_RegisterSceneEvent_eventtable);
			}
			(*(Event**) (o + 0x3c8))[idx].name[0x7f] = 0;
			strncpy((*(Event**) (o + 0x3c8))[idx].name, name, 0x7f);
			(*(Event**) (o + 0x3c8))[idx].id = id;
			return 1;
		}
		if (*(Event**) (o + 0x3c8) != 0) {
			e = &(*(Event**) (o + 0x3c8))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(Event**) (o + 0x3c8))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_FreeTracked(*(Event**) (o + 0x3c8));
					*(Event**) (o + 0x3c8) = 0;
				}
			}
		}
	}
	return 1;
}
