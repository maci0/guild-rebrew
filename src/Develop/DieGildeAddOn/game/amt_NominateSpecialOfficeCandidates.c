#include <string.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern unsigned char g_entity_base[];
extern int gm_CurrentYear;

typedef struct OfficeCandidateHit {
	ENTITY_RECORD* p;
	float f;
} OfficeCandidateHit;

void __cdecl amt_SendSpecialOfficeSlot(int a1);
char* __cdecl amt_GetOfficeOverlord(int kind);
float __cdecl amt_ScoreOfficeCandidate(unsigned char* a1, unsigned short* a2, int a3, int a4);
void __cdecl cm_RequestChangeBits(int a1, int a2, int a3, int a4, int a5);
int __cdecl io_FormatTextBuffer(char* buf, int a, int b);
int __cdecl he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);

#if defined(REBREW_GOLD)
#define ADDR_664E18 0x5edb80
#define ADDR_664E0C 0x5edb74
#define ADDR_664E24 0x5edb8c
#define ADDR_664E34 0x5edb9c
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x49b620: addresses read from its body (D18) */
#define ADDR_664E18 0x617d08
#define ADDR_664E0C 0x617cfc
#define ADDR_664E24 0x617d14
#define ADDR_664E34 0x617d24
#else
#define ADDR_664E18 0x664e18
#define ADDR_664E0C 0x664e0c
#define ADDR_664E24 0x664e24
#define ADDR_664E34 0x664e34
#endif
#if defined(REBREW_GOLD)
#define OFFICE_TIME gm_CurrentYear
#define OFFICE_ENTITY_BASE 0x770b80
#elif defined(REBREW_GOLDDE)
#define OFFICE_TIME gm_GameTime.a
#define OFFICE_ENTITY_BASE 0x79cd40
#else
#define OFFICE_TIME gm_GameTime.a
#define OFFICE_ENTITY_BASE 0x7f4ca0
#endif
/* ADDRESS: GOLDTL 0x004ad2e0 */
/* ADDRESS: GOLDDE 0x0049b620 */
void __cdecl amt_NominateSpecialOfficeCandidates(void)
{
	OfficeCandidateHit hits[4];
	char text[0x104];
	int idx;
	int requiredMask;
	int v4;
	int excludedMask;
	int v6;
	int count;
	int i;
	int pos;
	char* obj;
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
	v4 = *(int*) (idx * 4 + ADDR_664E0C);
	excludedMask = *(int*) (idx * 4 + ADDR_664E24);
	idx--;
	v6 = *(int*) (idx * 4 + ADDR_664E34);
	amt_SendSpecialOfficeSlot(idx);
	obj = amt_GetOfficeOverlord(v4);
	if (obj == 0) {
		return;
	}
	count = 0;
	memset(hits, 0, sizeof(hits));
	rec = (ENTITY_RECORD*) OFFICE_ENTITY_BASE;
	do {
		if (!(excludedMask & rec->entity_flags) && (requiredMask & rec->entity_flags) && rec->unk_00d >= 7 &&
		    (rec->entity_state == 6 || rec->entity_state == 7 ||
		     rec->entity_state == 5 || rec->entity_state == 4 ||
		     rec->entity_state == 3 || rec->entity_state == 2)) {
			f = amt_ScoreOfficeCandidate((unsigned char*) rec, (unsigned short*) obj, v4, 0);
			for (i = 4; i > 0; i--) {
				if (!(f > hits[i - 1].f)) {
					break;
				}
			}
			pos = i;
			if (pos < 4) {
				for (i = 3; i > pos; i--) {
					hits[i] = hits[i - 1];
				}
				hits[pos].f = f;
				hits[pos].p = rec;
				count++;
			}
		}
		rec++;
	} while ((int) &rec->entity_state < ((int) g_entity_base + 0x2));
	if (count >= 4) {
		count = 4;
	}
	for (i = 0; i < count; i++) {
		if (hits[i].p == 0) {
			return;
		}
		cm_RequestChangeBits(hits[i].p->entity_id, 0x1cc, 4, v6, 0);
		if ((char) hits[i].p->entity_state == 6 || (char) hits[i].p->entity_state == 7) {
			io_FormatTextBuffer(text, 0x42b1, (hits[i].p->gender != 0 ? 0x28 : 0) + 0x253 + v4);
			he_PostEntityMessage(hits[i].p->entity_id, -1, text, 0, 0x5fd, "_NACHRICHTEN_NEU_14");
		}
	}
}
