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
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
void __cdecl gm_ResolveEntityById(void*, void*, int, int);
void __cdecl he_AssignActionSlot(char*, int, int, int);
void __cdecl he_FreeAction(char*);
int __cdecl gm_GetBuildingTechEffect(char*, int, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
double __cdecl gm_CalcAvgEntityFavor(int, int, char*);
int __cdecl gm_CalcElapsedWorkMinutes(char*, char*, int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int __cdecl gm_CompareGameTime(char*, char*);
void __cdecl gm_AddTime(char*, int, int, int);
void __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);

extern char gm_EntitySlotTable[];
extern char gm_GameTime[];
extern char* gm_CityEntity;
extern unsigned char gm_ActiveTownIndex;
extern char* lpObjektePROT;
extern double g_6629c8;
extern double g_662908;

/* ADDRESS: GOLDTL 0x00571240 */
/* ADDRESS: GOLDDE 0x005571f0 */
void __cdecl he_RunAbbau(HE_ACTION_RECORD* self)
{
	char* node;
	float total;
	float prev;
	char* o1;
	char* o2;
	char buf[0x100];
	ENTITY_SLOT* map;
	char* entry;
	char* row;
	OBJECT_INSTANCE* q;
	int i;
	int n;

	map = 0;
	gm_ResolveEntityById(&node, 0, 0, self->f_b8);
	if (node == 0) {
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i]) + 0x17c) == ((char *) self))
				he_AssignActionSlot(0, 0, *(unsigned short*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i])), 0);
		}
		he_FreeAction((char *) self);
		return;
	}
	if (((BUILDING_RECORD*) node)->slot_index.u16 != 0xffff) {
		row = ((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[((BUILDING_RECORD*) node)->slot_index.u16]);
		if (row != gm_CityEntity)
			map = row;
	}
	switch (self->f_70) {
	case 0:
		self->f_70 += 1;
		return;
	case 1:
		if (self->f_14 == 0 && self->f_18 == 0) {
			self->f_70 = 2;
			return;
		}
		gm_ResolveEntityById(&node, 0, 0, self->f_b8);
		total = gm_GetBuildingTechEffect(node, 1, 1) * 0.01 + g_6629c8;
		if (self->f_c8.u8 >= 0x3c) {
			for (i = 0; i < 8; i++) {
				if (map == 0)
					goto skip_map;
				if (((int*) (((char *) self) + 0x8c))[i] != -1) {
					n = ((BUILDING_RECORD*) node)->f_41;
					if (n != 2)
						cm_RequestCopyEntityData(map->entity_id.s32, ((int*) (((char *) self) + 0x8c))[i], 2 - n, 0);
				}
			}
			self->f_c4.f32 = ((gm_CalcAvgEntityFavor(map->entity_index.u16, 8, ((char *) self) + 0x8c)
				- g_662908) * 0.25);
skip_map:
			self->f_c8.u8 = 0;
		}
		n = gm_CalcElapsedWorkMinutes(((char *) self) + 0x60, gm_GameTime, 0);
		if (n > 0)
			self->f_c8.u8 += n;
		total = total + self->f_c4.f32;
		if (gm_CompareGameTime(((char *) self) + 0x52, gm_GameTime) >= 0)
			return;
		do {
			entry = ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[self->f_ac.u16]);
			prev = self->f_b0;
			n = gm_CalcElapsedWorkMinutes(((char *) self) + 0x60, ((char *) self) + 0x52, 0)
				* (self->f_18 + self->f_14 * 2);
			self->f_b0 = (prev - n * total);
			while (self->f_b0 <= 0) {
				gm_ResolveEntityById(0, &o1, 0, self->f_bc);
				q = gm_QueryEntities(((OBJECT_INSTANCE*) o1)->children, 1, 0, self->f_ac.u16);
				gm_ResolveEntityById(0, &o2, 0, self->f_c0);
				if (q == 0) {
					io_FormatTextBuffer(buf, 0x1bb7, self->f_ac.u16 * 2 + 0x9a8, node);
					he_MessageBoxQuickjump(*(int*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[self->house]) + 4),
						-1, buf, 0, 0x5f1, ((BUILDING_RECORD*) node)->entity_id.s32, -1, 0, "_NACHRICHTEN_HS_07");
					for (i = 0; i < 768; i++) {
						if (*(char**) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i]) + 0x17c) == ((char *) self))
							he_AssignActionSlot(node, 0, *(unsigned short*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i])), 0);
					}
					he_FreeAction((char *) self);
					return;
				}
				n = ((OBJECT_PROTOTYPE *)entry)->value_036;
				if (n >= q->f_e)
					n = q->f_e;
				cm_SendSellObjekt(self->f_c0, self->f_bc, self->f_ac.u16,
					n, gm_ActiveTownIndex, 0);
				self->f_b0 += *(int *)&((OBJECT_PROTOTYPE *)entry)->value_022;
				self->f_b4.f32 = self->f_b0;
			}
			*(pos14_7f4c00*) (((char *) self) + 0x60) = *(pos14_7f4c00*) (((char *) self) + 0x52);
			gm_AddTime(((char *) self) + 0x52, 0, 0, 5);
		} while (gm_CompareGameTime(((char *) self) + 0x52, gm_GameTime) < 0);
		return;
	case 2:
		if (self->f_14 > 0 || self->f_18 > 0) {
			self->f_70 = 1;
			return;
		}
		gm_ResolveEntityById(&node, 0, 0, self->f_b8);
		if (node == 0) {
			self->f_70 = -1;
			return;
		}
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i]) + 0x17c) == ((char *) self))
				he_AssignActionSlot(node, 0, *(unsigned short*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i])), 0);
		}
		he_FreeAction((char *) self);
		return;
	case -2:
	case -1:
		for (i = 0; i < 768; i++) {
			if (*(char**) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i]) + 0x17c) == ((char *) self))
				he_AssignActionSlot(0, 0, *(unsigned short*) (((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[i])), 0);
		}
		he_FreeAction((char *) self);
		return;
	}
}
