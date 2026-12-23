/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern Rec2d_9a3800 cm_CrimeRecords[512];
extern int d2_ActiveCannonUiState[8];
extern Pair_99f800 cm_CrimeEvidenceLinks[0x800];
/* clang-format on */
extern char str_empty[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

void gm_NotifyStraftatWitnesses(int straftatId, int excludedId, int mask)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	int i;
	char* e;

	p = 0;
	for (i = ((int) cm_CrimeRecords + 0x16); i < ((int) d2_ActiveCannonUiState + 0x16); i += 0x2d) {
		if (*(int*) (i - 0x16) == straftatId) {
			p = gm_LookupEntityRecordById(*(int*) i);
			if (p != 0) {
				io_FormatTextBuffer(buf, 0x1747, p->entity_index.u16);
			}
		}
	}
	if (p == 0) {
		return;
	}
	for (e = gm_EntityIdField; (int) e < (int) (gm_EntityIdField + 0x65400); e += 0x21c) {
		if ((*(e - 2) == 6 || *(e - 2) == 7) && *(int*) e != excludedId && (*(int*) (e + 0x1e4) & mask) == 0) {
			for (i = 0; i < 0x800; i++) {
				if (*(int*) (((int) cm_CrimeEvidenceLinks) + i * 8) == *(int*) e &&
					*(int*) (((int) cm_CrimeEvidenceLinks + 0x4) + i * 8) == straftatId) {
					he_PostEntityMessage(*(int*) e, -1, buf, 0, 0x5ec, str_empty);
					*(int*) (((int) gm_EntitySlotTable + 0x1e8) + i * 540) &= mask;
					break;
				}
			}
		}
	}
}
