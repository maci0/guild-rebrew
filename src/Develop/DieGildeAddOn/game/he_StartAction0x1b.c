#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(1)
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad[0x24c];
};
#pragma pack()

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

extern char str_empty[];

unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, char*, char*);
void cm_RequestMoveCredits(int, int, unsigned char, int);
void he_FreeAction(char*);

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int gm_SumQueryEntryValues(int containerId);
#define gm_SumContainerCredits gm_SumQueryEntryValues
#endif

/* ADDRESS: GOLDDETL 0x005495b0 */
/* ADDRESS: GOLDDE 0x0055af70 */
void he_StartGebVerkaufen(char* u)
{
	struct BUILDING_PROTOTYPE* gd;
	char text[0x800];
	ENTITY_RECORD* h;
	BUILDING_RECORD* e;
	int i;
	int v;

	h = 0;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), gm_RandomMod(3) + 4, 0, 0);
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	if (e != 0) {
		gd = &((struct BUILDING_PROTOTYPE*) lpGebaeudePROT)[e->type.u8];
		if (gd->category != 0xd && gd->category != 0xc && gd->category != 0xb) {
			cm_RequestChangeBits(e->entity_id.s32, 0x5a, 2, 2, 0);
			((HE_ACTION_RECORD*) u)->f_b8 = 0;
			if (e->owner_slot_index.u16 != 0xffff) {
				h = &((ENTITY_RECORD*) gm_EntitySlotTable)[e->owner_slot_index.u16];
				if (h != 0 && (u[0x78] & 2) != 0 && e->type.u8 != 0x27) {
					for (i = 0; i < 768; i++) {
						if ((((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 6 ||
							 ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 7) &&
							((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id != h->entity_id) {
							io_FormatTextBuffer(text, 0x17f4, h->entity_index, e, ((HE_ACTION_RECORD*) u)->f_b0);
							he_MessageBoxQuickjump(
								((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id,
								-1,
								text,
								0,
								0x5ec,
								e->entity_id.s32,
								-1,
								str_empty,
								"_NACHRICHTEN_HS_43"
							);
						}
					}
				}
			}
			if (gd->category == 5 && h != 0 && h->entity_state != 6 && h->entity_state != 7) {
				v = gm_SumContainerCredits(e->object_list_head.s32);
				if (v != 0) {
					cm_RequestMoveCredits(h->entity_id, e->entity_id.s32, gm_ActiveTownIndex, v);
				}
			}
			((HE_ACTION_RECORD*) u)->pending_command_id = -1;
			return;
		}
	}
	he_FreeAction(u);
}
