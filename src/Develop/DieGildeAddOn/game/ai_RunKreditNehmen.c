#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_23.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
extern char str_AI_Kredit[];

void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestMoveCredits(int a, int b, char c, int n);
void cm_SendCopyEntityData(char* msg);

void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDDE 0x0048d7e0 */
int ai_RunKreditNehmen(char* actor, char* action, char* terms)
{
	BUILDING_RECORD* p1;
	char* p2;
	int v;
	char msg[0xf8];

	if (*action == 4 && *terms == 0x14) {
		gm_ResolveEntityById((void**) (&p1), 0, 0, *(int*) (action + 4));
		if (p1 != 0) {
			gm_ResolveEntityById((void**) (&p2), 0, 0, *(int*) (action + 8));
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x23;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((ENTITY_RECORD*) gm_EntitySlotTable)[p1->slot_index.u16].entity_id;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = p1->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
			msg[0x36] = 0x12;
			((HE_MESSAGE_23*) msg)->f_58 = p1->entity_id.s32;
			((HE_MESSAGE_23*) msg)->f_5c = *(int*) (actor + 4);
			((HE_MESSAGE_23*) msg)->f_60 = *(int*) (terms + 4);
			((HE_MESSAGE_23*) msg)->f_64 = *(int*) (terms + 8);
			((HE_MESSAGE_23*) msg)->f_6c = *(int*) (terms + 0x10);
			v = *(int*) (terms + 4);
			cm_SendLogAction(str_AI_Kredit);
			cm_RequestMoveCredits(
				*(int*) (actor + 4),
				p1->entity_id.s32,
				(*(char*) &gm_ActiveTownIndex),
				*(int*) (terms + 4)
			);
			cm_SendCopyEntityData(msg);
			if (p2 != 0) {
				cm_BeginPacketFieldDelta(p2, ((BUILDING_RECORD*) p2)->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, p2 - cm_PacketDeltaBase + 0x39, &v);
				cm_RequestChangeAttribute();
			}
			cm_SendTraceEnd(str_AI_Kredit);
		}
	}
	return 0;
}
