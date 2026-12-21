/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
typedef struct Cmd {
	int handle;
	unsigned short text;
} Cmd;

typedef struct Ent {
	unsigned short id;
	short pad2;
	int handle;
} Ent;

typedef struct Obj {
	char pad0[0xac];
	int home;
	int work;
	int shop;
} Obj;

typedef struct Player {
	char name[0x2f4];
} Player;
/* SIZE 0x2f4 */

Ent* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(Ent*, int);
Obj* he_StartHandlungSearch(int a, int b, int c);
Obj* he_fn_Handlung(void);

int gm_CheckEntityType(char*);
unsigned short gm_RandomMod(int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDDETL 0x004a75e0 */
/* ADDRESS: GOLD 0x004b9180 */
/* ADDRESS: GOLDDE 0x004b9180 */
int gm_HandleMsg24FineWorkshop(Cmd* cmd)
{
	char* shop;
	char* work;
	char* house;
	float f;
	Obj* objs[8];
	char* houses[8];
	char text[0x200];
	Ent* e;
	Obj* o;
	int amount;
	int n;
	int k;

	n = 0;
	e = gm_LookupEntityRecordById(cmd->handle);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (o = he_StartHandlungSearch(1, 0, 0xf); o != 0; o = he_fn_Handlung()) {
		if (n >= 8) {
			break;
		}
		gm_ResolveEntityById(0, (void**) (&house), 0, o->home);
		if (house != 0 && *(int*) (house + 0xa) == e->id) {
			gm_ResolveEntityById((void**) (&work), 0, 0, o->shop);
			gm_ResolveEntityById((void**) (&shop), 0, 0, o->work);
			if ((work != 0 && gm_CheckEntityType(work) != 0) || (shop != 0 && gm_CheckEntityType(shop) != 0)) {
				if ((shop != 0 && work != 0 && *shop == 'G') || *work == 'G') {
					objs[n] = o;
					houses[n] = house;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	f = ((gm_RandomMod(2) & 0xffff) + 1.0f) * 0.01f;
	amount = (gm_CalcPersonWealth(e->id) * f);
	cm_RequestTransferCurrencyNoKill(-1, cmd->handle, gm_ActiveTownIndex, amount);
	k = gm_RandomMod(n) & 0xffff;
	o = objs[k];
	house = houses[k];
	gm_ResolveEntityById((void**) (&shop), 0, 0, o->work);
	gm_ResolveEntityById((void**) (&work), 0, 0, o->shop);
	if (shop != 0 && work != 0) {
		if (*shop == 'G') {
			io_FormatTextBuffer(text, cmd->text + 0x12e7, ((Player*) gm_TownTable)[0].name);
		}
		else {
			io_FormatTextBuffer(
				text,
				cmd->text + 0x12e7,
				((Player*) gm_TownTable)[((BUILDING_RECORD*) work)->f_65.s32].name,
				amount
			);
		}
		he_PostEntityMessage(e->handle, e->handle, text, 0x100 < strlen(text), 0x5ef, 0);
	}
	return 0;
}
