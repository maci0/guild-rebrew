/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#pragma pack(2)
typedef struct {
	unsigned char kind;
	char pad1[1];
	int id;
	unsigned char active;
	unsigned char b7;
	unsigned short value;
	char pad10[0x1e - 0xa];
	float pos;
	char pad22[0x182 - 0x22];
	int flag;
	char pad186[0x21c - 0x186];
} ENTITY_UPDATE_SLOT;
#pragma pack()

void cm_StepCommandQueue(void);
void cm_BeginPacketFieldDelta(char* base, int entity_id);
int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char* src);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDTL 0x004ff0f0 */
/* ADDRESS: GOLDDETL 0x004eab00 */
/* ADDRESS: GOLDDE 0x004fc920 */
void gm_UpdateActiveEntities(void)
{
	unsigned char* kind;
	int i;
	int v;

	gm_QueuedCommandCount = 0;
	for (i = 0; i < 768; i++) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		kind = &((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].kind;
		if (*kind == 0x12) {
			v = 8;
			cm_BeginPacketFieldDelta((char*) kind - 2, ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].id);
			cm_AppendPacketFieldDelta(1, 1, 2, (char*) &v);
			cm_RequestChangeAttribute();
			++gm_QueuedCommandCount;
		}
	}
	for (i = 0; i < 768; i++) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if ((((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].kind < 10 ||
			 ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].kind == 0x14) &&
			((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].active != 0) {
			gm_AgeAndUpdateEntity((char*) &((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i] - 2);
			v = ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].value;
			if ((float) v == ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].pos - 1.0f &&
				((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].flag != 0) {
				if (((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].b7 == 0) {
					cm_SendSwapEntityModel(((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].id, "stallbursche_MANN");
				}
				else {
					cm_SendSwapEntityModel(((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].id, "magd_FRAU");
				}
				++gm_QueuedCommandCount;
			}
		}
	}
	gm_MaintainNpcPopulation();
	gm_QueuedCommandCount = 0;
}
