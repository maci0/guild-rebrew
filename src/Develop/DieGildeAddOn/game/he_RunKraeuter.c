#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"

#include <math.h>
#include <string.h>
extern unsigned char* lpGebaeudePROT;
typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} Building560290;
extern float gm_BuildingOpenHours[];
extern float gm_BuildingCloseHours[];
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern unsigned char gm_ActiveTownIndex;

int gm_GetSeason(int*);
void gm_AddTime(int, int, int, int);
void* gm_StartFilteredEntitySearch(int, int, int);
void d3_TransformPoint(int, int, float*);
void* gm_FindNextFilteredEntity(void);
int gm_LookupEntityRecordById(int);
void ch_StartMovement(int, int, int, int, int, char*);
int gm_IsEntityAtBuilding(int, int);
int gm_QueryEntities(int, int, ...);
int gm_GetBuildingTechEffect(unsigned char*, int, int);
int gm_RandomMod(unsigned short);
int gm_eval_SlotVoll(char*, int, int);
char* gm_FindBuildingOwner(unsigned char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void he_FreeAction(char*);

/* One step of the building placement state machine: validate the current
 * cell, pick the nearest matching entity or neighbour, place the icon and
 * advance the state. */
/* ADDRESS: GOLDTL 0x00560290 */
/* ADDRESS: GOLDDETL 0x00546460 */
/* ADDRESS: GOLDDE 0x00557e20 */
void he_RunKraeuter(char* action)
{
	struct {
		char text[1024];
		char name[512];
	} buf;
	int win;
	int value;
	BUILDING_RECORD* nearest;
	int rec;

	win = gm_GetSeason(&gm_GameTime);
	value = gm_GameTimeHour & 0xffff;
	nearest = 0;
	if ((!(gm_BuildingCloseHours[win] <= (float) value) && !((float) value < gm_BuildingOpenHours[win])) ||
		((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		if (((HE_ACTION_RECORD*) action)->house != 0xffff && ((HE_ACTION_RECORD*) action)->owner != -1) {
			switch (((HE_ACTION_RECORD*) action)->action_state) {
			case 1: {
				float here[4];
				float nextp[4];
				float best;
				float dx;
				float dy;
				float dz;
				float dist;
				BUILDING_RECORD* cur;
				int idx;

				cur = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!cur) {
					goto nearest_failed;
				}
				best = 1.0e8f;
				d3_TransformPoint(cur->scene_object.s32, cur->scene_object.s32 + 0x4c, here);
				cur = gm_StartFilteredEntitySearch(1, 5, 0xb);
				if (!cur) {
					goto nearest_failed;
				}
				do {
					d3_TransformPoint(cur->scene_object.s32, cur->scene_object.s32 + 0x4c, nextp);
					dx = nextp[0] - here[0];
					dy = nextp[1] - here[1];
					dz = nextp[2] - here[2];
					dist = sqrt(dz * dz + dy * dy + dx * dx);
					if (dist < best) {
						best = dist;
						nearest = cur;
					}
					cur = gm_FindNextFilteredEntity();
				} while (cur);
				if (!nearest) {
				nearest_failed:
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				((HE_ACTION_RECORD*) action)->f_b4.s32 = nearest->entity_id.s32;
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx])) {
						cm_SendCancelCharacterActions(((int*) (action + 0x8c))[idx]);
						ch_StartMovement(((int*) (action + 0x8c))[idx], nearest->entity_id.s32, -1, 0, 0, "Kr\xe4uter");
					}
				}
				((HE_ACTION_RECORD*) action)->action_state = ((HE_ACTION_RECORD*) action)->action_state + 1;
				return;
			}
			case 2: {
				unsigned char* target_building;
				int idx;

				target_building = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.u32);
				if (!target_building) {
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					rec = gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx]);
					if (rec && !gm_IsEntityAtBuilding(rec, (int) target_building)) {
						((HE_ACTION_RECORD*) action)->action_state = 2;
						gm_AddTime((int) (action + 0x52), 0, 5, 0);
						return;
					}
				}
				((HE_ACTION_RECORD*) action)->action_state = 3;
				gm_AddTime((int) (action + 0x52), 0, 10, 0);
				return;
			}
			case 3: {
				BUILDING_RECORD* ent;
				int found;
				int idx;

				found = 0;
				ent = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!ent) {
					((HE_ACTION_RECORD*) action)->action_state = -1;
					return;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx])) {
						found |= 1;
						cm_SendCancelCharacterActions(((int*) (action + 0x8c))[idx]);
						ch_StartMovement(
							((int*) (action + 0x8c))[idx],
							ent->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0,
							"Kr\xe4uter"
						);
					}
				}
				if (found) {
					((HE_ACTION_RECORD*) action)->action_state = 4;
					gm_AddTime((int) (action + 0x52), 0, 5, 0);
					return;
				}
				break;
			}
			case 4: {
				char* q;
				unsigned char* target_building;
				unsigned short* id;
				int season;
				int idx;
				int amount;

				target_building = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!target_building) {
					break;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					rec = gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx]);
					if (rec && !gm_IsEntityAtBuilding(rec, (int) target_building)) {
						((HE_ACTION_RECORD*) action)->action_state = 4;
						gm_AddTime((int) (action + 0x52), 0, 5, 0);
						return;
					}
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					id = (unsigned short*) gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx]);
					if (id) {
						he_AssignActionSlot(0, 0, *id, 0);
					}
				}
				q = (char*) gm_QueryEntities(((BUILDING_RECORD*) target_building)->object_list_head.s32, 2, 6, 0, 0x2a);
				if (!q) {
					break;
				}
				season = gm_GetSeason(&gm_GameTime);
				if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*target_building].category == 0x20) {
					amount =
						((double) gm_GetBuildingTechEffect(target_building, 0x1e, 1) * 0.011111111111111112 + 1.0) *
						(double) (((gm_RandomMod(6) & 0xffff) + 9) * ((HE_ACTION_RECORD*) action)->f_ac.u8[0]);
				}
				else {
					amount = ((double) gm_GetBuildingTechEffect(target_building, 0xb, 1) * 0.011111111111111112 + 1.0) *
							 (double) (((gm_RandomMod(6) & 0xffff) + 9) * ((HE_ACTION_RECORD*) action)->f_ac.u8[0]);
				}
				if (season == 3 && !(*(target_building + 0x5b) & 0x20)) {
					amount = ((double) amount * 0.5);
				}
				rec = gm_eval_SlotVoll(q, *(unsigned short*) (action + 0xae), amount);
				if (!*(unsigned short*) (action + 0xae)) {
					break;
				}
				amount = (int) gm_FindBuildingOwner(target_building);
				if (rec) {
					cm_SendSellObjekt(
						((OBJECT_INSTANCE*) q)->entity_id.s32,
						-1,
						*(unsigned short*) (action + 0xae),
						rec,
						gm_ActiveTownIndex,
						0
					);
					io_FormatTextBuffer(buf.text, 0x1802, 0x17fd, target_building);
					io_FormatTextBuffer(buf.name, 0x1803, rec, *(unsigned short*) (action + 0xae) * 2 + 0x9a8);
					strcat(buf.text, buf.name);
					if ((((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_state == 6 ||
						 ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_state ==
							 7) &&
						(!amount || !(((ENTITY_SLOT*) amount)->f_1b4.u8 & 1))) {
						he_MessageBoxQuickjump(
							((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_id,
							-1,
							buf.text,
							0,
							0x5ec,
							((BUILDING_RECORD*) target_building)->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0
						);
					}
					break;
				}
				else {
					io_FormatTextBuffer(buf.text, 0x1804, 0x17fd, target_building);
					if ((((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_state == 6 ||
						 ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_state ==
							 7) &&
						(!amount || !(((ENTITY_SLOT*) amount)->f_1b4.u8 & 1))) {
						he_MessageBoxQuickjump(
							((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_id,
							-1,
							buf.text,
							0,
							0x5ec,
							((BUILDING_RECORD*) target_building)->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0
						);
					}
					break;
				}
			}
			case -2:
			case -1: {
				BUILDING_RECORD* ent;
				int idx;

				ent = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
				if (!ent) {
					break;
				}
				for (idx = 0; idx < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; idx++) {
					if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[idx])) {
						cm_SendCancelCharacterActions(((int*) (action + 0x8c))[idx]);
						ch_StartMovement(
							((int*) (action + 0x8c))[idx],
							ent->entity_id.s32,
							((HE_ACTION_RECORD*) action)->f_b0,
							0,
							0,
							"Kr\xe4uter"
						);
					}
				}
				break;
			}
			default:
				return;
			}
		}
		he_FreeAction(action);
	}
	else {
		gm_AddTime((int) (action + 0x52), 0, 5, 0);
	}
}
