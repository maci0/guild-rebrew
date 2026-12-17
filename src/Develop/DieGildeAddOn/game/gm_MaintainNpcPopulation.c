#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char g_slot_table[];
extern unsigned char gm_ActiveTownIndex;
extern char* cm_PacketDeltaBase;

int gm_RandomMod(int);
int gm_IsEntityOrphaned(unsigned char*);
float gm_ApplyEntityHealthDelta(unsigned short, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_CheckEntityAgeLimit(int);
void cm_BeginPacketFieldDelta(void*, int);
int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
int cm_GetCommandResult(int);
void cm_StepCommandQueue(void);
int gm_GetRangeStatId(int, int);
int gm_IsNpcEntityState(void*);

extern unsigned char g_entity_base[];
#define ADDR_85A0A0 ((int) g_entity_base)
#define ADDR_85A0A2 ((int) (g_entity_base + 2))
/* ADDRESS: GOLDTL 0x004ff8f0 */
/* ADDRESS: GOLDDETL 0x004eb300 */
void gm_MaintainNpcPopulation(void)
{
	unsigned short _mk_97 = 0xffff;
	ENTITY_SLOT* q;
	BOOL tmp;
	unsigned char* s;
	ENTITY_SLOT* p;
	unsigned char _mk_4;
	unsigned char* e;
	unsigned char fifteen;
	int active;
	int count;
	int top;
	int passes;
	int rnd2;
	DWORD handle;
	int val;
	int syncVal;
	int initFlag;
	_mk_4 = -1;

	count ^= count;
	top = 8;
	active = 0;
	s = g_slot_table;
	while ((int) s < ADDR_85A0A0) {
		if (*(short*) s != -1 && s[8]) {
			active++;
		}
		s += 0x21c;
	}
	while ((int) s < ADDR_85A0A0)
		;
	s = (unsigned char*) ((int) g_slot_table + 2);
	do {
		e = s - 2;
		if (*(short*) e == -1 || !e[8] || e[2] != 3) {
			goto cont2;
		}
		if (*(unsigned short*) (e + 10) < ((gm_RandomMod(4) & 0xffff) + 0x2c) && (float) active < 652.8f) {
			goto cont2;
		}
		else {
			if (!e[0x166] && !e[0x168] && !e[0x169] && gm_IsEntityOrphaned(e)) {
				val = (-(*(float*) (e + 0x1c) + 1.0f));
				gm_ApplyEntityHealthDelta(*(unsigned short*) e, val);
				active--;
			}
		cont2:
			s += 0x21c;
		}
	} while ((int) s < ADDR_85A0A2);
	fifteen = 0x0f;
	s = (unsigned char*) ((int) g_slot_table + 2);
	do {
		e = s - 2;
		if (*(short*) e == _mk_4 || e[8] <= 1) {
			goto cont3;
		}
		if ((float) active > 652.8f && e[2] == 8) {
			p = gm_LookupEntityRecordById(*(int*) (e + 0x60));
			q = gm_LookupEntityRecordById(*(int*) (e + 0x64));
			if ((!p || p->entity_state.u8 == fifteen) && (!q || (*q).entity_state.u8 == fifteen)) {
				if (gm_IsEntityOrphaned(e)) {
					val = (-(*(float*) (0x1c + e) + 1.0f));
					gm_ApplyEntityHealthDelta(*(unsigned short*) e, val);
					--active;
				}
				goto cont3;
			}
		}
		if (e[2] == 8 && !((int (*)(short)) gm_CheckEntityAgeLimit)(*(short*) e)) {
			p = gm_LookupEntityRecordById(*(int*) (e + 0x60));
			q = gm_LookupEntityRecordById(*(int*) (e + 0x64));
			if ((p && p->entity_state.u8 != fifteen) || (q && q->entity_state.u8 != fifteen)) {
				goto cont3;
			}
			syncVal = 3;
			initFlag = 2;
			cm_BeginPacketFieldDelta(e, *(int*) (e + 4));
			p = (ENTITY_SLOT*) (s - 2);
			cm_AppendCommandSyncField(1, 1, ((int) p - (int) cm_PacketDeltaBase + 2), &syncVal);
			if (e[0xd] < 2) {
				cm_AppendCommandSyncField(1, 1, ((int) p - (int) cm_PacketDeltaBase + 0xd), &initFlag);
			}
			cm_SendSetAttribute();
			cm_RequestTransferCurrencyNoKill(
				*(int*) (e + 4),
				-1,
				gm_ActiveTownIndex,
				((gm_RandomMod(0x800) & 0xffff) + 0x800) * initFlag * 0x20
			);
			count++;
			goto cont3;
		}
		if (gm_IsNpcEntityState(e)) {
			count++;
			if (*(int*) (e + 0x1f0)) {
				top++;
			}
		}
	cont3:
		s += 0x21c;
	} while ((int) s < ADDR_85A0A2);
	if (top < 6 && !(unsigned short) gm_RandomMod(4)) {
		handle = cm_RequestAllocSpieler(0x10, -1, -1, gm_RandomMod(4) + 0x10, -1, 0, 0, 0);
		while (handle != -1 && !cm_GetCommandStatus(handle)) {
			{
				register int _reg_61;
				cm_StepCommandQueue();
				cm_StepCommandQueue();
			}
		}
		if (cm_GetCommandStatus(handle) == 1) {
			count++;
			handle = cm_GetCommandResult(handle);
			val = ((((int (*)(unsigned char)) gm_RandomMod)(0x2000) & 0xffff) + 10000) * 0x40;
			cm_RequestTransferCurrencyNoKill(*(int*) (handle + 4), -1, gm_ActiveTownIndex, val);
			goto spawned;
		}
	}
spawned:
	if ((float) active <= 652.8f) {
		if (count < 0x1e) {
			val = (0x28 - count) / 2;
		}
		else if (count < 0x28) {
			val = (gm_RandomMod(2) & 0xffff) + 1;
		}
		else {
			val = 0;
		}
		while (val > 0) {
			handle = cm_RequestAllocSpieler(
				3,
				-1,
				-1,
				0x14,
				-1,
				gm_GetRangeStatId((gm_RandomMod(0xc) & 0xffff) + 1, (gm_RandomMod(2) & 0xffff) + 1),
				0,
				2
			);
			while (handle != -1 && !cm_GetCommandStatus(handle)) {
				cm_StepCommandQueue();
			}
			if (cm_GetCommandStatus(handle) == 1) {
				{
					register int _reg_73;
					syncVal = (gm_RandomMod(0xc) & 0xffff) + 10;
					handle = cm_GetCommandResult(handle);
				}
				passes = gm_RandomMod(0x400);
				cm_RequestTransferCurrencyNoKill(
					*(int*) (handle + 4),
					-1,
					gm_ActiveTownIndex,
					((passes & 0xffff) + 0x400) * 0x40
				);
				cm_BeginPacketFieldDelta(handle, *(int*) (handle + 4));
				cm_AppendCommandSyncField(1, 1, (handle - (int) cm_PacketDeltaBase + 0x167), &syncVal);
				cm_SendSetAttribute();
			}
			val--;
		}
	}
}
