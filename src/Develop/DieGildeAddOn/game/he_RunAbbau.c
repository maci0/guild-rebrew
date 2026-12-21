/*
 * Kugel flight state machine, one step per frame.
 *
 * The handle at self+0xb8 resolves to a map slot; self+0x27 of that object
 * gives the slot index and 0x7f4ca0 + index * 0x21c is the map entry, unless
 * it is the current-entry pointer at 0x773da8.
 *
 * State word at self+0x70: negative unlinks the instance, 0 arms state 1,
 * 1 lets the ball start and sets the flight counters, 2 waits until both
 * counters have drained and then restarts. The two counters at self+0x14 and
 * self+0x18 weight the travel time; the ball position at self+0xb0 is summed
 * until it turns positive, and a negative socket test repeats the loop.
 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): declares OBJECT_PROTOTYPE for the native build. */
#include "Develop/client_types.h"
void gm_ResolveEntityById(void*, void*, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(char*);
int gm_GetBuildingTechEffect(char*, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
double gm_CalcAvgEntityFavor(int, int, char*);
typedef struct Time Time;
int gm_CalcElapsedWorkMinutes(Time* start, Time* end, char* building);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int gm_CompareGameTime(char* first_time, char* second_time);
void gm_AddTime(char*, int, int, int);
void cm_SendSellObjekt(int, int, int, int, unsigned char, int);

extern char gm_GameTime[];
extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
extern char* lpObjektePROT;
extern double dbl_1_0_alt;
extern double dbl_0_5;

/* ADDRESS: GOLD 0x00568e80 */
/* ADDRESS: GOLDTL 0x00571240 */
/* ADDRESS: GOLDDETL 0x005571f0 */
/* ADDRESS: GOLDDE 0x00568be0 */
void he_RunAbbau(char* self)
{
	char* node;
	float total;
	float prev;
	char* o1;
	char* o2;
	char buf[0x100];
	ENTITY_SLOT* map;
	char* entry;
	OBJECT_INSTANCE* q;
	int i;
	int n;

	map = 0;
	gm_ResolveEntityById(&node, 0, 0, ((HE_ACTION_RECORD*) self)->f_b8);
	if (node == 0) {
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]) + 0x17c) == self) {
				((void (*)(char*, int, int, int)) he_AssignActionSlot)(
					0,
					0,
					*(unsigned short*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i])),
					0
				);
			}
		}
		he_FreeAction(self);
		return;
	}
	if (((BUILDING_RECORD*) node)->slot_index.u16 != 0xffff &&
		(char*) gm_EntitySlotTable + ((BUILDING_RECORD*) node)->slot_index.u16 * sizeof(ENTITY_RECORD) !=
			gm_CityEntity) {
		map = (ENTITY_SLOT*) ((char*) gm_EntitySlotTable +
							  ((BUILDING_RECORD*) node)->slot_index.u16 * sizeof(ENTITY_RECORD));
	}
	switch (((HE_ACTION_RECORD*) self)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) self)->action_state += 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) self)->f_14 == 0 && ((HE_ACTION_RECORD*) self)->f_18 == 0) {
			((HE_ACTION_RECORD*) self)->action_state = 2;
			return;
		}
		gm_ResolveEntityById(&node, 0, 0, ((HE_ACTION_RECORD*) self)->f_b8);
		total = gm_GetBuildingTechEffect(node, 1, 1) * 0.01 + dbl_1_0_alt;
		if (((HE_ACTION_RECORD*) self)->f_c8.u8 >= 0x3c) {
			for (i = 0; i < 8; i++) {
				if (map == 0) {
					goto skip_map;
				}
				if (((int*) (self + 0x8c))[i] != -1) {
					n = ((BUILDING_RECORD*) node)->work_intensity_level;
					if (n != 2) {
						cm_RequestCopyEntityData(map->entity_id.s32, ((int*) (self + 0x8c))[i], 2 - n, 0);
					}
				}
			}
			((HE_ACTION_RECORD*) self)->f_c4.f32 =
				((gm_CalcAvgEntityFavor(map->entity_index.u16, 8, self + 0x8c) - dbl_0_5) * 0.25);
		skip_map:
			((HE_ACTION_RECORD*) self)->f_c8.u8 = 0;
		}
		n = ((int (*)(char*, char*, int)) gm_CalcElapsedWorkMinutes)(self + 0x60, gm_GameTime, 0);
		if (n > 0) {
			((HE_ACTION_RECORD*) self)->f_c8.u8 += n;
		}
		total = total + ((HE_ACTION_RECORD*) self)->f_c4.f32;
		if (gm_CompareGameTime(self + 0x52, gm_GameTime) >= 0) {
			return;
		}
		do {
			entry = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((HE_ACTION_RECORD*) self)->f_ac.u16]);
			prev = ((HE_ACTION_RECORD*) self)->f_b0;
			n = ((int (*)(char*, char*, int)) gm_CalcElapsedWorkMinutes)(self + 0x60, self + 0x52, 0) *
				(((HE_ACTION_RECORD*) self)->f_18 + ((HE_ACTION_RECORD*) self)->f_14 * 2);
			((HE_ACTION_RECORD*) self)->f_b0 = (prev - n * total);
			while (((HE_ACTION_RECORD*) self)->f_b0 <= 0) {
				gm_ResolveEntityById(0, &o1, 0, ((HE_ACTION_RECORD*) self)->f_bc);
				q = gm_QueryEntities(((OBJECT_INSTANCE*) o1)->children, 1, 0, ((HE_ACTION_RECORD*) self)->f_ac.u16);
				gm_ResolveEntityById(0, &o2, 0, ((HE_ACTION_RECORD*) self)->f_c0);
				if (q == 0) {
					io_FormatTextBuffer(buf, 0x1bb7, ((HE_ACTION_RECORD*) self)->f_ac.u16 * 2 + 0x9a8, node);
					he_MessageBoxQuickjump(
						*(int*) ((char*) gm_EntitySlotTable +
								 ((HE_ACTION_RECORD*) self)->house * sizeof(ENTITY_RECORD) + 4),
						-1,
						buf,
						0,
						0x5f1,
						((BUILDING_RECORD*) node)->entity_id.s32,
						-1,
						0,
						"_NACHRICHTEN_HS_07"
					);
					for (i = 0; i < 768; i++) {
						if (*(char**) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]) + 0x17c) == self) {
							((void (*)(char*, int, int, int)) he_AssignActionSlot)(
								node,
								0,
								*(unsigned short*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i])),
								0
							);
						}
					}
					he_FreeAction(self);
					return;
				}
				n = ((OBJECT_PROTOTYPE*) entry)->value_036;
				if (n >= q->quantity) {
					n = q->quantity;
				}
				cm_SendSellObjekt(
					((HE_ACTION_RECORD*) self)->f_c0,
					((HE_ACTION_RECORD*) self)->f_bc,
					((HE_ACTION_RECORD*) self)->f_ac.u16,
					n,
					gm_ActiveTownIndex,
					0
				);
				((HE_ACTION_RECORD*) self)->f_b0 += *(int*) &((OBJECT_PROTOTYPE*) entry)->value_022;
				((HE_ACTION_RECORD*) self)->f_b4.f32 = ((HE_ACTION_RECORD*) self)->f_b0;
			}
			*(pos14_7f4c00*) (self + 0x60) = *(pos14_7f4c00*) (self + 0x52);
			gm_AddTime(self + 0x52, 0, 0, 5);
		} while (gm_CompareGameTime(self + 0x52, gm_GameTime) < 0);
		return;
	case 2:
		if (((HE_ACTION_RECORD*) self)->f_14 > 0 || ((HE_ACTION_RECORD*) self)->f_18 > 0) {
			((HE_ACTION_RECORD*) self)->action_state = 1;
			return;
		}
		gm_ResolveEntityById(&node, 0, 0, ((HE_ACTION_RECORD*) self)->f_b8);
		if (node == 0) {
			((HE_ACTION_RECORD*) self)->action_state = -1;
			return;
		}
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]) + 0x17c) == self) {
				((void (*)(char*, int, int, int)) he_AssignActionSlot)(
					node,
					0,
					*(unsigned short*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i])),
					0
				);
			}
		}
		he_FreeAction(self);
		return;
	case -2:
	case -1:
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i]) + 0x17c) == self) {
				((void (*)(char*, int, int, int)) he_AssignActionSlot)(
					0,
					0,
					*(unsigned short*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i])),
					0
				);
			}
		}
		he_FreeAction(self);
		return;
	}
}
