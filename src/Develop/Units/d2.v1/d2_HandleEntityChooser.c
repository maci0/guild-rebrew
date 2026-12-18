#include "Develop/DieGildeAddOn/game/building_record.h"

#include <string.h>
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
	char pad14[0x38];
	int x4c;
} Query;
/* SIZE 0x50 */

extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char sv_SelectionGuardFlag;
#include "Develop/DieGildeAddOn/game/game_player.h"

unsigned char* d2_RunCityScrollMapDialog(int, Query*, int, int, int);
int gm_CheckEntityType(unsigned char*);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void d3_FocusCameraOnEntity();

/* ADDRESS: GOLDDETL 0x0057f2b0 */
void d2_HandleEntityChooser(void)
{
	Query q;
	unsigned char* e;

	if (io_LastKeyScancode != 0x32) {
		if (io_LeftButtonPressed == 0) {
			return;
		}
		if (d2_CurrentElementId != d2_HudCityMapButtonId && d2_CurrentElementId != d2_HudCompassButtonId) {
			return;
		}
	}
	memset(&q, 0, sizeof(q));
	q.x10 = 0;
	q.x8 = 0;
	q.x4c = 0x71f;
	e = d2_RunCityScrollMapDialog(1, &q, 0, 0, 0);
	if (e == 0 || sv_SelectionGuardFlag != 0) {
		return;
	}
	if ((*(int*) &d2_InteriorBuilding) != 0) {
		if (gm_CheckEntityType(e) && *e == 0x47) {
			d2_EnterBuildingObjekt(e, 0xfd, "");
			return;
		}
		d2_EnterBuildingObjekt(e, -1, "");
		return;
	}
	if (gm_CheckEntityType(e) && *e == 0x47) {
		if (((unsigned char (*)(int, unsigned char*, int, int)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, e, 0, 0) & 1) {
			d2_EnterBuildingObjekt(e, 0xfd, "");
		}
		return;
	}
	if ((*(int*) &d2_InteriorBuilding) == 0 && (*(int*) &d2_VisitedBuilding) == 0) {
		d3_FocusCameraOnEntity(e);
		return;
	}
	d2_EnterBuildingObjekt(e, ((BUILDING_RECORD*) e)->interior_object_id, "");
}
