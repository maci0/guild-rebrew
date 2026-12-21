#include <string.h>

unsigned short gm_RandomMod(int n);
#include "Develop/DieGildeAddOn/game/aemter.h"
char* gm_LookupEntityRecordById(int id);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);

/* ADDRESS: GOLDDETL 0x00497ce0 */
/* ADDRESS: GOLDDE 0x004a9880 */
int ai_SelectAction037Target(char* unused1, char* e, char* context, char* unused2, char* out)
{
	int id;
	float d;
	char* cands[6];
	OFFICE_SLOT recs[6];
	int n;
	int i;
	int k;
	int tries;
	char* c;

	if (*(int*) (e + 0x1c8) & 0x100) {
		return 0x20;
	}
	if (*(int*) (e + 0x194) < 4) {
		return 0x20;
	}
	if (*(int*) context == 1) {
		id = *(int*) (e + 4);
	}
	else if (*(int*) context == 2 && *(char**) (context + 0x21c) != 0) {
		id = *(int*) (*(char**) (context + 0x21c) + 4);
	}
	else {
		return 0;
	}
	n = amt_FindOfficeSlotsByKind(5, 6, recs);
	for (i = 0; i < n; i++) {
		cands[i] = gm_LookupEntityRecordById(recs[i].mplayerid);
	}
	for (i = n; i < 6; i++) {
		cands[i] = 0;
	}
	k = gm_RandomMod(6);
	for (tries = 6; tries != 0;) {
		c = cands[k];
		if (c != 0 && id != *(int*) (c + 4)) {
			d = gm_CalcEntityFavor(*(unsigned short*) c, *(unsigned short*) e, 1);
			if (gm_RandomMod(0x10) + 16.0f > d) {
				c = cands[k];
				if (c == 0 || *(int*) (e + 0x5c) == *(int*) (c + 4)) {
					return 0;
				}
				out[0] = 7;
				*(int*) (out + 4) = *(int*) (c + 4);
				return 1;
			}
		}
		tries--;
		k = (k + 1) % 6;
	}
	return 0;
}
