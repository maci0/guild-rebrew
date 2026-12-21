#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/client_types.h"

#pragma pack(push, 1)
typedef struct {
	int x00;
	unsigned short x04;
	int x06;
	int x0a;
} SIM_CLOCK;
#pragma pack(pop)

extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int a1);
void gm_AddTime(SIM_CLOCK* clock, int arg2, int arg3, int arg4);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
int io_FormatTextBuffer(char* dst, int id, ...);
int he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);
void gm_TryRecordCrime(int a, int b, int c, int d, int e);

/* ADDRESS: GOLD 0x00543260 */
/* ADDRESS: GOLDTL 0x0054b150 */
/* ADDRESS: GOLDDETL 0x00531610 */
/* ADDRESS: GOLDDE 0x00543020 */
void he_StartAction0x2e(char* entity)
{
	char buf[0x200];
	ENTITY_SLOT* firstEntity;
	ENTITY_SLOT* secondEntity;
	char* p;
	int v4;

	firstEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->f_ac.s32);
	secondEntity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) entity)->f_b0);
	((HE_ACTION_RECORD*) entity)->pending_command_id = -1;
	if ((entity[0x78] & 2) == 0) {
		return;
	}
	if (firstEntity == 0 || secondEntity == 0) {
		*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
		cm_SendSetHE(-1, (unsigned char*) entity);
	}
	*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
	gm_AddTime((SIM_CLOCK*) (entity + 0x52), 0x30, 0, 0);
	cm_SendSetHE(0, (unsigned char*) entity);
	cm_RequestCopyEntityData(secondEntity->entity_id.s32, firstEntity->entity_id.s32, -0x14, 1);
	if (firstEntity->entity_state.c == 6 || firstEntity->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x175a, secondEntity->entity_index.u16, secondEntity->entity_index.u16);
		he_PostEntityMessage(firstEntity->entity_id.s32, -1, buf, 0, 0x5fb, (char*) &str_empty);
	}
	v4 = -1;
	p = secondEntity->current_building.p;
	if (p != 0) {
		v4 = ((BUILDING_RECORD*) p)->entity_id.s32;
	}
	else {
		p = firstEntity->current_building.p;
		if (p != 0) {
			v4 = ((BUILDING_RECORD*) p)->entity_id.s32;
		}
	}
	gm_TryRecordCrime(0x13, 1, ((HE_ACTION_RECORD*) entity)->f_b0, ((HE_ACTION_RECORD*) entity)->f_ac.s32, v4);
}
