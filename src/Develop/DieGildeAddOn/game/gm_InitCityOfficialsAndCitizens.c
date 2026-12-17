/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x8 */
typedef struct {
	char pad0[4];
	int owner;
} Figure;

extern char* gm_RichterKatholisch;
extern char* gm_RichterEvangelisch;
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

void rand(void);
unsigned short gm_RandomMod(int);
int gm_ConvertUnitsToAmount(int, char);

void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int cm_RequestAllocSpieler(int, int, int, short, int, char, int, int);
void cm_PollCommandQueue(void);
int cm_ExecCommand(void);
Figure* cm_GetCommandResult(int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_StepCommandQueue(void);
int cm_SendSellObjekt(int, int, int, int, char, int);

/* ADDRESS: GOLDDETL 0x004fc240 */
void gm_InitCityOfficialsAndCitizens(void)
{
	int flag;
	int money;
	int figures[16];
	int i;
	int catholic_judge_cmd;
	int evang_judge_cmd;

	rand();
	for (i = 0; i < 16; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type < 5) {
			money = gm_ConvertUnitsToAmount(gm_RandomMod(0x122) + 10, (*(char*) &gm_ActiveTownIndex));
			cm_BeginPacketFieldDelta(
				(char*) ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]),
				((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id
			);
			cm_AppendPacketFieldValue(4, 1, 0x1ac, &money);
			cm_RequestChangeAttribute();
		}
	}
	cm_BeginCommandSync();
	catholic_judge_cmd = cm_RequestAllocSpieler(0xc, -1, -1, 0x12, -1, 0, 0, 0);
	evang_judge_cmd = cm_RequestAllocSpieler(0xc, -1, -1, 0x12, -1, 0, 0, 0);
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	gm_RichterKatholisch = (char*) cm_GetCommandResult(catholic_judge_cmd);
	gm_RichterEvangelisch = (char*) cm_GetCommandResult(evang_judge_cmd);
	cm_BeginCommandSync();
	flag = 0;
	cm_BeginPacketFieldDelta(gm_RichterKatholisch, ((Figure*) gm_RichterKatholisch)->owner);
	cm_AppendPacketFieldDelta(1, 1, gm_RichterKatholisch - cm_PacketDeltaBase + 0xc, &flag);
	cm_RequestChangeAttribute();
	flag = 1;
	cm_BeginPacketFieldDelta(gm_RichterEvangelisch, ((Figure*) gm_RichterEvangelisch)->owner);
	cm_AppendPacketFieldDelta(1, 1, gm_RichterEvangelisch - cm_PacketDeltaBase + 0xc, &flag);
	cm_RequestChangeAttribute();
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_FlushCommandQueue();
		cm_PollCommandQueue();
		cm_ExecCommand();
	}
	cm_BeginCommandSync();
	for (i = 0; i < 8; i++) {
		figures[i] = cm_RequestAllocSpieler(0, -1, -1, gm_RandomMod(8) + 0x10, -1, (gm_RandomMod(3) + 4), 0, 0);
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
	cm_BeginCommandSync();
	for (i = 0; i < 8; i++) {
		figures[i] = cm_RequestAllocSpieler(0xb, -1, -1, gm_RandomMod(8) + 0x10, -1, 0, 0x13, 0);
		cm_SendSellObjekt(-2, -1, 0x154, 1, (*(char*) &gm_ActiveTownIndex), 0);
	}
	cm_EndCommandSync();
	while (cm_AreQueuedCommandsDone() == 0) {
		cm_StepCommandQueue();
	}
}
