#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_EntitySlotTable[];
extern char g_6a69c8[];
extern char* cm_PacketDeltaBase;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/he_action.h"

int __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl d2_ShowModalMessageBox(char*, int);
int __cdecl d2_CheckActionBlocker(char*, int);
float __cdecl gm_GetEntitySkill(char*, int);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
int __cdecl cm_AppendPacketFieldDelta(int, int, int, int*);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_RequestModifyHealth(int, int);
void __cdecl cm_SendBlockCharacter(int, int, int);
int __cdecl ch_StartMovement(int, int, int, char*, int, char*);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void __cdecl d3_EndCameraAndUiMode(void);
float __cdecl gm_RandomFloat01(void);

/* ADDRESS: GOLD 0x005a5a60 */
/* ADDRESS: GOLDTL 0x005aee90 */
/* ADDRESS: GOLDDE 0x00593890 */
void __cdecl d2_AttemptThiefRescue(char* rec)
{
	char text[0x400];
	char line[0x400];
	float f;
	int a;
	int b;
	ENTITY_SLOT* ent;
	ENTITY_SLOT* ent2;
	HE_ACTION_RECORD* act;

	ent = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 540);
	ent2 = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable
	    + (unsigned int) *(unsigned short*) (rec + 0x27) * 540);
	d2_SetOverlayAnimation(0, 0);
	io_FormatTextBuffer(text, 0x3fea, ent->f_1b1.u8 * 2);
	if (d2_ShowModalMessageBox(text, 0x11) == 0) {
		goto done;
	}
	if (d2_CheckActionBlocker((char *) ent, ent->f_1b1.u8 * 2) == 0) {
		goto done;
	}
	f = gm_GetEntitySkill((char *) ent, 4);
	f = gm_GetEntitySkill((char *) ent, 3) + f;
	f = gm_GetEntitySkill((char *) ent, 2) + f;
	f = f * 0.2f + 0.15f;
	cm_RequestModifyHealth(ent->entity_id.s32, -(int) ent->f_1b1.u8 * 2);
	if (gm_RandomFloat01() < f) {
		int flags = -1;

		cm_BeginPacketFieldDelta(rec, *(int*) (rec + 1));
		cm_AppendPacketFieldDelta(4, 1, (int) (rec - cm_PacketDeltaBase) + 0x65, &flags);
		cm_RequestChangeAttribute();
		cm_SendBlockCharacter(ent->entity_id.s32, -(int) ent->f_1b1.u8, 0);
		if (ent->f_184.s32 != 0) {
			if (he_GetEntityHomeTarget((char *) ent, &a, &b, 0) != 0) {
				ch_StartMovement(ent->entity_id.s32, a, b, 0, 0,
				    (char*) &g_6a69c8);
			}
		}
		act = he_StartHandlungSearch(1, 0, 0x3d);
		while (act != 0) {
			if (act->f_b0 == *(int*) (rec + 1)
			    && ent->entity_id.s32 == act->f_ac.s32) {
				break;
			}
			act = he_fn_Handlung();
		}
		if (act != 0) {
			act->f_84 = cm_SendSetHE(-1, (char *) act);
		}
		io_FormatTextBuffer(line, 0x3feb);
		he_PostEntityMessage(ent->entity_id.s32, -1, line, 0, 0x5f3, 0);
		io_FormatTextBuffer(line, 0x3fed, ent->entity_index.u16);
		he_PostEntityMessage(ent2->entity_id.s32, -1, line, 0, 0x5f3, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	io_FormatTextBuffer(text, 0x3fec);
	he_PostEntityMessage(ent->entity_id.s32, -1, text, 0, 0x5f3, 0);
	io_FormatTextBuffer(text, 0x3fee, ent->entity_index.u16);
	he_PostEntityMessage(ent2->entity_id.s32, -1, text, 0, 0x5f3, 0);
done:
	d3_EndCameraAndUiMode();
}
