#include "Develop/DieGildeAddOn/game/building_prototype.h"

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x164];
	char* owner;
	char pad170[0x14];
	int busy;
	char pad188[0x94];
};

#pragma pack(1)
/* SIZE 0x24d */
struct good {
	unsigned char kind;
	char pad1[0x24c];
};
#pragma pack()

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntitySlotTable[];
extern unsigned char* lpGebaeudePROT;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_FindFallbackPublicBuilding(struct house*, int*, int*);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x0054a3c0 */
/* ADDRESS: GOLDDE 0x0055bd80 */
void he_UpdateGebAbreissen(char* e)
{
	int a;
	int b;
	char buf[0x400];
	BUILDING_RECORD* t;
	int i;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		t = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (t == 0) {
			return;
		}
		for (i = 0; i < 768; i++) {
			if (((struct house*) gm_EntitySlotTable)[i].owner == (char*) t) {
				if (((struct house*) gm_EntitySlotTable)[i].busy != 0) {
					cm_RequestCancelEntityEvent(((struct house*) gm_EntitySlotTable)[i].handle);
				}
				if (gm_FindFallbackPublicBuilding(&((struct house*) gm_EntitySlotTable)[i], &a, &b) != 0) {
					if (b != -1) {
						ch_StartMovement(((struct house*) gm_EntitySlotTable)[i].handle, a, b, 0, 0, "GebAbreissen");
					}
					else {
						ch_StartMovement(((struct house*) gm_EntitySlotTable)[i].handle, a, -1, 0, 1, "GebAbreissen");
					}
				}
			}
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 5, 0);
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		t = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) e)->f_ac.s32);
		if (t != 0 && ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[t->type.u8].category != 0xf) {
			for (i = 0; i < 768; i++) {
				if ((((struct house*) gm_EntitySlotTable)[i].type == 6 ||
					 ((struct house*) gm_EntitySlotTable)[i].type == 7) &&
					((struct house*) gm_EntitySlotTable)[i].id != t->slot_index.u16) {
					io_FormatTextBuffer(buf, 0x1c52, t->slot_index.u16, t);
					he_PostEntityMessage(
						((struct house*) gm_EntitySlotTable)[i].handle,
						-1,
						buf,
						0,
						0x5ed,
						"_NACHRICHTEN_HS_67"
					);
				}
			}
			cm_RequestDestroyBuilding(t->entity_id.s32);
		}
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		he_FreeAction(e);
		return;
	}
}
