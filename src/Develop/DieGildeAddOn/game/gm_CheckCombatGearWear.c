/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
/* Owned (both targets) by src/Develop/DieGildeAddOn/game/gm_GetEntityControlMask.c. */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
unsigned short gm_RandomMod(int);
void gm_RemoveSpecialTableItems(void*);

void cm_AppendPacketFieldValue(int, int, int, char*);
void cm_RequestChangeAttribute(void);
WEAPON_SPEC* gm_GetEquippedCombatGear(void*);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);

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
		gm_RemoveSpecialTableItems(entity);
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
