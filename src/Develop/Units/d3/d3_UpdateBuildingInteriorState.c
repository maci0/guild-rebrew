/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern unsigned short* sv_SelectedObjekt;
typedef struct {
	char type;
	char pad1[64];
} Rec65;
/* SIZE 0x41 */

extern char* lpObjektePROT;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_EnteredBuildingObjekt;
extern unsigned char* d2_EnteredBuildingEntity;
extern int sv_SelectedInteriorItem;
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
int gm_QueryEntities(int, int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void d3_SetupInteriorScene(unsigned char*, int);
void d2_OpenContactEinkaufPanel(unsigned char*);

/* ADDRESS: GOLDDETL 0x0057f400 */
void d3_UpdateBuildingInteriorState(void)
{
	int x;
	unsigned char* e;
	char* r;

	if (sv_SelectedObjekt != 0) {
		r = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*sv_SelectedObjekt].kind;
		if ((*r == 6 || *r == 2) &&
			(gm_GetEntityUiFlags(gm_LocalPlayerSlot, d2_InteriorBuilding, sv_SelectedObjekt, 0) & 0x4000)) {
			x = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd);
			d2_EnterObjektInterior((int) sv_SelectedObjekt);
			d3_UpdateBuildingView(d2_InteriorBuilding, 0xfd);
			d3_SetupInteriorScene(d2_InteriorBuilding, x);
			main_BaseFrameLoopDepth = main_FrameLoopDepth;
		}
	}
	if (d2_InsideBuildingActive != 0 && d2_EnteredBuildingObjekt != 0 &&
		d2_EnteredBuildingEntity == d2_InteriorBuilding) {
		x = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd);
		if (d2_EnteredBuildingObjekt != x) {
			d2_EnterObjektInterior(d2_EnteredBuildingObjekt);
			d3_UpdateBuildingView(d2_InteriorBuilding, 0xfd);
			d3_SetupInteriorScene(d2_InteriorBuilding, x);
		}
		else {
			d2_InsideBuildingActive = 0;
			d2_EnteredBuildingObjekt = 0;
			d2_EnteredBuildingEntity = 0;
		}
	}
	if (sv_SelectedInteriorItem != 0 && sv_SelectedPersonCount == 0) {
		x = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd);
		d2_EnterObjektInterior(sv_SelectedInteriorItem);
		d3_UpdateBuildingView(d2_InteriorBuilding, 0xfd);
		d3_SetupInteriorScene(d2_InteriorBuilding, x);
	}
	e = d2_InteriorBuilding;
	r = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	if (*e == 0x20 || *e == 0x1f || *e == 0x1e || ((char) ((BUILDING_PROTOTYPE*) r)->category) == 0x1f ||
		((char) ((BUILDING_PROTOTYPE*) r)->category) == 0x1d) {
		d2_OpenContactEinkaufPanel(e);
	}
}
