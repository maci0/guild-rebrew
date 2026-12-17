/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
unsigned char* gm_LookupEntityRecordById(int id);
#if defined(REBREW_GOLDDETL)
#define EVIDENCE_END 0x94b8a4
#else
#define EVIDENCE_END 0x9a3804
#endif
/* ADDRESS: GOLDTL 0x004f65a0 */
/* ADDRESS: GOLDDETL 0x004e2380 */
void* gm_FindMostWantedCrimeTarget(ENTITY_SLOT* a1, int cap, int* out, int* out_count)
{
	unsigned char* groups[0x300];
	int counts[0x300];
	unsigned char* list[0x200];
	unsigned char* best;
	int group_count;
	int n_saved;
	int best_count;
	int n;
	int group_limit;
	int off;
	int i;
	int k;
	int j;
	unsigned char* ent;
	unsigned char* rec;
	*out_count = 0;
	for (i = 0; i < 0x300; i++) {
		groups[i] = 0;
	}
	for (i = 0; i < 0x300; i++) {
		counts[i] = 0;
	}
	best = 0;
	best_count = 0;
	group_count = 0;
	n = 0;
	group_limit = 1;
	for (off = 0; off < 0x5a00; off += 0x2d) {
		if (((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->state <= 0) {
			goto next;
		}
		if (((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->target_id == a1->entity_id.s32) {
			goto next;
		}
		ent = gm_LookupEntityRecordById(((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->target_id);
		if (ent == 0) {
			goto next;
		}
		k = a1->entity_id.s32;
		rec = (unsigned char*) cm_CrimeEvidenceLinks + 4;
		do {
			if (*(int*) (rec - 4) == k && *(int*) rec == ((STRAFTAT_RECORD*) ((char*) cm_CrimeRecords + off))->id) {
				goto next;
			}
			rec += 8;
		} while ((int) rec < EVIDENCE_END);
		list[n++] = (unsigned char*) ((char*) cm_CrimeRecords + off);
		for (k = 0; k < group_limit; k++) {
			if (k >= 0x300) {
				break;
			}
			if (groups[k] == 0) {
				groups[k] = ent;
				counts[k]++;
				group_count = group_limit;
				group_limit++;
				break;
			}
			if (*(int*) (groups[k] + 4) == ((ENTITY_SLOT*) ent)->entity_id.s32) {
				counts[k]++;
				break;
			}
		}
	next:;
	}
	if (n != 0) {
		n_saved = n;
		if (group_count != 0) {
			for (i = 0; i < group_count; i++) {
				if (counts[i] > best_count) {
					best_count = counts[i];
					best = groups[i];
				}
			}
			k = 0;
			for (j = 0; j < n_saved; j++) {
				if (k >= cap) {
					break;
				}
				rec = list[j];
				if (*(int*) (rec + 0x16) == *(int*) (best + 4)) {
					out[k] = *(int*) rec;
					k++;
				}
			}
			*out_count = k;
			return best;
		}
	}
	return 0;
}
