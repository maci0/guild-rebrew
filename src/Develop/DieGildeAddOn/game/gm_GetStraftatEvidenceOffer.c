#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLDDE)
#define EVIDENCE_KIND_FIELD 0x94b8dc
#define EVIDENCE_ENTITY_FIELD 0x94b8d6
#else
#define EVIDENCE_KIND_FIELD 0x9a381c
#define EVIDENCE_ENTITY_FIELD 0x9a3816
#endif
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int a1);
float gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);

/* ADDRESS: GOLDTL 0x004f7120 */
/* ADDRESS: GOLDDE 0x004e2f00 */
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode)
{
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
				sum = rec.unknown0c;
				if (sum != 0) {
					o = gm_LookupEntityRecordById(*(int*) (EVIDENCE_ENTITY_FIELD + idx * 0x2d));
					if (o != 0) {
						*outEntityId = o->entity_index.s16;
						extra = amt_GetEffectiveRoleLevel(o->entity_index.u16, 1);
						f = gm_CalcEntityFavor(o->entity_index.u16, *(unsigned short*) referenceId, 1);
						*a2 = ((f * 0.005f + 0.5f) * (extra + sum) * 1600.0f);
						*outCode = rec.id;
						return 1;
					}
				}
			}
		}
	}
	return 0;
}
