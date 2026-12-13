#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern double dbl_inv_90;
extern char str_Kraeuter[8];

#include <math.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned char* lpGebaeudePROT;
typedef struct { unsigned char kind; unsigned char unknown01[0x24c]; } Building560290;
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
/* ADDRESS: GOLDDE 0x00546460 */
void he_RunKraeuter(char* action)
{
	char name[512];
	char text[1024];
	int value;
	int win;
	int i;
	int rec;
	int t;
	BUILDING_RECORD* e;
	BUILDING_RECORD* nearest;

	win = gm_GetSeason(&gm_GameTime);
	value = gm_GameTimeHour & 0xffff;
	nearest = 0;
	if (((float) value >= gm_BuildingCloseHours[win] || gm_BuildingOpenHours[win] > (float) value) &&
		-1 != ((HE_ACTION_RECORD*) action)->f_70 && -2 != ((HE_ACTION_RECORD*) action)->f_70) {
		gm_AddTime((int) (action + 0x52), 0, 5, 0);
		return;
	}
	if (0xffff != ((HE_ACTION_RECORD*) action)->house && -1 != ((HE_ACTION_RECORD*) action)->owner) {
		switch (((HE_ACTION_RECORD*) action)->f_70) {
		case 1: {
			float here[4];
			float nextp[4];
			float best;
			float dx;
			float dy;
			float dz;
			float dist;
			BUILDING_RECORD* cur;

			cur = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!cur) {
				goto nearest_failed;
			}
			best = 1.0e8f;
			d3_TransformPoint(cur->f_61.s32, cur->f_61.s32 + 0x4c, here);
			cur = gm_StartFilteredEntitySearch(1, 5, 0xb);
			if (!cur) {
				goto nearest_failed;
			}
			do {
				d3_TransformPoint(cur->f_61.s32, cur->f_61.s32 + 0x4c, nextp);
				dx = nextp[0] - here[0];
				dy = nextp[1] - here[1];
				dz = nextp[2] - here[2];
				dist = sqrt(dz * dz + dy * dy + dx * dx);
				if (best > dist) {
					best = dist;
					nearest = cur;
				}
				cur = gm_FindNextFilteredEntity();
			} while (e);
			if (!nearest) {
			nearest_failed:
				((HE_ACTION_RECORD*) action)->f_70 = -1;
				return;
			}
			((HE_ACTION_RECORD*) action)->f_b4.s32 = nearest->entity_id.s32;
			for (i = 0; i < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; i++) {
				if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[i])) {
					cm_SendCancelCharacterActions(((int*) (action + 0x8c))[i]);
					ch_StartMovement(((int*) (action + 0x8c))[i], nearest->entity_id.s32, -1, 0, 0, str_Kraeuter);
				}
			}
			((HE_ACTION_RECORD*) action)->f_70 = ((HE_ACTION_RECORD*) action)->f_70 + 1;
			return;
		}
		case 2: {
			unsigned char* v9;

			v9 = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_b4.u32);
			if (!v9) {
				((HE_ACTION_RECORD*) action)->f_70 = -1;
				return;
			}
			for (i = 0; i < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; i++) {
				rec = gm_LookupEntityRecordById(((int*) (action + 0x8c))[i]);
				if (rec && !gm_IsEntityAtBuilding(rec, (int) v9)) {
					((HE_ACTION_RECORD*) action)->f_70 = 2;
					gm_AddTime((int) (action + 0x52), 0, 5, 0);
					return;
				}
			}
			((HE_ACTION_RECORD*) action)->f_70 = 3;
			gm_AddTime((int) (action + 0x52), 0, 10, 0);
			return;
		}
		case 3: {
			int found;
			BUILDING_RECORD* cur;

			found = 0;
			cur = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!cur) {
				((HE_ACTION_RECORD*) action)->f_70 = -1;
				return;
			}
			for (i = 0; i < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; i++) {
				if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[i])) {
					found |= 1;
					cm_SendCancelCharacterActions(((int*) (action + 0x8c))[i]);
					ch_StartMovement(
						((int*) (action + 0x8c))[i],
						cur->entity_id.s32,
						((HE_ACTION_RECORD*) action)->f_b0,
						0,
						0,
						str_Kraeuter
					);
				}
			}
			if (found) {
				((HE_ACTION_RECORD*) action)->f_70 = 4;
				gm_AddTime((int) (action + 0x52), 0, 5, 0);
				return;
			}
			break;
		}
		case 4: {
			double scale;
			char* q;
			unsigned char* v9;
			unsigned short* id;
			int season;
			int full;

			v9 = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!v9) {
				break;
			}
			for (i = 0; i < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; i++) {
				rec = gm_LookupEntityRecordById(((int*) (action + 0x8c))[i]);
				if (rec && !gm_IsEntityAtBuilding(rec, (int) v9)) {
					((HE_ACTION_RECORD*) action)->f_70 = 4;
					gm_AddTime((int) (action + 0x52), 0, 5, 0);
					return;
				}
			}
			for (i = 0; i < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; i++) {
				id = (unsigned short*) gm_LookupEntityRecordById(((int*) (action + 0x8c))[i]);
				if (id) {
					he_AssignActionSlot(0, 0, *id, 0);
				}
			}
			q = (char*) gm_QueryEntities(((BUILDING_RECORD*) v9)->f_5d.s32, 2, 6, 0, 0x2a);
			if (!q) {
				break;
			}
			season = gm_GetSeason(&gm_GameTime);
			if (0x20 == ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*v9].category) {
				scale = (double) gm_GetBuildingTechEffect(v9, 0x1e, 1) * dbl_inv_90 + 1.0;
				t = gm_RandomMod(6) & 0xffff;
				t = ((double) ((t + 9) * ((HE_ACTION_RECORD*) action)->f_ac.u8[0]) * scale);
			}
			else {
				scale = (double) gm_GetBuildingTechEffect(v9, 0xb, 1) * dbl_inv_90 + 1.0;
				t = gm_RandomMod(6) & 0xffff;
				t = ((double) ((t + 9) * ((HE_ACTION_RECORD*) action)->f_ac.u8[0]) * scale);
			}
			if (season == 3 && !(*(v9 + 0x5b) & 0x20)) {
				t = ((double) t * 0.5);
			}
			full = gm_eval_SlotVoll(q, *(unsigned short*) (action + 0xae), t);
			if (!*(unsigned short*) (action + 0xae)) {
				break;
			}
			id = (unsigned short*) gm_FindBuildingOwner(v9);
			if (full) {
				cm_SendSellObjekt(
					((OBJECT_INSTANCE*) q)->entity_id.s32,
					-1,
					*(unsigned short*) (action + 0xae),
					full,
					gm_ActiveTownIndex,
					0
				);
				io_FormatTextBuffer(text, 0x1802, 0x17fd, v9);
				io_FormatTextBuffer(name, 0x1803, full, *(unsigned short*) (action + 0xae) * 2 + 0x9a8);
				strcat(text, name);
			}
			else {
				io_FormatTextBuffer(text, 0x1804, 0x17fd, v9);
			}
			if ((((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_state == 6 ||
				 ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_state == 7) &&
				(!id || !(((ENTITY_SLOT*) id)->f_1b4.u8 & 1))) {
				he_MessageBoxQuickjump(
					((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_id,
					-1,
					text,
					0,
					0x5ec,
					((BUILDING_RECORD*) v9)->entity_id.s32,
					((HE_ACTION_RECORD*) action)->f_b0,
					0,
					0
				);
			}
			break;
		}
		case -2:
		case -1:
			e = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!e) {
				break;
			}
			for (i = 0; i < ((HE_ACTION_RECORD*) action)->f_ac.u8[0]; i++) {
				if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[i])) {
					cm_SendCancelCharacterActions(((int*) (action + 0x8c))[i]);
					ch_StartMovement(
						((int*) (action + 0x8c))[i],
						e->entity_id.s32,
						((HE_ACTION_RECORD*) action)->f_b0,
						0,
						0,
						str_Kraeuter
					);
				}
			}
			break;
		default:
			return;
		}
	}
	he_FreeAction(action);
}
