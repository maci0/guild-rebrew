#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

char* gm_QueryEntities(int, int, int, int);

/* ADDRESS: GOLDDETL 0x00587be0 */
/* ADDRESS: GOLDDE 0x00599aa0 */
void d2_OpenDunkleEcke(char* building, char* context)
{
	char* entry;

	entry = gm_QueryEntities(*(int*) (context + 0x14), 1, 0, 0x12c);
	if (entry != 0) {
		if (*(unsigned short*) (building + 0x27) == gm_LocalPlayerSlot) {
			d2_RunDunkleEckeOwnerDialog(building, context, entry);
		}
		else {
			d2_ShowDunkleEcke(building, entry);
		}
	}
	d3_EndCameraAndUiMode();
}
