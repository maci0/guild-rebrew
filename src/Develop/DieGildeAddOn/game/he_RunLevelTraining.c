#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
#pragma pack(push, 1)

/* SIZE 0xe */
#pragma pack(pop)

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"

extern pos14_7f4c00 gm_GameTime;

int cm_GetCommandStatus(int id);
void he_FreeAction(char* t);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int gm_RandomMod(int n);
void cm_AppendPacketFieldValue(int, int, int, char*);
void cm_RequestChangeAttribute(void);
void cm_RequestSetEntityLevel(int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int cm_SendSetHE(int mode, char* e);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void he_RegisterApEvent(int, char*, int, int);

/* ADDRESS: GOLD 0x00549680 */
/* ADDRESS: GOLDTL 0x005516e0 */
/* ADDRESS: GOLDDETL 0x00537a90 */
/* ADDRESS: GOLDDE 0x00549430 */
void he_RunLevelTraining(char* t)
{
	char c;
	int a;
	int b;
	char buf[0x100];
	ENTITY_RECORD* e;
	ENTITY_SLOT* p;
	int h;

	if (((HE_ACTION_RECORD*) t)->action_state == -2 || ((HE_ACTION_RECORD*) t)->action_state == -1) {
		he_FreeAction(t);
		return;
	}
	if (t[0x78] & 4) {
		return;
	}
	if (((HE_ACTION_RECORD*) t)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) t)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) t)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) t)->action_state) {
	case 1:
		e = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		gm_GetJobTrainingAttributes(gm_MapEntityStatRange(*(unsigned char*) (t + 0xb0)), &a, &b);
		cm_BeginPacketFieldDelta((char*) e, e->entity_id);
		c = gm_RandomMod(0x10) + 0x10;
		cm_AppendPacketFieldValue(1, 1, a + 0x80, &c);
		c = gm_RandomMod(0x10) + 0x10;
		cm_AppendPacketFieldValue(1, 1, b + 0x80, &c);
		cm_RequestChangeAttribute();
		cm_RequestSetEntityLevel(e->entity_id, *(unsigned char*) (t + 0xb0));
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			cm_SendSetHE(-1, t);
			return;
		}
		io_FormatTextBuffer(buf, 0x1a9c, e->entity_index, (e->gender ? 0x18f : 0x130) + *(unsigned char*) (t + 0xb0));
		h = p->entity_id.s32;
		he_PostEntityMessage(h, h, buf, 0, 0x5f4, 0);
		*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
		cm_SendSetHE(-1, t);
		return;
	case 0:
		e = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) t)->house]);
		p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
		if (p == 0) {
			*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
			cm_SendSetHE(-1, t);
			return;
		}
		io_FormatTextBuffer(buf, 0x1a9b, e->entity_index);
		t[0xb8]++;
		((HE_ACTION_RECORD*) t)->f_56.s16 += 0x18;
		cm_SendSetHE((unsigned char) t[0xb8] >= 3, t);
		he_RegisterApEvent(p->entity_index.u16, buf, 0, -((HE_ACTION_RECORD*) t)->f_b4.s32);
		return;
	}
}
