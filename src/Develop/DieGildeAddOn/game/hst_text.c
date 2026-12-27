/* clang-format off */
#include <ctype.h>
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_window.h"
#define HST_WIN_ELEM(w) (&((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[w])
#else
#define HST_WIN_ELEM(w) (&((D2_WIN*) d2_FramePool.d2_Windows)[w])
#endif
#include "Develop/Units/net/nt_connection.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/vfs/vfs.h"
#include "client_table_names.h"
/* clang-format on */

int hst_DueHistoryScrollActive;

#ifdef REBREW_GOLD
#define SCROLL_TOP(w) (*(int*) ((char*) (w) + 0x248))
#define SCROLL_KIND(w) (*((char*) (w) + 0x260))
#define SCROLL_STEP(w) (*(int*) ((char*) (w) + 0x264))
#else
#define SCROLL_TOP(w) (*(int*) &((D2_WIN*) (w))->pad3c[0x21c])
#define SCROLL_KIND(w) (((D2_WIN*) (w))->pad3c[0x234])
#define SCROLL_STEP(w) (*(int*) &((D2_WIN*) (w))->pad3c[0x238])
#endif

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef int (*HST_HANDLER)();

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

int hst_HistoryTextBase = 0xffffffff;
int hst_HistoryTextSize = -1;
int hst_HistoryTextCursor = -1;
int hst_DueEventStartOffset = -1;
int hst_DueEventEndOffset = -1;
int hst_DueEventReadOffset = -1;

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

/* ADDRESS: GOLDTL 0x00680738 */
/* ADDRESS: GOLDDETL 0x0062ad88 */
/* ADDRESS: GOLD 0x00601ad0 */
/* ADDRESS: GOLDDE 0x00601af0 */
char hst_ContextSelectors[3][5] = {"_NEW", "_USE", "_REL"};
char hst_ContextModeSelectors[3][5] = {"_SET", "_USE"};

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

typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_SLOT_PAIR;

typedef struct {
	int enabled;
	HST_GROUP_SLOT_PAIR e[8];
} HST_GROUP_SLOT_DESC;

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	char pad0[2];
	int key;
	unsigned char active;
	unsigned char side;
	char pad1[0x15a];
	unsigned char cls;
	char pad1b;
	unsigned char kind;
	char pad2[2];
	unsigned char grade;
	char pad3[0xb2];
} Rec21c;

/* SIZE 0xe */
typedef struct Msg {
	int h0;
	int h4;
	unsigned char kind;
	char p9[3];
	int owner;
	int h10;
	int target;
	GAME_TIMESTAMP when;
	unsigned char flags;
	char p27[9];
	unsigned char count;
	char p31[3];
	int ids[16];
	char p74[8];
	unsigned char code;
	unsigned char one;
	char p7e[0x114 - 0x7e];
} Msg;
/* SIZE 0x114 */

void gm_AddTime(GAME_TIMESTAMP*, int, int, int);

typedef struct {
	HE_MESSAGE_HEADER header;
	int count;
	int batch;
	int faith;
} CHURCH_DEBUG_MSG;
typedef struct {
	unsigned short id;
	char pad2[2];
	int active;
	char pad8[0x20 - 8];
	float base;
	float price;
	char pad28[0x38 - 0x28];
	float value;
	char pad3c[0x80 - 0x3c];
} Ent80;
typedef struct Val {
	int x0;
	int x4;
	int x8;
	int xc;
} Val;
typedef struct Pair {
	int entity_id;
	int context_index;
} Pair;
typedef struct Slot {
	int enabled;
	Pair p[4];
	char pad24[0x20];
} Slot;
typedef struct Text {
	char name[0x60];
	int x60;
	int x64;
	int x68;
	char pad6c[8];
} Text;
typedef struct {
	int entity_id;
	int context_index;
} pair8;
typedef struct {
	int enabled;
	pair8 slot[8];
} rec44;
typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_PAIR;
typedef struct {
	int enabled;
	HST_GROUP_PAIR e[8];
} HST_GROUP_SLOT;
typedef struct {
	int entity_id;
	int context_index;
} HISTORY_BANK_ENTRY;
typedef struct {
	int enabled;
	HISTORY_BANK_ENTRY e[8];
} HISTORY_BANK_SLOT;
typedef struct {
	char name[0x74];
} TXT_BANK_HEADER;

struct HST_LAW_BOUNDS {
	char kind;
	char strict;
	short pad2;
	int lo;
	int hi;
};

struct HST_LAW_RANGE {
	char kind;
	char strict;
	short pad2;
	int lo;
	int hi;
	int pad0c[3];
	int cur;
};

struct slot_4b11a0 {
	int kind;
	int id;
	int pad[4];
};

typedef struct Parts {
	char a;
	char b;
	short year;
	int extra[2];
} Parts;

unsigned char hst_HistoryTextActive = 0;

/* Inline assembly takes the address of a complete type only. */
extern char* d2_CurrentWindow;

void* gm_LookupEntityRecordById(int);
int gm_AmountToUnits(int, unsigned char);
int io_FormatTextBuffer(void*, const char*, ...);
unsigned short gm_RandomMod(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CalculateGebaeudeValue(void*, int);
void* gm_GetGuildHall(int);
void* gm_QueryEntities(int, int, ...);
void* gm_NextEntityQueryMatch(void);
void cm_SendCopyEntityData(void*);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, int, int);
int gm_AccumulateTyped2(char*);
float gm_GetEntityHealth(char*);
void cm_AppendPacketFieldValue(int, int, int, char*);
void cm_RequestChangeAttribute(void);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int amt_FindOfficeSlotByType(int, void*);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
float eval_ObjektPreis2Credits(int, int);
int hst_ParseDate(int key, int flags, int* out, char* text);
void d2_SetOverlayAnimation(int, int);
int d2_SetForm(int k, int i);
int io_AppendText(char*, ...);
int main_RunFrameLoop(void*, int);
__declspec(dllimport) unsigned long __stdcall GetTickCount(void);
void cm_RequestSysMessage(int, int*);
void cm_StepCommandQueue(void);

/* ADDRESS: GOLDDETL 0x0049c3a0 */
/* ADDRESS: GOLDDE 0x004adf40 */
void hst_SplitFormatPrefix(char* src, char* out, int* consumed, int* rest)
{
	int dashes;
	char prev;
	char* p;
	char* dst;

	dst = out;
	dashes = 0;
	prev = ' ';
	p = src;
	while (*p != 0 && dashes < 2) {
		if (*p == '-') {
			dashes++;
		}
		else if (*p == '%') {
			if (prev == ' ') {
				*dst++ = *p;
			}
			else {
				*dst++ = ' ';
				*dst++ = prev = *p;
			}
		}
		else {
			prev = *p;
			*dst++ = *p;
		}
		p++;
	}
	*consumed = p - src;
	*rest = strlen(p);
}

/* ADDRESS: GOLDTL 0x004ae0f0 */
/* ADDRESS: GOLDDETL 0x0049c410 */
/* ADDRESS: GOLDDE 0x004adfb0 */
/* ADDRESS: GOLD 0x004adfb0 */
int hst_IsCandidateUnlisted(int id)
{
	int j;
	int i;

	for (j = 0; j < 4; j++) {
		for (i = 0; i < 8; i++) {
			if (((HST_GROUP_SLOT_DESC*) hst_text_Storage.hst_HistoryGroups)[j].e[i].entity_id == id) {
				return 0;
			}
		}
	}
	return 1;
}

/* The original translation unit held this callee in the same file as hst_HandleGeld, and msvc6's
 * same-TU callee analysis keeps `w` in edx across the call site below; without the body in view `w`
 * spills to a callee-saved register (object 267 bytes instead of 264). */
/* ADDRESS: GOLD 0x004adff0 */
/* ADDRESS: GOLDTL 0x004ae130 */
/* ADDRESS: GOLDDETL 0x0049c450 */
/* ADDRESS: GOLDDE 0x004adff0 */
int gm_IsSlotActivePerson(unsigned short slot)
{
	int o;

	o = (slot & 0xffff) * 540;
	if (*(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + o) != 0xffff &&
		*((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 8 + o) > 0 &&
		*((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2 + o) < 0xa) {
		return 1;
	}
	return 0;
}

/* --- gm_slot_kind_checks.c --- */

/* ADDRESS: GOLD 0x004ae030 */
/* ADDRESS: GOLDTL 0x004ae170 */
/* ADDRESS: GOLDDETL 0x0049c490 */
/* ADDRESS: GOLDDE 0x004ae030 */
int gm_IsSlotLivingPerson(int slot)
{
	unsigned char c;
	unsigned char f;

	slot &= 0xffff;
	if (*(unsigned short*) (((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) + slot * 540) != 0xffff) {
		c = (((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) + 8)[slot * 540];
		if (c > 0) {
			f = (((unsigned char*) ((char*) spiel_ActorSlots.gm_EntitySlotTable)) + 2)[slot * 540];
			if (f == 6 || f == 7 || f == 5) {
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004ae080 */
/* ADDRESS: GOLDTL 0x004ae1c0 */
/* ADDRESS: GOLDDETL 0x0049c4e0 */
/* ADDRESS: GOLDDE 0x004ae080 */
int gm_IsSlotNpcPerson(int slot)
{
	unsigned char c;
	unsigned char f;

	slot &= 0xffff;
	if (*(unsigned short*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + slot * 540) == 0xffff) {
		return 0;
	}
	c = *(unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 8 + slot * 540);
	if (c <= 0) {
		return 0;
	}
	f = *(unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2 + slot * 540);
	if (f < 0xa && f != 6 && f != 7) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004ae0d0 */
/* ADDRESS: GOLDTL 0x004ae210 */
/* ADDRESS: GOLDDETL 0x0049c530 */
/* ADDRESS: GOLDDE 0x004ae0d0 */
int gm_IsSlotPlayerPerson(int slot)
{
	unsigned char c;
	unsigned char f;

	slot &= 0xffff;
	if (*(unsigned short*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + slot * 540) != 0xffff) {
		c = *(unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 8 + slot * 540);
		if (c > 0) {
			f = *(unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2 + slot * 540);
			if (f == 6 || f == 7) {
				return 1;
			}
		}
	}
	return 0;
}

/* --- gm_slot_kind_checks.c --- */
/* ADDRESS: GOLD 0x004ae120 */
/* ADDRESS: GOLDTL 0x004ae260 */
/* ADDRESS: GOLDDETL 0x0049c580 */
/* ADDRESS: GOLDDE 0x004ae120 */
int gm_IsLivingPersonKind0(int slot)
{
	int o;

	o = (slot & 0xffff) * 540;
	if (*(unsigned short*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + o) != 0xffff &&
		*(unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 8 + o) > 0 &&
		*(unsigned char*) ((int) ((char*) spiel_ActorSlots.gm_EntitySlotTable) + 2 + o) == 0) {
		return 1;
	}
	return 0;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049c5c0 */
/* ADDRESS: GOLDDE 0x004ae160 */
int hst_HandleBuergermeister(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	int i;
	int p;
	int n;

	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active == 0 || r->kind != 0xf) {
			return 0;
		}
	}
	else {
		for (i = 0;; i++) {
			if (i >= 768) {
				return 0;
			}
			if (gm_IsSlotActivePerson(i) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].kind == 0xf) {
				break;
			}
		}
		r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
		if (mode == 0) {
			pairs[idx * 2 + 1] = r->key;
		}
		if (r == 0) {
			return 0;
		}
	}
	n = 0x200;
	p = (int) buf;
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
	hst_SplitFormatPrefix(text, buf, &p, &n);
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049c6e0 */
/* ADDRESS: GOLDDE 0x004ae280 */
int hst_HandleBischof(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	int i;
	int p;
	int n;

	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active == 0 || r->kind != 0x15) {
			return 0;
		}
	}
	else {
		for (i = 0;; i++) {
			if (i >= 768) {
				return 0;
			}
			if ((gm_IsSlotActivePerson(i) != 0 &&
				 ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].kind == 0x1a) ||
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].kind == 0x15) {
				break;
			}
		}
		r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
		if (mode == 0) {
			pairs[idx * 2 + 1] = r->key;
		}
		if (r == 0) {
			return 0;
		}
	}
	n = 0x200;
	p = (int) buf;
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
	hst_SplitFormatPrefix(text, buf, &p, &n);
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049c800 */
/* ADDRESS: GOLDDE 0x004ae3a0 */
int hst_HandleRndGildenmeister(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->grade == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotActivePerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade >= 0x1e &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade <= 0x21) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			left--;
			j = (j + 1) % 0x300;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotNpcPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade >= 0x1e &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade <= 0x21) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			left--;
			j = (j + 1) % 0x300;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (found == 0 && gm_IsSlotNpcPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade >= 0x1e &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade <= 0x21) {
				found = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
			}
			else if (
				gm_IsSlotPlayerPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade >= 0x1e &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].grade <= 0x21
			) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			left--;
			j = (j + 1) % 0x300;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049ca60 */
/* ADDRESS: GOLDDE 0x004ae600 */
int hst_HandleRndAmtstraegerin(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->kind == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].side == 1 &&
				gm_IsSlotActivePerson(j) != 0 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].side == 1 && gm_IsSlotNpcPerson(j) != 0 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].side == 1) {
				if (found == 0 && gm_IsSlotNpcPerson(j) != 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15) {
					if (hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) !=
						0) {
						found = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
					}
				}
				else if (
					gm_IsSlotPlayerPerson(j) != 0 &&
					hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15
				) {
					r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
					break;
				}
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049cd60 */
/* ADDRESS: GOLDDE 0x004ae900 */
int hst_HandleRndAmtstraeger(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->kind == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].side == 0 &&
				gm_IsSlotActivePerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].side == 0 && gm_IsSlotNpcPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].side == 0) {
				if (found == 0 && gm_IsSlotNpcPerson(j) != 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15) {
					if (hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) !=
						0) {
						found = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
					}
				}
				else if (
					gm_IsSlotPlayerPerson(j) != 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
					((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15 &&
					hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0
				) {
					r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
					break;
				}
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d060 */
/* ADDRESS: GOLDDE 0x004aec00 */
int hst_HandleRndAmtsperson(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 2) {
		return 0;
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0 || r->kind == 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotActivePerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (found == 0 && gm_IsSlotNpcPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15) {
				if (hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
					found = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				}
			}
			else if (
				gm_IsSlotPlayerPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind > 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0xf &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x1a &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0x15 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0
			) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* --- hst_SelectRichestPerson.c --- */

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x4aef10 */
/* ADDRESS: GOLDDETL 0x0049d370 */
/* ADDRESS: GOLDDE 0x004aef10 */
int hst_SelectRichestPerson(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int best;
	int want;
	int n;
	int sel;
	int i;
	int v;
	Rec21c* r;

	best = -10000000;
	want = 0;
	n = 0x200;
	/* Block scope lets the fill pointer and the parse position share the
	 * reference's [ebp-8] slot (same shape as hst_HandleRndReich). */
	{
		int dst;

		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
		mov edi, dst         ; edi = destination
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
	{
		int p;
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1) {
			return 0;
		}
		sel = atoi(text + p);
	}
	if (sel < 0 || sel > 2) {
		return 0;
	}
	n = 1;
	if (sel == 0) {
		n = 0;
	}
	else {
		want = sel != 1;
	}
	if (mode == 2) {
		return 0;
	}
	r = 0;
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 768; i++) {
		if (gm_IsSlotActivePerson(i) != 0 &&
			(n == 0 || (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].gender) == want)) {
			v = gm_CalcPersonWealth(i);
			if (v > best && hst_IsCandidateUnlisted(
								(*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id)
							) != 0) {
				best = v;
				r = ((Rec21c*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i]);
			}
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleBestesWirtshaus.c --- */
/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x204) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d4f0 */
/* ADDRESS: GOLDDE 0x004af090 */
int hst_HandleBestesWirtshaus(int mode, int tbl, int idx, char* token_text, int text_out)
{
	char buf[0x200];
	BUILDING_RECORD* entity = 0;
	int bestScore = -1;
	BUILDING_RECORD* e;

	if (mode == 2) {
		return 0;
	}
	if (mode == 1) {
		gm_ResolveEntityById((void**) (&entity), 0, 0, *(int*) ((char*) tbl + idx * 8 + 4));
		if (entity == 0) {
			return 0;
		}
	}
	else {
		int score;

		e = gm_StartFilteredEntitySearch(1, 5, 0x16);
		while (e != 0) {
			score = gm_CalculateGebaeudeValue(e, e->condition_percent.s8);
			if (score > bestScore) {
				entity = e;
				bestScore = score;
			}
			e = gm_FindNextFilteredEntity();
		}
		if (entity == 0) {
			return 0;
		}
		if (mode == 0) {
			*(int*) ((char*) tbl + idx * 8 + 4) = entity->entity_id.s32;
		}
	}
	/* The original keeps the scratch buffer pointer and its length in the dead a2/a3 argument homes
	 * ([ebp+0xc], [ebp+0x10]) and passes their addresses to gm_IsSlotNpcPerson, so no extra frame
	 * slot is allocated here; separate locals are spilled instead (object 0x208 frame instead of
	 * 0x204). */
	tbl = (int) buf;
	idx = 0x200;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); recorded C
	 * probes did not emit it. Reproduced with ordinary named operands. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (tbl);
		int fill_len_ = (int) (idx);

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
		mov edi, tbl         ; edi = destination
		mov ebx, idx         ; ebx = byte count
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
	hst_SplitFormatPrefix(token_text, buf, &tbl, &idx);
	io_FormatTextBuffer((void*) text_out, buf, entity);
	return 1;
}
#pragma optimize("", on)

/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x200) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d610 */
/* ADDRESS: GOLDDE 0x004af1b0 */
int hst_HandleGeld(int mode, int pairs, int idx, char* text, int out)
{
	char buf[0x200];
	unsigned short w;
	char* p;
	int n;
	int r;
	void* e;

	if (mode != 2 || pairs == 0 || idx == 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(*(int*) ((char*) pairs + idx * 8 + 4));
	if (e == 0) {
		return 0;
	}
	w = *(unsigned short*) e;
	if (gm_IsSlotActivePerson(w) == 0) {
		return 0;
	}
	r = gm_CalcPersonWealth(w);
	n = 0x200;
	p = buf;
	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); no msvc6 C
	 * spelling emits it. Reproduced with ordinary named operands. */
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
	hst_SplitFormatPrefix(text, buf, &n, (int*) &p);
	n = atoi(text + n);
	io_FormatTextBuffer(
		(void*) out,
		buf,
		gm_AmountToUnits((((float) n * 0.01f) * (float) r), gm_ActiveTownIndex),
		gm_ActiveTownIndex
	);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleStadtkasse.c --- */
/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x20c) and addresses the 0x200
 * scratch buffer off ebp; section 13 of archived docs/msvc6-c-shapes.md.
 *
 * The out-length of gm_IsSlotNpcPerson lives in the dead a4 argument home ([ebp+0x14]) while the
 * frame keeps only three slots. msvc6 only packs it there when the local is declared in its own
 * block after the block-fill (declaring it with the other locals spends a fourth slot and grows the
 * frame to 0x210); the same block shape keeps the caller's copy of a4 in esi, so the tail adds the
 * length in edx instead of reusing esi. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d720 */
/* ADDRESS: GOLDDE 0x004af2c0 */
int hst_HandleStadtkasse(int unused1, int unused2, int unused3, char* token_text, int text_out)
{
	char buf[0x200];
	int v = 0;
	void* e;
	unsigned short k;

	e = gm_GetGuildHall(1);
	if (e == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) ((char*) e + 0x5d), 2, 6, 0, 0x115);
	if (e == 0) {
		return 0;
	}
	e = gm_QueryEntities(*(int*) ((char*) e + 0x14), 1, 5);
	while (e != 0) {
		k = *(unsigned short*) e;
		if (((OBJECT_PROTOTYPE*) (*(int*) &lpObjektePROT))[k].kind == 9) {
			v = *(int*) ((char*) e + 0xe);
			break;
		}
		e = gm_NextEntityQueryMatch();
	}
	{
		char* p;
		int len;

		len = 0x200;
		p = buf;
		/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
		 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); recorded C
		 * probes did not emit it. Reproduced with ordinary named operands. */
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
		int n;
		int rest;

		hst_SplitFormatPrefix(token_text, buf, &n, &rest);
		n = atoi(token_text + n);
		io_FormatTextBuffer(
			(void*) text_out,
			buf,
			gm_AmountToUnits((((float) n * 0.01f) * (float) v), gm_ActiveTownIndex),
			gm_ActiveTownIndex
		);
	}
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049d850 */
/* ADDRESS: GOLDDE 0x004af3f0 */
int hst_HandleRndKirchenberuf(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	Rec21c* r;
	Rec21c* found;
	int sel;
	int j;
	int left;
	int next;
	int n;
	int p;

	n = 0x200;
	p = (int) buf;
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	if (sel == 0) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotActivePerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls >= 0xd &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls <= 0x12 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else if (sel == 1) {
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotNpcPerson(j) != 0 && ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls >= 0xd &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls <= 0x12 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
	}
	else {
		found = 0;
		r = 0;
		j = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (found == 0 && gm_IsSlotNpcPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls >= 0xd &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls <= 0x12) {
				if (hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0) {
					found = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				}
			}
			else if (
				gm_IsSlotPlayerPerson(j) != 0 &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls >= 0xd &&
				((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].cls <= 0x12 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key) != 0
			) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j];
				break;
			}
			next = (j + 1) % 0x300;
			left--;
			j = next;
		} while (left != 0);
		if (r == 0) {
			r = found;
		}
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleRndReich.c --- */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049db20 */
/* ADDRESS: GOLDDE 0x004af6c0 */
int hst_HandleRndReich(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int score[5];
	int found;
	unsigned short ids[5];
	int n;
	int sel;
	int i;
	int k;
	int v;
	int t;
	unsigned short w;
	Rec21c* r;
	int (*test)(int);

	score[0] = -10000000;
	score[1] = -10000000;
	score[2] = -10000000;
	score[3] = -10000000;
	score[4] = -10000000;
	found = 0;
	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	ids[4] = 0xffff;
	if (mode == 2) {
		return 0;
	}
	/* The fill pointer and the parse position live in separate blocks, so
	 * they share the reference's [ebp-0x10] slot; at function scope the asm
	 * operand lists weight the address-taken position above ids. */
	{
		int dst;

		n = 0x200;
		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
		mov edi, dst         ; edi = destination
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
	{
		int p;
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
		if (rest != 1 || (sel = atoi(text + p)) < 0 || sel > 2) {
			sel = 1;
		}
		if (sel == 0) {
			test = (int (*)(int)) gm_IsSlotActivePerson;
		}
		else if (sel == 1) {
			test = gm_IsSlotNpcPerson;
		}
		else {
			test = gm_IsSlotPlayerPerson;
		}
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 768; i++) {
		if (test(i) != 0) {
			v = gm_CalcPersonWealth(i);
			if (v > score[4] && hst_IsCandidateUnlisted((
									*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_id
								)) != 0) {
				score[4] = v;
				found |= 1;
				ids[4] = (*&((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].entity_index);
				for (k = 3; k >= 0; k--) {
					if (score[k + 1] > score[k]) {
						t = score[k];
						w = ids[k];
						score[k] = score[k + 1];
						score[k + 1] = t;
						ids[k] = ids[k + 1];
						ids[k + 1] = w;
					}
				}
			}
		}
	}
	if (found == 0) {
		return 0;
	}
	r = (Rec21c*) &((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ids[gm_RandomMod(5)]];
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleRndNpcEinwohner.c --- */
/* The reference builds a frame (push ebp; mov ebp,esp; sub esp,0x20c) and
 * addresses the 0x200 scratch buffer off ebp; section 13 of
 * archived docs/msvc6-c-shapes.md. */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049dd30 */
/* ADDRESS: GOLDDE 0x004af8d0 */
int hst_HandleRndNpcEinwohner(int selectionMode, int pairs, int idx, char* text, int out)
{
	char buf[0x200];
	char* entityRecord = 0;
	int wantGender = 0;
	int n = 0x200;
	char* p = buf;
	char* slotCursor;
	int i;
	int parsedOption;
	int flag;

	/* The original's zero-fill is the 24-byte hand-written block-fill prelude (archived
	 * docs/msvc6-c-shapes.md section 11, archived docs/codegen-walls.md section 6b); recorded C
	 * probes did not emit it. Reproduced with ordinary named operands. */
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
	{
		int len;

		hst_SplitFormatPrefix(text, buf, (int*) &p, &len);
		if (len != 1) {
			return 0;
		}
		parsedOption = atoi(text + (int) p);
	}
	if (parsedOption < 0 || parsedOption > 2) {
		return 0;
	}
	flag = 1;
	if (parsedOption == 0) {
		flag = 0;
	}
	else {
		wantGender = (parsedOption != 1);
	}
	if (selectionMode == 1) {
		entityRecord = gm_LookupEntityRecordById(*(int*) ((char*) pairs + idx * 8 + 4));
		if (entityRecord == 0 || *(unsigned char*) (entityRecord + 8) <= 0) {
			return 0;
		}
	}
	else {
		i = 0;
		slotCursor = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
		while ((int) slotCursor < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65400)) {
			if (hst_IsCandidateUnlisted(*(int*) slotCursor) != 0) {
				entityRecord = slotCursor - 4;
				if (flag == 0 || *(unsigned char*) (slotCursor + 5) == wantGender) {
					if (gm_IsLivingPersonKind0(i) != 0) {
						break;
					}
					entityRecord = 0;
				}
			}
			slotCursor += 0x21c;
			i++;
		}
		if (entityRecord == 0) {
			return 0;
		}
	}
	if (selectionMode == 0) {
		*(int*) ((char*) pairs + idx * 8 + 4) = *(int*) (entityRecord + 4);
	}
	io_FormatTextBuffer((void*) out, buf, *(unsigned short*) entityRecord);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleRndHandelsherr.c --- */
#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049de80 */
/* ADDRESS: GOLD 0x004afa20 */
/* ADDRESS: GOLDDE 0x004afa20 */
int hst_HandleRndHandelsherr(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int score[5];
	int found;
	unsigned short ids[5];
	int n;
	int i;
	int k;
	int v;
	int t;
	unsigned short w;
	Rec21c* r;

	score[0] = -10000000;
	score[1] = -10000000;
	score[2] = -10000000;
	score[3] = -10000000;
	score[4] = -10000000;
	found = 0;
	ids[0] = 0xffff;
	ids[1] = 0xffff;
	ids[2] = 0xffff;
	ids[3] = 0xffff;
	ids[4] = 0xffff;
	if (mode == 2) {
		return 0;
	}
	n = 0x200;
	/* Block scope lets the fill pointer and the parse position share one
	 * frame slot (same shape as hst_HandleRndReich). */
	{
		int dst;

		dst = (int) buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (dst);
			int fill_len_ = (int) (n);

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
		mov edi, dst         ; edi = destination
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
	{
		int p;
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 768; i++) {
		if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls >= 0x13 &&
			((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls <= 0x45 &&
			(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls < 0x1f ||
			 ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls > 0x21) &&
			(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls < 0x28 ||
			 ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls > 0x2d) &&
			(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls < 0x34 ||
			 ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].cls > 0x39) &&
			gm_IsSlotActivePerson(i) != 0) {
			v = gm_CalcPersonWealth(i);
			if (v > score[4] &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].key) != 0) {
				score[4] = v;
				found |= 1;
				ids[4] = ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].id;
				for (k = 3; k >= 0; k--) {
					if (score[k + 1] > score[k]) {
						t = score[k];
						w = ids[k];
						score[k] = score[k + 1];
						score[k + 1] = t;
						ids[k] = ids[k + 1];
						ids[k + 1] = w;
					}
				}
			}
		}
	}
	if (found == 0) {
		return 0;
	}
	r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[ids[gm_RandomMod(5)]];
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0049e090 */
/* ADDRESS: GOLDDE 0x004afc30 */
int hst_HandleRndSpieler(int mode, int* pairs, int idx, char* text, void* out)
{
	char buf[0x200];
	int steps[4];
	Rec21c* r;
	int n;
	int p;
	int i;
	int step;
	int left;
	int next;

	r = 0;
	if (mode == 2) {
		return 0;
	}
	n = 0x200;
	p = (int) buf;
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
	{
		int rest;

		hst_SplitFormatPrefix(text, buf, &p, &rest);
	}
	if (mode == 1) {
		r = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
		if (r == 0 || r->active <= 0) {
			return 0;
		}
		goto send;
	}
	for (i = 0; i < 0x300; i++) {
		steps[0] = 3;
		steps[1] = 5;
		steps[2] = 7;
		steps[3] = 11;
		step = steps[gm_RandomMod(4)];
		i = gm_RandomMod(0x300);
		left = 0x300;
		do {
			if (gm_IsSlotPlayerPerson(i) != 0 &&
				hst_IsCandidateUnlisted(((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i].key) != 0) {
				r = &((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[i];
				break;
			}
			next = (i + step) % 0x300;
			left--;
			i = next;
		} while (left != 0);
	}
	if (r == 0) {
		return 0;
	}
	if (mode == 0) {
		pairs[idx * 2 + 1] = r->key;
	}
send:
	io_FormatTextBuffer(out, buf, r->id);
	return 1;
}
#pragma optimize("", on)

/* --- hst_HandleFest.c --- */
/* ADDRESS: GOLDDETL 0x0049e230 */
/* ADDRESS: GOLDDE 0x004afdd0 */
int hst_HandleFest(int sel, int id, char* arg)
{
	char m[0xf8];

	if (*arg != '-') {
		return 0;
	}
	if (atoi(arg + 1) > 0) {
		memset(m, 0, sizeof(m));
		m[4] = 0x53;
		((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
		m[0x36] = 1;
		m[0x58] = 0;
		*(pos14_7f4c00*) (m + 0x28) = (*&gm_ClockTimestampNow);
		((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 0xc;
		*(int*) (m + 0x2e) = 0;
		cm_SendCopyEntityData(m);
	}
	return 1;
}

/* --- hst_HandleBelagerungStart.c --- */
/* ADDRESS: GOLDDETL 0x0049e2e0 */
/* ADDRESS: GOLDDE 0x004afe80 */
int hst_HandleBelagerungStart(void)
{
	char m[0xf8];
	char* p;

	memset(m, 0, sizeof(m));
	m[4] = 0x7f;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 8;
	*(int*) (m + 0x2e) = 0;
	m[0x36] = 1;
	for (p = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
		 (int) p < (int) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + 0x65400);
		 p += 0x21c) {
		if (p[-2] == 6 || p[-2] == 7) {
			((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) p;
			*(int*) (m + 0x58) = *(int*) p;
			cm_SendCopyEntityData(m);
		}
	}
	return 1;
}

/* --- hst_HandleAufstand.c --- */
/* ADDRESS: GOLDDETL 0x0049e390 */
/* ADDRESS: GOLDDE 0x004aff30 */
int hst_HandleAufstand(void)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x7d;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = 1;
	*(pos14_7f4c00*) (msg + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 8;
	*(int*) (msg + 0x2e) = 0;
	cm_SendCopyEntityData(msg);
	return 1;
}

/* --- hst_CmdBrand.c --- */
/* ADDRESS: GOLDDETL 0x0049e420 */
/* ADDRESS: GOLDDE 0x004affc0 */
int hst_CmdBrand(void)
{
	char m[0xf8];

	memset(m, 0, sizeof(m));
	m[4] = 0x4e;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	*(int*) (m + 0x58) = -1;
	m[0x36] = 1;
	*(int*) (m + 0x9c) = 1000;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 7;
	cm_SendCopyEntityData(m);
	return 1;
}

/* --- hst_HandleWirbelsturm.c --- */
/* ADDRESS: GOLDDETL 0x0049e4b0 */
/* ADDRESS: GOLDDE 0x004b0050 */
int hst_HandleWirbelsturm(void)
{
	char m[0xf8];

	memset(m, 0, sizeof(m));
	m[4] = 0x50;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	*(int*) (m + 0x58) = -1;
	m[0x36] = 2;
	*(int*) (m + 0x9c) = 1000;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 0x10;
	cm_SendCopyEntityData(m);
	return 1;
}

/* --- hst_CmdStadtkasse.c --- */
/* Native body ends at 0x4b03d6; the stored 448-byte extent adds 10 alignment NOPs. */
/* ADDRESS: GOLDTL 0x004b0220 */
/* ADDRESS: GOLDDETL 0x0049e540 */
/* ADDRESS: GOLDDE 0x004b00e0 */
int hst_CmdStadtkasse(int unused1, int unused2, char* argText)
{
	if (*argText != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char word[2][6] = {"MINUS", "PLUS"};
		float factor;
		int type;
		int i;
		int amount;
		int dir;
		char* cursor;
		char* e;
		OBJECT_INSTANCE* q;
		OBJECT_INSTANCE* item;

		cursor = argText + 1;
		for (i = 0; i < 2; i++) {
			if (memcmp(cursor, word[i], strlen(word[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		dir = sign[i];
		cursor += strlen(word[i]);
		if (*cursor != '_') {
			return 0;
		}
		cursor++;
		argText = (char*) atoi(cursor);
		if ((int) argText <= 0) {
			return 1;
		}
		e = gm_GetGuildHall(1);
		if (e == 0) {
			return 0;
		}
		q = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 2, 6, 0, 0x115);
		if (q == 0) {
			return 0;
		}
		item = gm_QueryEntities(q->children, 1, 5);
		if (item == 0) {
			return 1;
		}
		while (1) {
			type = lpObjektePROT[item->type.u16 * 0x41];
			if (type == 9) {
				break;
			}
			item = gm_NextEntityQueryMatch();
			if (item == 0) {
				return 1;
			}
		}
		amount = item->quantity;
		if (amount <= 0) {
			return 1;
		}
		if (dir == -1) {
			factor = (int) argText * 0.01f;
			cm_RequestTransferCurrencyNoKill(-1, q->entity_id.s32, 0, (factor * amount));
		}
		else if (dir == 1) {
			factor = (int) argText * 0.01f;
			cm_RequestTransferCurrencyNoKill(q->entity_id.s32, -1, 0, (factor * amount));
		}
		return 1;
	}
	return 0;
}

/* --- hst_HandleVermoegenSteuer.c --- */
/* ADDRESS: GOLDDETL 0x0049e700 */
/* ADDRESS: GOLDDE 0x004b02a0 */
int hst_HandleVermoegenSteuer(int sel, int id, char* arg)
{
	void* city;
	OBJECT_INSTANCE* obj;
	float scale;
	int i;

	city = gm_GetGuildHall(1);
	if (city == 0) {
		return 0;
	}
	obj = gm_QueryEntities(((BUILDING_RECORD*) city)->object_list_head.s32, 2, 6, 0, 0x115);
	if (obj == 0) {
		return 0;
	}
	if (*arg != '-') {
		return 0;
	}
	scale = (float) atoi(arg + 1) * 0.01f;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotActivePerson(i) != 0) {
			cm_RequestTransferCurrencyNoKill(
				obj->entity_id.s32,
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + i * 0x21c),
				0,
				((float) gm_CalcPersonWealth(*(unsigned short*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) +
																 i * 0x21c - 4)) *
				 scale)
			);
		}
	}
	return 1;
}

/* --- hst_HandleVermoegen.c --- */
/* ADDRESS: GOLD 0x004b0360 */
/* ADDRESS: GOLDTL 0x004b04a0 */
/* ADDRESS: GOLDDETL 0x0049e7c0 */
/* ADDRESS: GOLDDE 0x004b0360 */
int hst_HandleVermoegen(int* entries, int index, char* text)
{
	int sign[2] = {-1, 1};
	char names[2][6] = {"MINUS", "PLUS"};
	ENTITY_SLOT* e;
	float f;
	int amount;
	int i;

	if (entries == 0 || index >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(entries[index * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	if (*text != '-') {
		return 0;
	}
	text++;
	for (i = 0; i < 2; i++) {
		if (memcmp(text, names[i], strlen(names[i])) == 0) {
			break;
		}
	}
	if (i >= 2) {
		return 0;
	}
	text += strlen(names[i]);
	if (*text != '_') {
		return 0;
	}
	text++;
	f = atoi(text) * 0.01f;
	amount = (gm_AccumulateTyped2((char*) e) * f);
	if (sign[i] == -1) {
		cm_RequestTransferCurrencyNoKill(-1, e->entity_id.s32, 0, amount);
	}
	else {
		cm_RequestTransferCurrencyNoKill(e->entity_id.s32, -1, 0, amount);
	}
	return 1;
}

/* --- hst_HandleAnsehenBeiAmtstraegern.c --- */
/* ADDRESS: GOLD 0x004b04a0 */
/* ADDRESS: GOLDTL 0x004b05e0 */
/* ADDRESS: GOLDDETL 0x0049e900 */
/* ADDRESS: GOLDDE 0x004b04a0 */
int hst_HandleAnsehenBeiAmtstraegern(int* record, int index, char* text)
{
	ENTITY_SLOT* e;
	int n;
	int i;

	if (record == 0 || index >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(record[index * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	if (*text != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char names[2][6] = {"MINUS", "PLUS"};

		text++;
		for (i = 0; i < 2; i++) {
			if (memcmp(text, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		text += strlen(names[i]);
		if (*text != '_') {
			return 0;
		}
		text++;
		n = atoi(text) * sign[i] * 2;
	}
	for (i = 0; i < 768; i++) {
		if (gm_IsSlotActivePerson(i) != 0 && (((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 540 + 0x166] != 0 ||
											  ((char*) spiel_ActorSlots.gm_EntitySlotTable)[i * 540 + 0x169] != 0)) {
			cm_RequestCopyEntityData(
				e->entity_id.s32,
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable) + i * 540 + 4),
				n,
				1
			);
		}
	}
	return 1;
}

/* --- hst_HandleKillPlayer.c --- */
/* ADDRESS: GOLD 0x004b05e0 */
/* ADDRESS: GOLDTL 0x004b0720 */
/* ADDRESS: GOLDDETL 0x0049ea40 */
/* ADDRESS: GOLDDE 0x004b05e0 */
int hst_HandleKillPlayer(char* record, int index)
{
	char* p;

	if (record != 0 && index < 8) {
		p = gm_LookupEntityRecordById(*(int*) (record + index * 8 + 4));
		if (p != 0) {
			gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) p)->entity_index.s16, -(gm_GetEntityHealth(p) + 1.0f));
			return 1;
		}
	}
	return 0;
}

/* In this file for the same reason as hst_HandleGeld: with the bodies of
 * gm_IsSlotActivePerson/1c0/210 in view, c2 keeps the zero in edx across the first
 * call; declared from another file the object is 16 bytes longer. */
/* ADDRESS: GOLDTL 0x004b0780 */
/* ADDRESS: GOLDDETL 0x0049eaa0 */
/* ADDRESS: GOLDDE 0x004b0640 */
int hst_HandleStrafeHinrichtung(int* pairs, int idx, char* text)
{
	int n;
	ENTITY_SLOT* e;
	int codes[4];
	int i;
	int j;
	int key;

	e = gm_LookupEntityRecordById(pairs[idx * 2 + 1]);
	if (e == 0 || gm_IsSlotActivePerson(e->entity_index.u16) == 0) {
		return 0;
	}
	{
		char names[4][8] = {"SHAUFEN", "KOEPFEN", "GALGEN", "KANONE"};

		n = 4;
		codes[0] = 3;
		codes[1] = 0;
		codes[2] = 2;
		codes[3] = 4;
		if (text[0] != '-') {
			return 0;
		}
		for (i = 0; i < 4; i++) {
			if (memcmp(text + 1, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 4) {
			return 0;
		}
	}
	{
		int list[16];
		Msg msg;

		msg.kind = 5;
		msg.target = -1;
		msg.owner = ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[gm_LocalPlayerSlot].key;
		msg.flags = 0;
		msg.code = codes[i];
		msg.one = 1;
		list[1] = -1;
		key = e->entity_id.s32;
		list[2] = *(int*) (gm_RichterKatholisch + 4);
		list[0] = key;
		list[3] = *(int*) (gm_RichterEvangelisch + 4);
		for (j = 0; j < 0x300; j++) {
			if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key != key && gm_IsSlotNpcPerson(j) != 0) {
				if (((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].kind != 0) {
					list[1] = ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key;
				}
			}
			else if (n < 16 && gm_IsSlotPlayerPerson(j) != 0) {
				list[n] = ((Rec21c*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[j].key;
				n++;
			}
		}
		if (list[1] == -1) {
			list[1] = list[n - 1];
			n--;
		}
		for (j = 0; j < n; j++) {
			msg.ids[j] = list[j];
		}
		for (j = n; j < 16; j++) {
			msg.ids[j] = -1;
		}
		msg.count = n;
		msg.flags = 0x22;
		msg.when = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow);
		gm_AddTime(&msg.when, 0x18, 0, 0);
		msg.when.hour = 0xa;
		cm_EnqueueStagedPacket(&msg);
	}
	return 1;
}

/* --- hst_HandleStrafeKerker.c --- */
/* ADDRESS: GOLD 0x004b08e0 */
/* ADDRESS: GOLDTL 0x004b0a20 */
/* ADDRESS: GOLDDETL 0x0049ed40 */
/* ADDRESS: GOLDDE 0x004b08e0 */
int hst_HandleStrafeKerker(int* record, int slot, char* arg)
{
	char c = 0;
	char* e;

	if (*arg != '-') {
		return 0;
	}
	c = atoi(arg + 1);
	if (record == 0 || slot >= 8) {
		return 0;
	}
	e = gm_LookupEntityRecordById(record[slot * 2 + 1]);
	if (e == 0) {
		return 0;
	}
	cm_BeginPacketFieldDelta(e, ((ENTITY_SLOT*) e)->entity_id.s32);
	cm_AppendPacketFieldValue(1, 1, 0x1b1, &c);
	cm_RequestChangeAttribute();
	return 1;
}

/* ADDRESS: GOLDTL 0x004b0a90 */
/* ADDRESS: GOLDDETL 0x0049edb0 */
/* ADDRESS: GOLDDE 0x004b0950 */
/* ADDRESS: GOLD 0x004b0950 */
int hst_CmdAmtstraegerInventarPlus(int unused0, int unused1, char* arg)
{
	char* s;
	int objId;
	int i;
	char* slot;

	if (*arg != '-') {
		return 0;
	}
	s = arg + 1;
	if (strlen(s) < 4) {
		return 0;
	}
	s += 3;
	tolower((int) (s + 1));
	objId = gm_FindObjektPrototypeByName(s);
	if (objId == 0) {
		return 0;
	}
	for (i = 0, slot = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x169));
		 (int) slot < ((int) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x169)) + 0x65400);
		 slot += 0x21c, i++) {
		if (gm_IsSlotActivePerson(i) != 0) {
			if (*(slot - 3) != 0 || *slot != 0) {
				cm_SendSellObjekt(*(int*) (slot - 0x165), -1, objId, 1, gm_ActiveTownIndex, 0);
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b0b30 */
/* ADDRESS: GOLDDETL 0x0049ee50 */
/* ADDRESS: GOLDDE 0x004b09f0 */
/* ADDRESS: GOLD 0x004b09f0 */
int hst_HandleGesetz(int unused1, int unused2, char* arg)
{
	int ids[2];
	int i;
	int n;
	int id;

	(void) unused1;
	(void) unused2;

	if (*arg != '-') {
		return 0;
	}
	{
		char names[2][32] = {"RECHTSPRECHUNG_HAERTE", "AEMTEREINKOMMEN"};
		struct HST_LAW_BOUNDS* r;

		ids[0] = 0;
		ids[1] = 0xf;
		arg++;
		for (i = 0; i < 2; i++) {
			if (memcmp(arg, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		arg += strlen(names[i]);
		if (*arg != '_') {
			return 0;
		}
		arg++;
		n = atoi(arg);
		id = ids[i];
		r = (struct HST_LAW_BOUNDS*) names;
		if (gm_GetLawEntry(id, r) == 0) {
			return 0;
		}
		if ((n < r->lo || n > r->hi) && r->strict != 0) {
			return 0;
		}
		n = MAX(MIN(r->hi, n), r->lo);
	}
	gm_SetLawValue(0, id, n);
	return 1;
}

/* ADDRESS: GOLDTL 0x004b0c90 */
/* ADDRESS: GOLDDETL 0x0049efb0 */
/* ADDRESS: GOLDDE 0x004b0b50 */
/* ADDRESS: GOLD 0x004b0b50 */
int hst_HandleGesetzRel(int unused1, int unused2, char* text)
{
	int ids[2];
	int i;
	int n;
	int id;

	if (*text != '-') {
		return 0;
	}
	{
		int sign = -1;
		char signs[2][6] = {"MINUS", "PLUS"};
		char names[2][32] = {"RECHTSPRECHUNG_HAERTE", "AEMTEREINKOMMEN"};
		struct HST_LAW_RANGE* r;

		ids[0] = 0;
		ids[1] = 0xf;
		text++;
		for (i = 0; i < 2; i++) {
			if (memcmp(text, signs[i], strlen(signs[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		if (i == 1) {
			sign = i;
		}
		text += strlen(names[i]);
		if (*text != '_') {
			return 0;
		}
		text++;
		for (i = 0; i < 2; i++) {
			if (memcmp(text, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		text += strlen(names[i]);
		if (*text != '_') {
			return 0;
		}
		id = ids[i];
		r = (struct HST_LAW_RANGE*) names;
		if (gm_GetLawEntry(id, r) == 0) {
			return 0;
		}
		text++;
		n = atoi(text) * sign + r->cur;
		n = MAX(MIN(r->hi, n), r->lo);
	}
	gm_SetLawValue(0, id, n);
	return 1;
}

/* ADDRESS: GOLD 0x004b0d40 */
/* ADDRESS: GOLDTL 0x004b0e80 */
/* ADDRESS: GOLDDETL 0x0049f1a0 */
/* ADDRESS: GOLDDE 0x004b0d40 */
int hst_HandleFaithChange(int unused_arg1, int unused_arg2, char* argumentText)
{
	char message_bytes[0xf8];
	char denomination_names[2][16] = {"KATHOLISCH", "EVANGELISCH"};
	int population_percent;
	char batch_digits[4];
	char percent_digits[4];
	int matching_population;
	int faith;
	int scan_index;
	int digit_count;
	int batch_size;
	int affected_count;

	if (*argumentText != '-') {
		return 0;
	}
	argumentText++;
	for (scan_index = 0; scan_index < 2; scan_index++) {
		if (memcmp(argumentText, denomination_names[scan_index], strlen(denomination_names[scan_index])) == 0) {
			break;
		}
	}
	if (scan_index == 0) {
		faith = 1;
	}
	else if (scan_index == 1) {
		faith = 0;
	}
	else {
		return 0;
	}
	argumentText += strlen(denomination_names[scan_index]);
	if (*argumentText != '_') {
		return 0;
	}
	digit_count = 0;
	argumentText++;
	*(int*) percent_digits = 0;
	*(int*) batch_digits = 0;
	while (*argumentText != 0 && *argumentText != '_' && digit_count < 3) {
		if (*argumentText < '0' || *argumentText > '9') {
			return 0;
		}
		percent_digits[digit_count] = *argumentText;
		digit_count++;
		argumentText++;
	}
	if (*argumentText == 0 || digit_count == 0) {
		return 0;
	}
	digit_count = 0;
	argumentText++;
	while (*argumentText != 0 && digit_count < 3) {
		if (*argumentText < '0' || *argumentText > '9') {
			return 0;
		}
		batch_digits[digit_count] = *argumentText;
		digit_count++;
		argumentText++;
	}
	if (digit_count == 0) {
		return 0;
	}
	population_percent = atoi(percent_digits);
	batch_size = atoi(batch_digits);
	if (population_percent < 1 || population_percent > 0x50 || batch_size < 1 || batch_size > 8) {
		return 0;
	}
	matching_population = 0;
	for (scan_index = 0; scan_index < 0x300; scan_index++) {
		if (((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[scan_index].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[scan_index].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) ((char*) spiel_ActorSlots.gm_EntitySlotTable))[scan_index].side == faith) {
			matching_population++;
		}
	}
	affected_count = ((float) matching_population * population_percent * 0.01f);
	if (affected_count == 0) {
		return 1;
	}
	batch_size = MAX(MIN(batch_size, affected_count / 3), 1);
	memset(message_bytes, 0, sizeof(message_bytes));
	message_bytes[4] = 0x81;
	((HE_MESSAGE_HEADER*) message_bytes)->f_8.s32 = ((ENTITY_RECORD*) gm_CityEntity)->entity_id;
	((CHURCH_DEBUG_MSG*) message_bytes)->faith = faith;
	((HE_MESSAGE_HEADER*) message_bytes)->f_c.s32 = -1;
	message_bytes[0x36] = 2;
	((CHURCH_DEBUG_MSG*) message_bytes)->count = affected_count;
	((CHURCH_DEBUG_MSG*) message_bytes)->batch = batch_size;
	*(pos14_7f4c00*) (message_bytes + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) message_bytes)->game_time_hour.s16 = 8;
	*(int*) (message_bytes + 0x2e) = 0;
	cm_SendCopyEntityData(message_bytes);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0049f430 */
/* ADDRESS: GOLDDE 0x004b0fd0 */
/* ADDRESS: GOLD 0x004b0fd0 */
/* ADDRESS: GOLDTL 0x004b1110 */
int hst_HandleAufruhr(void)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x7d;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = 0;
	*(pos14_7f4c00*) (msg + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 8;
	*(int*) (msg + 0x2e) = 0;
	cm_SendCopyEntityData(msg);
	return 1;
}

/* ADDRESS: GOLD 0x004b1060 */
/* ADDRESS: GOLDTL 0x004b11a0 */
/* ADDRESS: GOLDDETL 0x0049f4c0 */
/* ADDRESS: GOLDDE 0x004b1060 */
int hst_HandleGildensitzeBrach(int unused1, int unused2, char* arg)
{
	struct slot_4b11a0 s;
	char m[0xf8];

	if (*arg != '-') {
		return 0;
	}
	if (amt_FindOfficeSlotByType(0x1e, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	if (amt_FindOfficeSlotByType(0x1f, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	if (amt_FindOfficeSlotByType(0x20, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	if (amt_FindOfficeSlotByType(0x21, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	atoi(arg + 1);
	memset(m, 0, sizeof(m));
	m[4] = 0x80;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	m[0x36] = 2;
	*(int*) (m + 0x58) = 4;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_ClockTimestampNow);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 8;
	*(int*) (m + 0x2e) = 0;
	cm_SendCopyEntityData(m);
	return 1;
}

/* ADDRESS: GOLDTL 0x004b1320 */
/* ADDRESS: GOLDDETL 0x0049f640 */
/* ADDRESS: GOLD 0x004b11e0 */
/* ADDRESS: GOLDDE 0x004b11e0 */
int hst_AdjustMarketCategoryPrices(int unused1, int unused2, char* argumentText)
{
	float f;
	float factor;

	if (*argumentText != '-') {
		return 0;
	}
	{
		int sign[2] = {-1, 1};
		char names[2][6] = {"MINUS", "PLUS"};
		char cats[3][12] = {"WAFFEN", "BUECHER", "ENDPRODUKTE"};
		Ent80 copy;
		int amount;
		int i;
		int j;
		char* row;
		WEAPON_SPEC* p;

		argumentText++;
		for (i = 0; i < 2; i++) {
			if (memcmp(argumentText, names[i], strlen(names[i])) == 0) {
				break;
			}
		}
		if (i >= 2) {
			return 0;
		}
		sign[0] = sign[i];
		argumentText += strlen(names[i]);
		if (*argumentText != '_') {
			return 0;
		}
		argumentText++;
		for (j = 0; j < 3; j++) {
			if (memcmp(argumentText, cats[j], strlen(cats[j])) == 0) {
				break;
			}
		}
		if (j >= 3) {
			return 0;
		}
		argumentText += strlen(cats[j]);
		if (*argumentText != '_') {
			return 0;
		}
		argumentText++;
		amount = atoi(argumentText) * sign[0];
		{
			factor = amount * 0.01;
			switch (j) {
			case 0: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + gm_ActiveTownIndex * 0x2a90 + i;
					if (((MARKET_STOCK_SLOT*) row)->objekt_id == 0) {
						continue;
					}
					if (((MARKET_STOCK_SLOT*) row)->active == 0) {
						continue;
					}
					p = gm_LookupWeaponSpec(((MARKET_STOCK_SLOT*) row)->objekt_id);
					if (p == 0 || p->f_0 == 0) {
						continue;
					}
					f = factor + 1.0f;
					copy = *(Ent80*) ((MARKET_STOCK_SLOT*) (((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) +
															gm_ActiveTownIndex * 0x2a90 + i));
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
				return 1;
			}
			case 1: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + gm_ActiveTownIndex * 0x2a90 + i;
					if (((MARKET_STOCK_SLOT*) row)->objekt_id == 0) {
						continue;
					}
					if (((MARKET_STOCK_SLOT*) row)->active == 0) {
						continue;
					}
					if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) row)->objekt_id].kind !=
						8) {
						continue;
					}
					f = factor + 1.0f;
					copy = *(Ent80*) row;
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
				return 1;
			}
			case 2: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = ((char*) spiel_MarketCoreArea.gm_SeasonTable + 0x10) + gm_ActiveTownIndex * 0x2a90 + i;
					if (((MARKET_STOCK_SLOT*) row)->objekt_id == 0) {
						continue;
					}
					if (((MARKET_STOCK_SLOT*) row)->active == 0) {
						continue;
					}
					if (*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[((MARKET_STOCK_SLOT*) row)->objekt_id].kind !=
						0x20) {
						continue;
					}
					f = factor + 1.0f;
					copy = *(Ent80*) row;
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
			}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b1740 */
/* ADDRESS: GOLDDETL 0x0049fa60 */
/* ADDRESS: GOLDDE 0x004b1600 */
/* ADDRESS: GOLD 0x004b1600 */
int hst_HandleMercenaryPlunder(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int i;
	int id;

#if defined(REBREW_GOLDDETL)
	*(int*) &stamp = *(int*) &gm_ClockTimestampNow;
	*((int*) &stamp + 1) = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
	*((int*) &stamp + 2) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
	*((short*) &stamp + 6) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
#else
	stamp = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
#endif
	memset(msg, 0, sizeof(msg));
	stamp.minute = 0;
	i = 0;
	rec = ((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4);
	do {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(msg, 0, sizeof(msg));
			stamp.hour = (short) (i % 4 + 0xa);
			id = *(int*) rec;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = id;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id;
			msg[4] = 0x57;
			msg[0x36] = 1;
			*(GAME_TIMESTAMP*) (msg + 0x28) = stamp;
			cm_SendCopyEntityData(msg);
		}
		rec += 0x21c;
		i++;
	} while ((int) rec < ((int) spiel_ActorSlots.g_entity_base + 0x4));
	return 1;
}

/* ADDRESS: GOLDDETL 0x0049fb40 */
/* ADDRESS: GOLDDE 0x004b16e0 */
/* ADDRESS: GOLD 0x004b16e0 */
/* ADDRESS: GOLDTL 0x004b1820 */
int hst_CmdSoeldnerMarodieren(void)
{
	GAME_TIMESTAMP st;
	char m[0xf8];
	int i;

	st = (*(GAME_TIMESTAMP*) &gm_ClockTimestampNow);
	memset(m, 0, sizeof(m));
	*(int*) ((char*) &st + 6) = 0;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(m, 0, sizeof(m));
			st.hour = i % 4 + 0xd;
			m[4] = 0x58;
			((HE_MESSAGE_HEADER*) m)->f_8.s32 =
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + i * 0x21c);
			((HE_MESSAGE_HEADER*) m)->f_c.s32 =
				*(int*) (((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4) + i * 0x21c);
			m[0x36] = 1;
			*(GAME_TIMESTAMP*) (m + 0x28) = st;
			cm_SendCopyEntityData(m);
		}
	}
	return 1;
}

/* ADDRESS: GOLD 0x004b17c0 */
/* ADDRESS: GOLDTL 0x004b1900 */
/* ADDRESS: GOLDDETL 0x0049fc20 */
/* ADDRESS: GOLDDE 0x004b17c0 */
int hst_CmdFernhandelRaubritter(int unused1, int unused2, char* s)
{
	char msg[0xf8];
	char c;
	int n;

	if (s[0] != '-') {
		return 0;
	}
	if (strlen(s + 1) < 2) {
		return 0;
	}
	c = s[1];
	if (c != 'N' && c != 'S' && c != 'O' && c != 'W' && c != 'A') {
		return 0;
	}
	n = atoi(s + 1);
	if (n > 0) {
		memset(msg, 0, sizeof(msg));
		msg[4] = 0x51;
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
		msg[0x58] = n;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x36] = 0x12;
		msg[0x59] = c;
		cm_SendCopyEntityData(msg);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b19c0 */
/* ADDRESS: GOLDDETL 0x0049fce0 */
/* ADDRESS: GOLDDE 0x004b1880 */
/* ADDRESS: GOLD 0x004b1880 */
int hst_SendPlayerRoundNotice(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int n;
	int sent;
	int id;

	stamp = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
	stamp.hour = 0xc;
	stamp.minute = 0;
	sent = 0;
	n = 0;
	rec = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
	do {
		if (sent >= 8) {
			break;
		}
		if (gm_IsSlotPlayerPerson(n) != 0) {
			memset(msg, 0, sizeof(msg));
			id = *(int*) rec;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = id;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id;
			msg[4] = 0x54;
			msg[0x36] = 9;
			*(GAME_TIMESTAMP*) (msg + 0x28) = stamp;
			cm_SendCopyEntityData(msg);
			sent++;
		}
		n++;
		rec += 0x21c;
	} while ((int) rec < (int) ((char (*)[])((char*) &spiel_ActorSlots.g_entity_base + 0x4)));
	return 1;
}

/* ADDRESS: GOLDTL 0x004b1a90 */
/* ADDRESS: GOLDDETL 0x0049fdb0 */
/* ADDRESS: GOLDDE 0x004b1950 */
/* ADDRESS: GOLD 0x004b1950 */
int gm_SendPlayerMorningEvents(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int n;
	int sent;
	int id;

	stamp = *(GAME_TIMESTAMP*) &gm_ClockTimestampNow;
	stamp.hour = 0xa;
	stamp.minute = 0;
	sent = 0;
	n = 0;
	rec = (char*) ((char (*)[])((char*) spiel_ActorSlots.gm_EntitySlotTable + 0x4));
	do {
		if (sent >= 8) {
			break;
		}
		if (gm_IsSlotPlayerPerson(n) != 0) {
			memset(msg, 0, sizeof(msg));
			id = *(int*) rec;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = id;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id;
			msg[4] = 0x55;
			msg[0x36] = 9;
			*(GAME_TIMESTAMP*) (msg + 0x28) = stamp;
			cm_SendCopyEntityData(msg);
			sent++;
		}
		n++;
		rec += 0x21c;
	} while ((int) rec < (int) ((char (*)[])((char*) &spiel_ActorSlots.g_entity_base + 0x4)));
	return 1;
}

/* ADDRESS: GOLD 0x004b1a20 */
/* ADDRESS: GOLDTL 0x004b1b60 */
/* ADDRESS: GOLDDETL 0x0049fe80 */
/* ADDRESS: GOLDDE 0x004b1a20 */
int hst_TriggerDueEvent(void)
{
	char msg[0xf8];
	char key[0x10];
	Val v;
	char buf[0x10];
	int pos;

	pos = hst_DueEventReadOffset;
	if (hst_DueEventStartOffset <= -1 &&
		(hst_DueEventReadOffset < hst_DueEventStartOffset || hst_DueEventReadOffset >= hst_DueEventEndOffset)) {
		return 0;
	}
	{
		char* p;
		int len;

		len = sizeof(key);
		p = key;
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
		int len;
		char* p;

		len = strlen(hst_text_Storage.hst_EventHistoryFlags);
		p = key;
		/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (p);
			const char* copy_src_ = (const char*) (&hst_EventHistoryFlags);
			int copy_len_ = (int) (len);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, p                            ; edi = destination
			mov esi, offset hst_text_Storage ; esi = source
			mov ebx, len                          ; ebx = byte count
			lea ecx, [edi+edi*2]                  ; ecx = 3 * destination
			and ecx, 3                            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx                          ; bytes left after the head
			jle short L2                          ; too short for the aligned path: do it all bytewise
			rep movsb                             ; copy one byte at a time
			mov ecx, ebx                          ; ecx = bytes after the head
			and ebx, 3                            ; ebx = tail bytes
			shr ecx, 2                            ; ecx = whole dwords
			rep movsd                             ; copy four bytes at a time
		L2:
			add ecx, ebx                          ; ecx = remaining bytes
			rep movsb                             ; copy one byte at a time
		}
		/* clang-format on */
#endif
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
			jle short L3         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L3:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	if (((int (*)(int pos, int k, Val* v, char* buf)) hst_ParseDate)(pos, 4, &v, buf) == 0) {
		return 0;
	}
	do {
		if (memcmp(key, buf, strlen(buf)) == 0) {
			hst_DueEventReadOffset = pos + 6;
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x52;
			*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
			*(int*) (msg + 0xc) = -1;
			*(int*) (msg + 0x58) = pos - hst_DueEventStartOffset;
			msg[0x36] = 0x12;
			cm_SendCopyEntityData(msg);
			return 1;
		}
		if (v.x0 > (*(int*) &gm_ClockTimestampNow)) {
			return 0;
		}
		pos += 6;
		if (((int (*)(int pos, int k, Val* v, char* buf)) hst_ParseDate)(pos, 4, &v, buf) == 0) {
			return 0;
		}
	} while (hst_DueEventReadOffset < hst_DueEventEndOffset);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004a0030 */
/* ADDRESS: GOLDDE 0x004b1bd0 */
/* ADDRESS: GOLD 0x004b1bd0 */
/* ADDRESS: GOLDTL 0x004b1d10 */
int gm_ParsePlagueCommand(int unused1, int unused2, char* s)
{
	char buf[0xf8];
	int v;

	(void) unused1;
	(void) unused2;

	if (*s != '-') {
		return 0;
	}
	v = atoi(s + 1);
	v = (v <= 10 ? v : 10) > 1 ? (v <= 10 ? v : 10) : 1;
	memset(buf, 0, sizeof(buf));
	buf[4] = 0x59;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
	buf[0x36] = 2;
	*(int*) (buf + 0x58) = v;
	*(pos14_7f4c00*) (buf + 0x28) = gm_ClockTimestampNow;
	((HE_MESSAGE_HEADER*) buf)->game_time_hour.s16 = 0xb;
	cm_SendCopyEntityData(buf);
	return 1;
}

/* ADDRESS: GOLDDETL 0x004a00f0 */
/* ADDRESS: GOLDDE 0x004b1c90 */
/* ADDRESS: GOLD 0x004b1c90 */
/* ADDRESS: GOLDTL 0x004b1dd0 */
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
		((Slot*) hst_text_Storage.hst_HistoryGroups)[i].enabled = 0;
		for (j = 0; j < 4; j++) {
			((Slot*) hst_text_Storage.hst_HistoryGroups)[i].p[j].entity_id = -1;
			((Slot*) hst_text_Storage.hst_HistoryGroups)[i].p[j].context_index = 0xffff;
		}
	}
	hst_HistoryTextBase = -1;
	hst_HistoryTextSize = -1;
	sprintf(buf, "historie\\text_H_%s", ((char (*)[0x2f4]) gm_TownBaseBlock.gm_TownTable)[gm_ActiveTownIndex]);
	if (((Text*) text_FullTables.txt_TextBanks)[txt_FindTextBank(buf)].x68 == 0 && txt_ReloadTextFile(buf) == 0) {
		hst_HistoryTextActive = 0;
		return;
	}
	i = txt_FindTextBank(buf);
	n = 0x10;
	hst_HistoryTextBase = ((Text*) text_FullTables.txt_TextBanks)[i].x60;
	hst_HistoryTextSize = ((Text*) text_FullTables.txt_TextBanks)[i].x64;
	hst_HistoryTextCursor = ((Text*) text_FullTables.txt_TextBanks)[i].x60;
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
		mov edi, offset hst_text_Storage ; edi = destination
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
/* ADDRESS: GOLD 0x004b1e40 */
/* ADDRESS: GOLDTL 0x004b1f80 */
void hst_ResetHistoryState(void)
{
	char buf[0x40];
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		((rec44*) hst_text_Storage.hst_HistoryGroups)[i].enabled = 1;
		for (j = 0; j < 4; j++) {
			((rec44*) hst_text_Storage.hst_HistoryGroups)[i].slot[j].entity_id = -1;
			((rec44*) hst_text_Storage.hst_HistoryGroups)[i].slot[j].context_index = 0xffff;
		}
	}
	sprintf(buf, "historie\\text_H_%s", gm_TownBaseBlock.gm_TownTable + gm_ActiveTownIndex * 0x2f4);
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
/* ADDRESS: GOLD 0x004b1ee0 */
int hst_ResetHistoryGroup(unsigned short g)
{
	int i;

	if (g >= 4) {
		return 0;
	}
	((HST_GROUP_SLOT*) hst_text_Storage.hst_HistoryGroups)[g].enabled = 1;
	for (i = 0; i < 4; i++) {
		((HST_GROUP_SLOT*) hst_text_Storage.hst_HistoryGroups)[g].e[i].entity_id = -1;
		((HST_GROUP_SLOT*) hst_text_Storage.hst_HistoryGroups)[g].e[i].context_index = 0xffff;
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b2070 */
/* ADDRESS: GOLDDETL 0x004a0390 */
/* ADDRESS: GOLDDE 0x004b1f30 */
/* ADDRESS: GOLD 0x004b1f30 */
void txt_ResetHistoryTextBanks(void)
{
	int j;
	int i;

	for (j = 0; j < 4; j++) {
		((HISTORY_BANK_SLOT*) hst_text_Storage.hst_HistoryGroups)[j].enabled = 1;
		for (i = 0; i < 4; i++) {
			((HISTORY_BANK_SLOT*) hst_text_Storage.hst_HistoryGroups)[j].e[i].entity_id = -1;
			((HISTORY_BANK_SLOT*) hst_text_Storage.hst_HistoryGroups)[j].e[i].context_index = 0xffff;
		}
	}
	for (i = 0; i < 128; i++) {
		if (strnicmp(((TXT_BANK_HEADER*) text_FullTables.txt_TextBanks)[i].name, "historie\\", 9) == 0) {
			txt_ReleaseTextBank((int) &((TXT_BANK_HEADER*) text_FullTables.txt_TextBanks)[i]);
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
		p = txt_TextTable.txt_TextEntries[id];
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
int hst_ParseContext(char* line, char* arg, int* out)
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
		s = txt_TextTable.txt_TextEntries[id];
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
	if (*(int*) (buf + 1) == *(int*) hst_ContextModeSelectors[0]) {
		msg[0] = buf[6];
		n = atoi(msg);
		set = 1;
	}
	else if (*(int*) (buf + 1) == *(int*) hst_ContextModeSelectors[1]) {
		msg[0] = buf[6];
		n = atoi(msg);
	}
	else {
		return 0;
	}
	if (n > -1 && n < 4) {
		slot = &((Slot*) hst_text_Storage.hst_HistoryGroups)[n];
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
		if (txt_TextTable.txt_TextEntries[textRef] == 0) {
			return 0;
		}
		len = strlen((char*) txt_TextTable.txt_TextEntries[textRef]);
		if ((unsigned int) len > 0x17c0) {
			sprintf(buf, "hst_ParseCommandline_2nd_Pass() failed: Label %i is too long", textRef);
			return 0;
		}
		strncpy(label, (char*) txt_TextTable.txt_TextEntries[textRef], 0x17c0);
	}
	else {
		strcpy(label, (char*) textRef);
	}

	if (*(int*) (label + 1) != *(int*) hst_ContextModeSelectors[0] &&
		*(int*) (label + 1) != *(int*) hst_ContextModeSelectors[1]) {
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
		rec = i * 0x44 + (int) hst_text_Storage.hst_HistoryGroups;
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
				if (*(int*) (buf + 1) == *(int*) hst_ContextModeSelectors[1]) {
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
					(*(void (**)(int, int, char*))((int) hst_CommandCallbacks + i * 4))(rec, len, end);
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
		if (*(int*) (buf + 1) == *(int*) hst_ContextModeSelectors[1]) {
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
			(*(void (**)(int, int, char*))((int) hst_CommandCallbacks + i * 4))(rec, textRef, end);
		}
	}
	return 1;
}

/* Second pass over a fake text line: every "_name--<n>" label is closed by
 * expanding its context through hst_ParseContext, everything else is copied. */
/* ADDRESS: GOLDTL 0x004b2a10 */
/* ADDRESS: GOLDDETL 0x004a0d30 */
/* ADDRESS: GOLD 0x004b28d0 */
/* ADDRESS: GOLDDE 0x004b28d0 */
int hst_ParseText_Fake_2nd_Pass(char* out, int id)
{
	char buf[0x17d0];
	char msg[0x400];
	struct {
		char slotname[0x100];
		char label[0x100];
	} work;
	Slot* slot;
	int in_label;
	int dashes;
	char* d;
	char* p;
	char* s;
	char c;
	char* q;

	in_label = 0;
	dashes = 0;
	{
		int n = sizeof(buf);
		char* fp = buf;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (fp);
			int fill_len_ = (int) (n);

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
			mov edi, fp          ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short fill_end1  ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		fill_end1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	{
		int n = strlen(out);
		char* fp = buf;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (fp);
			const char* copy_src_ = (const char*) (out);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, fp          ; edi = destination
			mov esi, out         ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short fill_end2  ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		fill_end2:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	slot = hst_ParseCommandline_1st_Pass(id);
	s = buf;
	d = out;
	{
		while (*s != 0) {
			if (in_label == 0) {
				c = *s;
				if (c == '_') {
					{
						int n = sizeof(work.label);
						char* fp = work.label;
#ifdef NOASM
						{
							char* fill_dst_ = (char*) (fp);
							int fill_len_ = (int) (n);

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low
						 * byte of eax), bytewise up to a 4-byte boundary, then dwords, then the
						 * tail. Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
						 * it sees used. Asm because the original likely used an inline asm fill
						 * macro, and no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, fp          ; edi = destination
							mov ebx, n           ; ebx = byte count
							xor eax, eax         ; fill value 0
							lea ecx, [edi+edi*2] ; ecx = 3 * destination
							and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
							sub ebx, ecx         ; bytes left after the head
							jle short fill_end3  ; too short for the aligned path: do it all bytewise
							rep stosb            ; fill one byte at a time
							mov ecx, ebx         ; ecx = bytes after the head
							and ebx, 3           ; ebx = tail bytes
							shr ecx, 2           ; ecx = whole dwords
							rep stosd            ; fill four bytes at a time
						fill_end3:
							add ecx, ebx         ; ecx = remaining bytes
							rep stosb            ; fill one byte at a time
						}
						/* clang-format on */
#endif
					}
					p = work.label;
					*p++ = *s;
					in_label = 1;
					dashes = 0;
				}
				else {
					*d++ = c;
				}
				s++;
				continue;
			}
			c = *s;
			if (c == ' ') {
				sprintf(
					msg,
					"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
					id - hst_HistoryTextBase - 1,
					work.label
				);
				return 0;
			}
			if (c == '-') {
				dashes++;
				*p++ = c;
				s++;
				if (dashes > 2) {
					sprintf(
						msg,
						"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
						id - hst_HistoryTextBase - 1,
						work.label
					);
					return 0;
				}
			}
			else if (dashes < 2) {
				*p++ = c;
				s++;
			}
			else if (dashes == 2) {
				if (isdigit(c) == 0) {
					sprintf(
						msg,
						"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
						id - hst_HistoryTextBase - 1,
						work.label
					);
					return 0;
				}
				while (isdigit(*s) && *s != 0) {
					*p++ = *s++;
				}
				{
					int n = sizeof(work.slotname);
					char* fp = work.slotname;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fp);
						int fill_len_ = (int) (n);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, fp          ; edi = destination
						mov ebx, n           ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short fill_end4  ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					fill_end4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				*p = 0;
				if (hst_ParseContext(work.label, work.slotname, (int*) slot) == 0) {
					goto parse_fail;
				}
				q = work.slotname;
				while (*q != 0) {
					*d++ = *q++;
				}
				*d++ = *s;
				in_label = 0;
				dashes = 0;
				s++;
			}
		}
	}
	if (in_label != 0 && dashes < 2) {
		sprintf(
			msg,
			"hst_ParseText_Fake_2nd_Pass() failed: Syntax Error in Label %i < %s >",
			id - hst_HistoryTextBase - 1,
			work.label
		);
		return 0;
	}
	if (in_label == 1 && dashes == 2) {
		{
			int n = sizeof(work.slotname);
			char* fp = work.slotname;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fp);
				int fill_len_ = (int) (n);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fp          ; edi = destination
				mov ebx, n           ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short fill_end5  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			fill_end5:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		*p = 0;
		if (hst_ParseContext(work.label, work.slotname, (int*) slot) == 0) {
			goto parse_fail;
		}
		q = work.slotname;
		while (*q != 0) {
			*d++ = *q++;
		}
	}
	*d = 0;
	return 1;
parse_fail:
	if (slot != 0) {
		slot->enabled = 0;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004b2dd0 */
/* ADDRESS: GOLDDETL 0x004a10f0 */
/* ADDRESS: GOLDDE 0x004b2c90 */
int hst_ParseTextPasses(int output_text, int cursor, int parse_commandline)
{
	if (hst_ParseText_Fake_1st_Pass((char*) output_text, cursor + 1) == 0) {
		return 0;
	}
	cursor += 2;
	if (hst_ParseText_Fake_2nd_Pass((char*) output_text, cursor) == 0) {
		return 0;
	}
	if (parse_commandline != 0) {
		hst_ParseCommandline_2nd_Pass(cursor);
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x004b2e20 */
/* ADDRESS: GOLD 0x004b2ce0 */
/* ADDRESS: GOLDDETL 0x004a1140 */
/* ADDRESS: GOLDDE 0x004b2ce0 */
void hst_ParseText_Real(int out, int src)
{
	char buf[0x17d0];
	char msg[0x100];
	char* open;
	char* hash;
	char* scan;
	char* p;
	char c;
	void* fill_dst;
	int fill_size;

	open = 0;
	hash = 0;
	if (hst_CommandlineErrorFlag == 0) {
		return;
	}
	fill_size = sizeof(buf);
	fill_dst = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_size);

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
		mov edi, fill_dst     ; edi = destination
		mov ebx, fill_size    ; ebx = byte count
		xor eax, eax          ; fill value 0
		lea ecx, [edi+edi*2]  ; ecx = 3 * destination
		and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx          ; bytes left after the head
		jle short L4b2e20fill ; too short for the aligned path: do it all bytewise
		rep stosb             ; fill one byte at a time
		mov ecx, ebx          ; ecx = bytes after the head
		and ebx, 3            ; ebx = tail bytes
		shr ecx, 2            ; ecx = whole dwords
		rep stosd             ; fill four bytes at a time
	L4b2e20fill:
		add ecx, ebx          ; ecx = remaining bytes
		rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	if (src < 0x4800) {
		p = *(char**) (src * 4 + (int) &txt_TextTable.txt_TextEntries);
		if (p == 0) {
			return;
		}
		if (strlen(p) > 0x17c0) {
			return;
		}
		strncpy(buf, p, 0x17c0);
	}
	else {
		strcpy(buf, (char*) src);
	}
	scan = buf;
	while (*scan) {
		c = *scan;
		if (c == '[') {
			if (open != 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			open = scan;
			scan++;
		}
		else if (c == '#') {
			if (open == 0 || hash != 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			hash = scan;
			scan++;
		}
		else if (c == ']') {
			if (open == 0 || hash == 0) {
				sprintf(msg, "hst_ParseText_Real() failed: Syntax Error in Label %i", src - hst_HistoryTextBase);
				return;
			}
			memmove(hash, scan + 1, strlen(scan + 1) + 1);
			memmove(open, open + 1, strlen(open + 1) + 1);
			scan = hash - 1;
			hash = 0;
			open = 0;
		}
		else {
			scan++;
		}
	}
	if (open != 0) {
		return;
	}
	if (hash != 0) {
		return;
	}
	io_FormatTextBuffer((void*) out, (const char*) &str_fmt_s, buf);
}

/*
 * Native frame is 0x17f8, but bytes -0x24..-0x1d are never read, written or
 * addressed by any instruction and no spill, fill or copy window lands there.
 * With evidenced locals only the frame is 0x17f0, so the 8-byte gap is
 * unreachable from C without inventing dead members; it is left unreproduced.
 */

/* block-copy prelude, see archived docs/codegen-walls.md section 6b */
__inline static void copy0(char* d, char* s, int n)
{
	char* dd;
	char* sp_;
	int nn;

	nn = n;
	sp_ = s;
	dd = d;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dd);
		const char* copy_src_ = (const char*) (sp_);
		int copy_len_ = (int) (nn);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dd          ; edi = destination
		mov esi, sp_         ; esi = source
		mov ebx, nn          ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

/* ADDRESS: GOLD 0x004b2ed0 */
/* ADDRESS: GOLDTL 0x004b3010 */
/* ADDRESS: GOLDDETL 0x004a1330 */
/* ADDRESS: GOLDDE 0x004b2ed0 */
int hst_ParseDate(int key, int flags, int* out, char* text)
{
#define HST_DATE_CACHE_ADDRESS offset hst_text_Storage
#define HST_DATE_CACHE_PTR ((char*) &hst_text_Storage.hst_EventHistoryFlags)
	char buf[0x17d0];
	Parts parts;
	int mode;
	unsigned char tmp[0x10];
	char* src;
	int val;

#define a parts.a
#define b parts.b
#define c parts.year

	mode = 0;
	do {
		if (hst_CommandlineErrorFlag == 0) {
			break;
		}
		if (hst_HistoryTextBase == -1) {
			break;
		}
		fill0(buf, 0x17d0);
		fill0((char*) tmp, 0x10);
		if (key < 0x4800) {
			src = txt_TextTable.txt_TextEntries[key];
			if (src == 0) {
				return 0;
			}
			if (strlen(src) > 0x17c0) {
				break;
			}
			strncpy(buf, src, 0x17c0);
		}
		else {
			strcpy(buf, (char*) key);
		}
		if (strlen(buf) == 0xa) {
			copy0((char*) tmp, buf, 2);
			a = atoi((const char*) tmp);
			copy0((char*) tmp, buf + 3, 2);
			b = atoi((const char*) tmp);
			copy0((char*) tmp, buf + 6, 4);
			c = atoi((const char*) tmp);
			val = atoi((const char*) tmp);
			if (a == 0) {
				a = 1;
				mode = 1;
			}
			if (b == 0) {
				b = 1;
				mode = 2;
			}
			*out = val - 0x578;
			if ((flags & 4) != 0) {
				int n6;
				char* s6;

				n6 = strlen(buf);
				s6 = buf;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (text);
					const char* copy_src_ = (const char*) (s6);
					int copy_len_ = (int) (n6);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, text        ; edi = destination
				mov esi, s6          ; esi = source
				mov ebx, n6          ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short Lc4        ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			Lc4:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
			}
			else if ((flags & 2) != 0) {
				switch (mode) {
				case 2:
					io_FormatTextBuffer(
						text,
						"%s, %i",
						((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4,
						c
					);
					break;
				case 1:
					io_FormatTextBuffer(
						text,
						"%s, %s %i",
						((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4,
						b + 0x4f,
						c
					);
					break;
				case 0:
					io_FormatTextBuffer(
						text,
						"%s, %i %s %i",
						((char*) gm_TownBaseBlock.gm_TownTable + 0x20) + gm_ActiveTownIndex * 0x2f4,
						a,
						b + 0x4f,
						c
					);
					break;
				}
			}
			if ((flags & 1) != 0) {
				int n7;
				char* s8;

				n7 = 0x10;
#ifdef NOASM
				{
					char* fill_dst_ = HST_DATE_CACHE_PTR;
					int fill_len_ = (int) (n7);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
			__asm {
				mov edi, HST_DATE_CACHE_ADDRESS ; edi = destination
				mov ebx, n7                     ; ebx = byte count
				xor eax, eax                    ; fill value 0
				lea ecx, [edi+edi*2]            ; ecx = 3 * destination
				and ecx, 3                      ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                    ; bytes left after the head
				jle short Lf5                   ; too short for the aligned path: do it all bytewise
				rep stosb                       ; fill one byte at a time
				mov ecx, ebx                    ; ecx = bytes after the head
				and ebx, 3                      ; ebx = tail bytes
				shr ecx, 2                      ; ecx = whole dwords
				rep stosd                       ; fill four bytes at a time
			Lf5:
				add ecx, ebx                    ; ecx = remaining bytes
				rep stosb                       ; fill one byte at a time
			}
			/* clang-format on */
#endif
				n7 = 0xa;
				s8 = buf;
#ifdef NOASM
				{
					char* copy_dst_ = HST_DATE_CACHE_PTR;
					const char* copy_src_ = (const char*) (s8);
					int copy_len_ = (int) (n7);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, HST_DATE_CACHE_ADDRESS ; edi = destination
				mov esi, s8                     ; esi = source
				mov ebx, n7                     ; ebx = byte count
				lea ecx, [edi+edi*2]            ; ecx = 3 * destination
				and ecx, 3                      ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx                    ; bytes left after the head
				jle short Lc6                   ; too short for the aligned path: do it all bytewise
				rep movsb                       ; copy one byte at a time
				mov ecx, ebx                    ; ecx = bytes after the head
				and ebx, 3                      ; ebx = tail bytes
				shr ecx, 2                      ; ecx = whole dwords
				rep movsd                       ; copy four bytes at a time
			Lc6:
				add ecx, ebx                    ; ecx = remaining bytes
				rep movsb                       ; copy one byte at a time
			}
			/* clang-format on */
#endif
			}
			return 1;
		}
		sprintf(buf, "hst_ParseDate() failed: Label %i is not a <<DATE>> ", key - hst_HistoryTextBase);
	} while (0);
	return 0;
#undef HST_DATE_CACHE_ADDRESS
#undef HST_DATE_CACHE_PTR
#undef a
#undef b
#undef c
}

/* ADDRESS: GOLD 0x004b3280 */
/* ADDRESS: GOLDTL 0x004b33c0 */
/* ADDRESS: GOLDDETL 0x004a16e0 */
/* ADDRESS: GOLDDE 0x004b3280 */
int hst_ReadDueText(int date_text, char* textOut)
{
	int result;
	int parsed_date[4];
	int diff;

	do {
		if (hst_HistoryTextActive == 0) {
			goto inactive;
		}
		if (((int (*)(int pos, int flags, int* out, int date_text))
				 hst_ParseDate)(hst_HistoryTextCursor, 3, parsed_date, date_text) == 0) {
			goto parse_err;
		}
#if defined(REBREW_GOLD)
		diff = (*(int*) (&gm_ClockTimestampNow)) - parsed_date[0];
#else
		diff = gm_ClockTimestampNow.a - parsed_date[0];
#endif
		if (diff == 1) {
			result = 1;
			hst_ParseText_Real((int) textOut, hst_HistoryTextCursor + 1);
		}
		else {
			if (diff <= 1) {
				result = 2;
				continue;
			}
			result = 0;
		}
		if (diff == 1 && *textOut == 0) {
			result = 6;
		}
		hst_HistoryTextCursor += 3;
		if (hst_HistoryTextSize < hst_HistoryTextCursor) {
			hst_HistoryTextActive = 0;
		}
	} while (result == 0 || result == 6);
	return result;
inactive:
	return 3;
parse_err:
	hst_HistoryTextActive = 0;
	return 4;
}

/* ADDRESS: GOLDTL 0x004b3490 */
/* ADDRESS: GOLD 0x004b3350 */
/* ADDRESS: GOLDDE 0x004b3350 */
/* ADDRESS: GOLDDETL 0x004a17b0 */
void hst_ShowDueTextScroll(void)
{
	char text[0x1fb8];
	char name[0x100];
	int h;
	int w;

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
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

		len = sizeof(text);
		p = text;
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
	if (hst_ReadDueText((int) name, text) != 1) {
		return;
	}
	h = d2_CreateScrollPerga();
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	w = d2_CurrentWindowId;
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x10b0));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	SCROLL_STEP(HST_WIN_ELEM(w)) = 0x18;
	d2_SetForm(h, 1);
	io_AppendText((char*) ((int) "$C%s"), text);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		d2_UpdateScrollPerga();
		if (d2_MouseInputTables.d2_DialogButtonAction == D2_ACTION_CONFIRM) {
			{
				char* p;
				int len;

				len = sizeof(text);
				p = text;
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
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			{
				char* p;
				int len;

				len = sizeof(name);
				p = name;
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
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			if (hst_ReadDueText((int) name, text) != 1) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetForm(h, 2);
				io_AppendText((char*) (0x10b0));
				d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
				SCROLL_STEP(HST_WIN_ELEM(w)) = 0x18;
				d2_SetForm(h, 1);
				io_AppendText((char*) ((int) "$C%s"), text);
				SCROLL_TOP(d2_CurrentWindow) = 0;
				SCROLL_KIND(d2_CurrentWindow) = 2;
				d2_SetForm(h, 3);
				io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
			}
		}
	} while (main_RunFrameLoop(hst_ShowDueTextScroll, 0x66087) != 0);
	d2_DestroyScrollPerga();
}

/* ADDRESS: GOLDTL 0x004b3720 */
/* ADDRESS: GOLDDETL 0x004a1a40 */
/* ADDRESS: GOLDDE 0x004b35e0 */
int hst_ReadNextChronicleEntry(char* text, char* outputText, int parse_commandline)
{
	int pos;
	int result = 0;
	int diff;
	int slot[4];
	unsigned char active;

	pos = hst_HistoryTextCursor;
	do {
		active = hst_HistoryTextActive;
		if (active != 0 && hst_ParseDate(pos, 3, slot, text)) {
			diff = gm_ClockTimestampNow.a - slot[0];
			if (diff == 1) {
				result = 1;
			}
			else if (diff <= 1) {
				result = 2;
				break;
			}
			else {
				result = 0;
			}
			if (diff == 1) {
				pos = hst_ParseTextPasses((int) outputText, hst_HistoryTextCursor, parse_commandline);
				if (pos == 0) {
					result = 5;
				}
			}
			if (result == 1 && *outputText == 0) {
				result = 6;
			}
			pos = hst_HistoryTextCursor + 3;
			hst_HistoryTextCursor = pos;
			if (hst_HistoryTextSize < pos) {
				hst_HistoryTextActive = 0;
			}
		}
		else if (active == 0) {
			return 3;
		}
		else {
			hst_HistoryTextActive = 0;
			return 4;
		}
	} while (result == 0 || result == 6 || result == 5);
	return result;
}

#if defined(REBREW_GOLD)
#undef gm_ClockTimestampNow
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004b3810 */
/* ADDRESS: GOLDDETL 0x004a1b30 */
void d2_ShowHistoryScrollDialog(int arg)
{
	char text[0x1fb8];
	char name[0x100];
	int h;
	int w;

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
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

		len = sizeof(text);
		p = text;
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
	if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
		return;
	}
	h = d2_CreateScrollPerga();
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 1);
	w = d2_CurrentWindowId;
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x10b0));
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[w].pad3c[0x238] = 0x18;
	d2_SetForm(h, 1);
	io_AppendText((char*) ((int) "$C%s"), text);
	d2_SetForm(h, 3);
	io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	do {
		d2_UpdateScrollPerga();
		if (d2_MouseInputTables.d2_DialogButtonAction == 2) {
			{
				char* p;
				int len;

				len = sizeof(text);
				p = text;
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
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			{
				char* p;
				int len;

				len = sizeof(name);
				p = name;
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
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, p           ; edi = destination
					mov ebx, len         ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L4         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L4:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetForm(h, 2);
				io_AppendText((char*) (0x10b0));
				d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
				*(int*) &((D2_WIN*) ((Win_1015f40*) d2_FramePool.d2_Windows))[w].pad3c[0x238] = 0x18;
				d2_SetForm(h, 1);
				io_AppendText((char*) ((int) "$C%s"), text);
				*(int*) &((D2_WIN*) d2_CurrentWindow)->pad3c[0x21c] = 0;
				((D2_WIN*) d2_CurrentWindow)->pad3c[0x234] = 2;
				d2_SetForm(h, 3);
				io_AppendText((char*) ((int) "$C$Z$[%s$]"), name);
			}
		}
	} while (main_RunFrameLoop(d2_ShowHistoryScrollDialog, 0x66087) != 0);
	d2_DestroyScrollPerga();
}
#else
#if defined(REBREW_GOLD)
/* Corresponding TL routine is d2_ShowHistoryScrollDialog. */
/* ADDRESS: GOLD 0x004b36d0 */
/* ADDRESS: GOLDDE 0x004b36d0 */
void d2_ShowHistoryScrollDialog(int arg)
{
	int h;
	int w;
	int* q;
	char name[0x100], text[0x1fb8];

	{
		char* p;
		int len;

		len = sizeof(name);
		p = name;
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

		len = sizeof(text);
		p = text;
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
	if (hst_ReadNextChronicleEntry(name, text, arg) == 1) {
		h = d2_CreateScrollPerga();
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(h, 1);
		w = d2_CurrentWindowId;
		d2_SetForm(h, 2);
		io_AppendText((char*) 0x10b0);
		d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
		q = (int*) (((int) d2_FramePool.d2_Windows + 0x264) + w * 0x3c4);
		*q = 0x18;
		d2_SetForm(h, 1);
		io_AppendText("$C%s", text);
		d2_SetForm(h, 3);
		io_AppendText("$C$Z$[%s$]", name);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			d2_UpdateScrollPerga();
			if (d2_MouseInputTables.d2_DialogButtonAction == 0) {
				{
					char* p;
					int len;

					len = sizeof(text);
					p = text;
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
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, p           ; edi = destination
						mov ebx, len         ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L3         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L3:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				{
					char* p;
					int len;

					len = sizeof(name);
					p = name;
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
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, p           ; edi = destination
						mov ebx, len         ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L4         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				if (hst_ReadNextChronicleEntry(name, text, arg) != 1) {
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetForm(h, 2);
					io_AppendText((char*) 0x10b0);
					d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
					*q = 0x18;
					d2_SetForm(h, 1);
					io_AppendText("$C%s", text);
					{
						*(int*) (d2_CurrentWindow + 0x248) = 0;
						*(unsigned char*) (d2_CurrentWindow + 0x260) = 2;
					}
					d2_SetForm(h, 3);
					io_AppendText("$C$Z$[%s$]", name);
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowHistoryScrollDialog, 0x66087) != 0);
		d2_DestroyScrollPerga();
	}
}
#endif
#endif

/* ADDRESS: GOLDDETL 0x004a1dc0 */
/* ADDRESS: GOLDDE 0x004b3960 */
void hst_ShowDueHistoryScroll(int mode)
{
	int buf[0x1f];

	if (((*(unsigned char*) &nt_NetSyncFlags) & 8) != 0 || nt_ClientSocket == -1) {
		buf[0] = GetTickCount();
		cm_RequestSysMessage(5, buf);
	}
	while (hst_DueHistoryScrollActive != 0 && nt_ConnectionClosed == 0) {
		cm_StepCommandQueue();
	}
	if (nt_ConnectionClosed == 0 && hst_HistoryTextActive != 0) {
		if (hst_HistoryTextActive == 1) {
			hst_ShowDueTextScroll();
		}
		else if (hst_HistoryTextActive == 2) {
			d2_ShowHistoryScrollDialog(mode);
		}
	}
}

HST_TEXT_STORAGE hst_text_Storage;
