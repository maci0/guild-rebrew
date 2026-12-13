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
	unsigned char* slot;
	volatile int len;
	float score;
	int count;
	int full;
	int j;
	int k;
	int t;
	int better;
	OFFICE_PICK* q;
	unsigned char need;

	count = 0;
	full = 0;
	if (n <= 0) {
		return 0;
	}
	len = n * 4;
	memset(picks, 0, len);
	for (j = n - 1; j >= 0; j--) {
		picks[j].score = -100.0f;
		picks[j].type = 0;
		picks[j].rank = 0;
	}
	for (slot = (unsigned char*) amt_OfficeSlots - 8; slot < (unsigned char*) amt_OfficeSlots + 712; slot += 24) {
		score = 0.0f;
		if (slot[8] != 3) {
			continue;
		}
		t = slot[0];
		if (amt_GetOfficeAffinity((unsigned char*) who, t, &score) == 0) {
			continue;
		}
		if (*(int*) (slot + 4) >= 4) {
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
		need = (unsigned char) g_office_role_templates[t].f8;
		j = n - 1;
		q = &picks[j];
		while (j >= 0) {
			if (q->rank < need) {
				j--;
				q--;
				continue;
			}
			if (q->rank != need || !(q->score <= score)) {
				better = 1;
				break;
			}
			j--;
			q--;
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
			picks[j].rank = g_office_role_templates[slot[0]].f8;
			picks[j].score = score;
			picks[j].type = slot[0];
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
