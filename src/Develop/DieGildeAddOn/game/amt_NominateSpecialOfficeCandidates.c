#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
extern unsigned char g_entity_base[];

typedef struct OfficeCandidateHit {
	ENTITY_RECORD* p;
	float f;
} OfficeCandidateHit;

void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void io_FormatTextBuffer(char* buf, int a, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

#if defined(REBREW_GOLD)
#define ADDR_664E18 0x5edb80
#define ADDR_664E0C 0x5edb74
#define ADDR_664E24 ((int) gm_OfficeCandidateIncludeMasks + 0x8)
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x49b620: addresses read from its body (D18) */
#define ADDR_664E18 0x617d08
#define ADDR_664E0C ((int) gm_BardEventEntries + 0x98c)
#define ADDR_664E24 ((int) gm_OfficeCandidateIncludeMasks + 0x8)
#else
#define ADDR_664E18 0x664e18
#define ADDR_664E0C 0x664e0c
#define ADDR_664E24 ((int) gm_OfficeCandidateIncludeMasks + 0x8)
#endif
#if defined(REBREW_GOLD)
#define OFFICE_TIME gm_CurrentYear
#define OFFICE_ENTITY_BASE ((int) gm_EntitySlotTable)
#elif defined(REBREW_GOLDDETL)
#define OFFICE_TIME gm_GameTime.a
#define OFFICE_ENTITY_BASE ((int) gm_EntitySlotTable)
#else
#define OFFICE_TIME gm_GameTime.a
#define OFFICE_ENTITY_BASE ((int) gm_EntitySlotTable)
#endif
/* ADDRESS: GOLDTL 0x004ad2e0 */
/* ADDRESS: GOLDDETL 0x0049b620 */
/* ADDRESS: GOLDDE 0x004ad1c0 */
void amt_NominateSpecialOfficeCandidates(void)
{
	OfficeCandidateHit hits[4];
	char text[0x100];
	int idx;
	int requiredMask;
	int office_id;
	int excludedMask;
	int nomination_flag_mask;
	int count;
	int i;
	int pos;
	int j;
	char* obj;
	char* p;
	ENTITY_RECORD* rec;
	float f;

	if (OFFICE_TIME < 4) {
		return;
	}
	idx = OFFICE_TIME % 4;
	if (idx == 0) {
		return;
	}
	requiredMask = *(int*) (idx * 4 + ADDR_664E18);
	office_id = *(int*) (idx * 4 + ADDR_664E0C);
	excludedMask = *(int*) (idx * 4 + ADDR_664E24);
	idx--;
	nomination_flag_mask = amt_SpecialOfficeFlagMasks[idx];
	amt_SendSpecialOfficeSlot(idx);
	obj = amt_GetOfficeOverlord(office_id);
	if (obj == 0) {
		return;
	}
	memset(hits, 0, sizeof(hits));
	count = 0;
	p = (char*) OFFICE_ENTITY_BASE + 2;
	do {
		rec = (ENTITY_RECORD*) (p - 2);
		if (!(excludedMask & *(int*) (p + 0x1ca)) && (requiredMask & *(int*) (p + 0x1ca)) &&
			*(unsigned char*) (p + 0xb) >= 7 && (*p == 6 || *p == 7 || *p == 5 || *p == 4 || *p == 3 || *p == 2)) {
			f = amt_ScoreOfficeCandidate((unsigned char*) rec, (unsigned short*) obj, office_id, 0);
			for (pos = 4; pos != 0; pos--) {
				if (!(f > hits[pos - 1].f)) {
					break;
				}
			}
			if (pos < 4) {
				for (i = pos + 1, j = 3; i < 4; i++, j--) {
					hits[j] = hits[j - 1];
				}
				hits[pos].f = f;
				hits[pos].p = rec;
				count++;
			}
		}
		p += 0x21c;
	} while ((int) p < ((int) g_entity_base + 0x2));
	if (count >= 4) {
		count = 4;
	}
	for (i = 0; i < count; i++) {
		if (hits[i].p == 0) {
			return;
		}
		cm_RequestChangeBits(hits[i].p->entity_id, 0x1cc, 4, nomination_flag_mask, 0);
		if ((char) hits[i].p->entity_state == 6 || (char) hits[i].p->entity_state == 7) {
			io_FormatTextBuffer(text, 0x42b1, (hits[i].p->gender != 0 ? 0x27b : 0x253) + office_id);
			he_PostEntityMessage(hits[i].p->entity_id, -1, text, 0, 0x5fd, "_NACHRICHTEN_NEU_14");
		}
	}
}
