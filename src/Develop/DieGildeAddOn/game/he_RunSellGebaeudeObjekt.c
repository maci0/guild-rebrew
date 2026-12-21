#include "Develop/DieGildeAddOn/game/building_prototype.h"

/* SIZE 0x7c */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct Req {
	int id;
	int x4;
	char pad8[0x74];
} Req;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_NACHRICHTEN_HS_53[];

typedef struct Ent {
	unsigned short id;
	char pad2[2];
	int handle;
	char pad8[0x21c - 8];
} Ent;
/* SIZE 0x21c */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int count, ...);
int gm_CheckEntityType(unsigned char* e);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void io_FormatTextBuffer(void* out, int id, ...);
char* gm_FindBuildingOwner(unsigned char* e);
void he_MessageBoxQuickjump(int a, int b, char* text, int c, int d, int e, int f, int g, char* h);
void gm_AddTime(pos14_7f4c00* t, int a, int b, int c);
int cm_RequestSysMessage(int kind, Req* r);
void he_FreeAction(char* o);

/* ADDRESS: GOLD 0x0055bd20 */
/* ADDRESS: GOLDDETL 0x0054a110 */
/* ADDRESS: GOLDDE 0x0055bad0 */
void he_RunSellGebaeudeObjekt(char* o)
{
	int kind;
	BUILDING_RECORD* e;
	unsigned char* race;
	OBJECT_INSTANCE* p;
	char* q;
	char buf[0x400];

	kind = 0x606;
	switch (((HE_ACTION_RECORD*) o)->action_state) {
	case 0:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
		if (e != 0) {
			cm_SendSellObjekt(
				e->entity_id.s32,
				-1,
				*(unsigned short*) (o + 0xb0),
				1,
				(*(char*) &gm_ActiveTownIndex),
				0
			);
			cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 0, 0x80);
		}
		(((HE_ACTION_RECORD*) o)->action_state)++;
		break;
	case 1:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
		if (e != 0) {
			p = gm_QueryEntities(e->object_list_head.s32, 1, 0, *(unsigned short*) (o + 0xb0));
			if (p != 0) {
				race = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e->type.u8];
				io_FormatTextBuffer(buf, 0x1c2b, e, *(unsigned short*) (o + 0xb0) * 2 + 0x9a8);
				if ((((BUILDING_PROTOTYPE*) race)->category) != 6) {
					q = gm_FindBuildingOwner((unsigned char*) e);
					if (q != 0 && q[2] == 1 && (q[0x1b4] & 1)) {
						kind = 0x60b;
					}
				}
				he_MessageBoxQuickjump(
					((Ent*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) o)->house].handle,
					((Ent*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) o)->house].handle,
					buf,
					0,
					kind,
					e->entity_id.s32,
					p->entity_id.s32,
					0,
					str_NACHRICHTEN_HS_53
				);
			}
			if (gm_CheckEntityType((unsigned char*) e)) {
				Req m;

				p = gm_QueryEntities(e->object_list_head.s32, 1, 4, 2);
				*(pos14_7f4c00*) &m = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) &m, 0, 0, 1);
				m.id = e->entity_id.s32;
				m.x4 = p->entity_id.s32;
				cm_RequestSysMessage(4, &m);
			}
		}
		he_FreeAction(o);
		break;
	case -2:
	case -1:
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
		if (e != 0) {
			cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 0, 0x80);
		}
		he_FreeAction(o);
		break;
	}
}
