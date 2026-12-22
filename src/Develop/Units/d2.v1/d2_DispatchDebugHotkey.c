#include <string.h>
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_04.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_06.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/client_types.h"
extern unsigned char io_LastKeyScancode;
extern char str_empty[];
extern char* d2_SelectedBuilding;
extern char* d2_SelectedPerson;
extern char gm_EntitySlotTable[];
extern pos14_7f4c00 gm_GameTime;
extern int gm_DebugCheatSlotIndex;
extern char* d2_VisitedBuilding;
extern unsigned char* d2_InteriorBuilding;
extern char* sv_SelectedBuilding;
extern unsigned char gm_ClientModeFlags;
extern int cut_CombatCutsceneLightingActive;
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

void ch_QueuePlayAnimation(char*, char*, int);
char* CreateAnimationEvent(char*, char*);
int ch_QueueStandUpAnimation(char*, char*);
void ch_SetBodyAttachment(char*, int, char*);
int gm_RandomMod(int);
void d3_DestroyObject(int);
void gm_SetMissionOverrideFlag(void);
void cm_SendCopyEntityData(void*);
int cm_RequestSysMessage(int, void*);
void cm_EnqueueStagedPacket(void*);
char* cm_GetCommandResult(int);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_StepCommandQueue(void);
extern char str_sitzend_aufstehen[];

/* The slot table fields the hotkeys touch. */
typedef struct HOTKEY_SLOT {
	unsigned short id;       /* +0x000 */
	unsigned char kind;      /* +0x002 */
	unsigned char pad_3;     /* +0x003 */
	int entity_id;           /* +0x004 */
	unsigned char f_8;       /* +0x008 */
	unsigned char f_9;       /* +0x009 */
	char pad_a[0x1a];        /* +0x00a */
	int f_24;                /* +0x024 */
	char pad_28[0x28];       /* +0x028 */
	unsigned short f_50;     /* +0x050 */
	char pad_52[0xa];        /* +0x052 */
	int f_5c;                /* +0x05c */
	char pad_60[0x106];      /* +0x060 */
	unsigned char f_166;     /* +0x166 */
	char pad_167[0x4a];      /* +0x167 */
	unsigned char f_1b1;     /* +0x1b1 */
	char pad_1b2[0x6a];      /* +0x1b2 */
} HOTKEY_SLOT;

#define SLOTS ((HOTKEY_SLOT*) gm_EntitySlotTable)

/* ADDRESS: GOLDTL 0x00535ec0 */
void d2_DispatchDebugHotkey(void)
{
	/* Slot, seat and action records are built in fixed char buffers and
	   written through byte offsets; the slot table stride is 0x21c. */
	char slot_buf[0x114];
	char seat_buf[0xf8];
	char act_buf[0xf8];

	switch (io_LastKeyScancode) {
	case 0x20: {
		int n;
		int i;

		memset(slot_buf, 0, sizeof(slot_buf));
		slot_buf[8] = 4;
		slot_buf[0x26] = 0x22;
		((CM_CUTSCENE_PACKET_04*) slot_buf)->f_14 = -1;
		slot_buf[0x30] = 2;
		((CM_CUTSCENE_PACKET_04*) slot_buf)->sender_entity_id = SLOTS[gm_LocalPlayerSlot].entity_id;
		((CM_CUTSCENE_PACKET_04*) slot_buf)->actor_entity_id = ((CM_CUTSCENE_PACKET_04*) slot_buf)->sender_entity_id;
		n = 1;
		for (i = 0; i < 768 && n < 2; i++) {
			if (SLOTS[i].id != 0xffff && SLOTS[i].f_166 != 0 && gm_LocalPlayerSlot != SLOTS[i].id) {
				((int*) (slot_buf + 0x34))[n] = SLOTS[i].entity_id;
				n++;
			}
		}
		slot_buf[0x7c] = 0;
		*(pos14_7f4c00*) (slot_buf + 0x18) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (slot_buf + 0x18), 0, 0x1e, 0);
		cm_EnqueueStagedPacket(slot_buf);
		return;
	}
	case 0x19:
		cm_RequestSetEntityLevel(SLOTS[gm_LocalPlayerSlot].entity_id, 1);
		return;
	case 0x22: {

		if (d2_SelectedPerson == 0) {
			return;
		}
		m_FreeTracked(*(void**) (d2_SelectedPerson + 0x184));
		*(int*) (d2_SelectedPerson + 0x184) = 0;
		return;
	}
	case 0x24:
		SLOTS[gm_LocalPlayerSlot].f_1b1 = 2;
		return;
	case 0x16:
		SLOTS[gm_DebugCheatSlotIndex].f_24 += gm_RandomMod(0x80) & 0xffff;
		return;
	case 0x30: {
		if (d2_SelectedBuilding == 0) {
			return;
		}
		act_buf[4] = 0x47;
		((HE_MESSAGE_HEADER*) act_buf)->f_c.s32 = -1;
		act_buf[0x36] = 2;
		((HE_MESSAGE_HEADER*) act_buf)->f_8.s32 = SLOTS[gm_LocalPlayerSlot].entity_id;
		*(pos14_7f4c00*) (act_buf + 0x28) = gm_GameTime;
		*(int*) (act_buf + 0x58) = SLOTS[*(unsigned short*) (d2_SelectedBuilding + 0x27)].entity_id;
		*(int*) (act_buf + 0x5c) = ((HE_MESSAGE_HEADER*) act_buf)->f_8.s32;
		*(unsigned short*) (act_buf + 0x62) = 0x1d76;
		*(unsigned short*) (act_buf + 0x60) = 0x1d6d;
		cm_SendCopyEntityData(act_buf);
		return;
	}
	case 0x23: {
		int me;
		int n;

		me = gm_LocalPlayerSlot;
		if (SLOTS[me].f_5c != -1) {
			return;
		}
		for (n = me + 1; n < 0xff; n++) {
			if (SLOTS[n].f_9 == 1 && SLOTS[n].kind != 0x0a && SLOTS[n].f_5c == -1) {
				SLOTS[n].kind = 8;
				SLOTS[n].f_5c = SLOTS[me].entity_id;
				SLOTS[n].f_50 = SLOTS[me].f_50;
				SLOTS[me].f_5c = SLOTS[n].entity_id;
				SLOTS[me].f_8 = 0;
				return;
			}
		}
		return;
	}
	case 0x17:
		gm_SetMissionOverrideFlag();
		return;
	case 0x11: {
		char* p;
		int n;
		int e;

		if (d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0) {
			return;
		}
		e = 0;
		if (d2_InteriorBuilding != 0) {
			e = (int) d2_InteriorBuilding;
		}
		else if (d2_VisitedBuilding != 0) {
			e = (int) d2_VisitedBuilding;
		}
		n = cm_SendAllocCharacter(0, *(int*) (e + 1), *(int*) (sv_SelectedBuilding + 2), 0, 4, 0, str_empty);
		if (cm_GetCommandStatus(n) == 0) {
			do {
				cm_StepCommandQueue();
			} while (cm_GetCommandStatus(n) == 0);
		}
		p = cm_GetCommandResult(n);
		if (*(char**) (p + 0x184) != 0) {
			*(unsigned short*) (*(char**) (p + 0x184) + 0x8c) |= 0x1000;
			ch_SetBodyAttachment(*(char**) (p + 0x184), 2, "ub_BIERKRUG");
			CreateAnimationEvent(*(char**) (p + 0x184), "sitzend/hinsetzen");
			ch_QueuePlayAnimation(*(char**) (p + 0x184), "sitzend/sitz_schreiben", 4);
		}
		return;
	}
	case 0x25: {
		if (d2_SelectedPerson == 0) {
			return;
		}
		memset(seat_buf, 0, sizeof(seat_buf));
		seat_buf[4] = 0x72;
		((HE_MESSAGE_HEADER*) seat_buf)->f_c.s32 = -1;
		seat_buf[0x36] = 2;
		((HE_MESSAGE_HEADER*) seat_buf)->f_8.s32 = SLOTS[gm_LocalPlayerSlot].entity_id;
		*(pos14_7f4c00*) (seat_buf + 0x28) = gm_GameTime;
		*(int*) (seat_buf + 0x58) = *(int*) (d2_SelectedPerson + 4);
		cm_SendCopyEntityData(seat_buf);
		return;
	}
	case 0x26:
		if (d2_SelectedBuilding == 0) {
			return;
		}
		d3_DestroyObject(*(int*) (d2_SelectedBuilding + 0x61));
		return;
	case 0x2e: {
		int n;

		if (cut_CombatCutsceneLightingActive != 0) {
			return;
		}
		memset(slot_buf, 0, sizeof(slot_buf));
		for (n = 1; n < 768; n++) {
			if (SLOTS[n].f_9 != SLOTS[gm_LocalPlayerSlot].f_9) {
				break;
			}
		}
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_c = SLOTS[gm_LocalPlayerSlot].entity_id;
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_34 = ((CM_CUTSCENE_PACKET_06*) slot_buf)->f_c;
		slot_buf[8] = 6;
		slot_buf[0x26] = 0x20;
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_14 = -1;
		slot_buf[0x30] = 2;
		((CM_CUTSCENE_PACKET_06*) slot_buf)->f_38 = SLOTS[n].entity_id;
		*(pos14_7f4c00*) (slot_buf + 0x18) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (slot_buf + 0x18), 0, 0x1e, 0);
		cm_EnqueueStagedPacket(slot_buf);
		return;
	}
	case 0x1e: {
		char* m;

		SLOTS[gm_LocalPlayerSlot].f_166 = SLOTS[gm_LocalPlayerSlot].f_166 ? 0 : 0xf;
		if (d2_SelectedPerson == 0) {
			return;
		}
		ch_CancelActionQueue(*(char**) (d2_SelectedPerson + 0x184));
		m = *(char**) (d2_SelectedPerson + 0x184);
		if (*(unsigned char*) (m + 0x8c) & 0x10) {
			ch_QueueStandUpAnimation(m, str_sitzend_aufstehen);
			return;
		}
		CreateAnimationEvent(m, "sitzend/hinsetzen");
		ch_QueuePlayAnimation(*(char**) (d2_SelectedPerson + 0x184), "sitzend/sitz_schreiben", 6);
		return;
	}
	case 0x1f: {
		if ((gm_ClientModeFlags & 4) == 0) {
			return;
		}
		memset(seat_buf, 0, 0x7c);
		((HE_MESSAGE_HEADER*) seat_buf)->f_0.s32 = -1;
		cm_RequestSysMessage(0x11, seat_buf);
		return;
	}
	default:
		return;
	}
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7e6068[17144];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7e6160[16896];
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_7ea360[38816];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7ea364[28];
unsigned char _dpad_7ea3bc[4];
unsigned char _dpad_7ea3c2[38398];
unsigned char _dpad_7f39c2[110];
unsigned char _dpad_7f3a38[36];
unsigned char _dpad_7f3a60[96];
unsigned char _dpad_7f3ae0[32];
#endif
