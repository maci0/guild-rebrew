#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern unsigned char g_slot_table[];
extern unsigned char gm_ActiveTownIndex;
extern int cm_PacketDeltaBase;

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

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4eb300: addresses read from its body (D18) */
#define ADDR_85A0A0 0x802140
#define ADDR_85A0A2 0x802142
#elif defined(REBREW_GOLD)
#define ADDR_85A0A0 0x7d5f80
#define ADDR_85A0A2 0x7d5f82
#else
#define ADDR_85A0A0 0x85a0a0
#define ADDR_85A0A2 0x85a0a2
#endif
/* ADDRESS: GOLDTL 0x004ff8f0 */
/* ADDRESS: GOLDDE 0x004eb300 */
void gm_MaintainNpcPopulation(void)
{
	ENTITY_SLOT* p;
	ENTITY_SLOT* q;
	unsigned char* s;
	unsigned char* e;
	int active;
	int count;
	int top;
	int passes;
	int rnd2;
	int handle;
	int val;
	int syncVal;
	int initFlag;
	unsigned char stateF;

	count = 0;
	top = 0;
	active = 0;
	s = g_slot_table;
	do {
		if (*(short*) s != -1 && s[8]) {
			active++;
		}
	} while ((int) (s += 0x21c) < ADDR_85A0A0);
	e = g_slot_table + 2;
	do {
		s = e - 2;
		if (*(short*) s == -1 || !s[8] || s[2] != 3) {
			continue;
		}
		if ((*(unsigned short*) (s + 10) < ((gm_RandomMod(4) & 0xffff) + 0x2c)) && (float) active < 652.8f) {
			continue;
		}
		if (!s[0x166] && !s[0x168] && !s[0x169] && gm_IsEntityOrphaned(s)) {
			handle = *(unsigned short*) s;
			val = (-(*(float*) (s + 0x1c) + 1.0f));
			gm_ApplyEntityHealthDelta(handle, val);
			active--;
		}
	} while ((int) (e += 0x21c) < ADDR_85A0A2);
	stateF = 15;
	e = g_slot_table + 2;
	do {
		p = (ENTITY_SLOT*) (e - 2);
		if (*(short*) p == -1 || ((unsigned char*) p)[8] <= 1) {
			continue;
		}
		if ((float) active > 652.8f) {
			if (((unsigned char*) p)[2] == 8) {
				s = (unsigned char*) gm_LookupEntityRecordById(*(int*) ((unsigned char*) p + 0x60));
				q = gm_LookupEntityRecordById(*(int*) ((unsigned char*) p + 0x64));
				if ((!s || ((ENTITY_SLOT*) s)->entity_state.u8 == stateF) && (!q || q->entity_state.u8 == stateF)) {
					if (gm_IsEntityOrphaned((unsigned char*) p)) {
						handle = *(unsigned short*) p;
						val = (-(*(float*) ((unsigned char*) p + 0x1c) + 1.0f));
						gm_ApplyEntityHealthDelta(handle, val);
						active--;
					}
					continue;
				}
			}
		}
		if (((unsigned char*) p)[2] == 8 && !((int (*)(short)) gm_CheckEntityAgeLimit)(*(short*) p)) {
			s = (unsigned char*) gm_LookupEntityRecordById(*(int*) ((unsigned char*) p + 0x60));
			q = gm_LookupEntityRecordById(*(int*) ((unsigned char*) p + 0x64));
			if ((s && ((ENTITY_SLOT*) s)->entity_state.u8 != stateF) || (q && q->entity_state.u8 != stateF)) {
				continue;
			}
			syncVal = 3;
			initFlag = 2;
			cm_BeginPacketFieldDelta(p, *(int*) ((unsigned char*) p + 4));
			s = e - 2;
			cm_AppendCommandSyncField(1, 1, ((int) s - cm_PacketDeltaBase + 2), &syncVal);
			if (s[13] < 2) {
				cm_AppendCommandSyncField(1, 1, ((int) s - cm_PacketDeltaBase + 0xd), &initFlag);
			}
			cm_SendSetAttribute();
			cm_RequestTransferCurrencyNoKill(
				*(int*) (s + 4),
				-1,
				gm_ActiveTownIndex,
				((gm_RandomMod(0x800) & 0xffff) + 0x800) * initFlag * 0x20
			);
			count++;
			continue;
		}
		if (gm_IsNpcEntityState(p)) {
			count++;
			if (*(int*) ((unsigned char*) p + 0x1f0)) {
				top++;
			}
		}
	} while ((int) (e += 0x21c) < ADDR_85A0A2);
	if (top < 6 && !(unsigned short) gm_RandomMod(4)) {
		handle = cm_RequestAllocSpieler(0x10, -1, -1, gm_RandomMod(4) + 0x10, -1, 0, 0, 0);
		if (handle != -1) {
			while (1) {
				if (cm_GetCommandStatus(handle)) {
					break;
				}
				cm_StepCommandQueue();
			}
		}
		if (cm_GetCommandStatus(handle) == 1) {
			count++;
			handle = cm_GetCommandResult(handle);
			val = ((gm_RandomMod(0x2000) & 0xffff) + 10000) * 0x40;
			cm_RequestTransferCurrencyNoKill(*(int*) (handle + 4), -1, gm_ActiveTownIndex, val);
		}
	}
	if (!((float) active > 652.8f)) {
		if (count < 0x1e) {
			val = (0x28 - count) / 2;
		}
		else if (count < 0x28) {
			val = (gm_RandomMod(2) & 0xffff) + 1;
		}
		else {
			val = 0;
		}
		for (count = val; count > 0; count--) {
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
			if (handle != -1) {
				while (1) {
					if (cm_GetCommandStatus(handle)) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(handle) == 1) {
				syncVal = (gm_RandomMod(0xc) & 0xffff) + 10;
				handle = cm_GetCommandResult(handle);
				passes = gm_RandomMod(0x400);
				val = ((passes & 0xffff) + 0x400) * 0x40;
				cm_RequestTransferCurrencyNoKill(*(int*) (handle + 4), -1, gm_ActiveTownIndex, val);
				cm_BeginPacketFieldDelta(handle, *(int*) (handle + 4));
				cm_AppendCommandSyncField(1, 1, (handle - cm_PacketDeltaBase + 0x167), &syncVal);
				cm_SendSetAttribute();
			}
		}
	}
}
