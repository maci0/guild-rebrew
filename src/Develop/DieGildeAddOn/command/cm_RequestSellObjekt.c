#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <stdio.h>

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#pragma pack(1)
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad1[0x24c];
};
#pragma pack()

unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_FindNextFilteredEntity(void);

unsigned short gm_RandomMod(int);
char* gm_QueryEntities();
char* gm_NextEntityQueryMatch(void);
int gm_GetMsgField(char*, char*);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
float gm_GetSeasonPrice(int, unsigned char);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x005371d0 */
/* ADDRESS: GOLDDE 0x00548bb0 */
void cm_RequestSellObjekt(char* e)
{
	int v;
	int amt;
	unsigned char* list[16];
	char msg[0x418];
	char dbg[0x400];
	unsigned char* c;
	unsigned char* sel;
	char* r;
	char* q;
	int n;
	struct BUILDING_PROTOTYPE* p;

	n = 0;
	amt = 0;
	if (((HE_ACTION_RECORD*) e)->action_state != -2) {
		if (((HE_ACTION_RECORD*) e)->action_state != 0) {
			return;
		}
		c = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) e)->house);
		if (c != 0) {
			for (; c != 0; c = gm_FindNextFilteredEntity()) {
				if (n >= 16) {
					break;
				}
				p = &((struct BUILDING_PROTOTYPE*) lpGebaeudePROT)[*c];
				if (gm_GetBuildingTypeCategory(*c) == 1 || p->category == 9) {
					list[n++] = c;
				}
			}
			if (n != 0) {
				sel = list[gm_RandomMod(n)];
				if (sel != 0) {
					r = gm_QueryEntities(*(int*) (sel + 0x5d), 2, 6, 0, 0x2a);
					if (r == 0) {
						r = gm_QueryEntities(*(int*) (sel + 0x5d), 2, 6, r, 0x116);
					}
					if (r != 0) {
						for (q = gm_QueryEntities(((OBJECT_INSTANCE*) r)->children, 1, 5); q != 0;
							 q = gm_NextEntityQueryMatch()) {
							v = gm_GetMsgField(r, q);
							v = (v * 0.25f);
							if (v < 1) {
								v = 1;
							}
							sprintf(
								dbg,
								"cm_RequestSellObjekt(%i, %i, %i, %i, %i, %i)",
								-1,
								((OBJECT_INSTANCE*) r)->entity_id.s32,
								((OBJECT_INSTANCE*) q)->type.u16,
								v,
								gm_ActiveTownIndex,
								0
							);
							cm_SendSellObjekt(
								-1,
								((OBJECT_INSTANCE*) r)->entity_id.s32,
								((OBJECT_INSTANCE*) q)->type.u16,
								v,
								gm_ActiveTownIndex,
								0
							);
							amt = (gm_GetSeasonPrice(((OBJECT_INSTANCE*) q)->type.u16, gm_ActiveTownIndex) * v + amt);
						}
					}
				}
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_state == 6 &&
					amt != 0) {
					io_FormatTextBuffer(msg, 0x10b7, sel, amt);
					he_MessageBoxQuickjump(
						((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
						((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) e)->house].entity_id,
						msg,
						0,
						0x5ec,
						*(int*) (sel + 1),
						-1,
						0,
						0
					);
				}
			}
		}
	}
	he_FreeAction(e);
}
