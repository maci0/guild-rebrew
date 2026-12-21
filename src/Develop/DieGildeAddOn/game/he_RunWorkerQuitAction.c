/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"
extern char str_Entlassen[10];

char* gm_LookupEntityRecordById(int);
int gm_GetEntityRelation(int, int);

int cm_AppendCommandSyncField(unsigned char, unsigned char, short, void*);
int gm_FindFallbackPublicBuilding(char*, int*, int*);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void cm_RequestCopyEntityData(int, int, int, int);
char* gm_FindBuildingPrimarySlot(char*);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x005666b0 */
/* Timed action 0x33 (HE_PERSONAL_KUENDIGEN) START: if the person still exists and is not
 * class 0x14, due = start; otherwise the action is freed. */
/* ADDRESS: GOLD 0x0055e400 */
/* ADDRESS: GOLDDETL 0x0054c7c0 */
/* ADDRESS: GOLDDE 0x0055e180 */
void he_StartWorkerQuitAction(char* h)
{
	char* p;

	p = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) h)->f_ac.s32);
	if (p != 0 && p[2] != 0x14) {
		*(pos14_7f4c00*) (h + 0x52) = *(pos14_7f4c00*) (h + 0x44);
		return;
	}
	he_FreeAction(h);
}

#if defined(REBREW_GOLDDETL)
#define QUIT_MOVE_TAG str_Entlassen
#define QUIT_MESSAGE_TAG "_NACHRICHTEN_HS_01"
#else
#define QUIT_MOVE_TAG "Entlassen"
#define QUIT_MESSAGE_TAG "_NACHRICHTEN_HS_01"
#endif

/* ADDRESS: GOLDDETL 0x0054c810 */
/* ADDRESS: GOLDDE 0x0055e1d0 */
void he_RunWorkerQuitAction(char* u)
{
	int v;
	int a;
	int b;
	char text[0x400];
	char* h;
	char* q;

	v = 0;
	switch (((HE_ACTION_RECORD*) u)->action_state) {
	case 0:
		h = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_ac.s32);
		if (h == 0 || *(char**) (h + 0x16c) == 0 ||
			gm_GetEntityRelation(*(unsigned short*) (*(char**) (h + 0x16c) + 0x27), *(unsigned short*) h) > -0x1a) {
			goto kill;
		}
		cm_RequestChangePlayerHe(*(int*) (h + 4), 0, 0);
		cm_RequestCancelEntityEvent(*(int*) (h + 4));
		cm_BeginPacketFieldDelta(h, *(int*) (h + 4));
		cm_AppendCommandSyncField(4, 1, h - cm_PacketDeltaBase + 0x16c, &v);
		cm_SendSetAttribute();
		if (gm_FindFallbackPublicBuilding(h, &a, &b) != 0) {
			if (b != -1) {
				ch_StartMovement(*(int*) (h + 4), a, b, 0, 0, QUIT_MOVE_TAG);
			}
			else {
				ch_StartMovement(*(int*) (h + 4), a, -1, 0, 1, QUIT_MOVE_TAG);
			}
		}
		v = -5;
		cm_RequestCopyEntityData(
			(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (*(char**) (h + 0x16c) + 0x27)])->entity_id,
			*(int*) (h + 4),
			v,
			1
		);
		q = gm_FindBuildingPrimarySlot(*(char**) (h + 0x16c));
		io_FormatTextBuffer(text, 0x1bac, *(unsigned short*) h, *(char**) (h + 0x16c));
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
		h = *(char**) (h + 0x16c);
		he_MessageBoxQuickjump(
			(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (h + 0x27)])->entity_id,
			-1,
			text,
			0,
			0x5f2,
			*(int*) (h + 1),
			((OBJECT_INSTANCE*) q)->entity_id.s32,
			0,
			QUIT_MESSAGE_TAG
		);
#else
		if (q != 0) {
			h = *(char**) (h + 0x16c);
			he_MessageBoxQuickjump(
				(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (h + 0x27)])->entity_id,
				-1,
				text,
				0,
				0x5f2,
				*(int*) (h + 1),
				((OBJECT_INSTANCE*) q)->entity_id.s32,
				0,
				QUIT_MESSAGE_TAG
			);
		}
		else {
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (*(char**) (h + 0x16c) + 0x27)])
					->entity_id,
				-1,
				text,
				0,
				0x5f2,
				QUIT_MESSAGE_TAG
			);
		}
#endif
		he_FreeAction(u);
		return;
	case -2:
	case -1:
	kill:
		he_FreeAction(u);
		break;
	}
}
