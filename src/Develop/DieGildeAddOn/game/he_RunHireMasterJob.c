#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_NACHRICHTEN_HS_03[];
extern char str_dummy_EINGANG[];
/*
 * Kugel (ball) packet state machine, one step per frame.
 *
 * The state word lives at self+0x70. States below zero only unlink the
 * instance; state 0 arms state 1, state 1 sends the ball request when the
 * network slot is free and builds the local packet, state 2 waits for the
 * answer, moves the ball once, and then restarts the timer with a random
 * delay. The local packet buffer holds the map slot index at +0x27, the
 * source index at +0, the object handle at +1 and an id at +0x29.
 */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#pragma pack(push, 1)
typedef struct S55cc80Packet {
	unsigned char idx0;
	int handle;
	char pad05[0x22];
	unsigned short slot;
	unsigned short id;
	char pad2b[0x32];
	int kind;
} S55cc80Packet;
#pragma pack(pop)
#include "Develop/DieGildeAddOn/game/client_data.h"
extern int d2_BuildingUiRefreshNeeded;
int gm_CompareGameTime(char* first_time, char* second_time);
char* gm_StartFilteredEntitySearch(int, int, int);
float gm_GetHireWage(char*, int, int, int);
int gm_AccumulateTyped2(char*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void he_FreeAction(char*);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
char* cm_GetCommandResult(int);
void he_PostEntityMessage(int, int, char*, int, int, int);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
char* gm_QueryEntities(int, int, int, int);
int gm_RandomMod(int);
void gm_AddTime(char*, int, int, int);
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct S55cc80Proto {
	unsigned char bytes[0x24d];
} S55cc80Proto;
/* ADDRESS: GOLDTL 0x0055cc80 */
/* ADDRESS: GOLDDETL 0x00542e90 */
/* ADDRESS: GOLDDE 0x00554860 */
void he_RunHireMasterJob(char* self)
{
	char buf[0x400];
	S55cc80Packet* packet;
	unsigned short* answer;
	char* q;
	char* row;
	int state, started, count;
	int t;
	int src;
	BUILDING_PROTOTYPE* proto;
	unsigned char job;
#include "Develop/DieGildeAddOn/game/entity_record.h"
	state = ((HE_ACTION_RECORD*) self)->action_state;
	switch (state) {
	case 1:
		if (gm_CompareGameTime(self + 0x52, (char*) &gm_GameTime) >= 0) {
			return;
		}
		packet = (S55cc80Packet*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_10);
		if (packet == 0) {
			he_FreeAction(self);
			return;
		}
		row = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[packet->slot];
		t = gm_GetHireWage(row, packet->idx0, ((HE_ACTION_RECORD*) self)->f_ac.u8[0], -1);
		proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[packet->idx0];
		src = gm_AccumulateTyped2((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[packet->slot]);
		if (t > src) {
			io_FormatTextBuffer(buf, 0x1a41, (char*) packet);
			he_MessageBoxQuickjump(
				*(int*) ((unsigned long) &gm_EntityIdField + packet->slot * 0x21c),
				((HE_ACTION_RECORD*) self)->f_10,
				buf,
				0,
				0x5f2,
				packet->handle,
				((HE_ACTION_RECORD*) self)->f_b4.s32,
				0,
				0
			);
			he_FreeAction(self);
			return;
		}
		started = 0;
		{
			int* p;
			p = (int*) (self + 0xb0);
			for (; started < 1; started++, p++) {
				if (*p > 0) {
					q = (char*) cm_RequestAssignWorker(
						(char*) packet,
						1,
						0,
						((unsigned char*) proto)[0x223 + ((HE_ACTION_RECORD*) self)->f_ac.u8[0]]
					);
					((HE_ACTION_RECORD*) self)->f_b8 = (int) q;
					break;
				}
			}
		}
		if (started >= 1) {
			he_FreeAction(self);
			return;
		}
		state = ((HE_ACTION_RECORD*) self)->action_state;
	case 0:
		state++;
		((HE_ACTION_RECORD*) self)->action_state = state;
		return;
	case 2:
		if (cm_GetCommandStatus(((HE_ACTION_RECORD*) self)->f_b8) == 0) {
			return;
		}
		answer = (unsigned short*) cm_GetCommandResult(((HE_ACTION_RECORD*) self)->f_b8);
		if (answer == 0) {
			he_PostEntityMessage(
				*(int*) ((unsigned long) &gm_EntityIdField + (((HE_ACTION_RECORD*) self)->house) * 0x21c),
				-1,
				"Einwohnerlimit erreicht!",
				0,
				0x5f8,
				0
			);
			he_FreeAction(self);
			return;
		}
		d2_BuildingUiRefreshNeeded = 1;
		((HE_ACTION_RECORD*) self)->f_bc = *(int*) (answer + 2);
		packet = (S55cc80Packet*) gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) self)->f_10);
		if (packet == 0) {
			he_FreeAction(self);
			return;
		}
		proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[packet->idx0];
		q = cm_GetCommandResult(((HE_ACTION_RECORD*) self)->f_b8);
		job = ((unsigned char*) proto)[0x223 + ((HE_ACTION_RECORD*) self)->f_ac.u8[0]];
		*(unsigned char*) (q + 0x164) = job;
		*(unsigned char*) (q + 0x165) = 0;
		for (count = 0; count < 1; count++) {
			if (((int*) (self + 0xb0))[count] <= 0) {
				continue;
			}
			row = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[packet->slot];
			t = gm_GetHireWage(row, packet->idx0, ((HE_ACTION_RECORD*) self)->f_ac.u8[0], -1);
			((int*) (self + 0xb0))[count] = ((int*) (self + 0xb0))[count] - 1;
			if (*(unsigned char*) ((unsigned long) &gm_SlotTableKindView +
								   (((HE_ACTION_RECORD*) self)->house) * 0x21c) == 6 ||
				*(unsigned char*) ((unsigned long) &gm_SlotTableKindView +
								   (((HE_ACTION_RECORD*) self)->house) * 0x21c) == 7) {
				io_FormatTextBuffer(buf, 0x1bb1, t, (unsigned int) answer[0], (char*) packet);
				he_MessageBoxQuickjump(
					*(int*) ((unsigned long) &gm_EntityIdField + (((HE_ACTION_RECORD*) self)->house) * 0x21c),
					packet->handle,
					buf,
					0,
					0x5f2,
					packet->handle,
					((HE_ACTION_RECORD*) self)->f_b4.s32,
					0,
					(int) &str_NACHRICHTEN_HS_03
				);
			}
			cm_RequestTransferCurrencyNoKill(
				*(int*) (answer + 2),
				*(int*) ((unsigned long) &gm_EntityIdField + (((HE_ACTION_RECORD*) self)->house) * 0x21c),
				*&gm_ActiveTownIndex,
				t
			);
			break;
		}
		t = ((HE_ACTION_RECORD*) self)->f_b4.s32;
		if (t != 0) {
			if (t != -1) {
				goto send;
			}
			packet = (S55cc80Packet*) gm_QueryEntities(packet->kind, 1, 0, 0xfd);
		}
		else {
			packet = (S55cc80Packet*) gm_QueryEntities(packet->kind, 1, 0, packet->id);
		}
		if (packet != 0) {
			t = *(int*) ((char*) packet + 2);
		}
		else {
			t = -1;
		}
	send:
		cm_RequestChrMoveToUniverse(
			((HE_ACTION_RECORD*) self)->f_bc,
			((HE_ACTION_RECORD*) self)->f_10,
			t,
			(char*) &str_dummy_EINGANG
		);
		for (count = 0; count < 1; count++) {
			if (((int*) (self + 0xb0))[count] > 0) {
				break;
			}
		}
		if (count >= 1) {
			he_FreeAction(self);
			return;
		}
		gm_AddTime(self + 0x52, 0, (gm_RandomMod(10) & 0xffff) + 10, 0);
		((HE_ACTION_RECORD*) self)->action_state = 1;
		return;
	case -2:
	case -1:
		he_FreeAction(self);
		return;
	}
}
