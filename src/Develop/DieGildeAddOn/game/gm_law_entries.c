#include "Develop/DieGildeAddOn/command/cm_set_law_body.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern Rec2d_9a3800 cm_CrimeRecords[512];

#pragma intrinsic(memcpy, memset)

/* ADDRESS: GOLDTL 0x004f4830 */
/* ADDRESS: GOLDDETL 0x004e08f0 */
/* ADDRESS: GOLDDE 0x004f2720 */
int gm_GetLawEntry(int idx, void* dst)
{
	if (idx >= 0x1d) {
		return 0;
	}
	memcpy(dst, &((GM_LAW_ENTRY*) gm_LawEntries)[idx], sizeof(GM_LAW_ENTRY));
	return 1;
}

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

char* gm_LookupEntityRecordById(int id);
void gm_FormatLawName(char* buf, int k);
void he_NotifyLawChange(char* o, char* buf);

/* ADDRESS: GOLD 0x004f27d0 */
/* ADDRESS: GOLDTL 0x004f48e0 */
/* ADDRESS: GOLDDETL 0x004e09a0 */
/* ADDRESS: GOLDDE 0x004f27d0 */
int gm_ApplyLawChange(char* msg)
{
	CM_SET_LAW_BODY* body;
	int rec[9];
	char buf[0x100];
	char* entity;

	body = (CM_SET_LAW_BODY*) msg;
	if (gm_GetLawEntry(body->law_id, rec) == 0) {
		return 0;
	}
	((GM_LAW_ENTRY*) gm_LawEntries)[body->law_id].value = body->law_value;
	if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id != body->entity_id) {
		entity = gm_LookupEntityRecordById(body->entity_id);
		if (entity != 0) {
			gm_FormatLawName(buf, body->law_id);
			he_NotifyLawChange(entity, buf);
		}
	}
	return 1;
}

/* The state field of the first crime record. */
#define CRIME_STATE_FIELD ((int) cm_CrimeRecords + 0x25)

/* ADDRESS: GOLD 0x004f39e0 */
/* ADDRESS: GOLDTL 0x004f5dd0 */
/* ADDRESS: GOLDDETL 0x004e1bb0 */
/* ADDRESS: GOLDDE 0x004f39e0 */
int gm_SumStraftatSeverity(int entityId)
{
	GM_LAW_ENTRY buf;
	int sum;
	int cursor;

	sum = 0;
	for (cursor = CRIME_STATE_FIELD; cursor < CRIME_STATE_FIELD + 0x5a00; cursor += 0x2d) {
		if (*(int*) (cursor - 0xf) == entityId && *(int*) cursor == 1) {
			gm_GetLawEntry(*(unsigned char*) (cursor - 9), &buf);
			sum += buf.severity;
		}
	}
	return sum;
}

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#if defined(REBREW_GOLDDETL)
#define EVIDENCE_KIND_FIELD ((int) cm_CrimeRecords + 0x1c)
#define EVIDENCE_ENTITY_FIELD ((int) cm_CrimeRecords + 0x16)
#elif defined(REBREW_GOLD)
#define EVIDENCE_KIND_FIELD ((int) cm_CrimeRecords + 0x1c)
#define EVIDENCE_ENTITY_FIELD ((int) cm_CrimeRecords + 0x16)
#else
#define EVIDENCE_KIND_FIELD ((int) cm_CrimeRecords + 0x1c)
#define EVIDENCE_ENTITY_FIELD ((int) cm_CrimeRecords + 0x16)
#endif
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLD 0x004f4d30 */
/* ADDRESS: GOLDTL 0x004f7120 */
/* ADDRESS: GOLDDETL 0x004e2f00 */
/* ADDRESS: GOLDDE 0x004f4d30 */
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode)
{
	int _sr_ret;
	GM_LAW_ENTRY rec;
	int idx;
	ENTITY_SLOT* o;
	int sum;
	int extra;
	float f;

	if (id != -1) {
		idx = FindStraftatIndexById(id);
		if (idx != -1) {
			if (gm_GetLawEntry(*(unsigned char*) (EVIDENCE_KIND_FIELD + idx * 0x2d), &rec) != 0) {
				sum = rec.severity;
				if (sum != 0) {
					o = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) (EVIDENCE_ENTITY_FIELD + idx * 0x2d));
					if (o != 0) {
						*outEntityId = o->entity_index.s16;
						extra = amt_GetEffectiveRoleLevel(o->entity_index.u16, 1);
						f = gm_CalcEntityFavor(o->entity_index.u16, *(unsigned short*) referenceId, 1);
						*a2 = ((f * 0.005f + 0.5f) * (extra + sum) * 1600.0f);
						*outCode = rec.id;
						{
							_sr_ret = (1);
							goto _sr_done;
						}
					}
				}
			}
		}
	}
	{
		_sr_ret = (0);
		goto _sr_done;
	}
_sr_done:
	return _sr_ret;
}
