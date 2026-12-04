#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float g_output_share[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
// SIZE 0x21c
struct s_7f4ca0 {
	char pad[2];
	char kind;
	char pad2[0x219];
};


BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_LookupEntityRecordById(int);
void __cdecl gv_SendExtendProductionTime(char*, unsigned char*, int, int, short, int);

/* ADDRESS: GOLDDE 0x00560ed0 */
void __cdecl he_ApplyAction0x92Favor(char* o)
{
	BUILDING_RECORD* e;
	char* x;
	struct s_7f4ca0* r;
	int a;
	int b;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0 && ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[e->type.u8].category == 0x1d) {
		x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->owner);
		if (x != 0) {
			gv_SendExtendProductionTime(x, (unsigned char *) e, ((HE_ACTION_RECORD*) o)->f_b0, ((HE_ACTION_RECORD*) o)->f_b4.u8,
			             *(short*) (o + 0xbc), ((HE_ACTION_RECORD*) o)->f_b8);
			r = &((struct s_7f4ca0*)gm_EntitySlotTable)[e->slot_index.u16];
			if (x != (char*) r && (((struct s_7f4ca0*)gm_EntitySlotTable)[e->slot_index.u16].kind == 6 ||
			                       ((struct s_7f4ca0*)gm_EntitySlotTable)[e->slot_index.u16].kind == 7)) {
				a = ((HE_ACTION_RECORD*) o)->f_b0;
				b = ((HE_ACTION_RECORD*) o)->f_b8;
				he_NotifyFriedhofEvent0x414f(r, x, (unsigned char *) e, a, b, (int) (b * g_output_share[a]));
			}
		}
	}
}
