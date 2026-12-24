#include "Develop/DieGildeAddOn/game/client_straftat.h"
#include "Develop/DieGildeAddOn/game/evidence_link.h"
#include "Develop/client_types.h"
#pragma pack(push, 1)
typedef Rec2d_9a3800 Rec2d;
/* SIZE 0x2d */
#pragma pack(pop)

typedef struct {
	int a;
	int b;
} Pair;
/* SIZE 0x8 */

/* ADDRESS: GOLD 0x004f3910 */
/* ADDRESS: GOLDTL 0x004f5d00 */
/* ADDRESS: GOLDDETL 0x004e1ae0 */
/* ADDRESS: GOLDDE 0x004f3910 */
int cm_UpdateStraftatState(int a, int b, unsigned int st, int flag)
{
	int cnt;
	int i;
	int j;
	int id;

	cnt = 0;
	if (flag) {
		for (i = 0; i < 0x800; i++) {
			if (((Pair*) cm_CrimeEvidenceLinks)[i].a == a) {
				id = ((Pair*) cm_CrimeEvidenceLinks)[i].b;
				for (j = 0; j < 512; j++) {
					if (cm_CrimeRecords[j].id == id) {
						if (cm_CrimeRecords[j].state == 1 && cm_CrimeRecords[j].target_id == b) {
							cm_CrimeRecords[j].state = st;
							cnt++;
						}
						break;
					}
				}
			}
		}
		return cnt;
	}
	for (j = 0; j < 512; j++) {
		if (cm_CrimeRecords[j].state == st) {
			cm_CrimeRecords[j].state = 1;
			cnt++;
		}
	}
	return cnt;
}
