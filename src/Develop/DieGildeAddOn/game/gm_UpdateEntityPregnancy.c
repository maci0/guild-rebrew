#include <string.h>

#include "Develop/DieGildeAddOn/game/game_timestamp.h"


#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_07.h"
extern float flt_neg_0_5;
extern int gm_QueuedCommandCount;
extern float gm_PregnancyAgeWeights[];

char* __cdecl gm_LookupEntityRecordById(int);
float __cdecl gm_RandomFloat01(void);
void __cdecl cm_RequestChangeFloat(int, int, float);
void __cdecl gm_AddTime(void*, int, int, int);
unsigned short __cdecl gm_RandomMod(int);
int __cdecl cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
void __cdecl cm_StepCommandQueue(void);
int __cdecl cm_GetCommandResult(int);
void __cdecl cm_BeginPacketFieldDelta(int, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, void*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_EnqueueStagedPacket(void*);

/* ADDRESS: GOLDTL 0x004ff490 */
/* ADDRESS: GOLDDE 0x004eaea0 */
void __cdecl gm_UpdateEntityPregnancy(char* entity)
{
	ENTITY_SLOT* ent;
	char* other;
	char* p;
	ENTITY_SLOT* e;
	int id;
	int handle;
	int count;
	int i;
	int extra;
	GAME_TIMESTAMP t;

	char pkt[0x114];
	float f;

	if ((unsigned char) entity[2] >= 10) {
		return;
	}
	if (entity[8] == 0) {
		return;
	}
	if (entity[9] != 1) {
		return;
	}
	if ((unsigned char) entity[0x1b1] > 0) {
		return;
	}
	if ((*(unsigned int*) (entity + 0x1c8)) & 0x40000) {
		return;
	}

	ent = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(unsigned int*) (entity + 0x5c));
	if (*(float*) (entity + 0x7c) > 1.0f) {
		cm_RequestChangeFloat(*(unsigned int*) (entity + 4), 0x7c, gm_RandomFloat01() * -0.5f - *(float*) (entity + 0x7c));
		gm_QueuedCommandCount++;
		if (ent == 0) {
			return;
		}

		t = *(GAME_TIMESTAMP*) &gm_GameTime;
		extra = 2;
		gm_AddTime(&t, 8, 0, 0);

		other = 0;
		t.hour = gm_RandomMod(4) + 8;
		t.minute = 0;
		handle = *(int*) (entity + 0x170);
		if (handle != 0) {
			id = *(int*) (handle + 1);
		} else {
			id = -1;
		}
		if (ent->entity_state.c == 6 || ent->entity_state.c == 7) {
			count = 0;
			p = ((char *) ent) + 0x68;
			for (i = 0; i < 4; i++) {
				if (*(int*) p != -1) {
					count++;
				}
				p += 4;
			}
			if (count == 0) {
				extra = (unsigned char) ent->gender.c;
			}
			if (ent->current_building.s32 != 0) {
				id = *(int*) (ent->current_building.s32 + 1);
			} else if (handle != 0) {
				id = *(int*) (handle + 1);
			} else {
				id = -1;
			}
			other = ent;
		} else if (entity[2] == 6 || entity[2] == 7) {
			count = 0;
			p = entity + 0x68;
			for (i = 0; i < 4; i++) {
				if (*(int*) p != -1) {
					count++;
				}
				p += 4;
			}
			if (count == 0) {
				extra = (unsigned char) entity[9];
			}
			if (handle != 0) {
				id = *(int*) (handle + 1);
			} else if (ent->current_building.s32 != 0) {
				id = *(int*) (ent->current_building.s32 + 1);
			} else {
				id = -1;
			}
			other = entity;
		}

		id = cm_RequestAllocSpieler(8, ent->entity_id.s32, *(int*) (entity + 4), 0, id, 0, 0, extra);
		while (cm_GetCommandStatus(id) == 0) {
			cm_StepCommandQueue();
		}
		if (cm_GetCommandStatus(id) == 2) {
			return;
		}
		handle = cm_GetCommandResult(id);
		if (other != 0) {
			int mode;

			mode = 0x12;
			memset(pkt, 0, 0x114);
			id = ((ENTITY_SLOT*) other)->entity_id.s32;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_18 = t.unit_0;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_1c = *(int*) ((char*) &t + 4);
			((CM_CUTSCENE_PACKET_07*) pkt)->f_c = id;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_34 = id;
			id = *(int*) (handle + 4);
			((CM_CUTSCENE_PACKET_07*) pkt)->f_20 = *(int*) ((char*) &t + 8);
			pkt[8] = 7;
			pkt[0x26] = 0xa0;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_14 = -1;
			pkt[0x30] = 2;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_38 = id;
			((CM_CUTSCENE_PACKET_07*) pkt)->f_24.u16 = *(unsigned short*) ((char*) &t + 12);
			cm_BeginPacketFieldDelta(handle, id);
			cm_AppendPacketFieldDelta(1, 1, 2, &mode);
			cm_RequestChangeAttribute();
			cm_EnqueueStagedPacket(pkt);
			gm_QueuedCommandCount++;
			return;
		}
	}

	if (ent != 0 && ent->health.c != 0 && *(unsigned short*) (entity + 0xa) <= 0x26) {
		count = 0;
		for (i = 3, p = entity + 0x68; i < 8; i++, p += 4) {
			if (*(int*) p != -1) {
				e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) p);
				if (e->entity_state.c == 6 || e->entity_state.c == 7 || e->entity_state.c == 5) {
					return;
				}
				if (e->entity_state.c != 0xf) {
					count++;
				}
			}
		}
		if (count == 4) {
			return;
		}
		if (ent->entity_state.c == 6 || ent->entity_state.c == 7) {
			extra = 0;
			for (i = 3, p = ((char *) ent) + 0x68; i < 8; i++, p += 4) {
				if (*(int*) p != -1) {
					e = (ENTITY_SLOT*) gm_LookupEntityRecordById(*(int*) p);
					if (e->entity_state.c == 6 || e->entity_state.c == 7 || e->entity_state.c == 5) {
						return;
					}
					if (e->entity_state.c != 0xf) {
						extra++;
					}
				}
			}
			if (extra == 5) {
				return;
			}
		}
		f = (gm_RandomFloat01() + 1.0f) * gm_PregnancyAgeWeights[count];
		cm_RequestChangeFloat(*(unsigned int*) (entity + 4), 0x7c, f);
		gm_QueuedCommandCount++;
		return;
	}
}
