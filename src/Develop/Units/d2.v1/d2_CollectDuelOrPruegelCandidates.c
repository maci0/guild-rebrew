/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
int gm_LookupEntityRecordById(int id);
HE_ACTION_RECORD* he_fn_Handlung(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, ...);
void d2_BuildPersonStatusDesc(int* out);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDTL 0x005cbe00 */
/* ADDRESS: GOLDDETL 0x005ad890 */
/* ADDRESS: GOLDDE 0x005bfa90 */
int d2_CollectDuelOrPruegelCandidates(int* src, unsigned limit, int* out, int filterKind)
{
	HE_ACTION_RECORD* rec;
	int found;
	int count;

	count = 0;
	if (limit == 0) {
		if (src[0x72] & 0x400) {
			rec = he_StartHandlungSearch(1, 0, 0x47);
			while (rec) {
				if (rec->f_ac.s32 == src[1]) {
					found = gm_LookupEntityRecordById(rec->f_b0);
				}
				else if (rec->f_b0 == src[1]) {
					found = gm_LookupEntityRecordById(rec->f_ac.s32);
				}
				else {
					rec = he_fn_Handlung();
					continue;
				}
				if (found) {
					count = 1;
				}
				break;
			}
		}
		rec = he_StartHandlungSearch(2, 2, *(unsigned short*) src, 0, 0x18);
		while (rec) {
			if (gm_LookupEntityRecordById(rec->f_c4.s32)) {
				count++;
			}
			rec = he_fn_Handlung();
		}
		return count;
	}
	{
		int* dst;
		int n;

		count = 0;
		if (src[0x72] & 0x400) {
			rec = he_StartHandlungSearch(1, 0, 0x47);
			while (rec) {
				if (rec->f_ac.s32 == src[1]) {
					found = gm_LookupEntityRecordById(rec->f_b0);
				}
				else if (rec->f_b0 == src[1]) {
					found = gm_LookupEntityRecordById(rec->f_ac.s32);
				}
				else {
					rec = he_fn_Handlung();
					continue;
				}
				if (found) {
					out[0] = found;
					out[0xb] = 0;
					count = 1;
				}
				break;
			}
		}
		rec = he_StartHandlungSearch(2, 2, *(unsigned short*) src, 0, 0x18);
		if (rec) {
			dst = (int*) ((char*) out + count * 0x38);
			do {
				if (count >= limit) {
					break;
				}
				found = gm_LookupEntityRecordById(rec->f_c4.s32);
				if (found) {
					dst[0] = found;
					dst[0xb] = 1;
					count++;
					dst = (int*) ((char*) dst + 0x38);
				}
				rec = he_fn_Handlung();
			} while (rec);
		}
		if (count > 0) {
			n = count;
			do {
				d2_BuildPersonStatusDesc(out);
				out[0xc] = gm_MatchesTargetFilter(
					*(unsigned short*) src,
					*(unsigned short*) out[0],
					(unsigned char*) filterKind,
					0
				);
				out = (int*) ((char*) out + 0x38);
				n--;
			} while (n);
		}
		return count;
	}
}
