#if defined(REBREW_GOLD)
typedef struct {
	int owner;
	int key;
} Pair_99f800;

typedef struct {
	union {
		short s16;
		unsigned short u16;
	} entity_index;
	union {
		short s16;
		char c;
		unsigned char u8;
	} entity_state;
	union {
		int s32;
		unsigned int u32;
		void* vp;
	} entity_id;
} ENTITY_SLOT;

extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
extern unsigned char cm_CrimeRecords[];
unsigned char* gm_LookupEntityRecordById(int id);
/* ADDRESS: GOLD 0x004f41b0 */
/* ADDRESS: GOLDDE 0x004f41b0 */
unsigned short* gm_FindMostWantedCrimeTarget(void* actor, int cap, int* out, int* out_count)
{
	ENTITY_SLOT* a1 = (ENTITY_SLOT*) actor;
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
		if (*(unsigned int*) ((char*) cm_CrimeRecords + off + 0x25) <= 0) {
			goto next;
		}
		if (*(int*) ((char*) cm_CrimeRecords + off + 0x16) == a1->entity_id.s32) {
			goto next;
		}
		ent = gm_LookupEntityRecordById(*(int*) ((char*) cm_CrimeRecords + off + 0x16));
		if (ent == 0) {
			goto next;
		}
		k = a1->entity_id.s32;
		rec = (unsigned char*) cm_CrimeEvidenceLinks + 4;
		do {
			if (*(int*) (rec - 4) == k && *(int*) rec == *(int*) ((char*) cm_CrimeRecords + off)) {
				goto next;
			}
			rec += 8;
		} while ((int) rec < (int) ((unsigned char*) cm_CrimeEvidenceLinks + sizeof(cm_CrimeEvidenceLinks) + 4));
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
			return (unsigned short*) best;
		}
	}
	return 0;
}
#else
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
unsigned char* gm_LookupEntityRecordById(int id);
#if defined(REBREW_GOLDDETL)
#define EVIDENCE_END ((int) &cm_CrimeEvidenceLinks + 0x4004)
#else
#define EVIDENCE_END ((int) &cm_CrimeEvidenceLinks + 0x4004)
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
#endif
