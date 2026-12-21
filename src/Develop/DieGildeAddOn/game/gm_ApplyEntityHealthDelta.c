#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int h;
	unsigned char alive;
	char pad9;
	unsigned short age;
	char padc[4];
	float lo;
	char pad14[8];
	float hi;
	float span;
	int bonus;
	char pad28[0x21c - 0x28];
} HEALTH_DELTA_ENTITY_VIEW;

#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/client_types.h"

/* SIZE 0xe */

#include "Develop/client_types.h"
#if defined(REBREW_SERVERDE)
#define SIM_HEALTH_CLOCK (*(pos14_7f4c00*) &gm_CurrentYear)
#define SIM_HEALTH_SLOTS g_slot_table
#else
extern pos14_7f4c00 gm_GameTime;
#define SIM_HEALTH_CLOCK gm_GameTime
#define SIM_HEALTH_SLOTS gm_EntitySlotTable
#endif

int cm_AppendCommandSyncField(unsigned char type, unsigned char count, short id, char* data);
void cm_SendCopyEntityData(char* msg);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeFloat(int entity_id, int offset, float delta);

/* ADDRESS: GOLDTL 0x004ff210 */
/* ADDRESS: GOLDDETL 0x004eac20 */
/* ADDRESS: GOLDDE 0x004fca40 */
float gm_ApplyEntityHealthDelta(unsigned short id, int delta)
{
	char dead;
	float res;
	char msg[0xf8];
	HEALTH_DELTA_ENTITY_VIEW* e;

	e = &((HEALTH_DELTA_ENTITY_VIEW*) SIM_HEALTH_SLOTS)[id];
	if (e->id == 0xffff || e->kind == 10 || e->alive == 0) {
		return -1.0f;
	}
	if (e->kind != 0x14) {
		res = (e->age <= e->span ? (e->hi - e->lo) / e->span * e->age + e->lo : e->hi) + ((float) e->bonus + delta);
		res = (res > 0.0 ? res : 0.0);
		if (res <= 0.0) {
			dead = 0;
			cm_BeginPacketFieldDelta((char*) e, e->h);
			cm_AppendCommandSyncField(1, 1, ((char*) e - cm_PacketDeltaBase + 8), &dead);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = e->h;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = SIM_HEALTH_CLOCK;
			*(int*) (msg + 0x58) = e->h;
			cm_SendCopyEntityData(msg);
			return 0.0f;
		}
		cm_BeginPacketFieldDelta((char*) e, e->h);
		cm_AppendPacketFieldValue(4, 1, 0x24, &delta);
		cm_RequestChangeAttribute();
		return res;
	}
	{
		float d;

		d = delta;
		res = e->hi;
		res += d;
		if (res <= 0.0) {
			dead = 0;
			cm_BeginPacketFieldDelta((char*) e, e->h);
			cm_AppendCommandSyncField(1, 1, ((char*) e - cm_PacketDeltaBase + 8), &dead);
			cm_SendSetAttribute();
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x72;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = e->h;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			msg[0x36] = 2;
			*(pos14_7f4c00*) (msg + 0x28) = SIM_HEALTH_CLOCK;
			*(int*) (msg + 0x58) = e->h;
			cm_SendCopyEntityData(msg);
			return 0.0f;
		}
		cm_RequestChangeFloat(e->h, 0x1c, d);
		return res;
	}
}
