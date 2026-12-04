#include <string.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern char str_upgrade_meister_ai[19];
extern char* lpObjektePROT;
extern float flt_0_005, flt_128_0, flt_0_75;
extern char str_renovieren[];
#pragma pack(push, 1)
typedef struct {
    unsigned char unknown000[0x22], count;
    unsigned short entries[0x40];
    unsigned char unknown0a3[0x1aa];
} BuildingProto487470;
#pragma pack(pop)
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
extern int lpGebaeudePROT;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntitySlotTable[];
extern char gm_SlotTableKindView[];
extern unsigned char gm_ActiveTownIndex;
unsigned short __cdecl gm_RandomMod(int);
int __cdecl gm_GetEntityMood(unsigned char* e);
int __cdecl gm_CalculateGebaeudeValue(int, int);
char* __cdecl gm_QueryEntities(int, int, int, int, ...);
float __cdecl eval_ObjektPreis2Credits(int id, int pct);
ENTITY_TABLE_ENTRY* __cdecl gm_GetEntityTableEntry(char*);
void __cdecl cm_SendLogAction(char*);
void __cdecl cm_SendTraceEnd(char*);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
void __cdecl cm_SendCopyEntityData(void*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* Picks a trade partner for the selected market stall and sends the offer.
 * The candidate list of the stall belongs to the entity table row of the
 * current shop; the first pass prefers a partner that the guild filter does
 * not already lock out, the fallback pass only accepts the first free one. */
#if defined(REBREW_GOLD)
#define ENTITY_TABLE_BASE 0x770b80
#else
#define ENTITY_TABLE_BASE 0x7f4ca0
#endif

/* ADDRESS: GOLDTL 0x00487470 */
/* ADDRESS: GOLDDE 0x00476420 */
void __cdecl ai_BuyStallGoods(ENTITY_SLOT* actor)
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
	int id;
	int amount;
	char kind;
	unsigned short w;
	unsigned short* entry;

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
	kind = ((ENTITY_RECORD*)gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)].entity_state;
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
		if ((float) actor->f_1b8 * flt_0_75 > amountf) {
			memset(pkt1, 0, 0xf8);
			p = actor->home_building.p;
			pkt1[4] = 0x1c;
			((HE_MESSAGE_HEADER*) pkt1)->f_c.s32 = -1;
			pkt1[0x36] = 1;
			((HE_MESSAGE_HEADER*) pkt1)->f_8.s32 = ((ENTITY_RECORD*)ENTITY_TABLE_BASE)[*(unsigned short*) (p + 0x27)].entity_id;
			*(int*) (pkt1 + 0x58) = *(int*) (p + 1);
			*(int*) (pkt1 + 0x5c) = 100 - p[0x5c];
			cm_SendLogAction(str_renovieren);
			p = actor->home_building.p;
			cm_RequestMoveCredits(-1,
						 ((ENTITY_RECORD*)ENTITY_TABLE_BASE)[*(unsigned short*) (p + 0x27)].entity_id,
						 gm_ActiveTownIndex,
						 amountf);
			cm_SendCopyEntityData(pkt1);
			cm_SendTraceEnd(str_renovieren);
			p = actor->home_building.p;
			other = gm_GetEntityTableEntry(((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)]));
			if (other != 0) {
				other->f_44 = ((float) other->f_44 + amountf);
			}
			actor->f_1b8 = ((float) actor->f_1b8 - amountf);
		}
	}
	p = (char*) actor->home_building.s32;
	id = *(unsigned char*) p;
	row = &((BUILDING_PROTOTYPE*)lpGebaeudePROT)[id];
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
				kind = *(((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[id]));
				if (kind != 2 && kind != 6) {
					if (cand != 0xfd && gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
						found = *entry & 0x7fff;
					}
				} else {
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
			kind = *(((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[id]));
			if (kind != 2 && kind != 6) {
				if (cand == 0xfd && gm_QueryEntities(*(int*) (actor->home_building.s32 + 0x5d), 2, 6, 0, id) == 0) {
					found = *entry & 0x7fff;
				}
			} else {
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
		if (actor->f_1b8 > amount * 3) {
			memset(pkt2, 0, 0xf8);
			building = (BUILDING_RECORD*) actor->home_building.p;
			pkt2[4] = 2;
			((HE_MESSAGE_HEADER*) pkt2)->f_8.s32 = ((ENTITY_RECORD*)ENTITY_TABLE_BASE)[building->filter_25.u16].entity_id;
			((HE_MESSAGE_HEADER*) pkt2)->f_c.s32 = building->entity_id.s32;
			((HE_MESSAGE_HEADER*) pkt2)->f_28 = gm_GameTime;
			((HE_MESSAGE_HEADER*) pkt2)->f_2c.s32 = gm_GameTimeHour;
			((HE_MESSAGE_HEADER*) pkt2)->f_30 = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) pkt2)->f_34.u16 = gm_GameTimeTailWord;
			pkt2[0x36] = 1;
			*(unsigned short*) (pkt2 + 0x58) = found;
			*(int*) (pkt2 + 0x5c) = *(int*) (p + 2);
			*(int*) (pkt2 + 0x64) = 1;
			other = gm_GetEntityTableEntry(((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[building->filter_25.u16]));
			if (other != 0) {
				other->f_40 = other->f_40 + amount;
			}
			cm_SendLogAction(str_upgrade_meister_ai);
			building = (BUILDING_RECORD*) actor->home_building.p;
			cm_RequestMoveCredits(-1,
						 ((ENTITY_RECORD*)ENTITY_TABLE_BASE)[building->filter_25.u16].entity_id,
						 gm_ActiveTownIndex,
						 amount);
			cm_SendCopyEntityData(pkt2);
			cm_SendTraceEnd(str_upgrade_meister_ai);
			actor->f_1b8 = actor->f_1b8 - amount;
		}
	}
	actor->f_1c8.s32 |= 8;
}
