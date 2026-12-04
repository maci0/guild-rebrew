#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
#include <string.h>

// SIZE 0x2f4
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct {
	char name[0x2f4];
} Dyn;

extern pos14_7f4c00 gm_GameTime;

char *__cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_HasActiveSpecialObject(char *, int);
char *__cdecl he_StartHandlungSearch(int, int, int);
char *__cdecl he_fn_Handlung(void);
int __cdecl gm_FindRecordById(int);
unsigned short __cdecl gm_RandomMod(int);

float __cdecl eval_ObjektPreis2Credits(int, char);
void *__cdecl gm_QueryEntities(int, int, ...);
void *__cdecl gm_NextEntityQueryMatch(void);
void __cdecl cm_SendRemoveLinkedObject(int, int, int);
void __cdecl cm_SendSetHE(int, void *);
void __cdecl io_FormatTextBuffer(char *, int, ...);
void __cdecl he_PostEntityMessage(int, int, char *, int, int, int);

/* ADDRESS: GOLDTL 0x004b9030 */
/* ADDRESS: GOLDDE 0x004a70e0 */
int __cdecl gm_SabotageHandlungShipment(int *msg)
{
	char *a;
	char *b;
	int total;
	ENTITY_SLOT* victim;
	char *recs[8];
	char *ents[8];
	char buf[0x200];
	char *task;
	char *item;
	OBJECT_INSTANCE* cargo;

	int n;
	int k;

	n = 0;
	victim = (ENTITY_SLOT*) gm_LookupEntityRecordById(*msg);
	if (victim == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject((char *) victim, 0x290) != 0) {
		return 0x400;
	}
	for (task = he_StartHandlungSearch(1, 0, 0xf); task != 0 && n < 8; task = he_fn_Handlung()) {
		item = (char *) gm_FindRecordById(*(int *) (task + 0xac));
		if (item != 0 && *(int *) (item + 0xa) == victim->entity_index.u16) {
			gm_ResolveEntityById((void **) (&a), 0, 0, *(int *) (task + 0xb4));
			gm_ResolveEntityById((void **) (&b), 0, 0, *(int *) (task + 0xb0));
			if ((a != 0 && gm_CheckEntityType(a) != 0) || (b != 0 && gm_CheckEntityType(b) != 0)) {
				if ((b != 0 && a != 0 && *b == 0x47) || *a == 0x47) {
					ents[n] = task;
					recs[n] = item;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	k = gm_RandomMod(n);
	task = ents[k];
	item = recs[k];
	total = eval_ObjektPreis2Credits(*(unsigned short *) item, item[0x12]);

	cargo = gm_QueryEntities(*(int *) (item + 0x14), 2, 5, 6);
	while (cargo != 0) {
		total = (eval_ObjektPreis2Credits(cargo->type.u16, item[0x12])
		             * cargo->f_e
		             + total);

		cargo = gm_NextEntityQueryMatch();
	}
	*(pos14_7f4c00 *) (task + 0x52) = gm_GameTime;
	cm_SendRemoveLinkedObject(-1, -1, *(int *) (item + 2));
	cm_SendSetHE(-1, task);
	gm_ResolveEntityById((void **) (&b), 0, 0, *(int *) (task + 0xb0));
	gm_ResolveEntityById((void **) (&a), 0, 0, *(int *) (task + 0xb4));
	if (b != 0 && a != 0) {
		if (*b == 0x47) {
			io_FormatTextBuffer(buf, *(unsigned short *) (msg + 1) + 0x12e7,
			             ((Dyn *) gm_TownTable)[((BUILDING_RECORD*) b)->f_65.s32].name,
			             ((Dyn *) gm_TownTable)[0].name, total);
		} else {
			io_FormatTextBuffer(buf, *(unsigned short *) (msg + 1) + 0x12e7,
			             ((Dyn *) gm_TownTable)[0].name,
			             ((Dyn *) gm_TownTable)[((BUILDING_RECORD*) a)->f_65.s32].name, total);
		}
		he_PostEntityMessage(victim->entity_id.s32, victim->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	}
	return 0;
}
