#include "Develop/DieGildeAddOn/game/aemter.h"
extern OFFICE_SLOT amt_CollectedSlots[];
int gm_LookupEntityRecordById(int);

int amt_CollectOfficeHolderRecords(int max, int a, int* out)
{
	int n;
	int cnt;
	int i;
	int r;

	n = amt_FindOfficeSlotsByKind(a, 6, (OFFICE_SLOT*) amt_CollectedSlots);
	cnt = 0;
	for (i = 0; i < n; i++) {
		if (cnt >= max) {
			break;
		}
		r = gm_LookupEntityRecordById(((OFFICE_SLOT*) amt_CollectedSlots)[i].mplayerid);
		if (r != 0) {
			out[cnt++] = r;
		}
	}
	return cnt;
}
