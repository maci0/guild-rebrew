/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */

#if defined(REBREW_GOLD)
#define GRAVE_ACTION_NAME(i) (((int*) he_GraveSlotTextIds)[i])
#endif

#if !defined(REBREW_GOLD)
#define GRAVE_ACTION_NAME(i) (*(int*) ((int) &he_GraveSlotTextIds + (i) * 4))
#endif
#define GRAVE_LABEL str_empty

extern pos14_7f4c00 gm_GameTime;
extern char str_empty[];
void io_FormatTextBuffer(void*, int, int, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);
int gm_RandomMod(int);
extern const char he_GraveSlotTextIds[];
extern char g_774e80[];
void he_MessageBoxQuickjump(int, int, void*, int, int, int, int, int, void*);
char str_NACHRICHTEN_FRIEDHOF_00[] = "_NACHRICHTEN_FRIEDHOF_00";
char he_DomizilNotifyKey[] = "_NACHRICHTEN_DOMIZIL_04";

char io_MessageFormatBuf[1024] = {0};

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char g_774e80[1176] = {0};
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char g_774e80[1024] = {0};
#endif

/* ADDRESS: GOLDDETL 0x00596b50 */
/* ADDRESS: GOLDDE 0x005a8b80 */
void he_NotifyAblassPurchase(void* entity, ENTITY_SLOT* recipient, int church, int payout, int cost)
{
	char t;
	int tag;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		if (recipient->side.c == 0) {
			tag = 0x20b7;
		}
		else {
			tag = ((*(int*) &gm_GameTime) >= 0x75) ? 0x20b9 : 0x20b8;
		}
		io_FormatTextBuffer(io_MessageFormatBuf, 0x20b6, *(unsigned short*) entity, church, cost, payout, tag);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ff, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x00596bd0 */
/* ADDRESS: GOLDDE 0x005a8c00 */
void he_NotifyConfession(void* entity, void* recipient, int church)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		((void (*)(void*, int, int, int))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x20ba, *(unsigned short*) entity, church);
		he_PostEntityMessage(((ENTITY_SLOT*) recipient)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ec, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x00596c20 */
/* ADDRESS: GOLDDE 0x005a8c50 */
void he_NotifyPlotSlotPurchase(ENTITY_SLOT* buyer, ENTITY_SLOT* recipient, int building, int slotInfo)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, int, int, int))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x20bc, buyer->entity_index.u16, building, slotInfo);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ff, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x00596c80 */
/* ADDRESS: GOLDDE 0x005a8cb0 */
void he_NotifyOfficeAction(ENTITY_SLOT* setter, ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x20bb, setter->entity_index.u16);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fd, str_empty);
	}
}

/* ADDRESS: GOLD 0x005a8e50 */
/* ADDRESS: GOLDDETL 0x00596cd0 */
/* ADDRESS: GOLDDE 0x005a8d00 */
void he_NotifyObjektMessage(ENTITY_SLOT* noticeEntity)
{
	char entityKind;

	entityKind = noticeEntity->entity_state.c;
	if (entityKind == 6 || entityKind == 7) {
		((void (*)(void*, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x20bd);
		he_PostEntityMessage(noticeEntity->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5ec, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x00596d10 */
/* ADDRESS: GOLDDE 0x005a8d40 */
void he_NotifyAction0x35Success(ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x20be);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fb, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x00596d50 */
/* ADDRESS: GOLDDE 0x005a8d80 */
void he_NotifyAction0x35Blocked(void* firstEntity, ENTITY_SLOT* secondEntity)
{
	char t;

	t = *((char*) firstEntity + 2);
	if (t == 6 || t != 7) {
		((void (*)(void*, int, ...)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x20bf);
		he_PostEntityMessage(*(int*) ((char*) firstEntity + 4), -1, io_MessageFormatBuf, 0, 0x5fb, str_empty);
	}
	t = secondEntity->entity_state.c;
	if (t == 6 || t != 7) {
		((void (*)(void*, int, ...)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x20c0, *(unsigned short*) firstEntity);
		he_PostEntityMessage(secondEntity->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fb, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x00596de0 */
/* ADDRESS: GOLDDE 0x005a8e10 */
void he_NotifyThemaPredigt(char* preacher, char* target, int topicBuilding)
{
	int i;

	if (target[2] == 6 || target[2] == 7) {
		((void (*)(char*, int, ...))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x20c1, *(unsigned short*) preacher, topicBuilding);
		he_PostEntityMessage(*(int*) (target + 4), -1, io_MessageFormatBuf, 0, 0x5fb, str_empty);
	}
	((void (*)(char*, int, ...)) io_FormatTextBuffer)(
		io_MessageFormatBuf,
		0x20c2,
		topicBuilding,
		*(unsigned short*) preacher,
		(preacher[9] != 0) + 0x20c3,
		*(unsigned short*) target
	);
	for (i = 0; i < 768; i++) {
		if (gm_EntitySlotTable + i * 540 != preacher && gm_EntitySlotTable + i * 540 != target &&
			(gm_EntitySlotTable[i * 540 + 2] == 6 || gm_EntitySlotTable[i * 540 + 2] == 7)) {
			he_PostEntityMessage(
				*(int*) (gm_EntitySlotTable + i * 540 + 4),
				-1,
				io_MessageFormatBuf,
				0,
				0x5ec,
				str_empty
			);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00596eb0 */
/* ADDRESS: GOLDDE 0x005a8ee0 */
void he_NotifyFeudEnded(ENTITY_SLOT* subject, ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x132f,
			subject->entity_index.u16,
			(gm_RandomMod(3) & 0xffff) + (recipient->gender.c ? 0x1333 : 0x1330),
			recipient->entity_index.u16,
			(gm_RandomMod(3) & 0xffff) + 0x1336,
			&((unsigned int*) gm_TownTable)[gm_ActiveTownIndex * 189]
		);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5ec, (void*) 0);
	}
}

/* ADDRESS: GOLDDETL 0x00596f60 */
/* ADDRESS: GOLDDE 0x005a8f90 */
void he_NotifyFeudDeclared(ENTITY_SLOT* initiator, void* recipient)
{
	char buf[0x200];
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		((
			void (*)(void*, int, ...)
		) io_FormatTextBuffer)(buf, ((unsigned short (*)(int)) gm_RandomMod)(3) + 0x1340, initiator->entity_index.u16);
		((void (*)(void*, int, ...)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x1339,
			initiator->entity_index.u16,
			((unsigned short (*)(int)) gm_RandomMod)(3) + (*((char*) recipient + 9) != 0 ? 0x133d : 0x133a),
			*(unsigned short*) recipient,
			buf
		);
		he_PostEntityMessage(*(int*) ((char*) recipient + 4), -1, io_MessageFormatBuf, 1, 0x5ec, 0);
	}
}

/* ADDRESS: GOLDDETL 0x00597020 */
/* ADDRESS: GOLDDE 0x005a9050 */
void he_NotifyFeudEscalated(ENTITY_SLOT* entity, ENTITY_SLOT* recipient)
{
	char buf[0x200];
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, ...))
			 io_FormatTextBuffer)(buf, ((unsigned short (*)(int)) gm_RandomMod)(3) + 0x134a, entity->entity_index.u16);
		((void (*)(void*, int, ...)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x1343,
			entity->entity_index.u16,
			((unsigned short (*)(int)) gm_RandomMod)(3) + (recipient->gender.c != 0 ? 0x1347 : 0x1344),
			recipient->entity_index.u16,
			buf
		);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5ec, 0);
	}
}

/* ADDRESS: GOLDDETL 0x005970e0 */
/* ADDRESS: GOLDDE 0x005a9110 */
void he_NotifyLawChange(ENTITY_SLOT* noticeEntity, int lawName)
{
	if (noticeEntity->entity_index.u16 != *(unsigned short*) ((char*) &gm_LocalPlayerSlot)) {
		((void (*)(void*, int, int, int))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x20c5, noticeEntity->entity_index.u16, lawName);
		he_PostEntityMessage(
			*(int*) (gm_EntityIdField + 540 * *(unsigned short*) ((char*) &gm_LocalPlayerSlot)),
			-1,
			io_MessageFormatBuf,
			0,
			0x605,
			str_empty
		);
	}
}

char str_NACHRICHTEN_HS_46[] = "_NACHRICHTEN_HS_46";

/* ADDRESS: GOLDDETL 0x00597140 */
/* ADDRESS: GOLDDE 0x005a9170 */
void he_NotifyCrimeRecorded(ENTITY_SLOT* offender, ENTITY_SLOT* recipient)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x20c6, offender->entity_index.u16);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_HS_46);
	}
}

/* ADDRESS: GOLDDETL 0x00597190 */
/* ADDRESS: GOLDDE 0x005a91c0 */
void he_BroadcastPlagueOutbreak(void)
{
	char buf[0x100];
	int id;
	int p;

	id = ((unsigned short (*)(int)) gm_RandomMod)(3);
	sprintf(buf, "_KATASTROPHE_PEST_HS_0%i", id);
	((void (*)(void*, int)) io_FormatTextBuffer)(io_MessageFormatBuf, id + 0x20c7);
	for (p = (int) gm_EntitySlotTable + 2; p < (int) gm_EntitySlotTable + 0x65402; p += 0x21c) {
		if (*(char*) p == 6 || *(char*) p == 7) {
			he_PostEntityMessage(*(int*) (p + 2), -1, io_MessageFormatBuf, 0, 0x600, buf);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00597210 */
/* ADDRESS: GOLDDE 0x005a9240 */
void he_NotifyPlagueInfection(ENTITY_SLOT* recipient)
{
	char buf[0x40];
	int id;
	char t;

	id = ((unsigned short (*)(int)) gm_RandomMod)(2);
	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		sprintf(buf, "_KATASTROPHE_PEST_HS_0%i", id + 3);
		((void (*)(void*, int)) io_FormatTextBuffer)(io_MessageFormatBuf, id + 0x20ca);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x600, buf);
	}
}

/* ADDRESS: GOLDDETL 0x00597280 */
/* ADDRESS: GOLDDE 0x005a92b0 */
void he_BroadcastReaperEvent(void)
{
	char buf[0x40];
	int id;
	int p;

	id = ((unsigned short (*)(int)) gm_RandomMod)(2);
	sprintf(buf, "_KATASTROPHE_PEST_HS_%i", id + 0x12);
	((void (*)(void*, int)) io_FormatTextBuffer)(io_MessageFormatBuf, id + 0x20cd);
	for (p = (int) gm_EntityIdField; p < (int) gm_EntityIdField + 0x65400; p += 0x21c) {
		if (*(char*) (p - 2) == 6) {
			he_PostEntityMessage(*(int*) p, -1, io_MessageFormatBuf, 0, 0x600, buf);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00597300 */
/* ADDRESS: GOLDDE 0x005a9330 */
void amt_NotifyOfficeSwap(ENTITY_SLOT* first, ENTITY_SLOT* second, ENTITY_SLOT* third)
{
	if (second->entity_state.c == 6) {
		((void (*)(void*, int, ...))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x1dcc, first->entity_index.u16, third->entity_index.u16);
		he_PostEntityMessage(second->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fd, str_empty);
		return;
	}
	if (third->entity_state.c == 6) {
		((void (*)(void*, int, ...))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x1dcc, first->entity_index.u16, second->entity_index.u16);
		he_PostEntityMessage(third->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fd, str_empty);
		return;
	}
	if (first->entity_state.c != 6) {
		((void (*)(void*, int, ...)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x1dcd,
			first->entity_index.u16,
			second->entity_index.u16,
			third->entity_index.u16
		);
		he_PostEntityMessage(
			*(int*) (gm_EntityIdField + 540 * *(unsigned short*) ((char*) &gm_LocalPlayerSlot)),
			-1,
			io_MessageFormatBuf,
			0,
			0x5fe,
			str_empty
		);
	}
}

/* ADDRESS: GOLDDETL 0x00597400 */
/* ADDRESS: GOLDDE 0x005a9430 */
void he_NotifyStraftatExpired(void* recipientRecord, void* messageSubject)
{
	((void (*)(void*, int, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x1747, *(unsigned short*) messageSubject);
	he_PostEntityMessage(*(int*) ((char*) recipientRecord + 4), -1, io_MessageFormatBuf, 0, 0x5fa, str_empty);
}

/* ADDRESS: GOLDTL 0x005b2a40 */
/* ADDRESS: GOLDDETL 0x00597440 */
/* ADDRESS: GOLDDE 0x005a9470 */
void he_ShowZigeunerGroupMessage(ENTITY_SLOT* senderEntity, int n, char** arr)
{
	char buf[0x80];
	char* e;
	unsigned long offset;
	char ch;
	int i;
	int found;
	int limit;

	if (n < 1 || n >= 4) {
		return;
	}
	((void (*)(void*, int, ...)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x41bf, senderEntity->entity_index.u16);
	for (i = 0; i < n; i++) {
		e = arr[i];
		if (e[2] == 6 || e[2] == 7) {
			he_PostEntityMessage(*(int*) (e + 4), -1, io_MessageFormatBuf, 1, 0x5fb, "_NACHRICHTEN_ZIGEUNER_06");
		}
	}
	e = txt_TextEntries[16826];
	offset = (unsigned long) io_MessageFormatBuf - (unsigned long) e;
	do {
		ch = *e;
		*(char*) ((unsigned long) e + offset) = ch;
		e++;
	} while (ch != 0);
	if (n > 1) {
		limit = n - 1;
		for (i = 0; i < 4; i++) {
			if (i >= limit) {
				break;
			}
			((void (*)(void*, int, ...)) io_FormatTextBuffer)(buf, 0x41bb, *(unsigned short*) arr[i]);
			strcat(io_MessageFormatBuf, buf);
		}
		found = 0;
		for (; i < 4; i++) {
			if (found) {
				break;
			}
			((void (*)(void*, int, ...)) io_FormatTextBuffer)(buf, 0x41bc, *(unsigned short*) arr[i]);
			strcat(io_MessageFormatBuf, buf);
			found = 1;
		}
		strcat(io_MessageFormatBuf, txt_TextEntries[16830]);
	}
	else {
		for (i = 0; i < 4; i++) {
			if (i >= 1) {
				break;
			}
			((void (*)(void*, int, ...)) io_FormatTextBuffer)(buf, 0x41bb, *(unsigned short*) arr[i]);
			strcat(io_MessageFormatBuf, buf);
		}
		strcat(io_MessageFormatBuf, txt_TextEntries[16829]);
	}
	he_PostEntityMessage(senderEntity->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5fb, "_NACHRICHTEN_ZIGEUNER_05");
}

/* ADDRESS: GOLDDETL 0x00597660 */
/* ADDRESS: GOLDDE 0x005a9690 */
void he_NotifyContractDefault(void* recipient, int entryName)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		((void (*)(void*, int, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x4154, entryName);
		he_PostEntityMessage(((ENTITY_SLOT*) recipient)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x005976b0 */
/* ADDRESS: GOLD 0x005a9830 */
/* ADDRESS: GOLDDE 0x005a96e0 */
void he_NotifyFriedhofEvent08(
	char* entity,
	ENTITY_SLOT* otherEntity,
	void* targetPtr,
	int actionKind,
	int amount,
	int bonus
)
{
	char t;

	t = ((ENTITY_SLOT*) entity)->entity_state.c;
	if (t == 6 || t == 7) {
		switch (main_GetLanguage()) {
		case 0:
		case 2:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x414e,
				otherEntity->entity_index.u16,
				(int) targetPtr,
				GRAVE_ACTION_NAME(actionKind),
				amount,
				bonus
			);
			break;
		case 1:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x414e,
				otherEntity->entity_index.u16,
				GRAVE_ACTION_NAME(actionKind),
				(int) targetPtr,
				amount,
				bonus
			);
			break;
		}
		he_PostEntityMessage(
			((ENTITY_SLOT*) entity)->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5fc,
			"_NACHRICHTEN_FRIEDHOF_08"
		);
	}
}

/* ADDRESS: GOLDDETL 0x00597750 */
/* ADDRESS: GOLDDE 0x005a9780 */
void he_NotifyContractBatch(void* recipient, int sourceName, int count, int total)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		((void (*)(void*, int, int, int, int, int))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x4151, sourceName, count, count != 1 ? 0x4153 : 0x4152, total);
		he_PostEntityMessage(((ENTITY_SLOT*) recipient)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x005977b0 */
/* ADDRESS: GOLD 0x005a9930 */
/* ADDRESS: GOLDDE 0x005a97e0 */
void he_NotifyFriedhofEvent0x414f(void* entity, void* otherEntity, int targetPtr, int actionKind, int amount, int bonus)
{
	char t;

	t = ((ENTITY_SLOT*) entity)->entity_state.c;
	if (t == 6 || t == 7) {
		switch (main_GetLanguage()) {
		case 0:
		case 2:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x414f,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				targetPtr,
				GRAVE_ACTION_NAME(actionKind),
				amount,
				bonus
			);
			break;
		case 1:
			io_FormatTextBuffer(
				io_MessageFormatBuf,
				0x414f,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				GRAVE_ACTION_NAME(actionKind),
				targetPtr,
				amount,
				bonus
			);
			break;
		}
		he_PostEntityMessage(((ENTITY_SLOT*) entity)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, GRAVE_LABEL);
	}
}

/* ADDRESS: GOLDDETL 0x00597850 */
/* ADDRESS: GOLDDE 0x005a9880 */
void he_NotifyStorageTransfer(void* entity, void* otherEntity, int count, int tableIndex)
{
	char t;

	t = *((char*) entity + 2);
	if (t == 6 || t == 7) {
		switch (main_GetLanguage()) {
		case 0:
		case 2:
			((void (*)(void*, int, int, int, int)) io_FormatTextBuffer)(
				io_MessageFormatBuf,
				0x4150,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				count,
				((int*) he_GraveSlotTextIds)[tableIndex]
			);
			break;
		case 1:
			((void (*)(void*, int, int, int, int)) io_FormatTextBuffer)(
				io_MessageFormatBuf,
				0x4150,
				((ENTITY_SLOT*) otherEntity)->entity_index.u16,
				((int*) he_GraveSlotTextIds)[tableIndex],
				count
			);
			break;
		}
		he_PostEntityMessage(((ENTITY_SLOT*) entity)->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fc, str_empty);
	}
}

/* ADDRESS: GOLDDETL 0x005978e0 */
/* ADDRESS: GOLDDE 0x005a9910 */
void he_NotifyHeimsuchung(void* subject, void* recipient, void* target)
{
	switch (main_GetLanguage()) {
	case 0:
	case 2:
		((void (*)(void*, int, int, int, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x409b,
			((unsigned short (*)(int)) gm_RandomMod)(3) + 0x409c,
			((ENTITY_SLOT*) subject)->entity_index.u16,
			target,
			((ENTITY_SLOT*) subject)->entity_index.u16
		);
		break;
	case 1:
		((void (*)(void*, int, int, int, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x409b,
			((unsigned short (*)(int)) gm_RandomMod)(3) + 0x409c,
			((ENTITY_SLOT*) subject)->entity_index.u16,
			(void*) ((ENTITY_SLOT*) subject)->entity_index.u16,
			(int) target
		);
		break;
	}
	he_PostEntityMessage(
		*(int*) ((char*) recipient + 4),
		-1,
		io_MessageFormatBuf,
		1,
		0x5fb,
		"_NACHRICHTEN_FRIEDHOF_11"
	);
}

char str_NACHRICHTEN_FRIEDHOF_12[] = "_NACHRICHTEN_FRIEDHOF_12";

/* ADDRESS: GOLDDETL 0x00597960 */
/* ADDRESS: GOLDDE 0x005a9990 */
void he_NotifyFriedhof12(ENTITY_SLOT* recipient)
{
	((void (*)(void*, int, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x40a8, (gm_RandomMod(3) & 0xffff) + 0x40a9);
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5fb, str_NACHRICHTEN_FRIEDHOF_12);
}

char str_NACHRICHTEN_FRIEDHOF_13[] = "_NACHRICHTEN_FRIEDHOF_13";

/* ADDRESS: GOLDDETL 0x005979b0 */
/* ADDRESS: GOLDDE 0x005a99e0 */
void he_NotifyFriedhof13(ENTITY_SLOT* recipient)
{
	((void (*)(void*, int, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x40ac, (gm_RandomMod(3) & 0xffff) + 0x40a9);
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5fb, str_NACHRICHTEN_FRIEDHOF_13);
}

/* ADDRESS: GOLDDETL 0x00597a00 */
/* ADDRESS: GOLDDE 0x005a9a30 */
void he_NotifyHauchDesVerfalls(ENTITY_SLOT* recipient, ENTITY_SLOT* entity, unsigned short* id, int includeDetails)
{
	((void (*)(char*, int, ...)) io_FormatTextBuffer)(
		io_MessageFormatBuf,
		0x40ad,
		0x40a3,
		entity->entity_index.u16,
		entity->home_building.s32,
		*id
	);
	if (includeDetails != 0) {
		((void (*)(char*, int, ...))
			 io_FormatTextBuffer)(g_774e80, 0x40ae, (entity->gender.u8 != 0 ? 0x230 : 0x20d) + entity->role_id.u8);
		strcat(io_MessageFormatBuf, g_774e80);
	}
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_FRIEDHOF_00);
}

/* ADDRESS: GOLDDETL 0x00597ac0 */
/* ADDRESS: GOLDDE 0x005a9af0 */
void he_ShowFriedhofMessage(ENTITY_SLOT* recipient, ENTITY_SLOT* a2, ENTITY_SLOT* a3)
{
	((void (*)(void*, int, int, int, int, int)) io_FormatTextBuffer)(
		io_MessageFormatBuf,
		0x40af,
		0x40a3,
		a2->entity_index.u16,
		a2->home_building.s32,
		a3->entity_index.u16
	);
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_FRIEDHOF_00);
}

/* ADDRESS: GOLDDETL 0x00597b20 */
/* ADDRESS: GOLDDE 0x005a9b50 */
void he_NotifyAlchemistEssence(ENTITY_SLOT* slot, ENTITY_SLOT* actor, OBJECT_INSTANCE* building, int essenceId)
{
	char t;

	t = slot->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, void*, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x4074,
			(char*) actor + 0x30,
			(char*) actor + 0x40,
			essenceId + 0x4172
		);
		he_MessageBoxQuickjump(
			slot->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5ec,
			*(int*) ((char*) actor->home_building.s32 + 1),
			building->entity_id.s32,
			0,
			"_NACHRICHTEN_DOMIZIL_03"
		);
	}
}

/* ADDRESS: GOLD 0x5a9d10 */
/* ADDRESS: GOLDDETL 0x00597b90 */
/* ADDRESS: GOLD 0x005a9d10 */
/* ADDRESS: GOLDDE 0x005a9bc0 */
void he_NotifyDomizil03(ENTITY_SLOT* recipient, ENTITY_SLOT* subject, OBJECT_INSTANCE* targetObj, int recipeId)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, void*, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x4075,
			(char*) subject + 0x30,
			(char*) subject + 0x40,
			2 * recipeId + 0x9a8
		);
		he_MessageBoxQuickjump(
			recipient->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5ec,
			*(int*) ((char*) subject->home_building.s32 + 1),
			targetObj->entity_id.s32,
			0,
			"_NACHRICHTEN_DOMIZIL_03"
		);
	}
}

/* ADDRESS: GOLD 0x5a9d80 */
/* ADDRESS: GOLDDETL 0x00597c00 */
/* ADDRESS: GOLD 0x005a9d80 */
/* ADDRESS: GOLDDE 0x005a9c30 */
void he_NotifyDomizil01(void* recipient, void* subject, void* targetObj, int recipeId)
{
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		((void (*)(void*, int, void*, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x4077,
			(char*) subject + 0x30,
			(char*) subject + 0x40,
			2 * recipeId + 0x9a8
		);
		he_MessageBoxQuickjump(
			((ENTITY_SLOT*) recipient)->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			0,
			0x5ec,
			*(int*) ((char*) ((ENTITY_SLOT*) subject)->home_building.s32 + 1),
			((OBJECT_INSTANCE*) targetObj)->entity_id.s32,
			0,
			"_NACHRICHTEN_DOMIZIL_01"
		);
	}
}

/* ADDRESS: GOLDDETL 0x00597c70 */
/* ADDRESS: GOLDDE 0x005a9ca0 */
void he_NotifyDomizilAccident(ENTITY_SLOT* entity, int actor, BUILDING_RECORD* building)
{
	char kind;

	kind = entity->entity_state.c;
	if (kind == 6 || kind == 7) {
		((void (*)(void*, int, void*, void*, void*))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x407a, (char*) actor + 0x30, (char*) actor + 0x40, building);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			1,
			0x5ec,
			building->entity_id.s32,
			-1,
			0,
			he_DomizilNotifyKey
		);
	}
}

/* ADDRESS: GOLDDETL 0x00597cd0 */
/* ADDRESS: GOLDDE 0x005a9d00 */
void he_NotifyDomizilEvent(ENTITY_SLOT* recipient, int subject, BUILDING_RECORD* building)
{
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, void*, void*))
			 io_FormatTextBuffer)(io_MessageFormatBuf, 0x407b, (char*) subject + 0x30, (char*) subject + 0x40);
		he_MessageBoxQuickjump(
			recipient->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			1,
			0x5ec,
			building->entity_id.s32,
			-1,
			0,
			he_DomizilNotifyKey
		);
	}
}

/* ADDRESS: GOLDDETL 0x00597d30 */
/* ADDRESS: GOLDDE 0x005a9d60 */
void he_NotifyAlchemistDiscovery(void* entity, void* actor, void* building, void* record)
{
	char kind;

	kind = *((char*) entity + 2);
	if (kind == 6 || kind == 7) {
		((void (*)(void*, int, void*, void*, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x407c,
			(char*) actor + 0x30,
			(char*) actor + 0x40,
			building,
			2 * *(unsigned short*) record + 0x9a8
		);
		he_MessageBoxQuickjump(
			((ENTITY_SLOT*) entity)->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			1,
			0x5ec,
			((BUILDING_RECORD*) building)->entity_id.s32,
			*(int*) ((char*) record + 2),
			0,
			he_DomizilNotifyKey
		);
	}
}

/* ADDRESS: GOLDDETL 0x00597da0 */
/* ADDRESS: GOLDDE 0x005a9dd0 */
void he_NotifyDomizilSkillGain(ENTITY_SLOT* entity, void* actor, BUILDING_RECORD* building, int index)
{
	char t;

	t = entity->entity_state.c;
	if (t == 6 || t == 7) {
		((void (*)(void*, int, void*, void*, int)) io_FormatTextBuffer)(
			io_MessageFormatBuf,
			0x407f,
			(char*) actor + 0x30,
			(char*) actor + 0x40,
			2 * index + 0x9a8
		);
		he_MessageBoxQuickjump(
			entity->entity_id.s32,
			-1,
			io_MessageFormatBuf,
			1,
			0x5ec,
			building->entity_id.s32,
			-1,
			0,
			he_DomizilNotifyKey
		);
	}
}

char str_NACHRICHTEN_DOMIZIL_12[] = "_NACHRICHTEN_DOMIZIL_12";

/* ADDRESS: GOLDDETL 0x00597e10 */
/* ADDRESS: GOLDDE 0x005a9e40 */
void he_NotifyDomizilStatus(void* recipient, void* subject, int variant)
{
	((void (*)(void*, int, void*, int)) io_FormatTextBuffer)(io_MessageFormatBuf, 0x4070, subject, variant + 0x4071);
	he_MessageBoxQuickjump(
		((ENTITY_SLOT*) recipient)->entity_id.s32,
		-1,
		io_MessageFormatBuf,
		1,
		0x5ec,
		((BUILDING_RECORD*) subject)->entity_id.s32,
		-1,
		0,
		str_NACHRICHTEN_DOMIZIL_12
	);
}
