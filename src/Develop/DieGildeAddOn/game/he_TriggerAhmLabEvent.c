#include <string.h>
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char* lpGebaeudePROT;
extern float g_6629d0;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
extern float flt_0_05;

unsigned short __cdecl gm_RandomMod(int range);
float __cdecl gm_RandomFloat01(void);
void* __cdecl gm_QueryEntities(int container_id, int arg_count, ...);
void __cdecl cm_AppendPacketFieldDelta(int a, int b, int offset, void* value);
void __cdecl cm_AppendPacketFieldValue(int a, int b, int offset, void* value);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl ahm_RequestSetMatchingSlotValue(int city, int id, float value);
void __cdecl gm_IncreaseEntityStat(int a, unsigned short b);
void __cdecl he_NotifyDomizilAccident(char* slot, int a, char* object);
void __cdecl he_NotifyDomizilEvent(char* slot, int a, char* object);
void __cdecl he_NotifyDomizilSkillGain(char* slot, int a, char* object, int id);

/* ADDRESS: GOLDTL 0x00576750 */
/* ADDRESS: GOLDDE 0x0055c680 */
void __cdecl he_TriggerAhmLabEvent(int city, char* owner, char* object, int mode)
{
	int flags[5];
	void* found[3];
	int selected;
	int vertices;
	char* record;
	int value;
	int index;
	int i;
	char byte;

	selected = 0;
	record = (char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[((BUILDING_RECORD*) object)->type.u8];
	if (((char)(((BUILDING_PROTOTYPE*)record)->category)) != 0x1e) {
		return;
	}
	memset(flags, 0, sizeof flags);
	flags[3] = 1;
	if (((BUILDING_RECORD*) object)->f_5c.s8 > 0xa) {
		flags[2] = 1;
	}
	vertices = ((BUILDING_RECORD*) object)->f_65.s32;
	if (mode != 2) {
		for (i = 0; i < 6; i++) {
			if (*(int*) (vertices + 0xc + i * 8) != 0
			    && *(float*) (vertices + 0x10 + i * 8) > g_6629d0) {
				flags[4] = 1;
				break;
			}
		}
	}
	found[0] = gm_QueryEntities(((BUILDING_RECORD*) object)->f_5d.s32, 2, 6, 0, 0x24b);
	if (found[0] != 0 && *(int*) ((char*) found[0] + 0x1c) == 0) {
		flags[1] = 1;
	}
	found[1] = gm_QueryEntities(((BUILDING_RECORD*) object)->f_5d.s32, 2, 6, 0, 0x256);
	if (found[1] != 0 && *(int*) ((char*) found[1] + 0x1c) == 0) {
		flags[1] = 1;
	}
	found[2] = gm_QueryEntities(((BUILDING_RECORD*) object)->f_5d.s32, 2, 6, 0, 0x266);
	if (found[2] != 0 && *(int*) ((char*) found[2] + 0x1c) == 0) {
		flags[1] = 1;
	}
	value = (gm_RandomMod(4) & 0xffff) + 1;
	for (i = 5; i != 0; i--) {
		if (value != 0 && flags[value] != 0) {
			selected = value;
			break;
		}
		value = (value + 1) % 5;
	}
	switch (selected) {
	case 1:
		index = gm_RandomMod(3) & 0xffff;
		for (i = 3; i != 0; i--) {
			if (found[index] != 0 && *(int*) ((char*) found[index] + 0x1c) == 0) {
				int one;
				int amount;

				one = 1;
				amount = (gm_RandomMod(4) & 0xffff) + 3;
				cm_BeginPacketFieldDelta(found[index], *(int*) ((char*) found[index] + 2));
				cm_AppendPacketFieldDelta(4, 1, 0x1c, &one);
				cm_AppendPacketFieldDelta(4, 1, 0x20, &amount);
				cm_RequestChangeAttribute();
				he_NotifyAlchemistDiscovery((char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable),
				    city, object, found[index]);
				break;
			}
			index = (index + 1) % 3;
		}
		break;
	case 2:
		if (((char)(((BUILDING_PROTOTYPE*)record)->level)) == 3) {
			byte = (0xfc - gm_RandomMod(3));
		}
		else if (((char)(((BUILDING_PROTOTYPE*)record)->level)) == 2) {
			byte = (0xfa - gm_RandomMod(3));
		}
		else {
			byte = (0xf8 - gm_RandomMod(3));
		}
		cm_BeginPacketFieldDelta(object, ((BUILDING_RECORD*) object)->entity_id.s32);
		cm_AppendPacketFieldValue(1, 1, 0x5c, &byte);
		cm_RequestChangeAttribute();
		he_NotifyDomizilAccident((char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable),
		    city, object);
		break;
	case 3:
		gm_IncreaseEntityStat(city, gm_RandomMod(3) + 1);
		he_NotifyDomizilEvent((char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable),
		    city, object);
		break;
	case 4:
		index = gm_RandomMod(6) & 0xffff;
		for (i = 6; i != 0; i--) {
			if (*(int*) (vertices + 0xc + index * 8) != 0
			    && *(float*) (vertices + 0x10 + index * 8) > g_6629d0) {
				float f;

				f = *(float*) (vertices + 0x10 + index * 8)
				    - (gm_RandomFloat01() * 0.1f + flt_0_05);
				ahm_RequestSetMatchingSlotValue(city, *(int*) (vertices + 0xc + index * 8), f);
				he_NotifyDomizilSkillGain((char*) (((BUILDING_RECORD*) object)->slot_index.u16 * 0x21c + (int) &gm_EntitySlotTable),
				    city, object, *(int*) (vertices + 0xc + index * 8));
				break;
			}
			index = (index + 1) % 6;
		}
		break;
	default:
		return;
	}
	((HE_ACTION_RECORD*) owner)->f_ac.s32 = selected;
}
