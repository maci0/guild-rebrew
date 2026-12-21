#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
extern char* lpObjektePROT;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"

#include <string.h>
extern char str_dummy_gate_ob_AUSSEN_RAUM[];
extern char str_dummy_gate_ob_fmt_s[];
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
/* ADDRESS: GOLDDETL 0x004b8c30 */
/* ADDRESS: GOLDDE 0x004ca8a0 */
int cm_ExUseGate(char* command, char* result)
{
	char source_gate_name[0x80];
	char character_lookup_name[0x80];
	char destination_gate_name[0x80];
	char* character;
	BUILDING_RECORD* building;
	OBJECT_INSTANCE* destination_gate_object;
	OBJECT_INSTANCE* source_gate_object;
	char* prototype_record;
	int source_gate_entity_id;
	int destination_scene_index;
	sprintf(character_lookup_name, str_sp_fmt_i, *(int*) (command + 0x10));
	character = ch_FindCharacterByName(character_lookup_name);
	if (!character) {
		return 1;
	}
	building = gm_StartFilteredEntitySearch(1, 1, *(int*) (command + 0x14));
	destination_gate_object = gm_QueryEntities(building->object_list_head.s32, 1, 1, *(int*) (command + 0x18));
	source_gate_entity_id = ((CH_CHARACTER_RECORD*) character)->f_30;
	if (source_gate_entity_id != -1) {
		source_gate_object = gm_QueryEntities(building->object_list_head.s32, 1, 1, source_gate_entity_id);
	}
	else {
		source_gate_object = gm_QueryEntities(building->object_list_head.s32, 1, 0, 0xfd);
	}
	if (destination_gate_object->type.u16 == 0xfd) {
		destination_scene_index = init_AllocateGebaeudeSceneSlot((char*) building);
		sprintf(destination_gate_name, str_dummy_gate_ob_AUSSEN_RAUM);
	}
	else {
		prototype_record = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[destination_gate_object->type.u16];
		destination_scene_index = init_EnsureObjektSceneContext((char*) destination_gate_object);
		sprintf(destination_gate_name, str_dummy_gate_ob_fmt_s, strupr(prototype_record + 1));
	}
	prototype_record = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[source_gate_object->type.u16];
	sprintf(source_gate_name, str_dummy_gate_ob_fmt_s, strupr(prototype_record + 1));
	if (destination_scene_index >= 0) {
		ch_UseGate(
			character,
			source_gate_name,
			destination_gate_name,
			destination_scene_index,
			building->entity_id.s32,
			destination_gate_object->entity_id.s32
		);
	}
	if (result) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
