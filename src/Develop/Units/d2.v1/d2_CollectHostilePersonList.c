#include <string.h>

float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int d2_BuildPersonStatusDesc(void*);
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

extern char gm_EntitySlotTable[];

/* ADDRESS: GOLD 0x005bf640 */
/* ADDRESS: GOLDTL 0x005cb860 */
/* ADDRESS: GOLDDETL 0x005ad2f0 */
/* ADDRESS: GOLDDE 0x005bf4f0 */
unsigned int d2_CollectHostilePersonList(char* a0, int maxCount, char* a2, unsigned char* a3)
{
	char* h;
	int count;
	int i;
	int t;
	float d;

	count = 0;
	if (maxCount == 0) {
		h = (char*) &gm_EntitySlotTable;
		while ((int) h < ((int) &gm_EntitySlotTable + 0x65400)) {
			if (h != a0 && *(unsigned short*) h != 0xffff && *(unsigned char*) (h + 2) >= 2 &&
				*(unsigned char*) (h + 2) <= 7) {
				d = gm_CalcEntityFavor(*(unsigned short*) a0, *(unsigned short*) h, 1);
				if (d <= 33.0f || *(int*) (h + 0x210) == *(int*) (a0 + 4)) {
					count++;
				}
			}
			h += 0x21c;
		}
		return count;
	}
	memset(a2, 0, maxCount * 0x38);
	for (i = 0; (unsigned int) i < (unsigned int) maxCount; i++) {
		*(int*) (a2 + i * 0x38 + 0x2c) = 100;
	}
	h = (char*) &gm_EntitySlotTable;
	while ((int) h < ((int) &gm_EntitySlotTable + 0x65400)) {
		if (h != a0 && *(unsigned short*) h != 0xffff && *(unsigned char*) (h + 2) >= 2 &&
			*(unsigned char*) (h + 2) <= 7) {
			if (*(int*) (h + 0x210) == *(int*) (a0 + 4)) {
				d = 0.0f;
			}
			else {
				d = gm_CalcEntityFavor(*(unsigned short*) a0, *(unsigned short*) h, 1);
				if (!(d <= 33.0f)) {
					goto next;
				}
			}
			if (d < (float) *(int*) (a2 + maxCount * 0x38 - 0xc)) {
				*(int*) (a2 + maxCount * 0x38 - 0x38) = (int) h;
				*(int*) (a2 + maxCount * 0x38 - 0xc) = d;
				count++;
				for (i = maxCount - 1; i != 0; i--) {
					if (*(int*) (a2 + (i - 1) * 0x38 + 0x2c) > *(int*) (a2 + i * 0x38 + 0x2c)) {
						d = *(int*) (a2 + (i - 1) * 0x38 + 0x2c);
						t = *(int*) (a2 + (i - 1) * 0x38);
						*(int*) (a2 + (i - 1) * 0x38) = *(int*) (a2 + i * 0x38);
						*(int*) (a2 + (i - 1) * 0x38 + 0x2c) = *(int*) (a2 + i * 0x38 + 0x2c);
						*(int*) (a2 + i * 0x38) = t;
						*(int*) (a2 + i * 0x38 + 0x2c) = d;
					}
				}
			}
		}
	next:
		h += 0x21c;
	}
	if ((unsigned int) count >= (unsigned int) maxCount) {
		count = maxCount;
	}
	for (i = 0; i < count; i++) {
		d2_BuildPersonStatusDesc(a2 + i * 0x38);
		*(int*) (a2 + i * 0x38 + 0x30) =
			gm_MatchesTargetFilter(*(unsigned short*) a0, *(unsigned short*) *(int*) (a2 + i * 0x38), a3, 0);
	}
	return count;
}
