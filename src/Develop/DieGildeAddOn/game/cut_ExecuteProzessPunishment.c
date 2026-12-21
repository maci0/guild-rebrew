#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern unsigned char g_85a0a2[];
extern char gm_SlotTableKindView[];
#include "Develop/DieGildeAddOn/game/game_timestamp.h"

extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* gm_RichterKatholisch;
extern char* gm_RichterEvangelisch;
extern float flt_0_03;
extern char gm_EntityIdField[];

int gm_CalcPersonWealth(unsigned short);
int gm_RandomMod(int);
void gm_AddTime(GAME_TIMESTAMP*, int, int, int);
void cm_SendCopyEntityData(char*);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_EnqueueStagedPacket(void*);
int srv_GetEntityOfficeSlot(unsigned char*, void*, void*);
int amt_SendOfficeCommand(unsigned char, int, int, int, int);

/* ADDRESS: GOLDTL 0x004f6850 */
/* ADDRESS: GOLDDETL 0x004e2630 */
/* ADDRESS: GOLDDE 0x004f4460 */
void cut_ExecuteProzessPunishment(ENTITY_SLOT* entity, int action)
{
	char level;
	int n;
	char msg[0xf8];
	char b9[0x144];
	int id;
	char* p;
	char* pkt;
	int* list;

	n = gm_CalcPersonWealth(entity->entity_index.u16);

	switch (action) {
	case 0:
		msg[4] = 0x5c;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = 3;
		*(int*) (msg + 0x5c) = 1;
		cm_SendCopyEntityData(msg);
		return;
	case 1:
		msg[4] = 0x5b;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = ((float) n * flt_0_03);
		*(int*) (msg + 0x5c) = 1;
		cm_SendCopyEntityData(msg);
		return;
	case 2:
		msg[4] = 0x5c;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = 3;
		*(int*) (msg + 0x5c) = 3;
		cm_SendCopyEntityData(msg);
		return;
	case 3:
		msg[4] = 0x5b;
		msg[0x36] = 1;
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.u16 = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (msg + 0x28), 1, 0, 0);
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = entity->entity_id.s32;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		*(int*) (msg + 0x58) = ((float) n * flt_0_03);
		*(int*) (msg + 0x5c) = 4;
		cm_SendCopyEntityData(msg);
		return;
	case 4:
		cm_SendBlockCharacter(entity->entity_id.s32, 1, 0);
		return;
	case 5:
		amt_SendOfficeCommand(((char*) entity)[0x166], 0, 0, 4, 0xff);
		return;
	case 6:
		cm_SendBlockCharacter(entity->entity_id.s32, 2, 0);
		return;
	case 7:
		level = (((unsigned char*) entity)[0xd] > 2 ? 2 : 1);
		cm_BeginPacketFieldDelta(entity, entity->entity_id.s32);
		cm_AppendPacketFieldDelta(1, 1, 0xd, &level);
		cm_RequestChangeAttribute();
		return;
	case 8:
		cm_SendBlockCharacter(entity->entity_id.s32, 3, 0);
		return;
	case 9:
		cm_SendBlockCharacter(entity->entity_id.s32, 0xff, 1);
		pkt = b9 + 0x18;
		list = (int*) (pkt + 0x34);
		id = entity->entity_id.s32;
		list[0] = id;
		list[1] = *(int*) (gm_RichterKatholisch + 4);
		list[2] = *(int*) (gm_RichterEvangelisch + 4);
		n = 3;
		for (p = (char*) &gm_SlotTableKindView; n < 0x10 && (int) p < (int) &g_85a0a2; p += 0x21c) {
			if (id != *(int*) (p + 2) && (p[0] == 6 || p[0] == 7 || p[0] == 5)) {
				list[n] = *(int*) (p + 2);
				n++;
			}
		}
		pkt[0x30] = n;
		*(int*) (pkt + 0x0c) = *(int*) (gm_EntityIdField + (unsigned int) gm_LocalPlayerSlot * 0x21c);
		*(int*) (pkt + 0x14) = -1;
		*(int*) (pkt + 0x18) = gm_GameTime.a;
		*(int*) (pkt + 0x1c) = gm_GameTimeHour;
		*(int*) (pkt + 0x20) = gm_GameTimeSliceDword;
		*(unsigned short*) (pkt + 0x24) = gm_GameTimeTailWord;
		gm_AddTime((GAME_TIMESTAMP*) (pkt + 0x18), 0x18, 0, 0);
		/* packed packet fields: 2-byte hour override, then 4 zeroed bytes */
		*(unsigned short*) (pkt + 0x1c) = 10;
		*(int*) (pkt + 0x1e) = 0;
		pkt[0x08] = 5;
		pkt[0x7c] = gm_RandomMod(5);
		pkt[0x7d] = 0;
		pkt[0x26] = 0x22;
		if (((char*) entity)[2] == 6 || ((char*) entity)[2] == 7) {
			pkt[0x26] = 0xa2;
		}
		cm_EnqueueStagedPacket(pkt);
		if (srv_GetEntityOfficeSlot((unsigned char*) entity, b9 + 0x12c, b9) == 0) {
			return;
		}
		amt_SendOfficeCommand(*(int*) b9, 0, 0, 3, 0xff);
		return;
	default:
		return;
	}
}
