#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
extern char str_dummy_gate_ob_AUSSEN_RAUM[];
extern char str_dummy_gate_ob_fmt_s[];
extern char* lpObjektePROT;
char* ch_FindCharacterByName(char*);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int, ...);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, ...);
int init_EnsureObjektSceneContext(char*);
int init_AllocateGebaeudeSceneSlot(char*);
void ch_UseGate(char*, char*, char*, int, int, int);
int sprintf(char*, const char*, ...);
char* strupr(char*);

/* ADDRESS: GOLD 0x004ca8a0 */
/* ADDRESS: GOLDTL 0x004cb450 */
/* ADDRESS: GOLDDE 0x004b8c30 */
int cm_ExUseGate(char* command, char* result)
{
	char gate2[0x80];
	char search[0x80];
	char gate[0x80];
	char* o;
	BUILDING_RECORD* s;
	OBJECT_INSTANCE* d;
	OBJECT_INSTANCE* v4;
	char* name;
	int id;
	int k;
	sprintf(search, str_sp_fmt_i, *(int*) (command + 0x10));
	o = ch_FindCharacterByName(search);
	if (!o) {
		return 1;
	}
	s = gm_StartFilteredEntitySearch(1, 1, *(int*) (command + 0x14));
	d = gm_QueryEntities(s->object_list_head.s32, 1, 1, *(int*) (command + 0x18));
	id = ((CH_CHARACTER_RECORD*) o)->f_30;
	if (id != -1) {
		v4 = gm_QueryEntities(s->object_list_head.s32, 1, 1, id);
	}
	else {
		v4 = gm_QueryEntities(s->object_list_head.s32, 1, 0, 0xfd);
	}
	if (d->type.u16 == 0xfd) {
		k = init_AllocateGebaeudeSceneSlot((char*) s);
		sprintf(gate, str_dummy_gate_ob_AUSSEN_RAUM);
	}
	else {
		name = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[d->type.u16];
		k = init_EnsureObjektSceneContext((char*) d);
		sprintf(gate, str_dummy_gate_ob_fmt_s, strupr(name + 1));
	}
	name = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[v4->type.u16];
	sprintf(gate2, str_dummy_gate_ob_fmt_s, strupr(name + 1));
	if (k >= 0) {
		ch_UseGate(o, gate2, gate, k, s->entity_id.s32, d->entity_id.s32);
	}
	if (result) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
