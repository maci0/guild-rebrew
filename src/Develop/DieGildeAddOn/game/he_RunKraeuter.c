#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLD)
#define KRAEUTER_MOVEMENT_TEXT 0x6274b8
#define KRAEUTER_TECH_SCALE 0x5eec08
#else
#define KRAEUTER_MOVEMENT_TEXT 0x6a6508
#define KRAEUTER_TECH_SCALE 0x665eb0
#endif

#include <math.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned char* lpGebaeudePROT;
typedef struct { unsigned char kind; unsigned char unknown01[0x24c]; } Building560290;
extern float g_696540[];
extern float g_696550[];
extern double g_6629c8;
extern double g_662908;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern unsigned char gm_ActiveTownIndex;

int __cdecl gm_GetSeason(int*);
void __cdecl gm_AddTime(int, int, int, int);
void* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl d3_TransformPoint(int, int, float*);
void* __cdecl gm_FindNextFilteredEntity(void);
int __cdecl gm_LookupEntityRecordById(int);
void __cdecl cm_SendCancelCharacterActions(int);
void __cdecl ch_StartMovement(int, int, int, int, int, char*);
int __cdecl gm_IsEntityAtBuilding(int, int);
void __cdecl he_AssignActionSlot(int, int, int, int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, ...);
int __cdecl gm_GetBuildingTechEffect(unsigned char*, int, int);
int __cdecl gm_RandomMod(unsigned short);
int __cdecl gm_eval_SlotVoll(char*, int, int);
char* __cdecl gm_FindBuildingOwner(unsigned char*);
int __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
void __cdecl he_FreeAction(char*);

/* One step of the building placement state machine: validate the current
 * cell, pick the nearest matching entity or neighbour, place the icon and
 * advance the state. */
/* ADDRESS: GOLDTL 0x00560290 */
/* ADDRESS: GOLDDE 0x00546460 */
void __cdecl he_RunKraeuter(char* action)
{
	char name[512];
	char text[1024];
	int win;
	int value;
	BUILDING_RECORD* nearest;
	int rec;
	int i;
	int t;
	BUILDING_RECORD* e;

	win = gm_GetSeason(&gm_GameTime);
	value = gm_GameTimeHour & 0xffff;
	nearest = 0;
	if ((g_696550[win] <= (float) value || (float) value < g_696540[win]) && *(int*) (action + 0x70) != -1 && *(int*) (action + 0x70) != -2) {
		gm_AddTime((int) (action + 0x52), 0, 5, 0);
		return;
	}
	if (*(unsigned short*) (action + 8) != 0xffff && *(int*) (action + 0xc) != -1) {
		switch (*(int*) (action + 0x70)) {
		case 1: {
			float here[4];
			float nextp[4];
			float best;
			float dx;
			float dy;
			float dz;
			float dist;

			e = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!e) {
				goto nearest_failed;
			}
			best = 1.0e8f;
			d3_TransformPoint(e->f_61.s32, e->f_61.s32 + 0x4c, here);
			e = gm_StartFilteredEntitySearch(1, 5, 0xb);
			if (!e) {
				goto nearest_failed;
			}
			do {
				d3_TransformPoint(e->f_61.s32, e->f_61.s32 + 0x4c, nextp);
				dx = nextp[0] - here[0];
				dy = nextp[1] - here[1];
				dz = nextp[2] - here[2];
				dist = (float) sqrt(dz * dz + dy * dy + dx * dx);
				if (dist < best) {
					best = dist;
					nearest = e;
				}
				e = gm_FindNextFilteredEntity();
			} while (e);
			if (!nearest) {
				nearest_failed:
				*(int*) (action + 0x70) = -1;
				return;
			}
			*(int*) (action + 0xb4) = nearest->entity_id.s32;
			for (i = 0; i < *(unsigned char*) (action + 0xac); i++) {
				if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[i])) {
					cm_SendCancelCharacterActions(((int*) (action + 0x8c))[i]);
					ch_StartMovement(((int*) (action + 0x8c))[i], nearest->entity_id.s32, -1, 0, 0, (char*) KRAEUTER_MOVEMENT_TEXT);
				}
			}
			*(int*) (action + 0x70) = *(int*) (action + 0x70) + 1;
			return;
		}
		case 2: {
			unsigned char* v9;

			v9 = (unsigned char*) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0xb4));
			if (!v9) {
				*(int*) (action + 0x70) = -1;
				return;
			}
			for (i = 0; i < *(unsigned char*) (action + 0xac); i++) {
				rec = gm_LookupEntityRecordById(((int*) (action + 0x8c))[i]);
				if (rec && !gm_IsEntityAtBuilding(rec, (int) v9)) {
					*(int*) (action + 0x70) = 2;
					gm_AddTime((int) (action + 0x52), 0, 5, 0);
					return;
				}
			}
			*(int*) (action + 0x70) = 3;
			gm_AddTime((int) (action + 0x52), 0, 10, 0);
			return;
		}
		case 3: {
			int found;

			found = 0;
			e = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!e) {
				*(int*) (action + 0x70) = -1;
				return;
			}
			for (i = 0; i < *(unsigned char*) (action + 0xac); i++) {
				if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[i])) {
					found |= 1;
					cm_SendCancelCharacterActions(((int*) (action + 0x8c))[i]);
					ch_StartMovement(((int*) (action + 0x8c))[i], e->entity_id.s32, *(int*) (action + 0xb0), 0, 0, (char*) KRAEUTER_MOVEMENT_TEXT);
				}
			}
			if (found) {
				*(int*) (action + 0x70) = 4;
				gm_AddTime((int) (action + 0x52), 0, 5, 0);
				return;
			}
			break;
		}
		case 4: {
			double scale;
			OBJECT_INSTANCE* q;
			unsigned char* v9;
			unsigned short* id;

			v9 = (unsigned char*) gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!v9) {
				break;
			}
			for (i = 0; i < *(unsigned char*) (action + 0xac); i++) {
				rec = gm_LookupEntityRecordById(((int*) (action + 0x8c))[i]);
				if (rec && !gm_IsEntityAtBuilding(rec, (int) v9)) {
					*(int*) (action + 0x70) = 4;
					gm_AddTime((int) (action + 0x52), 0, 5, 0);
					return;
				}
			}
			for (i = 0; i < *(unsigned char*) (action + 0xac); i++) {
				id = (unsigned short*) gm_LookupEntityRecordById(((int*) (action + 0x8c))[i]);
				if (id) {
					he_AssignActionSlot(0, 0, *id, 0);
				}
			}
			q = gm_QueryEntities(*(int*) (v9 + 0x5d), 2, 6, 0, 0x2a);
			if (!q) {
				break;
			}
			win = gm_GetSeason(&gm_GameTime);
			if (((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*v9].category == 0x20) {
				scale = (double) gm_GetBuildingTechEffect(v9, 0x1e, 1) * *(double*) KRAEUTER_TECH_SCALE + 1.0;
				t = gm_RandomMod(6) & 0xffff;
				t = (int) ((double) ((t + 9) * *(unsigned char*) (action + 0xac)) * scale);
			} else {
				scale = (double) gm_GetBuildingTechEffect(v9, 0xb, 1) * *(double*) KRAEUTER_TECH_SCALE + 1.0;
				t = gm_RandomMod(6) & 0xffff;
				t = (int) ((double) ((t + 9) * *(unsigned char*) (action + 0xac)) * scale);
			}
			if (win == 3 && !(*(v9 + 0x5b) & 0x20)) {
				t = (int) ((double) t * 0.5);
			}
			rec = gm_eval_SlotVoll((char *) q, *(unsigned short*) (action + 0xae), t);
			if (!*(unsigned short*) (action + 0xae)) {
				break;
			}
			id = (unsigned short*) gm_FindBuildingOwner(v9);
			if (rec) {
				cm_SendSellObjekt(q->entity_id.s32, -1, *(unsigned short*) (action + 0xae), rec, gm_ActiveTownIndex, 0);
				io_FormatTextBuffer(text, 0x1802, 0x17fd, v9);
				io_FormatTextBuffer(name, 0x1803, rec, *(unsigned short*) (action + 0xae) * 2 + 0x9a8);
				strcat(text, name);
			} else {
				io_FormatTextBuffer(text, 0x1804, 0x17fd, v9);
			}
			if ((((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (action + 8)].entity_state == 6
					|| ((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (action + 8)].entity_state == 7)
				&& (!id || !(*(unsigned char*) ((int) id + 0x1b4) & 1))) {
				he_MessageBoxQuickjump(((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (action + 8)].entity_id, -1, text, 0, 0x5ec,
					*(int*) (v9 + 1), *(int*) (action + 0xb0), 0, 0);
			}
			break;
		}
		case -2:
		case -1:
			e = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (action + 0x10));
			if (!e) {
				break;
			}
			for (i = 0; i < *(unsigned char*) (action + 0xac); i++) {
				if (gm_LookupEntityRecordById(((int*) (action + 0x8c))[i])) {
					cm_SendCancelCharacterActions(((int*) (action + 0x8c))[i]);
					ch_StartMovement(((int*) (action + 0x8c))[i], e->entity_id.s32, *(int*) (action + 0xb0), 0, 0, (char*) KRAEUTER_MOVEMENT_TEXT);
				}
			}
			break;
		default:
			return;
		}
	}
	he_FreeAction(action);
}
