/* SIZE 0x228 */
typedef struct {
	char pad0[8];
	char name[0x20];
	char pad28[4];
	int scene_building_id;
	int scene_object_entity_id;
	char pad34[4];
	char position[0x10];
	char rotation[0xc];
	char pad54[0x38];
	unsigned short flags;
	char pad8e[0x9e];
	int linked_entity_id;
	char character_resource_component[0x40];
	char character_resource_prefix[0x30];
	char pad1a0[8];
	char body_attachment_name[0x40];
	char looping_animation_name[0x40];
} Figure;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
Figure* ch_AllocateCharacterSlot(int);

/* ADDRESS: GOLD 0x0051e780 */
/* ADDRESS: GOLDTL 0x00523710 */
/* ADDRESS: GOLDDETL 0x0050c9e0 */
/* ADDRESS: GOLDDE 0x0051e750 */
Figure* ls_ReadCharacterRecord(void* stream)
{
	int slot_index_or_linked_entity_id;
	char has_flag_20;
	Figure* figure;

	if (ls_ReadVfsDataChecked(&slot_index_or_linked_entity_id, 4, 1, stream) == 0) {
		return 0;
	}
	figure = ch_AllocateCharacterSlot(slot_index_or_linked_entity_id);
	if (ls_ReadVfsDataChecked(figure->name, 0x20, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->scene_building_id, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->scene_object_entity_id, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&figure->flags, 2, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->character_resource_prefix, 0x30, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->character_resource_component, 0x40, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->position, 0x10, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(figure->rotation, 0xc, 1, stream) == 0) {
		return 0;
	}
	if (ls_ReadVfsDataChecked(&has_flag_20, 1, 1, stream) == 0) {
		return 0;
	}
	if (has_flag_20 == 1) {
		figure->flags |= 0x20;
	}
	if (ls_ReadVfsDataChecked(&slot_index_or_linked_entity_id, 4, 1, stream) == 0) {
		return 0;
	}
	if (ls_SaveVersion >= 0x10013 && ls_ReadVfsDataChecked(figure->body_attachment_name, 0x40, 1, stream) == 0) {
		return 0;
	}
	if (ls_SaveVersion >= 0x1005a && ls_ReadVfsDataChecked(figure->looping_animation_name, 0x40, 1, stream) == 0) {
		return 0;
	}
	figure->linked_entity_id = slot_index_or_linked_entity_id;
	figure->flags &= 0xdffb;
	return figure;
}
