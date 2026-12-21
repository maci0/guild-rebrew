#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char d3_Universes[];

/* Transport event step: on the first call starts the transport (flag */
/* +0xd0); afterwards, once the carrier arrived (within 100 units of +0xd8) */
/* or +0xd4 ran past 6, files the arrival message and schedules the next */
/* step (+0x84). */

typedef struct Level {
	unsigned char kind;
	char pad1[0x24c];
} Level;
/* SIZE 0x24d */

typedef struct Slot21c {
	char pad0[2];
	unsigned char kind;
	char pad3;
	int id;
	char pad8[0x214];
} Slot21c;
/* SIZE 0x21c */

typedef struct Handler {
	void (*fn)(void*, int);
	int arg;
} Handler;
/* SIZE 8 */

extern unsigned char* lpGebaeudePROT;
extern int d3_CurrentContextIndex;
extern Slot21c gm_EntitySlotTable[];
extern int main_FrameHandlerStack[];
extern int main_FrameLoopDepth;
extern char* d2_VisitedBuilding;
extern unsigned short* sv_SelectedBuilding;

char* gm_StartFilteredEntitySearch(int, ...);
char* gm_FindRecordById(int);
void he_ApplyTransportSpeedModifiers(char* e, char* r);
void cm_SendCancelCharacterActions(int);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
int cm_RequestMoveObjekt(int, int, int);
#include "Develop/Units/d3/client_scene_transform.h"
int gm_IsWarehouse(char*);
void cm_SendCreateAction0x38(int, int);
int cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
char* gm_FindBuildingPrimarySlot(char*);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int cm_SendSetHE(int, char*);
void d3_SelectSceneContext(int, int);
void d2_RunTradeInventoryPanel(void*, int);

/* ADDRESS: GOLDDETL 0x00543980 */
/* ADDRESS: GOLD 0x005555a0 */
/* ADDRESS: GOLDDE 0x00555350 */
void he_StepTransportCart(char* action)
{
	BUILDING_RECORD* transit_building;
	Level* origin_building_prototype;
	int saved_context_index;
	char arrival_message[0x400];
	BUILDING_RECORD* origin_building;
	char* destination_building;
	OBJECT_INSTANCE* transport;
	char* transport_scene_object;
	char* destination_primary_slot;
	unsigned char house_kind;
	unsigned short selected_building_word;

	transit_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 0, 0x44);
	gm_StartFilteredEntitySearch(1, 0, 0x45);
	origin_building = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b0);
	origin_building_prototype = (Level*) (lpGebaeudePROT + origin_building->type.u8 * sizeof(Level));
	destination_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.s32);
	saved_context_index = d3_CurrentContextIndex;
	transport = (OBJECT_INSTANCE*) gm_FindRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	if (transport == 0) {
		return;
	}
	he_ApplyTransportSpeedModifiers(action, (char*) transport);
	if (action[0xd0] == 0) {
		cm_SendCancelCharacterActions(transport->entity_id.s32);
		ch_StartMovement(
			transport->entity_id.s32,
			((BUILDING_RECORD*) destination_building)->entity_id.s32,
			-1,
			0,
			1,
			"Trans"
		);
		((HE_ACTION_RECORD*) action)->f_ec = cm_RequestMoveObjekt(
			transit_building->entity_id.s32,
			origin_building->entity_id.s32,
			transport->entity_id.s32
		);
		action[0xd0] = 1;
	}
	else {
		transport_scene_object = transport->scene_object;
		if (transport_scene_object != 0 && *(int*) (transport_scene_object + 0x128) == 0 &&
			((*(int*) (transport_scene_object + 0x88) == (int) &d3_Universes &&
			  CompareVector3WithinTolerance(
				  (float*) (*(char**) (transport_scene_object + 0x34) + 0x4c),
				  (float*) (action + 0xd8),
				  100.0f
			  )) ||
			 ((HE_ACTION_RECORD*) action)->f_d4 > 6)) {
			if (!gm_IsWarehouse(destination_building)) {
				((HE_ACTION_RECORD*) action)->f_ec = cm_RequestMoveObjekt(
					((BUILDING_RECORD*) destination_building)->entity_id.s32,
					transit_building->entity_id.s32,
					transport->entity_id.s32
				);
				cm_SendCreateAction0x38(transport->entity_id.s32, 0);
			}
			cm_RequestChangeBits(transport->entity_id.s32, 0x13, 1, 0, 0x40);
			if (gm_IsWarehouse(
					destination_building
				)) { /* NOLINT(bugprone-branch-clone): Preserve the two warehouse checks. */
				io_FormatTextBuffer(arrival_message, 0x1c43);
			}
			else if (origin_building_prototype->kind != 0x1d && origin_building_prototype->kind != 0x1f) {
				io_FormatTextBuffer(
					arrival_message,
					0x1c41,
					1,
					0x1c39,
					origin_building,
					((BUILDING_RECORD*) destination_building)->slot_index.u16,
					destination_building
				);
			}
			else if (gm_IsWarehouse(destination_building)) {
				io_FormatTextBuffer(arrival_message, 0x1c43);
			}
			else {
				io_FormatTextBuffer(arrival_message, 0x1c44, destination_building);
			}
			house_kind = gm_EntitySlotTable[((HE_ACTION_RECORD*) action)->house].kind;
			if (house_kind == 6 || house_kind == 7) {
				if (((Handler*) main_FrameHandlerStack)[main_FrameLoopDepth].fn == d2_RunTradeInventoryPanel) {
					if (d2_VisitedBuilding == destination_building) {
						goto done;
					}
					if (gm_IsWarehouse(destination_building) && sv_SelectedBuilding != 0) {
						selected_building_word = *sv_SelectedBuilding;
						if ((selected_building_word >= 0x92 && selected_building_word <= 0x97) ||
							selected_building_word == 0x2db) {
							goto done;
						}
					}
				}
				if (!(transport->f_20.c & 1) && action[0xf2] == 0) {
					destination_primary_slot = gm_FindBuildingPrimarySlot(destination_building);
					if (destination_primary_slot != 0) {
						he_MessageBoxQuickjump(
							gm_EntitySlotTable[((HE_ACTION_RECORD*) action)->house].id,
							transport->entity_id.s32,
							arrival_message,
							0,
							0x608,
							((BUILDING_RECORD*) destination_building)->entity_id.s32,
							((OBJECT_INSTANCE*) destination_primary_slot)->entity_id.s32,
							0,
							0
						);
					}
					else {
						he_MessageBoxQuickjump(
							gm_EntitySlotTable[((HE_ACTION_RECORD*) action)->house].id,
							transport->entity_id.s32,
							arrival_message,
							0,
							0x608,
							((BUILDING_RECORD*) destination_building)->entity_id.s32,
							-1,
							0,
							0
						);
					}
				}
			}
		done:
			((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(3, action);
		}
	}
	d3_SelectSceneContext(saved_context_index, 1);
}
