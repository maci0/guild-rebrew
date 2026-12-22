#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
extern char str_upgrade_meister_ai[19];
extern char* lpObjektePROT;
extern float flt_0_005, flt_128_0, flt_0_75;
extern char str_renovieren[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern int lpGebaeudePROT;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
unsigned short gm_RandomMod(int);
int gm_GetEntityMood(unsigned char* e);
int gm_CalculateGebaeudeValue(int, int);
char* gm_QueryEntities(int, int, int, int, ...);
float eval_ObjektPreis2Credits(int id, int pct);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_SendCopyEntityData(void*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* Picks a trade partner for the selected market stall and sends the offer.
 * The candidate list of the stall belongs to the entity table row of the
 * current shop; the first pass prefers a partner that the guild filter does
 * not already lock out, the fallback pass only accepts the first free one. */
#if defined(REBREW_GOLD)
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#elif defined(REBREW_GOLDDETL)
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#else
#define ENTITY_TABLE_BASE ((int) gm_EntitySlotTable)
#endif

/* ADDRESS: GOLDDETL 0x00476420 */
/* ADDRESS: GOLDTL 0x00487470 */
/* ADDRESS: GOLDDE 0x00487fb0 */
void ai_BuyStallGoods(ENTITY_SLOT* actor)
{
	unsigned int found;
	int cand;
	float amountf;
	unsigned char pkt2[0xf8];
	unsigned char pkt1[0xf8];
	char* p;
	BUILDING_PROTOTYPE* row;
	BUILDING_RECORD* building;
	ENTITY_TABLE_ENTRY* other;
	int i;
	register int id;
	unsigned int objectOffset;
	int amount;
	char kind;
	unsigned short w;
	int slot;
	unsigned short* entry;
	char* object;

	found = 0;
	cand = 0xfd;
	if (actor->f_1c8.u8 & 8) {
		return;
	}
	if ((short) gm_GameTimeHour != 7 && (short) gm_GameTimeHour != 0xc && (short) gm_GameTimeHour != 0x12) {
		actor->f_1b4.s32 &= ~0x400;
		return;
	}
	if (actor->f_1b4.s32 & 0x400) {
		return;
	}
	p = (char*) actor->home_building.s32;
	actor->f_1b4.s32 |= 0x400;
	kind = ((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)].entity_state;
	if (kind != 6 && kind != 7) {
		return;
	}
	if (!(actor->f_1b4.s32 & 8)) {
		return;
	}
	if (gm_GetEntityMood((unsigned char*) p) < gm_RandomMod(0x14) + 0x4b) {
		amountf = (float) gm_CalculateGebaeudeValue(actor->home_building.s32, 100) * flt_0_005 * flt_0_005;
		if (flt_128_0 > amountf) {
			amountf = 128.0f;
		}
		if ((float) actor->ai_spending_budget * flt_0_75 > amountf) {
			memset(pkt1, 0, 0xf8);
			p = actor->home_building.p;
			pkt1[4] = 0x1c;
			slot = *(unsigned short*) (p + 0x27);
			((HE_MESSAGE_HEADER*) pkt1)->f_c.s32 = -1;
			pkt1[0x36] = 1;
			((HE_MESSAGE_HEADER*) pkt1)->f_8.s32 = ((ENTITY_RECORD*) ENTITY_TABLE_BASE)[slot].entity_id;
			*(int*) (pkt1 + 0x58) = *(int*) (p + 1);
			*(int*) (pkt1 + 0x5c) = 100 - p[0x5c];
			cm_SendLogAction(str_renovieren);
			p = actor->home_building.p;
			cm_RequestMoveCredits(
				-1,
				((ENTITY_RECORD*) ENTITY_TABLE_BASE)[*(unsigned short*) (p + 0x27)].entity_id,
				gm_ActiveTownIndex,
				amountf
			);
			cm_SendCopyEntityData(pkt1);
			cm_SendTraceEnd(str_renovieren);
			slot = *(unsigned short*) (actor->home_building.p + 0x27);
			other = gm_GetEntityTableEntry((char*) (gm_EntitySlotTable + 0x21c * slot));
			if (other != 0) {
				other->f_44 = ((float) other->f_44 + amountf);
			}
			actor->ai_spending_budget = ((float) actor->ai_spending_budget - amountf);
		}
	}
	id = *(unsigned char*) actor->home_building.p;
	row = (BUILDING_PROTOTYPE*) (lpGebaeudePROT + id + (id * 0x24c));
	if (row->component_count > 0) {
		i = 0;
		entry = row->components;
		do {
			if (found != 0) {
				goto have;
			}
			w = *entry;
			if (w & 0x7fff) {
				id = w & 0x7fff;
				objectOffset = (w & 0x7fff) * sizeof(OBJECT_PROTOTYPE);
				object = lpObjektePROT + objectOffset;
				if (*object != 2 && *object != 6) {
					if (cand != 0xfd && gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
						found = *entry & 0x7fff;
					}
				}
				else {
					cand = id;
				}
			}
			i++;
			entry++;
		} while (i < row->component_count);
		if (found != 0) {
			goto have;
		}
	}
	i = 0;
	cand = 0;
	if (row->component_count <= 0) {
		return;
	}
	entry = row->components;
	do {
		if (found != 0) {
			goto have;
		}
		w = *entry;
		if (w & 0x7fff) {
			id = w & 0x7fff;
			objectOffset = (w & 0x7fff) * sizeof(OBJECT_PROTOTYPE);
			object = lpObjektePROT + objectOffset;
			if (*object != 2 && *object != 6) {
				if (cand == 0xfd && gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
					found = *entry & 0x7fff;
				}
			}
			else {
				cand = id;
			}
		}
		i++;
		entry++;
	} while (i < row->component_count);
	if (found == 0) {
		return;
	}

have:
	p = gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 1, 0, cand);
	if (p != 0) {
		amount = eval_ObjektPreis2Credits(found, 100);
		if (actor->ai_spending_budget > amount * 3) {
			memset(pkt2, 0, 0xf8);
			building = (BUILDING_RECORD*) actor->home_building.p;
			pkt2[4] = 2;
			((HE_MESSAGE_HEADER*) pkt2)->f_8.s32 =
				((ENTITY_RECORD*) ENTITY_TABLE_BASE)[building->owner_slot_index.u16].entity_id;
			((HE_MESSAGE_HEADER*) pkt2)->f_c.s32 = building->entity_id.s32;
			((HE_MESSAGE_HEADER*) pkt2)->game_time = gm_GameTime;
			((HE_MESSAGE_HEADER*) pkt2)->game_time_hour.s32 = gm_GameTimeHour;
			((HE_MESSAGE_HEADER*) pkt2)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) pkt2)->game_time_tail.u16 = gm_GameTimeTailWord;
			pkt2[0x36] = 1;
			*(int*) (pkt2 + 0x5c) = *(int*) (p + 2);
			*(unsigned short*) (pkt2 + 0x58) = found;
			*(int*) (pkt2 + 0x64) = 1;
			slot = building->owner_slot_index.u16;
			other = gm_GetEntityTableEntry((char*) (gm_EntitySlotTable + 0x21c * slot));
			if (other != 0) {
				other->f_40 = other->f_40 + amount;
			}
			cm_SendLogAction(str_upgrade_meister_ai);
			building = (BUILDING_RECORD*) actor->home_building.p;
			cm_RequestMoveCredits(
				-1,
				((ENTITY_RECORD*) ENTITY_TABLE_BASE)[building->owner_slot_index.u16].entity_id,
				gm_ActiveTownIndex,
				amount
			);
			cm_SendCopyEntityData(pkt2);
			cm_SendTraceEnd(str_upgrade_meister_ai);
			actor->ai_spending_budget = actor->ai_spending_budget - amount;
		}
	}
	actor->f_1c8.s32 |= 8;
}
