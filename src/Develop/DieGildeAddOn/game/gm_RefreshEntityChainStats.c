/* Per-tick refresh of the visible entity rows: sends the three slot amounts
 * and the averaged fill level, then updates the row's animation values. */

extern int gm_QueuedCommandCount;
extern unsigned char g_slot_table[2];
extern int cm_PacketDeltaBase;
extern double g_6629c8;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#if defined(REBREW_GOLD)
#define g_6640f0 (*(double*) 0x5ece68)
#else
extern double g_6640f0;
#endif

int __cdecl gm_CalcPersonWealth(unsigned short);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_StepCommandQueue(void);
void __cdecl cm_RequestChangeFloat(int, int, float);
void __cdecl cm_BeginSecondaryPacketDelta(int*);
void __cdecl cm_SendChangeDesire(void);

/* ADDRESS: GOLD 0x004faa00 */
/* ADDRESS: GOLDTL 0x004fd0a0 */
/* ADDRESS: GOLDDE 0x004e8bd0 */
void __cdecl gm_RefreshEntityChainStats(void)
{
	short flag;
	int n;
	int total;
	int count;
	int v;
	int r;
	int i;
	/* Unaligned 8-byte temp: the native body stores the ratio as a qword at
	 * [esp+0x24] without a /Oy frame, so it cannot be a plain `double` local. */
	float dmem[2];
	float inv;

	char* e;

	gm_FindRichestEntity(&flag, &n);
	gm_QueuedCommandCount = 0;
	for (e = (char*) g_slot_table; (int) e < (int) g_slot_table + 0x65400; e += 0x21c) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if (*(short*) e == -1) {
			continue;
		}
		if (*(unsigned char*) (e + 2) >= 0xa) {
			continue;
		}
		if (*(unsigned char*) (e + 8) <= 0) {
			continue;
		}
		total = 0;
		count = 0;
		r = gm_CalcPersonWealth(*(unsigned short*) e);
		cm_BeginPacketFieldDelta(e, *(int*) (e + 4));
		for (i = 0; i < 3; i++) {
			v = *(int*) (e + 0x1d8 + i * 4);
			total += v;
			count += v != 0;
			cm_AppendPacketFieldDelta(4, 1, (int) e + 0x1d4 + i * 4 - cm_PacketDeltaBase, &v);
		}
		count = (r + total) / (count + 1);
		cm_AppendPacketFieldDelta(4, 1, ((int) e - cm_PacketDeltaBase) + 0x1e0, &r);
		*(double*) dmem = (double) count / (double) r;
		if (!(*(double*) dmem < g_6629c8)) {
			*(double*) dmem = 1.0;
		}
		inv = 1.0f - (float) r / (float) n;
		cm_RequestChangeAttribute();
		gm_QueuedCommandCount++;
		cm_RequestChangeFloat(*(int*) (e + 4), 0x1e4, -(*(float*) (e + 0x1e4) - (*(double*) dmem + inv) * 0.5));
		inv = (float) (-(*(float*) (e + 0xb4) - g_6640f0 * *(float*) (e + 0xb4)));
		cm_BeginSecondaryPacketDelta((int*) e);
		cm_AppendDesireDelta(3, inv);
		cm_SendChangeDesire();
		gm_QueuedCommandCount++;
	}
	gm_QueuedCommandCount = 0;
}
