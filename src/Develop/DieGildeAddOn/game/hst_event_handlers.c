#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/client_types.h"

#include <stdlib.h>
#include <string.h>

struct HST_LAW_BOUNDS {
	char kind;
	char strict;
	short pad2;
	int lo;
	int hi;
};
/* SIZE 0xc */

struct HST_LAW_RANGE {
	char kind;
	char strict;
	short pad2;
	int lo;
	int hi;
	int pad0c[3];
	int cur;
};
/* SIZE 0x1c */

/* HE_MESSAGE_HEADER (0x58) plus the church-debug tail written below. */
#pragma pack(push, 1)
typedef struct {
	HE_MESSAGE_HEADER header;
	int count;
	int batch;
	int faith;
} CHURCH_DEBUG_MSG;
#pragma pack(pop)

struct slot_4b11a0 {
	int kind;
	int id;
	int pad[4];
};
/* SIZE 0x18 */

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
/* SIZE 0x10 */

extern pos14_7f4c00 gm_GameTime;
extern char hst_EventHistoryFlags[16];
#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif
extern unsigned char g_entity_base[];

int amt_FindOfficeSlotByType(int, void*);
void cm_SendCopyEntityData(void*);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
float eval_ObjektPreis2Credits(int, int);
int gm_IsSlotLivingPerson(int);
int hst_ParseDate(int key, int flags, int* out, char* text);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x004b0b30 */
/* ADDRESS: GOLDDETL 0x0049ee50 */
/* ADDRESS: GOLDDE 0x004b09f0 */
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
int cm_ParseChurchDebugArgument(int unused_arg1, int unused_arg2, char* argumentText)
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
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[scan_index].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[scan_index].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[scan_index].side == faith) {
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
	*(pos14_7f4c00*) (message_bytes + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) message_bytes)->game_time_hour.s16 = 8;
	*(int*) (message_bytes + 0x2e) = 0;
	cm_SendCopyEntityData(message_bytes);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0049f430 */
/* ADDRESS: GOLDDE 0x004b0fd0 */
int hst_HandleAufruhr(void)
{
	char msg[0xf8];

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x7d;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[0x36] = 1;
	*(int*) (msg + 0x58) = 0;
	*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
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
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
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
					row = gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i;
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
					copy = *(Ent80*) ((MARKET_STOCK_SLOT*) (gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i));
					copy.price = copy.base * (factor + 1.0f);
					copy.value = eval_ObjektPreis2Credits(((MARKET_STOCK_SLOT*) row)->objekt_id, 0x64) * f;
					cm_SendUpdateSlot80((char*) &copy, gm_ActiveTownIndex);
				}
				return 1;
			}
			case 1: {
				for (i = 0; i < 0x2a80; i += 0x80) {
					row = gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i;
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
					row = gm_MarketStockTable + gm_ActiveTownIndex * 0x2a90 + i;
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
int he_ScheduleSellObjektForPersons(void)
{
	char msg[0xf8];
	GAME_TIMESTAMP stamp;
	char* rec;
	int i;
	int id;

#if defined(REBREW_GOLDDETL)
	*(int*) &stamp = *(int*) &gm_GameTime;
	*((int*) &stamp + 1) = *(int*) &gm_GameTimeHour;
	*((int*) &stamp + 2) = gm_GameTimeSliceDword;
	*((short*) &stamp + 6) = gm_GameTimeTailWord;
#else
	stamp = *(GAME_TIMESTAMP*) &gm_GameTime;
#endif
	memset(msg, 0, sizeof(msg));
	stamp.minute = 0;
	i = 0;
	rec = gm_EntityIdField;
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
	} while ((int) rec < ((int) g_entity_base + 0x4));
	return 1;
}

/* ADDRESS: GOLDDETL 0x0049fb40 */
/* ADDRESS: GOLDDE 0x004b16e0 */
int hst_CmdSoeldnerMarodieren(void)
{
	GAME_TIMESTAMP st;
	char m[0xf8];
	int i;

	st = (*(GAME_TIMESTAMP*) &gm_GameTime);
	memset(m, 0, sizeof(m));
	*(int*) ((char*) &st + 6) = 0;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotLivingPerson(i) != 0) {
			memset(m, 0, sizeof(m));
			st.hour = i % 4 + 0xd;
			m[4] = 0x58;
			((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_EntityIdField + i * 0x21c);
			((HE_MESSAGE_HEADER*) m)->f_c.s32 = *(int*) (gm_EntityIdField + i * 0x21c);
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

	stamp = *(GAME_TIMESTAMP*) &gm_GameTime;
	stamp.hour = 0xc;
	stamp.minute = 0;
	sent = 0;
	n = 0;
	rec = (char*) &gm_EntityIdField;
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
	} while ((int) rec < (int) &gm_EntitySlotTableEnd);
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

	stamp = *(GAME_TIMESTAMP*) &gm_GameTime;
	stamp.hour = 0xa;
	stamp.minute = 0;
	sent = 0;
	n = 0;
	rec = (char*) &gm_EntityIdField;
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
	} while ((int) rec < (int) &gm_EntitySlotTableEnd);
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

		len = strlen(hst_EventHistoryFlags);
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
			mov esi, offset hst_EventHistoryFlags ; esi = source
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
		if (v.x0 > (*(int*) &gm_GameTime)) {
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
	*(pos14_7f4c00*) (buf + 0x28) = gm_GameTime;
	((HE_MESSAGE_HEADER*) buf)->game_time_hour.s16 = 0xb;
	cm_SendCopyEntityData(buf);
	return 1;
}
