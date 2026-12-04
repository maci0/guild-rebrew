#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_EntityIdField[];
extern char g_6a68b0[];
extern int cm_PacketDeltaBase;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int a0);
void __cdecl cm_BeginPacketFieldDelta(char* a0, int a1);
void __cdecl cm_AppendCommandSyncField(int a0, int a1, int a2, int* a3);
void __cdecl cm_SendSetAttribute(void);
int __cdecl gm_GetEntityRelation(int a0, int a1);
void __cdecl cm_RequestCopyEntityData(int a0, int a1, int a2, int a3);
void __cdecl cm_RequestChangePlayerHe(int a0, int a1, int a2);
void __cdecl cm_RequestCancelEntityEvent(int a0);
int __cdecl gm_FindFallbackPublicBuilding(char* a0, int* a1, int* a2);
int __cdecl ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void __cdecl he_FreeAction(int a0);

/* ADDRESS: GOLD 0x0055de60 */
/* ADDRESS: GOLDTL 0x00566110 */
/* ADDRESS: GOLDDE 0x0054c220 */
void __cdecl he_HandleEntlassen(HE_ACTION_RECORD* event)
{
	ENTITY_SLOT* ent;
	int v6;
	int v7;
	int v5;
	int v8;
	unsigned short v2;

	v6 = 0;
	switch (event->f_70) {
	case 0:
		ent = gm_LookupEntityRecordById(event->f_ac.s32);
		if (ent == 0 || ent->health.c == 0) {
			event->f_70 = -1;
			return;
		}
		v6 = 0;
		if (ent->home_building.s32 != 0) {
			cm_BeginPacketFieldDelta((char *) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (int) ent - cm_PacketDeltaBase + 0x16c, &v6);
			cm_SendSetAttribute();
			if (gm_GetEntityRelation(*(unsigned short*) (ent->home_building.s32 + 0x27), ent->entity_index.u16) > -0x1e) {
				v6 = -0x1e - gm_GetEntityRelation(*(unsigned short*) (ent->home_building.s32 + 0x27), ent->entity_index.u16);
			}
			v2 = *(unsigned short*) (ent->home_building.s32 + 0x27);
			v5 = v6;
			cm_RequestCopyEntityData(*(int*) (v2 * 0x21c + (int) &gm_EntityIdField), ent->entity_id.s32, v5, 1);
		}
		cm_RequestChangePlayerHe(ent->entity_id.s32, 0, 0);
		cm_RequestCancelEntityEvent(ent->entity_id.s32);
		if (gm_FindFallbackPublicBuilding((char *) ent, &v8, &v7) != 0) {
			if (v7 != -1) {
				ch_StartMovement(ent->entity_id.s32, v8, v7, 0, 0, (char*) &g_6a68b0);
			} else {
				ch_StartMovement(ent->entity_id.s32, v8, -1, 0, 1, (char*) &g_6a68b0);
			}
		}
		he_FreeAction((int) event);
		break;
	case -2:
	case -1:
		he_FreeAction((int) event);
		break;
	}
}
