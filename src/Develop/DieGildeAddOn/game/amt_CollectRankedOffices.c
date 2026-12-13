#include <string.h>
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_data.h"

typedef struct {
    int type;
    float score;
    unsigned char rank;
    char pad9[3];
} OFFICE_PICK;

int amt_GetOfficeAffinity(unsigned char*, int, float*);

/* Inferred name; Gold4e733d..4e7369 clears n*4 bytes before initializing the 12-byte entries. */
/* ADDRESS: GOLD 0x004e7320 */
int amt_CollectRankedOffices(char* who, int n, OFFICE_PICK* picks, int* full_out)
{
	OFFICE_SLOT* slot;
	union {
		int i;
		float f;
	} u;
	int count;
	int full;
	int j;
	int k;
	int t;
	int better;
	unsigned char need;
	OFFICE_PICK* p;

	count = 0;
	full = 0;
	if (n <= 0) {
		return 0;
	}
	u.i = n * 4;
	memset(picks, 0, *(volatile int*) &u.i);
	for (j = n - 1; j >= 0; j--) {
		picks[j].score = -100.0f;
		picks[j].type = 0;
		picks[j].rank = 0;
	}
	slot = (OFFICE_SLOT*) amt_OfficeSlots;
	while ((int) slot < (int) ((OFFICE_SLOT*) amt_OfficeSlots + 30)) {
		u.f = 0.0f;
		if (slot->status == 3) {
			t = slot->mamt;
			if (amt_GetOfficeAffinity((unsigned char*) who, t, &u.f) != 0) {
				if (slot->pcount >= 4) {
					full = 1;
				}
				else {
					better = 0;
					j = n - 1;
					while (j >= 0) {
						if (better) {
							break;
						}
						if (picks[j].type == t) {
							better = 1;
						}
						j--;
					}
					if (!better) {
						need = (unsigned char) g_office_role_templates[t].f8;
						better = 0;
						j = n - 1;
						while (j >= 0) {
							if (picks[j].rank < need) {
								j--;
								continue;
							}
							if (picks[j].rank != need || !(picks[j].score <= u.f)) {
								better = 1;
								break;
							}
							j--;
						}
						if (j == -1) {
							j = 0;
							if (picks[0].rank < need || (picks[0].rank == need && picks[0].score <= u.f)) {
								better = 1;
							}
						}
						if (better) {
							count++;
							for (k = n - 1; k > j; k--) {
								picks[k].rank = picks[k - 1].rank;
								picks[k].score = picks[k - 1].score;
								picks[k].type = picks[k - 1].type;
							}
							picks[j].rank = g_office_role_templates[slot->mamt].f8;
							picks[j].score = u.f;
							picks[j].type = slot->mamt;
						}
					}
				}
			}
		}
		slot++;
	}
	if (full_out != 0) {
		*full_out = full;
	}
	if (count < n) {
		return count;
	}
	return n;
}
