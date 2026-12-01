


// SIZE 0x85
typedef struct {
	char pad0[4];
	int id;
	char pad8[0x78];
	unsigned char skills[5];
} Figure;

extern int g_7e1fa0[];
extern unsigned char gm_ActiveTownIndex;
extern int g_7747f8;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"

unsigned short __cdecl gm_RandomMod(int);
void __cdecl cm_BeginCommandSync(void);
void __cdecl cm_EndCommandSync(void);
int __cdecl cm_AreQueuedCommandsDone(void);
void __cdecl cm_PollCommandQueue(void);
void __cdecl ls_ID2Ptr(void);
int __cdecl cm_RequestAllocSpieler(int, int, int, short, int, int, int, int);
int __cdecl gm_ConvertUnitsToAmount(int, unsigned char);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
Figure* __cdecl cm_GetCommandResult(int);

int __cdecl cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
void __cdecl cm_SendSetAttribute(void);

/* ADDRESS: GOLDDE 0x004fc4a0 */
void __cdecl cm_DistributeStartingWares(int count, int size, int* faces)
{
	int face;
	int price[5];
	int bonus[5];
	int ids[8];
	int start;
	int step;
	int i;
	int j;
	int k;
	Figure* p;
	float v;
	int n;

	face = 0;
	start = gm_RandomMod(size);
	step = gm_RandomMod(2) != 0 ? 1 : 3;
	price[0] = 500;
	price[1] = 750;
	price[2] = 1000;
	price[3] = 20000;
	price[4] = 40000;
	bonus[0] = -31;
	bonus[1] = -21;
	bonus[2] = 0;
	bonus[3] = 42;
	bonus[4] = 84;
	cm_BeginCommandSync();
	for (i = 0; i < count; i++) {
		k = size;
		while (k != 0) {
			if (faces[start] != 0) {
				face = faces[start];
				faces[start] = 0;
				break;
			}
			k--;
			start = (step + start) % size;
		}
		ids[i] = cm_RequestAllocSpieler(5, -1, -1, 0x10, -1, face, 0, 2);
		cm_RequestMoveCredits(-2, -1, (*(char*)&gm_ActiveTownIndex), gm_ConvertUnitsToAmount(price[g_7e1fa0[i]], (*(char*)&gm_ActiveTownIndex)));
		if (g_7747f8 != 0) {
			cm_RequestMoveCredits(-2, -1, (*(char*)&gm_ActiveTownIndex), gm_ConvertUnitsToAmount(gm_RandomMod(5000) + 5000, (*(char*)&gm_ActiveTownIndex)));
		}
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		ls_ID2Ptr();
	}
	cm_BeginCommandSync();
	for (i = 0; i < count; i++) {
		p = cm_GetCommandResult(ids[i]);
		if (g_7e1fa0[i] != 2) {
			cm_BeginPacketFieldDelta((char*) p, p->id);
			for (j = 0; j < 5; j++) {
				unsigned char b;

				v = (float) (p->skills[j] + bonus[g_7e1fa0[i]]);
				n = (int) (252.0f < v ? 252.0f : v);
				b = n < 0 ? 0 : n;
				cm_AppendCommandSyncField(1, 1, (short) (&p->skills[j] - cm_PacketDeltaBase), &b);
			}
			cm_SendSetAttribute();
		}
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		ls_ID2Ptr();
	}
}
