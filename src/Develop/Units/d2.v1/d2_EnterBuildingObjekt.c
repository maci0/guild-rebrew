#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_entered_building.h"

#include <string.h>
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

/* Scene context record; the T&L build has no unk_3dc. */
typedef struct {
	char unk_000[0x3d5];
	char needs_load; /* 0x3d5 */
	char unk_3d6[6];
#if defined(REBREW_GOLD)
	char unk_3dc[4];
#endif
} SCENE_CONTEXT_VIEW;
extern char d3_Universes[];

char* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
int gm_CheckEntityType(void* p);
int gm_IsWarehouse(void* p);
int init_EnsureObjektSceneContext(void* p);
void init_LoadObjektScene(int objectTypeIndex);
void main_ExitToFrameHandler(void* p);

void d2_RunWorldHudLoop(void);
#define ENTER_BUILDING_HUD ((void*) d2_RunWorldHudLoop)

/* ADDRESS: GOLDTL 0x00526920 */
/* ADDRESS: GOLD 0x00521990 */
/* ADDRESS: GOLDDETL 0x0050fbe0 */
/* ADDRESS: GOLDDE 0x00521960 */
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
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* The German clients have no main_LoopFlags test here. */
	if ((main_LoopFlags & 0x10000) != 0) {
		return;
	}
#endif
	if (gm_LocalPlayerSlot != 0xffff && gm_EntityBlockedField[(int) gm_LocalPlayerSlot * 540] != 0) {
		row = &((BUILDING_PROTO_VIEW*) lpGebaeudePROT)[(unsigned char) *buildingRecord];
		if (row->type != 6 && (row->type != 4 || *(int*) (buildingRecord + 0x65) !=
													 *(int*) (gm_EntityIdField + (int) gm_LocalPlayerSlot * 540))) {
			return;
		}
	}
	if (d2_VisitedBuilding != 0) {
		hit = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		hit = d2_InteriorBuilding;
	}
	d2_EnteredBuilding.entity = buildingRecord;
	d2_EnteredBuilding.objekt = gm_QueryEntities(*(int*) (buildingRecord + 0x5d), 1, 1, objektId);
	if (*buildingRecord == 0x47) {
		d2_EnteredBuilding.objekt = gm_QueryEntities(*(int*) (buildingRecord + 0x5d), 1, 0, 0xfd);
	}
	strcpy(d2_EnteredBuilding.name, entryText);
	d2_InsideBuildingActive = 1;
	if (d2_EnteredBuilding.objekt != 0 && *(unsigned short*) d2_EnteredBuilding.objekt != 0) {
		if (d2_EnteredBuilding.objekt != sv_SelectedBuilding) {
			if (buildingRecord == hit) {
				if (gm_CheckEntityType(hit) != 0) {
					*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuilding.objekt;
					if (sv_SelectedBuilding != 0) {
						d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth + 1;
						return;
					}
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					return;
				}
			}
			old = sv_SelectedBuilding;
			saved = d2_SceneOverlayModalCount;
			*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuilding.objekt;
			if (gm_CheckEntityType(buildingRecord) == 0 && gm_IsWarehouse(buildingRecord) == 0) {
				sv_SelectedBuilding = d2_EnteredBuilding.objekt;
				d2_InsideBuildingActive = 0;
				d2_SceneOverlayModalCount = 0;
				n = init_EnsureObjektSceneContext(d2_EnteredBuilding.objekt);
				if (((SCENE_CONTEXT_VIEW*) d3_Universes)[n].needs_load != 0) {
					init_LoadObjektScene(*(unsigned short*) d2_EnteredBuilding.objekt);
				}
				sv_SelectedBuilding = old;
				d2_InsideBuildingActive = 1;
				d2_SceneOverlayModalCount = saved;
			}
			main_ExitToFrameHandler(ENTER_BUILDING_HUD);
			return;
		}
		if (main_FrameLoopDepth > main_BaseFrameLoopDepth) {
			d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
			return;
		}
		d2_InsideBuildingActive = 0;
		return;
	}
	if (((hit == buildingRecord)) && ((d2_InteriorBuilding == 0))) {
		d2_InsideBuildingActive = 0;
		return;
	}
	main_ExitToFrameHandler(ENTER_BUILDING_HUD);
}
D2_ENTERED_BUILDING d2_EnteredBuilding;
