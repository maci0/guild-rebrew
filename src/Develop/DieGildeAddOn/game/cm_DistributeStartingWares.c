/* SIZE 0x85 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	char pad0[4];
	int id;
	char pad8[0x78];
	unsigned char skills[5];
} Figure;

extern int cm_StartingBonusChoices[];
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

unsigned short gm_RandomMod(int);
int cm_PollCommandQueue(void);
int cm_ExecCommand(void);
int cm_RequestAllocSpieler(int, int, int, short, int, int, int, int);
int gm_ConvertUnitsToAmount(int, unsigned char);
void cm_RequestMoveCredits(int, int, char, int);
int cm_GetCommandResult(int);

int cm_AppendCommandSyncField(unsigned char, unsigned char, short, char*);

/* ADDRESS: GOLD 0x0050e330 */
/* ADDRESS: GOLDTL 0x00511900 */
/* ADDRESS: GOLDDETL 0x004fc4a0 */
/* ADDRESS: GOLDDE 0x0050e330 */
void cm_DistributeStartingWares(int count, int size, int* faces)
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
		cm_RequestMoveCredits(
			-2,
			-1,
			(*(char*) &gm_ActiveTownIndex),
			gm_ConvertUnitsToAmount(price[cm_StartingBonusChoices[i]], (*(char*) &gm_ActiveTownIndex))
		);
		if (gm_BonusStartEnabled != 0) {
			cm_RequestMoveCredits(
				-2,
				-1,
				(*(char*) &gm_ActiveTownIndex),
				gm_ConvertUnitsToAmount(gm_RandomMod(5000) + 5000, (*(char*) &gm_ActiveTownIndex))
			);
		}
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	cm_BeginCommandSync();
	for (i = 0; i < count; i++) {
		p = (Figure*) cm_GetCommandResult(ids[i]);
		if (cm_StartingBonusChoices[i] != 2) {
			cm_BeginPacketFieldDelta((char*) p, p->id);
			for (j = 0; j < 5; j++) {
				unsigned char b;

				v = (p->skills[j] + bonus[cm_StartingBonusChoices[i]]);
				n = (252.0f < v ? 252.0f : v);
				b = n < 0 ? 0 : n;
				cm_AppendCommandSyncField(1, 1, (short) ((char*) &p->skills[j] - cm_PacketDeltaBase), &b);
			}
			cm_SendSetAttribute();
		}
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
}
