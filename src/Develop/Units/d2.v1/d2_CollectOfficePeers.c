typedef struct Sel {
	char* who;
	char pad4[0x28];
	int x2c;
	int x30;
	int x34;
} Sel;
/* SIZE 0x38 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

int amt_CollectOfficeCandidates(int k, int max, char** out);
int d2_BuildPersonStatusDesc(Sel* s);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* Block fill: zero (or, for the value variant, fill with the low byte of eax)
 * the ebx bytes at edi: bytewise up to a 4-byte boundary, then dwords, then
 * the tail. Inputs: edi destination, ebx byte count. Clobbers eax, ebx, ecx
 * and edi; the compiler saves the ebx and edi it sees used. Asm because the
 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling
 * emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x005bfd90 */
/* ADDRESS: GOLDTL 0x005cbfb0 */
/* ADDRESS: GOLDDETL 0x005ada40 */
/* ADDRESS: GOLDDE 0x005bfc40 */
unsigned int d2_CollectOfficePeers(char* e, unsigned int max, Sel* out, void* q)
{
	int m;
	unsigned int n;
	ENTITY_RECORD* pl[3];
	char* ids[6];
	unsigned int k;
	int j;
	int i;

	if (*(unsigned char*) (e + 0x168) == 0) {
		return 0;
	}
	n = amt_CollectOfficeCandidates(*(unsigned char*) (e + 0x168), 6, ids);
	m = 0;
	for (i = 0; i < 768; i++) {
		if (m >= 3) {
			break;
		}
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != *(unsigned short*) e &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].role_flags[3] == *(unsigned char*) (e + 0x168)) {
			pl[m] = &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
			m++;
		}
	}
	if (max == 0) {
		return m + n;
	}
	out->x34 = *(unsigned char*) (e + 0x168);
	for (k = 0; k < MIN(max, n); k++) {
		out[k].who = ids[k];
		out[k].x2c = 0;
		d2_BuildPersonStatusDesc(&out[k]);
		out[k].x30 = gm_MatchesTargetFilter(*(unsigned short*) e, *(unsigned short*) out[k].who, q, 0);
	}
	for (j = 0; j < m; j++) {
		if (k >= max) {
			break;
		}
		out[k].who = (char*) pl[j];
		out[k].x2c = 1;
		d2_BuildPersonStatusDesc(&out[k]);
		out[k].x30 = gm_MatchesTargetFilter(*(unsigned short*) e, *(unsigned short*) out[k].who, q, 0);
		k++;
	}
	return k;
}
