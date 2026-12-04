#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char g_7f4c00[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
extern int cm_PacketDeltaBase;
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_CompareGameTime(void*, void*);
int __cdecl d2_CreateActionPopupSlot(char*, int, int, char*, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, int, char*, int, int);
void __cdecl he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void __cdecl cm_BeginPacketFieldDelta(char*, int);
void __cdecl cm_AppendPacketFieldDelta(int, int, int, void*);
void __cdecl cm_AppendPacketFieldValue(int, int, int, void*);
void __cdecl cm_RequestChangeAttribute(void);
int __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
int __cdecl ch_StartMovement(int, int, int, int, int, char*);
int __cdecl cm_SendBlockCharacter(int, int, int);
int __cdecl gm_GetEntityTableEntry(char*);
int __cdecl cm_SendSetHE(int, void*);
void __cdecl he_FreeAction(char*);
int __cdecl he_fn_Handlung(void);
int __cdecl he_StartHandlungSearch(int, int, int);
int __cdecl gm_RandomMod(int);

#ifdef REBREW_GOLD
#define LOESEGELD_PAY_ACTION 0
#else
#define LOESEGELD_PAY_ACTION 2
#endif

/* ADDRESS: GOLDTL 0x00569a90 */
/* ADDRESS: GOLDDE 0x0054fad0 */
void __cdecl gm_HandleLoesegeld(char* action)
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
			if (((HE_ACTION_RECORD*) action)->f_70 == 0 || ((HE_ACTION_RECORD*) action)->f_70 == 2) {
				if (gm_CompareGameTime(action + 0x52, (char*) &g_7f4c00) > 0)
					return;
				((HE_ACTION_RECORD*) action)->f_70 = 2;
			}
		}
		switch (((HE_ACTION_RECORD*) action)->f_70) {
		case 0:
			d2_CreateActionPopupSlot(action, 0, 0, "locations\\diebesgilde\\Diebesgilde_Loesegeld_Msg", 0x5ec);
			d2_SetForm(*(int*) (*(int*) (action + 0x74) + 8), 0);
			io_AppendText((char*) (0x19cb), ((HE_ACTION_RECORD*) action)->f_b4.s32);
			(((HE_ACTION_RECORD*) action)->f_70)++;
			return;
		case 1:
			if (g_100f884 != *(int*) (*(int*) (action + 0x74) + 8))
				return;
			if (d2_DialogButtonAction == -1)
				return;
			if (d2_DialogButtonAction == LOESEGELD_PAY_ACTION) {
				v[2] = -1;
				pkt = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				io_FormatTextBuffer(buf, 0x19d4, v3->entity_index.u16,
				    ((HE_ACTION_RECORD*) action)->f_b4.s32, v3->entity_index.u16);
				he_PostEntityMessage(v4->entity_id.s32, v4->entity_id.s32,
				    buf, 0, 0x5fa, 0);
				if (pkt != 0) {
					cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
					cm_AppendPacketFieldDelta(4, 1,
					    (pkt - cm_PacketDeltaBase) + 0x65, &v[2]);
					cm_RequestChangeAttribute();
				}
				cm_SendBlockCharacter(v3->entity_id.s32,
				    -(int) v3->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(v4->entity_id.s32, v3->entity_id.s32,
				    gm_ActiveTownIndex, ((HE_ACTION_RECORD*) action)->f_b4.s32);
				if (v3->f_184.s32 != 0
				    && he_GetEntityHomeTarget((unsigned short *) v3, &v[1], &v[0], 0) != 0)
					ch_StartMovement(v3->entity_id.s32, v[1], v[0], 0, 0,
					    "L\xf6segeld");
				if (pkt != 0) {
					entity = gm_GetEntityTableEntry((char*) v4);
					cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
					cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
					cm_RequestChangeAttribute();
					if (entity != 0)
						*(int*) (entity + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
					*(int*) (pkt + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				}
				((HE_ACTION_RECORD*) action)->f_70 = 3;
				goto done_case1;
			}
			if (d2_DialogButtonAction == 1) {
				pkt = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (pkt == 0)
					break;
				io_FormatTextBuffer(buf, 0x19d5, v3->entity_index.u16);
				entity = v4->entity_id.s32;
				he_MessageBoxQuickjump(entity, entity, buf, 0, 0x5f0, *(int*) (pkt + 1),
				    -1, 0, 0);
			}
done_case1:
			((HE_ACTION_RECORD*) action)->f_70 = -1;
			return;
		case 2:
			if ((unsigned short) gm_RandomMod(100) > 0x14) {
				v[1] = -1;
				pkt = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_10);
				if (pkt == 0)
					break;
				io_FormatTextBuffer(buf, 0x19d4, v3->entity_index.u16,
				    ((HE_ACTION_RECORD*) action)->f_b4.s32, v3->entity_index.u16);
				he_PostEntityMessage(v4->entity_id.s32, ((HE_ACTION_RECORD*) action)->f_10,
				    buf, 0, 0x5fa, 0);
				cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
				cm_AppendPacketFieldDelta(4, 1, (pkt - cm_PacketDeltaBase) + 0x65, &v[1]);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(v3->entity_id.s32,
				    -(int) v3->f_1b1.u8, 0);
				cm_RequestTransferCurrencyNoKill(v4->entity_id.s32, v3->entity_id.s32,
				    gm_ActiveTownIndex, ((HE_ACTION_RECORD*) action)->f_b4.s32);
				if (v3->f_184.s32 != 0
				    && he_GetEntityHomeTarget((unsigned short *) v3, &v[2], &v[0], 0) != 0)
					ch_StartMovement(v3->entity_id.s32, v[2], v[0], 0, 0,
					    "L\xf6segeld");
				cm_BeginPacketFieldDelta((char*) pkt, *(int*) (pkt + 1));
				cm_AppendPacketFieldValue(4, 1, 0x69, (action + 0xb4));
				cm_RequestChangeAttribute();
				entity = gm_GetEntityTableEntry((char*) v4);
				if (entity != 0)
					*(int*) (entity + 0x20) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				*(int*) (pkt + 0x4d) += ((HE_ACTION_RECORD*) action)->f_b4.s32;
				((HE_ACTION_RECORD*) action)->f_70 = 3;
				return;
			}
			io_FormatTextBuffer(buf, 0x19d5, v3->entity_index.u16);
			entity = v4->entity_id.s32;
			he_PostEntityMessage(entity, entity, buf, 0, 0x5fb, 0);
			he_FreeAction(action);
			return;
		case 3:
			pkt = he_StartHandlungSearch(1, 0, 0x3d);
			if (pkt != 0) {
				while (*(int*) (pkt + 0xac) != ((HE_ACTION_RECORD*) action)->f_ac.s32) {
					pkt = he_fn_Handlung();
					if (pkt != 0)
						continue;
					he_FreeAction(action);
					return;
				}
				((HE_ACTION_RECORD*) action)->f_84 = cm_SendSetHE(-1, action);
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
