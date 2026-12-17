unsigned short* gm_StartFilteredEntitySearch(int, ...);
unsigned short* gm_NextEntityQueryMatch(void);
void* gm_QueryEntities(int, int, ...);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int* d2_SelectedItem;
extern char* d2_SelectedBuilding;
extern char* d3_FocusedEntityObject;
extern char sv_SelectionGuardFlag;
extern int sv_SelectionClearedFlag;
/* ADDRESS: GOLDTL 0x00530510 */
/* ADDRESS: GOLD 0x0052ade0 */
/* ADDRESS: GOLDDETL 0x00518e90 */
void sv_ResetSelectionState(void)
{
	unsigned short* entity;
	void* visited;
	unsigned short id;

	visited = d2_VisitedBuilding;
	d2_SelectedItem = 0;
	d2_SelectedBuilding = 0;
	sv_SelectionClearedFlag = 0;
	d3_FocusedEntityObject = 0;
	if (visited == 0) {
		entity = (unsigned short*) d2_InteriorBuilding;
		if (entity == 0) {
			entity = gm_StartFilteredEntitySearch(1, 0, 0x44);
		}
	}
	else {
		if (d2_InteriorBuilding == 0) {
			return;
		}
		entity = (unsigned short*) d2_InteriorBuilding;
	}
	if (entity == 0) {
		return;
	}
	sv_SelectionGuardFlag = 0;
	entity = gm_QueryEntities(*(int*) ((char*) entity + 0x5d), 1, 5);
	if (entity == 0) {
		return;
	}
	do {
		id = *entity;
		if ((unsigned char) g_item_def_table[id * 65] == 0x1d) {
			*(int*) ((char*) entity + 0x20) &= 0xfffffffd;
		}
	} while ((entity = gm_NextEntityQueryMatch()) != 0);
}
