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
	float score;
	int count;
	int full;
	int j;
	int k;
	int t;
	int better;
	unsigned char* rankp;
	float* scorep;

	count = 0;
	full = 0;
	if (n <= 0) {
		return 0;
	}
	memset(picks, 0, n * 4);
	for (j = n - 1; j >= 0; j--) {
		picks[j].score = -100.0f;
		picks[j].type = 0;
		picks[j].rank = 0;
	}
	for (slot = (OFFICE_SLOT*) amt_OfficeSlots; slot < (OFFICE_SLOT*) amt_OfficeSlots + 30; slot++) {
		if (slot->status != 3) {
			continue;
		}
		t = slot->mamt;
		if (amt_GetOfficeAffinity((unsigned char*) who, t, &score) == 0) {
			continue;
		}
		if (slot->pcount >= 4) {
			full = 1;
			continue;
		}
		better = 0;
		for (j = n - 1; j >= 0; j--) {
			if (better) {
				break;
			}
			if (picks[j].type == t) {
				better = 1;
			}
		}
		if (better) {
			continue;
		}
		better = 0;
		j = n - 1;
		rankp = &picks[j].rank;
		scorep = &picks[j].score;
		while (j >= 0) {
			if (*rankp < (unsigned char) g_office_role_templates[t].f8) {
				j--;
				rankp -= 12;
				scorep -= 3;
				continue;
			}
			if (*rankp != (unsigned char) g_office_role_templates[t].f8 || !(*scorep <= score)) {
				better = 1;
				break;
			}
			j--;
			rankp -= 12;
			scorep -= 3;
		}
		if (j == -1) {
			j = 0;
			if (picks[0].rank < (unsigned char) g_office_role_templates[t].f8 ||
				(picks[0].rank == (unsigned char) g_office_role_templates[t].f8 && picks[0].score <= score)) {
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
			picks[j].score = score;
			picks[j].type = slot->mamt;
		}
	}
	if (full_out != 0) {
		*full_out = full;
	}
	if (count < n) {
		return count;
	}
	return n;
}
