/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_GetEntityControlMask.c. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
/* clang-format on */

extern char* lpObjektePROT;

typedef struct {
	int id;
	int f4;
	char pad8[0x24];
} ent2c;
/* SIZE 0x2c */

typedef struct {
	char pad0[0x94];
	ent2c slots[16];
} rec35c;
/* SIZE 0x3d4 */

typedef struct {
	int id;
	char pad[0x28];
} Slot2c;
/* SIZE 0x2c */

typedef struct {
	char head[0x94];
	Slot2c slots[16];
	char tail[8];
} Player35c;
/* SIZE 0x35c */

OBJECT_INSTANCE* gm_QueryEntities(int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
unsigned short gm_RandomMod(int);
void cm_AppendPacketFieldValue(int, int, int, char*);
void cm_RequestChangeAttribute(void);
WEAPON_SPEC* gm_GetEquippedCombatGear(void*);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);

/* 10 combat weapon records (0x5c bytes each, total 920 bytes). */
unsigned char ahm_CombatActionRecords[920] =
	/* Entity 340 */
	"\x54\x01\x00\x00\x78\x05\x14\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x02"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x63\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 342 */
	"\x56\x01\x00\x00\x5f\x0a\x0f\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x05"
	"kampf/streich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x64\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 344 */
	"\x58\x01\x00\x00\x50\x14\x28\x00\x01\x04\x01\x00\x00\x00\xa0\x42\x0a"
	"kampf/hieb\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x65\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 370 */
	"\x72\x01\x00\x00\x6e\x05\x0a\x00\x01\x05\x00\x00\x00\x00\xa0\x42\x0a"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x66\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 366 */
	"\x6e\x01\x00\x00\x64\x05\x0a\x00\x01\x05\x00\x00\x00\x00\xa0\x42\x0a"
	"kampf/stich\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x67\x11\x00\x00\x00\x00\x00\x00"

	/* Entity 372 */
	"\x74\x01\x00\x00\x64\x00\x1e\x01\x02\x06\x00\x00\x00\x00\x48\x43\x02"
	"kampf/werfen\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x68\x11\x00\x00\x02\x00\x00\x00"

	/* Entity 374 */
	"\x76\x01\x00\x00\x5a\x00\x1e\x01\x01\x06\x00\x00\x00\x00\x48\x43\x02"
	"kampf/werfen\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x69\x11\x00\x00\x02\x00\x00\x00"

	/* Entity 350 */
	"\x5e\x01\x00\x00\x3c\x05\x14\x01\x01\x03\x00\x00\x00\x00\xc8\x43\x05"
	"kampf/schiessen_pistole\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x6a\x11\x00\x00\x01\x00\x00\x00"

	/* Entity 352 */
	"\x60\x01\x00\x00\x46\x0a\x1e\x01\x01\x03\x00\x00\x00\x00\x16\x44\x05"
	"kampf/schiessen_armbrust\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x6b\x11\x00\x00\x01\x00\x00\x00"

	/* Entity 0 */
	"\x00\x00\x00\x00\x96\x02\x08\x00\x01\x05\x01\x00\x00\x00\xa0\x42\x02"
	"kampf/schlagen1\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
	"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
	"\x00\x00\x00\x00\x00\x00\x00"
	"\x63\x11\x00\x00\x00\x00\x00\x00";

float cut_CombatDamageScale = 1.0f;
int cut_CombatActive = -1;
int d2_CombatCommandFormId = -1;
int d2_CombatTurnTimerGaugeId = -1;
int d2_CombatSpecialActionBtnId = -1;

/* ADDRESS: GOLDDETL 0x004bbe20 */
/* ADDRESS: GOLDDE 0x004cdac0 */
unsigned short* gm_FindEntityActiveItem(char* entity)
{
	unsigned short* p;
	WEAPON_SPEC* r;

	for (p = (unsigned short*) gm_QueryEntities(*(int*) (entity + 0x178), 1, 5); p != 0;
		 p = (unsigned short*) gm_NextEntityQueryMatch()) {
		r = gm_LookupWeaponSpec(*p);
		if (r != 0) {
			if ((r->f_58 == 1 || r->f_58 == 2) && *(int*) ((char*) p + 0x20) <= 0) {
				return 0;
			}
			return p;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004bbe80 */
/* ADDRESS: GOLDDE 0x004cdb20 */
void gm_RemoveSpecialTableItems(char* entity)
{
	OBJECT_INSTANCE* p;
	int id;

	for (p = gm_QueryEntities(*(int*) (entity + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		id = p->type.u16;
		if (gm_LookupWeaponSpec(id) != 0) {
			cm_SendSellObjekt(-1, *(int*) (entity + 4), id, p->quantity, (*(char*) &gm_ActiveTownIndex), 0);
		}
	}
}

/* ADDRESS: GOLD 0x004cdb80 */
/* ADDRESS: GOLDTL 0x004ce740 */
/* ADDRESS: GOLDDETL 0x004bbee0 */
/* ADDRESS: GOLDDE 0x004cdb80 */
char gm_CheckCombatGearWear(ENTITY_SLOT* entity)
{
	char buf[0x800];
	char c;
	signed char c0;
	unsigned short idx;
	BUILDING_RECORD* e;
	WEAPON_SPEC* q;
	char* p;
	int r;

	c = 1;
	if (entity == 0) {
		return 0;
	}
	if ((entity->f_1c8.s32 & 0x20000000) == 0) {
		return 0;
	}
	c0 = entity->f_1c5;
	if (gm_RandomMod(10) < (unsigned short) (unsigned char) c0) {
		c = -c0;
		gm_RemoveSpecialTableItems((char*) entity);
		cm_BeginPacketFieldDelta((char*) entity, entity->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, ((char*) entity) - cm_PacketDeltaBase + 0x1c5, &c);
		cm_RequestChangeAttribute();
		e = entity->home_building.vp;
		if (e != 0) {
			idx = e->slot_index.u16;
			if (idx != 0xffff) {
				p = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
				if (*(char*) &((ENTITY_RECORD_VIEW*) p)->entity_type == 6 ||
					*(char*) &((ENTITY_RECORD_VIEW*) p)->entity_type == 7) {
					q = gm_GetEquippedCombatGear(entity);
					r = q->f_0;
					if (r != 0) {
						io_FormatTextBuffer(
							buf,
							0x1bca,
							r * 2 + 0x9a8,
							entity->entity_index.u16,
							entity->home_building.s32
						);
						he_PostEntityMessage(*&((ENTITY_RECORD_VIEW*) p)->entity_id, -1, buf, 0, 0x5f2, 0);
					}
				}
			}
		}
		return 1;
	}
	cm_BeginPacketFieldDelta((char*) entity, entity->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, ((char*) entity) - cm_PacketDeltaBase + 0x1c5, &c);
	cm_RequestChangeAttribute();
	cm_RequestChangeBits(entity->entity_id.s32, 0x1c8, 4, 0, 0x20000000);
	return 0;
}

/* ADDRESS: GOLDTL 0x004ce8b0 */
/* ADDRESS: GOLDDETL 0x004bc050 */
/* ADDRESS: GOLDDE 0x004cdcf0 */
float gm_CalcCombatStrength(char* e)
{
	float mult;
	float base;
	int* p;

	mult = 0.5f;
	base = gm_GetEntitySkill(e, 3);
	p = (int*) gm_GetEquippedCombatGear(e);
	if (p != 0) {
		switch (*p) {
		case 0x158:
			mult = 1.0f;
			break;
		case 0x154:
			mult = 0.5f;
			break;
		case 0x156:
		case 0x16e:
		case 0x172:
			mult = 0.8f;
			break;
		case 0x174:
		case 0x176:
			mult = 0.9f;
			break;
		case 0x15e:
		case 0x160:
			mult = 0.7f;
			break;
		default:
			mult = 0.3f;
			break;
		}
	}
	return gm_GetEntityHealthRatio(e) * base * mult;
}

/* ADDRESS: GOLDDETL 0x004bc180 */
/* ADDRESS: GOLDDE 0x004cde20 */
void ch_UpdateHeldObjectAttachment(char* entity)
{
	char buf[0x80];
	int* obj_rec;
	int obj_kind;
	char* name;

	obj_rec = (int*) gm_GetEquippedCombatGear(entity);
	if (obj_rec != 0 && *obj_rec != 0) {
		obj_kind = *obj_rec;
		name = lpObjektePROT + obj_kind * 0x40 + obj_kind;
		if (*(char**) (entity + 0x184) == 0) {
			return;
		}
		sprintf(buf, "ob_%s", strupr(name + 1));
		if (*(char**) (*(char**) (entity + 0x184) + 0x64) != 0 &&
			strcmpi(*(char**) (*(char**) (entity + 0x184) + 0x64), buf) == 0) {
			return;
		}
		if (*(char**) (*(char**) (entity + 0x184) + 0x64) != 0) {
			ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, 0);
		}
		ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, buf);
		return;
	}
	if (*(char**) (entity + 0x184) != 0 && *(char**) (*(char**) (entity + 0x184) + 0x64) != 0) {
		ch_SetBodyAttachment(*(char**) (entity + 0x184), 2, 0);
	}
}

/* ADDRESS: GOLDDETL 0x004bc260 */
/* ADDRESS: GOLDDE 0x004cdf00 */
ent2c* gm_FindOrCreateEntitySlot(rec35c* rec, char* e)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (rec->slots[i].id == *(int*) (e + 4)) {
			return &rec->slots[i];
		}
	}
	for (i = 0; i < 16; i++) {
		if (rec->slots[i].id == -1) {
			memset(&rec->slots[i], 0, sizeof(ent2c));
			rec->slots[i].id = *(int*) (e + 4);
			rec->slots[i].f4 = 0;
			return &rec->slots[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004bc2e0 */
/* ADDRESS: GOLDDE 0x004cdf80 */
Slot2c* gm_FindEntitySlot(char* entity)
{
	int n;
	int i;
	int j;
	Player35c* p;

	n = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
	for (i = 0; i < n; i++) {
		p = &((Player35c*) cut_ParticipantSlots)[i];
		for (j = 0; j < 16; j++) {
			if (p->slots[j].id == *(int*) (entity + 4)) {
				return &p->slots[j];
			}
		}
	}
	return 0;
}
