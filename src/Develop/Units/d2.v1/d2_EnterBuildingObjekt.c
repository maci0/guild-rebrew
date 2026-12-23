#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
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
	register char* hit;
	char* old;
	int saved;
	BUILDING_PROTO_VIEW* row;
	int n;
	register int zero;
	register int one;

	zero = 0;
	hit = zero;
	if (d2_InsideBuildingActive != zero) {
		return;
	}
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* The German clients have no main_LoopFlags test here. */
	if ((main_LoopFlags & 0x10000) != 0) {
		return;
	}
#endif
	if (gm_LocalPlayerSlot != 0xffff && gm_EntityBlockedField[(int) gm_LocalPlayerSlot * 540] != zero) {
		row = &((BUILDING_PROTO_VIEW*) lpGebaeudePROT)[(unsigned char) *buildingRecord];
		if (row->type != 6 && (row->type != 4 || *(int*) (buildingRecord + 0x65) !=
													 *(int*) (gm_EntityIdField + (int) gm_LocalPlayerSlot * 540))) {
			return;
		}
	}
	if (d2_VisitedBuilding != zero) {
		hit = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != zero) {
		hit = d2_InteriorBuilding;
	}
	one = 1;
	d2_EnteredBuildingEntity = buildingRecord;
	d2_EnteredBuildingObjekt = gm_QueryEntities(*(int*) (buildingRecord + 0x5d), one, one, objektId);
	if (*buildingRecord == 0x47) {
		d2_EnteredBuildingObjekt = gm_QueryEntities(*(int*) (buildingRecord + 0x5d), one, zero, 0xfd);
	}
	strcpy(d2_EnteredBuildingObjektName, entryText);
	d2_InsideBuildingActive = one;
	if (d2_EnteredBuildingObjekt != zero && *(unsigned short*) d2_EnteredBuildingObjekt != zero) {
		if (d2_EnteredBuildingObjekt != sv_SelectedBuilding) {
			if (buildingRecord == hit) {
				if (gm_CheckEntityType(hit) != zero) {
					*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuildingObjekt;
					if (sv_SelectedBuilding != zero) {
						d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth + 1;
						return;
					}
					d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
					return;
				}
			}
			old = sv_SelectedBuilding;
			saved = d2_SceneOverlayModalCount;
			*(unsigned short*) (buildingRecord + 0x29) = *(unsigned short*) d2_EnteredBuildingObjekt;
			if (gm_CheckEntityType(buildingRecord) == zero && gm_IsWarehouse(buildingRecord) == zero) {
				sv_SelectedBuilding = d2_EnteredBuildingObjekt;
				d2_InsideBuildingActive = zero;
				d2_SceneOverlayModalCount = zero;
				n = init_EnsureObjektSceneContext(d2_EnteredBuildingObjekt);
				if (((SCENE_CONTEXT_VIEW*) d3_Universes)[n].needs_load != zero) {
					init_LoadObjektScene(*(unsigned short*) d2_EnteredBuildingObjekt);
				}
				sv_SelectedBuilding = old;
				d2_InsideBuildingActive = one;
				d2_SceneOverlayModalCount = saved;
			}
			main_ExitToFrameHandler(ENTER_BUILDING_HUD);
			return;
		}
		if (main_FrameLoopDepth > main_BaseFrameLoopDepth) {
			d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth;
			return;
		}
		d2_InsideBuildingActive = zero;
		return;
	}
	if (((hit == buildingRecord)) && ((d2_InteriorBuilding == zero))) {
		d2_InsideBuildingActive = zero;
		return;
	}
	main_ExitToFrameHandler(ENTER_BUILDING_HUD);
}
unsigned char _dpad_7e2708[88];
