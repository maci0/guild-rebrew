/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

#pragma pack(push, 1)
/* SIZE 0x29 */
typedef struct {
	unsigned char office;
	int id;
	char pad5[0x22];
	unsigned short slot;
} Player;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x22f];
	unsigned char level;
	char pad231[0x1c];
} Office;

/* SIZE 0x6 */
typedef struct {
	char pad0[2];
	int id;
} Site;
#pragma pack(pop)

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

/* SIZE 0x8 */
typedef struct {
	char pad0[4];
	int id;
} Handle;

extern unsigned char* lpGebaeudePROT;

extern unsigned char gm_ActiveTownIndex;

int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int gm_ConvertUnitsToAmount(int, char);
void cm_RequestMoveCredits(int, int, char, int);
int gv_AssignGraveyardField(Player*);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
void cm_StepCommandQueue(void);
Handle* cm_GetCommandResult(int);
int gm_CheckEntityType(Player*);
Site* gm_FindBuildingPrimarySlot(Player*);
void init_Betrieb(Player*);

/* ADDRESS: GOLDDETL 0x004fd8c0 */
/* ADDRESS: GOLDDE 0x0050f750 */
void init_SetupBetriebWorkers(Player* p)
{
	BUILDING_PROTOTYPE* o;
	int h;
	Handle* q;
	Site* s;

	gm_GetBuildingTypeCategory(p->office);
	o = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p->office];
	if (o->category == 9) {
		cm_SendSellObjekt(p->id, -1, 0x136, 1, (*(char*) &gm_ActiveTownIndex), 0);
		cm_RequestMoveCredits(
			((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot].entity_id,
			-1,
			(*(char*) &gm_ActiveTownIndex),
			gm_ConvertUnitsToAmount(0x1f4, (*(char*) &gm_ActiveTownIndex))
		);
	}
	else if (o->category != 4 && o->category != 0x10 && o->category != 0x13) {
		cm_SendSellObjekt(p->id, -1, 0x134, 1, (*(char*) &gm_ActiveTownIndex), 0);
	}
	if (o->category != 9) {
		if (o->category == 4 || o->category == 0x10 || o->category == 0x13 || o->category == 0x1d) {
			if (o->category == 0x1d) {
				h = gv_AssignGraveyardField(p);
			}
			else {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot].entity_state != 6 &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[p->slot].entity_state != 7) {
					cm_RequestAssignWorker(p, 0, o->role_230, 0);
				}
				h = cm_RequestAssignWorker(p, 0, o->role_230, 0);
			}
		}
		else {
			h = cm_RequestAssignWorker(p, 0, o->role_230, 0);
		}
		while (cm_GetCommandStatus(h) == 0) {
			cm_StepCommandQueue();
		}
		q = cm_GetCommandResult(h);
		if (gm_CheckEntityType(p) == 0) {
			s = gm_FindBuildingPrimarySlot(p);
			if (s != 0) {
				cm_RequestChrMoveToUniverse(q->id, p->id, s->id, "dummy_EINGANG");
			}
		}
		else {
			cm_RequestChrMoveToUniverse(q->id, p->id, -1, "dummy_EINGANG");
		}
	}
	init_Betrieb(p);
}
