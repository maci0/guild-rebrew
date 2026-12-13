#include <string.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* d2_EnteredBuildingEntity;
extern char* d2_EnteredBuildingObjekt;
extern char d2_EnteredBuildingObjektName[];
extern char* lpGebaeudePROT;

/* SIZE 0x24d: building prototype row of lpGebaeudePROT */
typedef struct {
	unsigned char type;
	char rest[0x24c];
} BUILDING_PROTO_VIEW;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* d2_InteriorBuilding;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern char gm_EntityBlockedField[];
extern char g_1043690[];

char* gm_QueryEntities(int a0, int a1, int a2, int a3);
int gm_CheckEntityType(void* p);
int gm_IsWarehouse(void* p);
int init_EnsureObjektSceneContext(void* p);
void init_LoadObjektScene(int id);
void main_ExitToFrameHandler(void* p);

#if defined(REBREW_GOLDDE)
#define ENTER_BUILDING_HUD ((void*)0x57f660)
#else
#define ENTER_BUILDING_HUD ((void*)0x59a340)
#endif

/* ADDRESS: GOLDTL 0x00526920 */
/* ADDRESS: GOLDDE 0x0050fbe0 */
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText)
{
	char* hit;
	char* old;
	int saved;
	BUILDING_PROTO_VIEW* row;
	int n;

	hit = 0;
	if (d2_InsideBuildingActive != 0) {
		return;
	}
#if !defined(REBREW_GOLDDE)
#if !defined(REBREW_GOLDDE)
	/* German 0x0050fbe0 has no main_LoopFlags test before gm_LocalPlayerSlot. */
	if ((main_LoopFlags & 0x10000) != 0) {
		return;
	}
#endif
#endif
	if (gm_LocalPlayerSlot != 0xffff && gm_EntityBlockedField[(int) gm_LocalPlayerSlot * 540] != 0) {
		row = &((BUILDING_PROTO_VIEW*) lpGebaeudePROT)[(unsigned char) *buildingRecord];
		if (row->type != 6 && (row->type != 4 || *(int*) (buildingRecord + 0x65) != *(int*) (gm_EntityIdField + (int) gm_LocalPlayerSlot * 540))) {
			return;
		}
	}
	if (d2_VisitedBuilding != 0) {
		hit = d2_VisitedBuilding;
	} else if (d2_InteriorBuilding != 0) {
		hit = d2_InteriorBuilding;
	}
	d2_EnteredBuildingEntity = buildingRecord;
	d2_EnteredBuildingObjekt = gm_QueryEntities(*(int*) (buildingRecord + 0x5d), 1, 1, objektId);
	if (*buildingRecord == 0x47) {
		d2_EnteredBuildingObjekt = gm_QueryEntities(*(int*) (buildingRecord + 0x5d), 1, 0, 0xfd);
	}
	strcpy(d2_EnteredBuildingObjektName, entryText);
	d2_InsideBuildingActive = 1;
	if (d2_EnteredBuildingObjekt != 0 && *(unsigned short*) d2_EnteredBuildingObjekt != 0) {
		if (d2_EnteredBuildingObjekt != sv_SelectedBuilding) {
			if (buildingRecord == hit) {
				if (gm_CheckEntityType(hit) != 0) {
					*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuildingObjekt;
					if (sv_SelectedBuilding != 0) {
						d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth + 1;
						return;
					}
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					return;
				}
			}
			*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuildingObjekt;
			old = sv_SelectedBuilding;
			saved = d2_SceneOverlayModalCount;
			if (gm_CheckEntityType(buildingRecord) == 0 && gm_IsWarehouse(buildingRecord) == 0) {
				sv_SelectedBuilding = d2_EnteredBuildingObjekt;
				d2_InsideBuildingActive = 0;
				d2_SceneOverlayModalCount = 0;
				n = init_EnsureObjektSceneContext(d2_EnteredBuildingObjekt);
				if (g_1043690[n * 988 + 5] != 0) {
					init_LoadObjektScene(*(unsigned short*) d2_EnteredBuildingObjekt);
				}
				sv_SelectedBuilding = old;
				d2_InsideBuildingActive = 1;
				d2_SceneOverlayModalCount = saved;
			}
			main_ExitToFrameHandler(ENTER_BUILDING_HUD);
			return;
		}
		if (main_FrameLoopDepth >= main_BaseFrameLoopDepth + 1) {
			d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
			return;
		}
		d2_InsideBuildingActive = 0;
		return;
	}
	if (hit == buildingRecord && d2_InteriorBuilding == 0) {
		d2_InsideBuildingActive = 0;
		return;
	}
	main_ExitToFrameHandler(ENTER_BUILDING_HUD);
}
unsigned char _dpad_7e2708[88];
