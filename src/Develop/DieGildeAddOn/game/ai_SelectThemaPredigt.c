#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
unsigned short gm_RandomMod(unsigned short n);
char* gm_LookupEntityRecordById(int id);
int amt_GetRoleTemplate(int kind, int* out);
int amt_FindOfficeSlotsByKind(int kind, int max, void* out);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
unsigned int gm_FindEntityCandidatesInRange(
	unsigned short* actor,
	unsigned int requestedCount,
	unsigned int* queryFlags,
	float minimumScore,
	float maximumScore,
	unsigned short* outIds
);
void cm_BeginPacketFieldDelta(char* obj, int id);
void cm_AppendPacketFieldDelta(int a, int b, int offset, void* value);
void cm_RequestChangeAttribute(void);
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* ADDRESS: GOLDTL 0x00493200 */
/* ADDRESS: GOLDDETL 0x00482050 */
/* ADDRESS: GOLD 0x00493bd0 */
/* ADDRESS: GOLDDE 0x00493be0 */
int ai_SelectThemaPredigt(char* actorEntity, char* sermonObj)
{
	char* pick;
	int roll;
	unsigned char drive_id;
	char b;

	pick = 0;
	roll = gm_RandomMod(3);
	if (actorEntity == 0 || sermonObj == 0) {
		return 0;
	}
	drive_id = ((const ENTITY_RECORD_VIEW*) actorEntity)->current_drive_id;
	if (drive_id == 0 || *(int*) (actorEntity + 0x194) < 2) {
		return 0;
	}
	if (drive_id == 7) {
		char slots[0x90];
		int rec[6];
		int count;
		int left;
		int index;
		int r;
		float f;

		if (*(unsigned char*) (actorEntity + 0x166) == 0) {
			goto other;
		}
		if (amt_GetRoleTemplate(*(unsigned char*) (actorEntity + 0x166), rec) == 0) {
			return 0;
		}
		count = amt_FindOfficeSlotsByKind(rec[1], 6, slots);
		if (count == 0) {
			return 0;
		}
		index = gm_RandomMod(count);
		left = count;
		do {
			r = *(int*) (slots + index * 24 + 4);
			if (*(int*) (actorEntity + 4) != r) {
				pick = gm_LookupEntityRecordById(r);
				if (pick != 0) {
					f = gm_CalcEntityFavor(*(unsigned short*) actorEntity, ((ENTITY_SLOT*) pick)->entity_index.u16, 1);
					r = gm_RandomMod(0x1e);
					if ((float) r + flt_40_0 > f) {
						break;
					}
					pick = 0;
				}
			}
			left--;
			index = (index + 1) % count;
		} while (left != 0);
	}
	else if (drive_id == 0xa) {
		unsigned int code;
		unsigned int pos;

		code = 0xc00;
		if (gm_FindEntityCandidatesInRange(
				(unsigned short*) actorEntity,
				1,
				&code,
				0.0f,
				(float) gm_RandomMod(0x1e) + flt_40_0,
				(unsigned short*) &pos
			) == 0) {
			goto other;
		}
		pick = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[(pos & 0xffff)]);
	}
	if (pick != 0) {
		b = 1;
		cm_BeginPacketFieldDelta(sermonObj, ((OBJECT_INSTANCE*) sermonObj)->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x1e, pick + 4);
		cm_AppendPacketFieldDelta(1, 1, 0x22, &b);
		b = gm_RandomMod(8);
		cm_AppendPacketFieldDelta(1, 1, 0x1c, &b);
		b = gm_RandomMod(8);
		cm_AppendPacketFieldDelta(1, 1, 0x1d, &b);
		cm_RequestChangeAttribute();
		return 1;
	}

other:
	{
		int m;

		drive_id = ((const ENTITY_RECORD_VIEW*) actorEntity)->current_drive_id;
		if (drive_id != 3 && drive_id != 4 && roll == 0) {
			return 0;
		}
		b = 1;
		m = -1;
		cm_BeginPacketFieldDelta(sermonObj, ((OBJECT_INSTANCE*) sermonObj)->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x1e, &m);
		cm_AppendPacketFieldDelta(1, 1, 0x22, &b);
		b = -1;
		cm_AppendPacketFieldDelta(1, 1, 0x1c, &b);
		cm_AppendPacketFieldDelta(1, 1, 0x1d, &b);
		cm_RequestChangeAttribute();
		return 1;
	}
}
