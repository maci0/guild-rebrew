#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/net/net.h"
#if !defined(REBREW_GOLD)
extern char g_699364[];
#endif
typedef struct {
	short v[7];
} stamp14;

extern int gm_NextEntityId;

BUILDING_RECORD* __cdecl gm_SearchTable67(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
OBJECT_INSTANCE* __cdecl gm_AllocObjekt(int, int, int);

#if !defined(REBREW_GOLD)
int __cdecl gv_BuryInGrave(char*);
int __cdecl gv_RentGravePlot(char*);
int __cdecl gv_ExtendProductionTime(char*);
int __cdecl gv_SetGraveHolder(char*);
int __cdecl gv_ActivateSection(char*);
int __cdecl gv_UpdateGraveCondition(char*);
int __cdecl gv_ValidateEntityAction(char*);
int __cdecl rand(void);
#endif

/* ADDRESS: GOLD 0x004ccce0 */
/* ADDRESS: GOLDTL 0x004cd860 */
/* ADDRESS: GOLDDE 0x004bb040 */
int __cdecl cm_ExUpdateWarEvent(char* input, char* response)
{
	BUILDING_RECORD* e1;
	BUILDING_RECORD* e2;
	OBJECT_INSTANCE* q;

	if (nt_ClientSocket != -1)
		gm_NextEntityId = *(int*) (input + 0x10);
	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	e1 = gm_SearchTable67(*(int*) (input + 0x26));
	if (e1 == 0)
		return 1;
	e2 = gm_SearchTable67(*(int*) (input + 0x14));
	if (e2 == 0)
		return 1;
	for (q = gm_QueryEntities(e2->f_5d.s32, 1, 0, 0xca); q != 0; q = gm_NextEntityQueryMatch()) {
		if (*(int*) (((char *) q) + 0x2a) == e1->entity_id.s32)
			goto found;
	}
	q = gm_AllocObjekt(e2->entity_id.s32, 0xca, 1);
	if (q == 0)
		return 1;
	(*(int*)cm_LastObjectId) = q->entity_id.s32;
found:
	*(stamp14*) (((char *) q) + 0x1c) = *(stamp14*) (input + 0x18);
	*(int*) (((char *) q) + 0x2a) = *(int*) (input + 0x26);
	*(int*) (((char *) q) + 0x32) = *(int*) (input + 0x2e);
	q->f_36.c = input[0x32];
	q->f_37 += input[0x33];
	q->f_37 = q->f_37 > 100 ? 100 : q->f_37;
	if (response != 0)
		response[0] = 1;
	return 0;
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004cd990 */
/* ADDRESS: GOLDDE 0x004bb170 */
int __cdecl cm_DispatchGraveyardCommand(char* input, char* response)
{
	int r;
	char* p;

	if (response != 0) {
		response[0] = 2;
		response[1] = 0;
		*(int*) (response + 6) = 0;
	}
	if (*&nt_ClientSocket != -1) {
		*(int*) &g_699364 = *(int*) (input + 0x27);
	} else {
		*(int*) (input + 0x2b) = rand();
	}
	p = input + 0x10;
	switch (*(int*) p) {
	case 0:
		r = gv_BuryInGrave(p);
		break;
	case 1:
		r = gv_RentGravePlot(p);
		break;
	case 2:
		r = gv_ExtendProductionTime(p);
		break;
	case 3:
		r = gv_SetGraveHolder(p);
		break;
	case 4:
		r = gv_ActivateSection(p);
		break;
	case 5:
		r = gv_UpdateGraveCondition(p);
		break;
	case 6:
		r = gv_ValidateEntityAction(p);
		break;
	default:
		return -1;
	}
	if (response != 0 && r == 0)
		response[0] = 1;
	return r;
}
#endif
