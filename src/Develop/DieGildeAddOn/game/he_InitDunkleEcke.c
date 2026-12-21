#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_Dunkle_Ecke[];

unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
char* he_StartHandlungSearch(int, int, int, ...);
char* he_fn_Handlung(void);

char* gm_QueryEntities(int, int, ...);

void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);
int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x0053d5d0 */
/* ADDRESS: GOLDDE 0x0054ef70 */
void he_InitDunkleEcke(char* u)
{
	char* e;
	BUILDING_RECORD* o;
	char* q;

	if (u[0x78] & 4) {
		return;
	}
	((HE_ACTION_RECORD*) u)->f_ac.s32 = -1;
	((HE_ACTION_RECORD*) u)->f_c4.s32 = gm_RandomMod(0x100);
	((HE_ACTION_RECORD*) u)->f_c8.s32 = ai_SmallCellSearchSteps[gm_RandomMod(0x10)];
	((HE_ACTION_RECORD*) u)->f_bc = gm_RandomMod(4) + 5;
	((HE_ACTION_RECORD*) u)->f_c0 = 0;
	((HE_ACTION_RECORD*) u)->f_b8 = -1;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	for (e = he_StartHandlungSearch(1, 0, 0x74); e != 0; e = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) e)->serial != ((HE_ACTION_RECORD*) u)->serial &&
			((HE_ACTION_RECORD*) e)->f_b0 == ((HE_ACTION_RECORD*) u)->f_b0) {
			break;
		}
	}
	if (e == 0) {
		gm_ResolveEntityById((void**) (&o), 0, 0, ((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0) {
			q = gm_QueryEntities(o->object_list_head.s32, 2, 6, 0, 0x12c);
			if (q != 0) {
				int t = gm_GameTime.a;

				cm_BeginPacketFieldDelta(q, ((OBJECT_INSTANCE*) q)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, q - cm_PacketDeltaBase + 0x28, &t);
				cm_RequestChangeAttribute();
				cm_SendLogAction(str_Dunkle_Ecke);
				((HE_ACTION_RECORD*) u)->f_ac.s32 =
					cm_SendAllocCharacter(0xe, o->entity_id.s32, -1, 0, 0, 0, "DunkleEcke");
				((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(0, u);
				cm_SendTraceEnd(str_Dunkle_Ecke);
				return;
			}
		}
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
}
