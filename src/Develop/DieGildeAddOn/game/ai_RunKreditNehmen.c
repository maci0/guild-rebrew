#include "Develop/DieGildeAddOn/game/spiel.h"



#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_record.h"







#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_23.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
extern char g_67eb48[];


void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
void __cdecl cm_RequestMoveCredits(int a, int b, char c, int n);
void __cdecl cm_SendCopyEntityData(char* msg);

void __cdecl cm_AppendPacketFieldValue(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);

/* ADDRESS: GOLDDE 0x0048d7e0 */
int __cdecl ai_RunKreditNehmen(char* actor, char* action, char* terms)
{
	BUILDING_RECORD* p1;
	char* p2;
	int v;
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	if (*action == 4 && *terms == 0x14) {
		gm_ResolveEntityById((void**) (&p1), 0, 0, *(int*) (action + 4));
		if (p1 != 0) {
			gm_ResolveEntityById((void**) (&p2), 0, 0, *(int*) (action + 8));
			memset(msg, 0, sizeof(msg));
			msg[4] = 0x23;
			msg_record->f_8.s32 = ((ENTITY_RECORD*)gm_EntitySlotTable)[p1->slot_index.u16].entity_id;
			msg_record->f_c = p1->entity_id.s32;
			msg_record->f_28 = (*(int*)&gm_GameTime);
			msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
			msg_record->f_30 = gm_GameTimeSliceDword;
			msg_record->f_34.s16 = gm_GameTimeTailWord;
			msg[0x36] = 0x12;
			((HE_MESSAGE_23*) msg)->f_58 = p1->entity_id.s32;
			((HE_MESSAGE_23*) msg)->f_5c = *(int*) (actor + 4);
			((HE_MESSAGE_23*) msg)->f_60 = *(int*) (terms + 4);
			((HE_MESSAGE_23*) msg)->f_64 = *(int*) (terms + 8);
			((HE_MESSAGE_23*) msg)->f_6c = *(int*) (terms + 0x10);
			v = *(int*) (terms + 4);
			cm_SendLogAction(g_67eb48);
			cm_RequestMoveCredits(*(int*) (actor + 4), p1->entity_id.s32, (*(char*)&gm_ActiveTownIndex), *(int*) (terms + 4));
			cm_SendCopyEntityData(msg);
			if (p2 != 0) {
				cm_BeginPacketFieldDelta(p2, ((BUILDING_RECORD*) p2)->entity_id.s32);
				cm_AppendPacketFieldValue(4, 1, p2 - cm_PacketDeltaBase + 0x39, &v);
				cm_RequestChangeAttribute();
			}
			cm_SendTraceEnd(g_67eb48);
		}
	}
	return 0;
}
