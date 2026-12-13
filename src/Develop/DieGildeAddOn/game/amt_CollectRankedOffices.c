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
	int count;
	int len;
	int i;
	int j;
	int k;
	int t;
	int better;
	int full;
	float score;

	count = 0;
	full = 0;
	if (n <= 0) {
		return 0;
	}
	len = n * 4;
	memset(picks, 0, len);
	j = n - 1;
	if (j >= 0) {
		do {
			picks[j].score = -100.0f;
			picks[j].type = 0;
			picks[j].rank = 0;
			j--;
		} while (j >= 0);
	}
	for (i = 0; i < 30; i++) {
		score = 0.0f;

		if (((OFFICE_SLOT*) amt_OfficeSlots)[i].status != 3) {
			continue;
		}
		t = ((OFFICE_SLOT*) amt_OfficeSlots)[i].mamt;
		if (amt_GetOfficeAffinity((unsigned char*) who, t, &score) == 0) {
			continue;
		}
		if (((OFFICE_SLOT*) amt_OfficeSlots)[i].pcount >= 4) {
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
		while (j >= 0) {
			if (picks[j].rank < (unsigned char) g_office_role_templates[t].f8) {
				j--;
				continue;
			}
			if (picks[j].rank != (unsigned char) g_office_role_templates[t].f8 || !(picks[j].score <= score)) {
				better = 1;
				break;
			}
			j--;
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
			picks[j].rank = g_office_role_templates[((OFFICE_SLOT*) amt_OfficeSlots)[i].mamt].f8;
			picks[j].score = score;
			picks[j].type = ((OFFICE_SLOT*) amt_OfficeSlots)[i].mamt;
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
