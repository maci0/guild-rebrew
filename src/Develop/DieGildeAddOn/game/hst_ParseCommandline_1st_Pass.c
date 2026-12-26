/* clang-format off */
#include "client_table_names.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* clang-format on */

/* The handlers read their arguments through views of their own. */
typedef int (*HST_HANDLER)();

typedef struct Slot {
	int x0;
	char pad4[0x40];
} Slot;
/* SIZE 0x44 */

extern char hst_HistoryGroups[272];
extern char* txt_TextEntries[];
extern void* hst_CommandCallbacks[27];
extern char hst_ContextSelectors[3][5];
extern HST_HANDLER hst_ContextHandlers[15];

void hst_ResetHistoryGroup(int n);

int hst_HistoryTextBase = 0xffffffff;

/* ADDRESS: GOLDTL 0x0067fcb8 */
/* ADDRESS: GOLD 0x00601050 */
/* ADDRESS: GOLDDETL 0x0062a308 */
char hst_CommandNames[27][64] = {
	"FEST",
	"BELAGERUNG_START",
	"AUFSTAND",
	"BRAND",
	"WIRBELSTURM",
	"STADTKASSE",
	"VERMOEGEN_STEUER",
	"VERMOEGEN",
	"ANSEHEN_BEI_AMTSTRAEGERN",
	"KILL_PLAYER",
	"STRAFE_HINRICHTUNG",
	"STRAFE_KERKER",
	"AMTSTRAEGER_INVENTAR_PLUS",
	"GESETZ",
	"GESETZ_REL",
	"GLAUBENSWECHSEL",
	"AUFRUHR",
	"GILDENSITZE_BRACH",
	"NACHFRAGE",
	"SOELDNER_PLUENDERN",
	"SOELDNER_MARODIEREN",
	"FERNHANDEL_RAUBRITTER",
	"SPENDE_ANSEHEN",
	"BETEILIGUNG",
	"KOMMENTARE",
	"PEST",
	"INVENTAR_PLUS",
};

/* ADDRESS: GOLDTL 0x00680378 */
/* ADDRESS: GOLD 0x00601710 */
/* ADDRESS: GOLDDETL 0x0062a9c8 */
char hst_ContextNames[15][64] = {
	"BUERGERMEISTER",
	"BISCHOF",
	"RND_GILDENMEISTER",
	"RND_AMTSTRAEGERIN",
	"RND_AMTSTRAEGER",
	"RND_AMTSPERSON",
	"REICHSTER_EINWOHNER",
	"BESTES_WIRTSHAUS",
	"GELD",
	"STADTKASSE",
	"RND_KIRCHENBERUF",
	"RND_REICH",
	"RND_NPC_EINWOHNER",
	"RND_HANDELSHERR",
	"RND_SPIELER",
};

/* ADDRESS: GOLD 0x004b1fa0 */
/* ADDRESS: GOLDTL 0x004b20e0 */
/* ADDRESS: GOLDDETL 0x004a0400 */
/* ADDRESS: GOLDDE 0x004b1fa0 */
int hst_ParseText_Fake_1st_Pass(char* out, int id)
{
	char buf[0x17d0];
	char msg[0x100];
	char* open;
	char* hash;
	char* p;
	int fill_len;
	void* fill_dst;

	open = 0;
	hash = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return 0;
	}
	fill_len = sizeof(buf);
	fill_dst = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_len);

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
		mov edi, fill_dst        ; edi = destination
		mov ebx, fill_len        ; ebx = byte count
		xor eax, eax             ; fill value 0
		lea ecx, [edi+edi*2]     ; ecx = 3 * destination
		and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx             ; bytes left after the head
		jle short text_fill_done ; too short for the aligned path: do it all bytewise
		rep stosb                ; fill one byte at a time
		mov ecx, ebx             ; ecx = bytes after the head
		and ebx, 3               ; ebx = tail bytes
		shr ecx, 2               ; ecx = whole dwords
		rep stosd                ; fill four bytes at a time
	text_fill_done:
		add ecx, ebx             ; ecx = remaining bytes
		rep stosb                ; fill one byte at a time
	}
	/* clang-format on */
#endif
	if (id < 0x4800) {
		p = txt_TextEntries[id];
		if (p == 0) {
			return 0;
		}
		if (strlen(p) > 0x17c0) {
			sprintf(msg, "hst_ParseText_Fake_1st_Pass() failed: Label %i is too long", id);
			return 0;
		}
		strncpy(buf, p, 0x17c0);
	}
	else {
		strcpy(buf, (char*) id);
	}
	p = buf;
	while (*p != 0) {
		if (*p == '[') {
			if (open != 0) {
				sprintf(
					msg,
					"hst_ParseText_Fake_1st_Pass() failed: Syntax Error in Label %i",
					id - hst_HistoryTextBase
				);
				return 0;
			}
			open = p;
			p++;
		}
		else if (*p == '#') {
			if (open == 0 || hash != 0) {
				sprintf(
					msg,
					"hst_ParseText_Fake_1st_Pass() failed: Syntax Error in Label %i",
					id - hst_HistoryTextBase
				);
				return 0;
			}
			hash = p;
			p++;
		}
		else if (*p == ']') {
			if (open == 0 || hash == 0) {
				sprintf(
					msg,
					"hst_ParseText_Fake_1st_Pass() failed: Syntax Error in Label %i",
					id - hst_HistoryTextBase
				);
				return 0;
			}
			memmove(p, p + 1, strlen(p + 1) + 1);
			memmove(open, hash + 1, strlen(hash + 1) + 1);
			p += (open - hash) - 1;
			hash = 0;
			open = 0;
		}
		else {
			p++;
		}
	}
	if (open != 0 || hash != 0) {
		sprintf(msg, "hst_ParseText_Fake_1st_Pass() failed: Syntax Error in Label %i", id - hst_HistoryTextBase);
		return 0;
	}
	sprintf(out, "%s", buf);
	return 1;
}

/* --- hst_ParseContext.c --- */

/* Attested name: hst_ParseContext (its log strings) */

/* ADDRESS: GOLDTL 0x004b2300 */
/* ADDRESS: GOLD 0x004b21c0 */
/* ADDRESS: GOLDDETL 0x004a0620 */
/* ADDRESS: GOLDDE 0x004b21c0 */
int hst_ParseContext(char* line, int* arg, int* out)
{
	int id;
	int sel;
	int n;
	char* p;
	char buf[0x100];
	int i;
	int index;
	char* text;

	text = line;
	id = -1;
	sel = 4;
	if (text == 0 || arg == 0) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		if (*(int*) text == *(int*) hst_ContextSelectors[i]) {
			sel = i;
		}
	}
	n = 0x100;
	p = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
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
		mov edi, p           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short FillBuf    ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	FillBuf:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	if (sel != 4) {
		if (out == 0 || *out == 0) {
			sprintf(buf, "hst_ParseContext() failed: Wrong group reference");
			return 0;
		}
		buf[0] = text[5];
		id = atoi(buf);
		text += 6;
		if (id < 0 || id >= 8) {
			sprintf(buf, "hst_ParseContext() failed: Wrong slot reference %i", id);
			return 0;
		}
	}
	if (sel == 1) {
		index = out[id * 2 + 2];
	}
	else {
		text += 1;
		for (index = 0; index < 15; index++) {
			if (memcmp(text, hst_ContextNames[index], strlen(hst_ContextNames[index])) == 0) {
				text += strlen(hst_ContextNames[index]);
				if (sel == 0) {
					out[id * 2 + 2] = index;
				}
				break;
			}
		}
	}
	if (index >= 15) {
		sprintf(buf, "hst_ParseContext() failed: Unknown Replacement");
		return 0;
	}
	index = hst_ContextHandlers[index](sel, out, id, text, arg);
	if (index == 0 && out != 0) {
		*out = index;
	}
	return index;
}

/* ADDRESS: GOLD 0x004b2380 */
/* ADDRESS: GOLDTL 0x004b24c0 */
/* ADDRESS: GOLDDETL 0x004a07e0 */
/* ADDRESS: GOLDDE 0x004b2380 */
Slot* hst_ParseCommandline_1st_Pass(int id)
{
	char buf[0x17d0];
	char msg[0x100];
	char* s;
	int set;
	int n;
	Slot* slot;

	set = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(buf);
		p = buf;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		char* p;
		int len;

		len = sizeof(msg);
		p = msg;
		/* block-fill prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (p);
			int fill_len_ = (int) (len);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p           ; edi = destination
			mov ebx, len         ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L2         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (id < 0x4800) {
		s = txt_TextEntries[id];
		if (s == 0) {
			return 0;
		}
		if (strlen(s) > 0x17c0) {
			sprintf(msg, "hst_ParseCommandline_1st_Pass() failed: Label %i is too long", id);
			return 0;
		}
		strncpy(buf, s, 0x17c0);
	}
	else {
		strcpy(buf, (char*) id);
	}
	if (*(int*) (buf + 1) == *(int*) "_SET") {
		msg[0] = buf[6];
		n = atoi(msg);
		set = 1;
	}
	else if (*(int*) (buf + 1) == *(int*) "_USE") {
		msg[0] = buf[6];
		n = atoi(msg);
	}
	else {
		return 0;
	}
	if (n > -1 && n < 4) {
		slot = &((Slot*) hst_HistoryGroups)[n];
		if (set) {
			hst_ResetHistoryGroup(n);
		}
		return slot;
	}
	if (n >= 4) {
		sprintf(msg, "hst_ParseCommandline_1st_Pass() failed: Wrong group index in Label %i", id - hst_HistoryTextBase);
	}
	return 0;
}

/* Inferred helper name; the operand-homed fill is the reviewed original
 * inline assembly (see .scratch/sol/RULES.md, inline fill/copy block). */
__inline static void fill0(char* dst, int size)
{
	char* d;
	int n;

	n = size;
	d = dst;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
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
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLD 0x004b2530 */
/* ADDRESS: GOLDTL 0x004b2670 */
/* ADDRESS: GOLDDETL 0x004a0990 */
/* ADDRESS: GOLDDE 0x004b2530 */
int hst_ParseCommandline_2nd_Pass(int textRef)
{
#if defined(REBREW_GOLDDETL)
#define HST_COMMAND_CALLBACKS ((int) hst_CommandCallbacks)
#elif defined(REBREW_GOLDDE)
#define HST_COMMAND_CALLBACKS ((int) &hst_CommandCallbacks)
#elif defined(REBREW_GOLD)
#define HST_COMMAND_CALLBACKS ((int) hst_CommandCallbacks)
#else
#define HST_COMMAND_CALLBACKS ((int) hst_CommandCallbacks)
#endif
	char label[0x17d0];
	char buf[0x100];
	int rec;
	int len;
	char* p;
	char* start;
	char* wp;
	char* end;
	char c;
	int inToken;
	int i;

	rec = 0;
	wp = buf;

	if (hst_CommandlineErrorFlag == 0) {
		return 0;
	}
	fill0(label, 0x17d0);
	fill0(buf, 0x100);

	if (textRef < 0x4800) {
		if (txt_TextEntries[textRef] == 0) {
			return 0;
		}
		len = strlen((char*) txt_TextEntries[textRef]);
		if ((unsigned int) len > 0x17c0) {
			sprintf(buf, "hst_ParseCommandline_2nd_Pass() failed: Label %i is too long", textRef);
			return 0;
		}
		strncpy(label, (char*) txt_TextEntries[textRef], 0x17c0);
	}
	else {
		strcpy(label, (char*) textRef);
	}

	if (*(int*) (label + 1) != *(int*) "_SET" && *(int*) (label + 1) != *(int*) "_USE") {
		p = label;
	}
	else {
		buf[0] = label[6];
		i = atoi(buf);
		if (i <= -1 || i >= 4) {
			sprintf(
				buf,
				"hst_ParseCommandline_2nd_Pass() failed: Invalid GROUP reference in Label %i",
				textRef - hst_HistoryTextBase
			);
			return 0;
		}
		rec = i * 0x44 + (int) hst_HistoryGroups;
		if (*(int*) rec == 0) {
			return 0;
		}
		p = label + 7;
	}

	inToken = 0;
	fill0(buf, 0x100);
	wp = buf;

	while (*p != 0) {
		c = *p;
		if (c == ' ') {
			if (inToken) {
				len = 8;
				if (*(int*) (buf + 1) == *(int*) "_USE") {
					len = atoi(buf);
					start = buf + 8;
				}
				else {
					start = buf + 2;
				}
				for (i = 0; i < 27; i++) {
					if (memcmp(start, hst_CommandNames[i], strlen(hst_CommandNames[i])) == 0) {
						break;
					}
				}
				if (i < 27) {
					end = start + strlen(hst_CommandNames[i]);
					(*(void (**)(int, int, char*))(HST_COMMAND_CALLBACKS + i * 4))(rec, len, end);
				}
				inToken = 0;
				fill0(buf, 0x100);
				wp = buf;
				continue;
			}
		}
		else {
			if (!inToken) {
				inToken = 1;
			}
			*wp = c;
			wp++;
		}
		p++;
	}

	if (inToken) {
		textRef = 8;
		if (*(int*) (buf + 1) == *(int*) "_USE") {
			textRef = atoi(buf);
			start = buf + 8;
		}
		else {
			start = buf + 2;
		}
		for (i = 0; i < 27; i++) {
			if (memcmp(start, hst_CommandNames[i], strlen(hst_CommandNames[i])) == 0) {
				break;
			}
		}
		if (i < 27) {
			end = start + strlen(hst_CommandNames[i]);
			(*(void (**)(int, int, char*))(HST_COMMAND_CALLBACKS + i * 4))(rec, textRef, end);
		}
	}
	return 1;
#undef HST_COMMAND_CALLBACKS
#if defined(REBREW_GOLDDETL)
#undef hst_CommandlineErrorFlag
#undef hst_CommandTagFourcc
#undef hst_HistoryTextBase
#undef hst_CommandNames
#endif
}

int hst_HandleBuergermeister(int, int*, int, char*, void*);
int hst_HandleBischof(int, int*, int, char*, void*);
int hst_HandleRndGildenmeister(int, int*, int, char*, void*);
int hst_HandleRndAmtstraegerin(int, int*, int, char*, void*);
int hst_HandleRndAmtstraeger(int, int*, int, char*, void*);
int hst_HandleRndAmtsperson(int, int*, int, char*, void*);
int hst_SelectRichestPerson(int, int*, int, char*, void*);
int hst_HandleBestesWirtshaus(int, int, int, char*, int);
int hst_HandleGeld(int, int, int, char*, int);
int hst_HandleStadtkasse(int, int, int, char*, int);
int hst_HandleRndKirchenberuf(int, int*, int, char*, void*);
int hst_HandleRndReich(int, int*, int, char*, void*);
int hst_HandleRndNpcEinwohner(int, int, int, char*, int);
int hst_HandleRndHandelsherr(int, int*, int, char*, void*);
int hst_HandleRndSpieler(int, int*, int, char*, void*);

/* ADDRESS: GOLDTL 0x00680738 */
/* ADDRESS: GOLDDETL 0x0062ad88 */
/* ADDRESS: GOLD 0x00601ad0 */
/* ADDRESS: GOLDDE 0x00601af0 */
char hst_ContextSelectors[3][5] = {"_NEW", "_USE", "_REL"};
char hst_ContextModeSelectors[2][5] = {"_SET", "_USE"}; /* unreferenced, present in all 4 clients */

/* In the order of hst_ContextNames. */
/* ADDRESS: GOLDTL 0x00680758 */
/* ADDRESS: GOLDDETL 0x0062ada8 */
/* ADDRESS: GOLD 0x00601af0 */
/* ADDRESS: GOLDDE 0x00601b10 */
HST_HANDLER hst_ContextHandlers[15] = {
	hst_HandleBuergermeister,
	hst_HandleBischof,
	hst_HandleRndGildenmeister,
	hst_HandleRndAmtstraegerin,
	hst_HandleRndAmtstraeger,
	hst_HandleRndAmtsperson,
	hst_SelectRichestPerson,
	hst_HandleBestesWirtshaus,
	hst_HandleGeld,
	hst_HandleStadtkasse,
	hst_HandleRndKirchenberuf,
	hst_HandleRndReich,
	hst_HandleRndNpcEinwohner,
	hst_HandleRndHandelsherr,
	hst_HandleRndSpieler,
};

int hst_HandleFest(int, int, char*);
int hst_HandleBelagerungStart(void);
int hst_HandleAufstand(void);
int hst_CmdBrand(void);
int hst_HandleWirbelsturm(void);
int hst_CmdStadtkasse(int, int, char*);
int hst_HandleVermoegenSteuer(int, int, char*);
int hst_HandleVermoegen(int*, int, char*);
int hst_HandleAnsehenBeiAmtstraegern(int*, int, char*);
int hst_HandleKillPlayer(char*, int);
int hst_HandleStrafeHinrichtung(int*, int, char*);
int hst_HandleStrafeKerker(int*, int, char*);
int hst_CmdAmtstraegerInventarPlus(int, int, char*);
int hst_HandleGesetz(int, int, char*);
int hst_HandleGesetzRel(int, int, char*);
int hst_HandleFaithChange(int, int, char*);
int hst_HandleAufruhr(void);
int hst_HandleGildensitzeBrach(int, int, char*);
int hst_AdjustMarketCategoryPrices(int, int, char*);
int hst_HandleMercenaryPlunder(void);
int hst_CmdSoeldnerMarodieren(void);
int hst_CmdFernhandelRaubritter(int, int, char*);
int hst_SendPlayerRoundNotice(void);
int gm_SendPlayerMorningEvents(void);
int hst_TriggerDueEvent(void);
int gm_ParsePlagueCommand(int, int, char*);
int hst_CmdInventarPlus(char*, int, char*);

/* Handlers of the history commands, in the order of hst_CommandNames. */
/* ADDRESS: GOLDTL 0x00680798 */
/* ADDRESS: GOLDDETL 0x0062ade8 */
/* ADDRESS: GOLD 0x00601b30 */
/* ADDRESS: GOLDDE 0x00601b50 */
void* hst_CommandCallbacks[27] = {
	(void*) hst_HandleFest,
	(void*) hst_HandleBelagerungStart,
	(void*) hst_HandleAufstand,
	(void*) hst_CmdBrand,
	(void*) hst_HandleWirbelsturm,
	(void*) hst_CmdStadtkasse,
	(void*) hst_HandleVermoegenSteuer,
	(void*) hst_HandleVermoegen,
	(void*) hst_HandleAnsehenBeiAmtstraegern,
	(void*) hst_HandleKillPlayer,
	(void*) hst_HandleStrafeHinrichtung,
	(void*) hst_HandleStrafeKerker,
	(void*) hst_CmdAmtstraegerInventarPlus,
	(void*) hst_HandleGesetz,
	(void*) hst_HandleGesetzRel,
	(void*) hst_HandleFaithChange,
	(void*) hst_HandleAufruhr,
	(void*) hst_HandleGildensitzeBrach,
	(void*) hst_AdjustMarketCategoryPrices,
	(void*) hst_HandleMercenaryPlunder,
	(void*) hst_CmdSoeldnerMarodieren,
	(void*) hst_CmdFernhandelRaubritter,
	(void*) hst_SendPlayerRoundNotice,
	(void*) gm_SendPlayerMorningEvents,
	(void*) hst_TriggerDueEvent,
	(void*) gm_ParsePlagueCommand,
	(void*) hst_CmdInventarPlus,
};
