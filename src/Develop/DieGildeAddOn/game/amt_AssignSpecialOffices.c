#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/client_types.h"

#include <string.h>
extern unsigned char g_entity_base[];

typedef struct Hit4ad6a0 {
	char* p;
	float f;
} Hit4ad6a0;

/* Message record handed to the guild request buffer: the 0xf8-byte guild request
 * record, only the fields written below are evidenced. */
typedef struct Msg4ad6a0 {
	char pad0[4];
	unsigned char type; /* +0x04 */
	char pad5[3];
	int id;                 /* +0x08 */
	int unk_c;              /* +0x0c */
	double unk_10;          /* +0x10 */
	int unk_18;             /* +0x18 */
	int unk_1c;             /* +0x1c */
	int unk_20;             /* +0x20 */
	int unk_24;             /* +0x24 */
	pos14_7f4c00 timestamp; /* +0x28 */
	unsigned char flag;     /* +0x36 */
	char pad37[0x31];       /* +0x37 */
	int unk_68;             /* +0x68 */
	int unk_6c;             /* +0x6c */
	char pad70[0x88];       /* +0x70 */
} Msg4ad6a0;

extern int amt_SelectedSpecialOfficeIdx;
extern int g_664e10[];
extern const int amt_SpecialOfficeFlagMasks[3];
extern char gm_EntitySlotTable[];
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern int gm_CurrentYear;
extern unsigned char g_slot_table[];

int amt_FindOfficeSlotByType(int id, int* out);
char* amt_GetOfficeOverlord(int kind);
float amt_ScoreOfficeCandidate(
	unsigned char* subjectEntity,
	unsigned short* otherEntity,
	int unusedOfficeId,
	int doubleFavor
);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
int amt_SendOfficeCommand(
	unsigned char id,
	char* owner_entity,
	char* setter_entity,
	int office_status,
	int validation_mode
);
void cm_SendCopyEntityData(char* msg);
void amt_SendSpecialOfficeSlot(int slot);

/* Rates every listed entity against the office record, then hands the highest
 * scoring owner to the office and notifies the other guild masters. */
#if defined(REBREW_GOLD)
extern int g_6f0720;
extern int g_5edb78[];
extern int g_5edb9c[];
extern unsigned char g_770b80[];
extern int g_770ae0;
extern int g_770ae4;
extern int g_770ae8;
extern short g_770aec;
#define amt_SelectedSpecialOfficeIdx g_6f0720
#define g_664e10 g_5edb78
#define amt_SpecialOfficeFlagMasks g_5edb9c
#define gm_EntitySlotTable ((char*) g_770b80)
#define g_entity_base 0x7d5f80
#define gm_GameTime g_770ae0
#define gm_GameTimeHour g_770ae4
#define gm_GameTimeSliceDword g_770ae8
#define gm_GameTimeTailWord g_770aec
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x49b9e0: addresses read from its body (D18) */
#else
#endif
/* ADDRESS: GOLDTL 0x004ad6a0 */
/* ADDRESS: GOLDDETL 0x0049b9e0 */
/* ADDRESS: GOLD 0x004ad580 */
void amt_AssignSpecialOffices(void)
{
	Hit4ad6a0 hits[4];
	int info[6];
	Msg4ad6a0 msg;
	char* obj;
	char* best;
	char* rec;
	int id;
	int mask;
	int count;
	int i;
	int selectedOwnerId;
	float highestScore;

	if ((unsigned int) amt_SelectedSpecialOfficeIdx >= 3) {
		return;
	}
	id = g_664e10[amt_SelectedSpecialOfficeIdx];
	mask = amt_SpecialOfficeFlagMasks[amt_SelectedSpecialOfficeIdx];
	if (amt_FindOfficeSlotByType(id, info) == 0) {
		return;
	}
	memset(hits, 0, sizeof(hits));
	count = 0;
	rec = gm_EntitySlotTable;
	do {
		if (count >= 4) {
			break;
		}
		if (*(int*) (rec + 0x1cc) & mask) {
			hits[count].p = rec;
			count++;
		}
		rec += 0x21c;
	} while ((int) rec < (int) g_entity_base);
	obj = amt_GetOfficeOverlord(id);
	if (obj == 0) {
		for (i = 0; i < count; i++) {
			if (hits[i].p == 0) {
				goto end;
			}
			cm_RequestChangeBits(*(int*) (hits[i].p + 4), 0x1cc, 4, 0, mask);
		}
		amt_SendSpecialOfficeSlot(-1);
		return;
	}
	best = 0;
	highestScore = -1.0;
	for (i = 0; i < count; i++) {
		hits[i].f = amt_ScoreOfficeCandidate((unsigned char*) hits[i].p, (unsigned short*) obj, id, 1);
	}
	for (i = 0; i < count; i++) {
		if (hits[i].f > highestScore) {
			highestScore = hits[i].f;
			best = hits[i].p;
		}
	}
	if (best != 0) {
		amt_SendOfficeCommand(info[0], best, 0, 1, 0xff);
		if (best[2] == 6 || best[2] == 7 || best[2] == 5) {
			struct {
				int year, hour, owner;
			} selected;
			selected.year = gm_GameTime;
			selected.hour = gm_GameTimeHour;
			selected.owner = ((ENTITY_SLOT*) best)->entity_id.s32;
			msg.timestamp.a = selected.year;
			msg.timestamp.b = selected.hour;
			selectedOwnerId = selected.owner;
			msg.timestamp.c = gm_GameTimeSliceDword;
			msg.timestamp.d = gm_GameTimeTailWord;
			msg.type = 0xa5;
			msg.id = selectedOwnerId;
			msg.unk_c = -1;
			msg.flag = 1;
			msg.unk_6c = id;
			msg.unk_68 = selectedOwnerId;
			cm_SendCopyEntityData((char*) &msg);
			for (rec = gm_EntitySlotTable + 2; (int) rec < (int) gm_EntitySlotTable + 0x65402; rec += 0x21c) {
				if (*(unsigned short*) (rec - 2) != 0xffff && rec - 2 != best && (*rec == 6 || *rec == 7)) {
					msg.id = *(int*) (rec + 2);
					cm_SendCopyEntityData((char*) &msg);
				}
			}
		}
	}
end:
	amt_SendSpecialOfficeSlot(-1);
}
