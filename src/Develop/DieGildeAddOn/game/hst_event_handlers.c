#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/aemter.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/client_types.h"
#include "client_table_names.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	int entity_id;
	int context_index;
} HST_GROUP_SLOT_PAIR;
typedef struct {
	int enabled;
	HST_GROUP_SLOT_PAIR e[8];
} HST_GROUP_SLOT_DESC;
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
typedef int (*HST_HANDLER)();

extern char g_7f4e09[];
extern char hst_EventHistoryFlags[16];
extern unsigned char g_entity_base[];
extern char hst_HistoryTextActive;
extern char hst_HistoryGroups[272];
extern char* txt_TextEntries[];
extern void* hst_CommandCallbacks[27];
extern char hst_ContextSelectors[3][5];
extern char hst_ContextModeSelectors[3][5];
extern HST_HANDLER hst_ContextHandlers[15];
extern int hst_HistoryTextBase;

int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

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

#if defined(REBREW_GOLD)
extern char* lpObjektePROT;
#endif

int amt_FindOfficeSlotByType(int, void*);
void cm_SendCopyEntityData(void*);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
float eval_ObjektPreis2Credits(int, int);
int gm_IsSlotLivingPerson(int);
int hst_ParseDate(int key, int flags, int* out, char* text);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int sprintf(char* buf, const char* fmt, ...);

Slot* hst_ParseCommandline_1st_Pass(int id);
int hst_ParseContext(char* label, char* out, Slot* slot);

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
			if (((HST_GROUP_SLOT_DESC*) hst_HistoryGroups)[j].e[i].entity_id == id) {
				return 0;
			}
		}
	}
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
	tolower(s + 1);
	objId = gm_FindObjektPrototypeByName(s);
	if (objId == 0) {
		return 0;
	}
	for (i = 0, slot = (char*) &g_7f4e09; (int) slot < ((int) &g_7f4e09 + 0x65400); slot += 0x21c, i++) {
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
int hst_HandleMercenaryPlunder(void)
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
/* ADDRESS: GOLD 0x004b16e0 */
/* ADDRESS: GOLDTL 0x004b1820 */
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
/* ADDRESS: GOLD 0x004b1e40 */
/* ADDRESS: GOLDTL 0x004b1f80 */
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
/* ADDRESS: GOLD 0x004b1ee0 */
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
/* ADDRESS: GOLD 0x004b1f30 */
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
				if (hst_ParseContext(work.label, work.slotname, slot) == 0) {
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
		if (hst_ParseContext(work.label, work.slotname, slot) == 0) {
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
