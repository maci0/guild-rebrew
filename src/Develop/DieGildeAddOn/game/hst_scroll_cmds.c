/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

int hst_HistoryTextSize = -1;
int hst_HistoryTextCursor = -1;
int hst_DueEventStartOffset = -1;
int hst_DueEventEndOffset = -1;
int hst_DueEventReadOffset = -1;

extern char hst_EventHistoryFlags[16];
extern char hst_HistoryTextActive;

typedef struct Pair {
	int entity_id;
	int context_index;
} Pair;

typedef struct Slot {
	int enabled;
	Pair p[4];
	char pad24[0x20];
} Slot;
/* SIZE 0x44 */

typedef struct Text {
	char name[0x60];
	int x60;
	int x64;
	int x68;
	char pad6c[8];
} Text;
/* SIZE 0x74 */

typedef struct {
	int entity_id;
	int context_index;
} pair8;
/* SIZE 0x8 */

typedef struct {
	int enabled;
	pair8 slot[8];
} rec44;
/* SIZE 0x44 */

typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_PAIR;

typedef struct {
	int enabled;
	HST_GROUP_PAIR e[8];
} HST_GROUP_SLOT;
/* SIZE 0x44 */

typedef struct {
	int entity_id;
	int context_index;
} HISTORY_BANK_ENTRY;

typedef struct {
	int enabled;
	HISTORY_BANK_ENTRY e[8];
} HISTORY_BANK_SLOT;
/* SIZE 0x44 */

typedef struct {
	char name[0x74];
} TXT_BANK_HEADER;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int sprintf(char* buf, const char* fmt, ...);

/* ADDRESS: GOLDDETL 0x004a00f0 */
/* ADDRESS: GOLDDE 0x004b1c90 */
int hst_CmdInventarPlus(char* tbl, int idx, char* arg)
{
	ENTITY_SLOT* e;
	char* s;
	int r;

	e = gm_LookupEntityRecordById(*(int*) (tbl + idx * 8 + 4));
	if (e != 0 && gm_IsSlotActivePerson(e->entity_index.u16) != 0 && *arg == '-') {
		s = arg + 1;
		if (strlen(s) >= 4) {
			s += 3;
			tolower((int) (s + 1));
			r = gm_FindObjektPrototypeByName(s);
			if (r != 0) {
				cm_SendSellObjekt(e->entity_id.s32, -1, r, 1, gm_ActiveTownIndex, 0);
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004b1d20 */
/* ADDRESS: GOLDTL 0x004b1e60 */
/* ADDRESS: GOLDDETL 0x004a0180 */
/* ADDRESS: GOLDDE 0x004b1d20 */
void hst_LoadHistoryText(void)
{
	char buf[0x40];
	int n;
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		((Slot*) hst_HistoryGroups)[i].enabled = 0;
		for (j = 0; j < 4; j++) {
			((Slot*) hst_HistoryGroups)[i].p[j].entity_id = -1;
			((Slot*) hst_HistoryGroups)[i].p[j].context_index = 0xffff;
		}
	}
	hst_HistoryTextBase = -1;
	hst_HistoryTextSize = -1;
	sprintf(buf, "historie\\text_H_%s", ((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex]);
	if (((Text*) txt_TextBanks)[txt_FindTextBank(buf)].x68 == 0 && txt_ReloadTextFile(buf) == 0) {
		hst_HistoryTextActive = 0;
		return;
	}
	i = txt_FindTextBank(buf);
	n = 0x10;
	hst_HistoryTextBase = ((Text*) txt_TextBanks)[i].x60;
	hst_HistoryTextSize = ((Text*) txt_TextBanks)[i].x64;
	hst_HistoryTextCursor = ((Text*) txt_TextBanks)[i].x60;
	/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (&hst_EventHistoryFlags);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset hst_EventHistoryFlags ; edi = destination
		mov ebx, n                            ; ebx = byte count
		xor eax, eax                          ; fill value 0
		lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
		and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                          ; bytes left after the head
		jle short L1                          ; too short for the aligned path: do it all bytewise
		rep stosb                             ; fill one byte at a time
		mov ecx, ebx                          ; ecx = bytes after the head
		and ebx, 3                            ; ebx = tail bytes
		shr ecx, 2                            ; ecx = whole dwords
		rep stosd                             ; fill four bytes at a time
	L1:
		add ecx, ebx                          ; ecx = remaining bytes
		rep stosb                             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	hst_DueEventStartOffset = -1;
	hst_DueEventEndOffset = -1;
}

/* ADDRESS: GOLDDETL 0x004a02a0 */
/* ADDRESS: GOLDDE 0x004b1e40 */
void hst_ResetHistoryState(void)
{
	char buf[0x40];
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		((rec44*) hst_HistoryGroups)[i].enabled = 1;
		for (j = 0; j < 4; j++) {
			((rec44*) hst_HistoryGroups)[i].slot[j].entity_id = -1;
			((rec44*) hst_HistoryGroups)[i].slot[j].context_index = 0xffff;
		}
	}
	sprintf(buf, "historie\\text_H_%s", gm_TownTable + gm_ActiveTownIndex * 0x2f4);
	txt_ReleaseTextBank((int) buf);
	hst_HistoryTextBase = -1;
	hst_HistoryTextSize = -1;
	hst_HistoryTextCursor = -1;
	hst_DueEventStartOffset = -1;
	hst_DueEventEndOffset = -1;
	hst_DueEventReadOffset = -1;
}

/* ADDRESS: GOLDTL 0x004b2020 */
/* ADDRESS: GOLDDETL 0x004a0340 */
/* ADDRESS: GOLDDE 0x004b1ee0 */
int hst_ResetHistoryGroup(unsigned short g)
{
	int i;

	if (g >= 4) {
		return 0;
	}
	((HST_GROUP_SLOT*) hst_HistoryGroups)[g].enabled = 1;
	for (i = 0; i < 4; i++) {
		((HST_GROUP_SLOT*) hst_HistoryGroups)[g].e[i].entity_id = -1;
		((HST_GROUP_SLOT*) hst_HistoryGroups)[g].e[i].context_index = 0xffff;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b2070 */
/* ADDRESS: GOLDDETL 0x004a0390 */
/* ADDRESS: GOLDDE 0x004b1f30 */
void txt_ResetHistoryTextBanks(void)
{
	int j;
	int i;

	for (j = 0; j < 4; j++) {
		((HISTORY_BANK_SLOT*) hst_HistoryGroups)[j].enabled = 1;
		for (i = 0; i < 4; i++) {
			((HISTORY_BANK_SLOT*) hst_HistoryGroups)[j].e[i].entity_id = -1;
			((HISTORY_BANK_SLOT*) hst_HistoryGroups)[j].e[i].context_index = 0xffff;
		}
	}
	for (i = 0; i < 128; i++) {
		if (strnicmp(((TXT_BANK_HEADER*) txt_TextBanks)[i].name, "historie\\", 9) == 0) {
			txt_ReleaseTextBank((int) &((TXT_BANK_HEADER*) txt_TextBanks)[i]);
		}
	}
}

/* ADDRESS: GOLDTL 0x004b20d0 */
/* ADDRESS: GOLDDETL 0x004a03f0 */
/* ADDRESS: GOLD 0x004b1f90 */
/* ADDRESS: GOLDDE 0x004b1f90 */
void hst_SetHistoryScrollModeFlag(unsigned char v)
{
	*(unsigned char*) &hst_HistoryTextActive = v;
}
