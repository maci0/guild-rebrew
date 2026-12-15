#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_GameTime[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char* cm_PacketDeltaBase;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_CompareGameTime(void*, void*);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
int gm_StartFilteredEntitySearch(int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, int, char*, int, int);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_AppendPacketFieldValue(int, int, int, void*);
void cm_RequestChangeAttribute(void);
int cm_RequestTransferCurrencyNoKill(int, int, char, int);
int ch_StartMovement(int, int, int, int, int, char*);
int cm_SendBlockCharacter(int, int, int);
int gm_GetEntityTableEntry(char*);
int cm_SendSetHE(int, void*);
void he_FreeAction(char*);
int he_fn_Handlung(void);
int he_StartHandlungSearch(int, int, int);
int gm_RandomMod(int);

#ifdef REBREW_GOLD
#define LOESEGELD_PAY_ACTION 0
#else
#define LOESEGELD_PAY_ACTION 2
#endif

/* ADDRESS: GOLD 0x00561760 */
/* ADDRESS: GOLDTL 0x00569a90 */
/* ADDRESS: GOLDDE 0x0054fad0 */
void gm_HandleLoesegeld(char* action)
{
	ENTITY_SLOT* v3;
	ENTITY_SLOT* v4;
	int v[3];
	char buf[0x200];
	int pkt;
	int entity;

	v3 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	v4 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (v3 != 0 && v4 != 0) {
		if (v3->entity_state.c != 6 && v3->entity_state.c != 7) {
			if (((HE_ACTION_RECORD*) action)->action_state == 0 || ((HE_ACTION_RECORD*) action)->action_state == 2) {
				if (gm_CompareGameTime(action + 0x52, (char*) &gm_GameTime) > 0) {
					return;
				}
				((HE_ACTION_RECORD*) action)->action_state = 2;
			}
		}
		switch (((HE_ACTION_RECORD*) action)->action_state) {
		case 0:
			d2_CreateActionPopupSlot(action, 0, 0, "locations\\diebesgilde\\Diebesgilde_Loesegeld_Msg", 0x5ec);
			d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
			io_AppendText((char*) (0x19cb), ((HE_ACTION_RECORD*) action)->f_b4.s32);
			(((HE_ACTION_RECORD*) action)->action_state)++;
			return;
		case 1:
			if (he_ActivePromptActorId != *(int*) (*(int*) (action + 0x74) + 8)) {
				return;
			}
			if (d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == LOESEGELD_PAY_ACTION) {
				v[2] = -1;
				pkt = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				io_FormatTextBuffer(
					buf,
					0x19d4,
					v3->entity_index.u16,
					((HE_ACTION_RECORD*) action)->f_b4.s32,
					v3->entity_index.u16
				);
				he_PostEntityMessage(v4->entity_id.s32, v4->entity_id.s32, (int) buf, 0, 0x5fa, 0);
				if (pkt != 0) {
					cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
					cm_AppendPacketFieldDelta(4, 1, (pkt - (int) cm_PacketDeltaBase) + 0x65, &v[2]);
					cm_RequestChangeAttribute();
				}
				cm_SendBlockCharacter(v3->entity_id.s32, -(int) v3->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(
					v4->entity_id.s32,
					v3->entity_id.s32,
					gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) action)->f_b4.s32
				);
				if (v3->character_instance.s32 != 0 && he_GetEntityHomeTarget((char*) v3, &v[1], &v[0], 0) != 0) {
					ch_StartMovement(v3->entity_id.s32, v[1], v[0], 0, 0, "L\xf6segeld");
				}
				if (pkt != 0) {
					entity = gm_GetEntityTableEntry((char*) v4);
					cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
					cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
					cm_RequestChangeAttribute();
					if (entity != 0) {
						*(int*) (entity + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
					}
					*(int*) (pkt + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				((HE_ACTION_RECORD*) action)->action_state = 3;
				goto done_case1;
			}
			if (d2_DialogButtonAction == 1) {
				pkt = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (pkt == 0) {
					break;
				}
				io_FormatTextBuffer(buf, 0x19d5, v3->entity_index.u16);
				entity = v4->entity_id.s32;
				he_MessageBoxQuickjump(entity, entity, buf, 0, 0x5f0, *(int*) (pkt + 1), -1, 0, 0);
			}
		done_case1:
			((HE_ACTION_RECORD*) action)->action_state = -1;
			return;
		case 2:
			if ((unsigned short) gm_RandomMod(100) > 0x14) {
				v[1] = -1;
				pkt = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (pkt == 0) {
					break;
				}
				io_FormatTextBuffer(
					buf,
					0x19d4,
					v3->entity_index.u16,
					((HE_ACTION_RECORD*) action)->f_b4.s32,
					v3->entity_index.u16
				);
				he_PostEntityMessage(v4->entity_id.s32, ((HE_ACTION_RECORD*) action)->f_10, (int) buf, 0, 0x5fa, 0);
				cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
				cm_AppendPacketFieldDelta(4, 1, (pkt - (int) cm_PacketDeltaBase) + 0x65, &v[1]);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(v3->entity_id.s32, -(int) v3->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(
					v4->entity_id.s32,
					v3->entity_id.s32,
					gm_ActiveTownIndex,
					((HE_ACTION_RECORD*) action)->f_b4.s32
				);
				if (v3->character_instance.s32 != 0 && he_GetEntityHomeTarget((char*) v3, &v[2], &v[0], 0) != 0) {
					ch_StartMovement(v3->entity_id.s32, v[2], v[0], 0, 0, "L\xf6segeld");
				}
				cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
				cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
				cm_RequestChangeAttribute();
				entity = gm_GetEntityTableEntry((char*) v4);
				if (entity != 0) {
					*(int*) (entity + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				*(int*) (pkt + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				((HE_ACTION_RECORD*) action)->action_state = 3;
				return;
			}
			io_FormatTextBuffer(buf, 0x19d5, v3->entity_index.u16);
			entity = v4->entity_id.s32;
			he_PostEntityMessage(entity, entity, (int) buf, 0, 0x5fb, 0);
			he_FreeAction(action);
			return;
		case 3:
			pkt = he_StartHandlungSearch(1, 0, 0x3d);
			if (pkt != 0) {
				while (*(int*) (pkt + 0xac) != ((HE_ACTION_RECORD*) action)->f_ac.s32) {
					pkt = he_fn_Handlung();
					if (pkt != 0) {
						continue;
					}
					he_FreeAction(action);
					return;
				}
				((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
			}
			break;
		case -2:
		case -1:
			break;
		default:
			return;
		}
	}
	he_FreeAction(action);
}
