#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern int gm_QueuedCommandCount;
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

void __cdecl cm_StepCommandQueue(void);
void __cdecl cm_BeginPacketFieldDelta(char* base, int entity_id);
int __cdecl cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, char* src);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_SendSwapEntityModel(int entity_id, char* model_name);
void __cdecl gm_MaintainNpcPopulation(void);

/* ADDRESS: GOLDTL 0x004ff0f0 */
/* ADDRESS: GOLDDE 0x004eab00 */
void __cdecl gm_UpdateActiveEntities(void)
{
	ENTITY_UPDATE_SLOT* p;
	int i;
	int v;

	gm_QueuedCommandCount = 0;
	p = (ENTITY_UPDATE_SLOT*) gm_SlotTableKindView;
	do {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if (p->kind == 0x12) {
			v = 8;
			cm_BeginPacketFieldDelta((char*) p - 2, p->id);
			cm_AppendPacketFieldDelta(1, 1, 2, (char*) &v);
			cm_RequestChangeAttribute();
			++gm_QueuedCommandCount;
		}
		p++;
	} while ((int) p < (int) &gm_SlotTableKindView[768]);
	for (i = 0; i < 768; i++) {
		if (gm_QueuedCommandCount > 0x40) {
			cm_StepCommandQueue();
			gm_QueuedCommandCount = 0;
		}
		if ((((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].kind < 10
		        || ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].kind == 0x14)
		    && ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].active != 0) {
			gm_AgeAndUpdateEntity((char*) &((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i] - 2);
			v = ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].value;
			if ((float) v == ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].pos - 1.0f
			    && ((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].flag != 0) {
				if (((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].b7 == 0) {
					cm_SendSwapEntityModel(((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].id,
					    "stallbursche_MANN");
				}
				else {
					cm_SendSwapEntityModel(((ENTITY_UPDATE_SLOT*) gm_SlotTableKindView)[i].id,
					    "magd_FRAU");
				}
				++gm_QueuedCommandCount;
			}
		}
	}
	gm_MaintainNpcPopulation();
	gm_QueuedCommandCount = 0;
}
