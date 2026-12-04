#include "Develop/DieGildeAddOn/game/alchemistry_logic.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(char*);
int __cdecl ahm_ApplyColorComponent(char*, int);
int __cdecl ahm_SlotClearMatch(char*, int, char*);
int __cdecl ahm_AllocateEntitySlot(char*, int, char*);

/* ADDRESS: GOLDTL 0x004cdb90 */
/* ADDRESS: GOLDDE 0x004bb370 */
int __cdecl ahm_DispatchCommand(char* cfg, char* out)
{
	ENTITY_SLOT* s;
	int r;

	if (out) {
		out[0] = 2;
		out[1] = 0;
		*(int*)(out + 6) = 0;
	}
	s = gm_LookupEntityRecordById(*(int*)(cfg + 0x14));
	if (!s)
		return -1;
	if (!ahm_CheckFlag((char *) s))
		return -2;

	switch (*(unsigned int*)(cfg + 0x10)) {
	case 0x61535263:
		r = ahm_SetMatchingSlotValue(cfg + 0x10, *(int*)(s->home_building.p + 0x65));
		break;
	case 0x61437353:
		r = ahm_ApplyColorComponent(cfg + 0x10, *(int*)(s->home_building.p + 0x65));
		break;
	case 0x46697245:
		r = ahm_HandleFireCommand(cfg + 0x10, *(int*)(s->home_building.p + 0x65), s->home_building.p);
		break;
	case 0x61536d53:
		r = ahm_AccumulateClampedValue(cfg + 0x10, *(int*)(s->home_building.p + 0x65));
		break;
	case 0x61736452:
		r = ahm_SlotClearMatch(cfg + 0x10, *(int*)(s->home_building.p + 0x65), s->home_building.p);
		break;
	case 0x61616452:
		r = ahm_AllocateEntitySlot(cfg + 0x10, *(int*)(s->home_building.p + 0x65), s->home_building.p);
		break;
	default:
		return -3;
	}

	if (out && r)
		out[0] = 1;
	return 0;
}
