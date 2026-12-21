#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* SIZE 0x84 */
typedef struct D3E_SCENE_EVENT {
	int id;
	char name[0x80];
} D3E_SCENE_EVENT;

extern char str_d3e_RegisterSceneEvent_eventtable[35];

/* ADDRESS: GOLD 0x0043e820 */
/* ADDRESS: GOLDTL 0x0043b660 */
/* ADDRESS: GOLDDETL 0x00434410 */
/* ADDRESS: GOLDDE 0x0043e820 */
char d3e_RegisterSceneEvent(char* scene, int idx, int id, char* name)
{
	D3E_SCENE_EVENT* e;
	int i;

	if (scene == 0) {
		return 0;
	}
	if (idx != 0) {
		if (id != 0) {
			if (*(D3E_SCENE_EVENT**) (scene + 0x3c8) == 0) {
				*(D3E_SCENE_EVENT**) (scene + 0x3c8) = m_alloc(0x39c, str_d3e_RegisterSceneEvent_eventtable);
			}
			(*(D3E_SCENE_EVENT**) (scene + 0x3c8))[idx].name[0x7f] = 0;
			strncpy((*(D3E_SCENE_EVENT**) (scene + 0x3c8))[idx].name, name, 0x7f);
			(*(D3E_SCENE_EVENT**) (scene + 0x3c8))[idx].id = id;
			return 1;
		}
		if (*(D3E_SCENE_EVENT**) (scene + 0x3c8) != 0) {
			e = &(*(D3E_SCENE_EVENT**) (scene + 0x3c8))[idx];
			if (e->id != 0) {
				e->id = 0;
				for (i = 0; i < 7; i++) {
					if ((*(D3E_SCENE_EVENT**) (scene + 0x3c8))[i].id != 0) {
						break;
					}
				}
				if (i == 7) {
					m_FreeTracked(*(D3E_SCENE_EVENT**) (scene + 0x3c8));
					*(D3E_SCENE_EVENT**) (scene + 0x3c8) = 0;
				}
			}
		}
	}
	return 1;
}
