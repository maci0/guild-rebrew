#include "Develop/DieGildeAddOn/game/building_record.h"
extern unsigned char* lpGebaeudePROT;
extern float g_6652d8[];
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
// SIZE 0x21c
struct s_7f4ca0 {
	char pad[2];
	char kind;
	char pad2[0x219];
};

extern char gm_EntitySlotTable[];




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

	e = gm_StartFilteredEntitySearch(1, 1, *(int*) (o + 0xac));
	if (e != 0 && ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[e->type.u8].category == 0x1d) {
		x = gm_LookupEntityRecordById(*(int*) (o + 0xc));
		if (x != 0) {
			gv_SendExtendProductionTime(x, (unsigned char *) e, *(int*) (o + 0xb0), *(unsigned char*) (o + 0xb4),
			             *(short*) (o + 0xbc), *(int*) (o + 0xb8));
			r = &((struct s_7f4ca0*)gm_EntitySlotTable)[e->slot_index.u16];
			if (x != (char*) r && (((struct s_7f4ca0*)gm_EntitySlotTable)[e->slot_index.u16].kind == 6 ||
			                       ((struct s_7f4ca0*)gm_EntitySlotTable)[e->slot_index.u16].kind == 7)) {
				a = *(int*) (o + 0xb0);
				b = *(int*) (o + 0xb8);
				he_NotifyFriedhofEvent0x414f(r, x, (unsigned char *) e, a, b, (int) (b * g_6652d8[a]));
			}
		}
	}
}
