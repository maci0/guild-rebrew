#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"

/* Relation-matrix command body at +0x10: source/target ids, delta, kind,
 * float factor and mode. Offsets and widths are the indexed reads below. */
#pragma pack(push, 1)
typedef struct {
	char command_prefix[0x10];
	int source_id;
	int target_id;
	int delta;
	int kind;
	float factor;
	int mode;
} CM_RELATION_MATRIX_CMD;
#pragma pack(pop)

/* Updates one slot's relation matrix for the given update kind and mode.
 * Native body: 889 bytes at 0x004c8de0. */
/* ADDRESS: GOLD 0x004c8240 */
/* ADDRESS: GOLDTL 0x004c8de0 */
/* ADDRESS: GOLDDETL 0x004b65c0 */
int cm_ExUpdateRelationMatrix(int* packet_words, unsigned char* changed)
{
	CM_RELATION_MATRIX_CMD* cmd;
	char* target_delta_cell;
	int row_index;
	int column_index;
	int source_entity_id;
	int target_entity_id;
	unsigned int lookup_slot_index;
	unsigned int target_slot_index;
	unsigned int mode;
	int kind;
	int excluded_entity_id;
	int relation_value;
	int upper_threshold;
	int lower_threshold;
	int upper_adjustment;
	int lower_adjustment;

	cmd = (CM_RELATION_MATRIX_CMD*) packet_words;
	source_entity_id = cm_ResolveSpecialEntityId((int) cmd, cmd->source_id);
	cmd->source_id = source_entity_id;
	target_entity_id = cm_ResolveSpecialEntityId((int) cmd, cmd->target_id);
	cmd->target_id = target_entity_id;
	kind = cmd->kind;

	if (kind == 4) {
		mode = (unsigned int) cmd->mode <= 0 ? 0 : (unsigned int) cmd->mode >= 4 ? 4 : cmd->mode;
		if (mode <= 0) {
			upper_threshold = 0x64;
			lower_threshold = -0x4b;
			upper_adjustment = -5;
			lower_adjustment = 0xb;
		}
		else if (mode == 4) {
			upper_threshold = 0x28;
			lower_threshold = -0x73;
			upper_adjustment = -0x14;
			lower_adjustment = 3;
		}
		else if (mode == 3) {
			upper_threshold = 0x37;
			lower_threshold = -0x69;
			upper_adjustment = -0x10;
			lower_adjustment = 5;
		}
		else if (mode == 2) {
			upper_threshold = 0x46;
			lower_threshold = -0x5f;
			upper_adjustment = -0xc;
			lower_adjustment = 7;
		}
		else if (mode == 1) {
			upper_threshold = 0x55;
			lower_threshold = -0x55;
			upper_adjustment = -8;
			lower_adjustment = 9;
		}
		else {
			upper_threshold = 0x64;
			lower_threshold = -0x4b;
			upper_adjustment = -5;
			lower_adjustment = 0xb;
		}
		for (row_index = 0; row_index < 0x300; row_index++) {
			for (column_index = 0; column_index < 0x300; column_index++) {
				relation_value = (signed char) gm_EntityRelationMatrix[row_index][column_index];
				if (row_index != column_index &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[row_index].entity_index != 0xffff &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[column_index].entity_index != 0xffff) {
					if (relation_value > upper_threshold) {
						relation_value += upper_adjustment;
					}
					else if (relation_value < lower_threshold) {
						relation_value += lower_adjustment;
					}
					if (relation_value > -0x7f) {
						if (relation_value >= 0x7f) {
							relation_value = 0x7f;
						}
					}
					else {
						relation_value = -0x7f;
					}
					gm_EntityRelationMatrix[row_index][column_index] = (signed char) relation_value;
				}
			}
		}
	}
	else {
		for (lookup_slot_index = 0; lookup_slot_index < 0x300; lookup_slot_index++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_id == target_entity_id) {
				break;
			}
		}
		if (lookup_slot_index >= 0x300 ||
			((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_index == 0xffff) {
			return 1;
		}
		if (kind == 3) {
			excluded_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].relationship_id;
			target_delta_cell = &gm_RelationDeltaMatrix[0][lookup_slot_index];
			for (row_index = 0; row_index < 0x300; row_index++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[row_index].entity_id != excluded_entity_id) {
					*target_delta_cell = (int) ((float) *target_delta_cell * cmd->factor);
				}
				target_delta_cell += 0x300;
			}
		}
		else {
			target_slot_index = lookup_slot_index;
			for (lookup_slot_index = 0; lookup_slot_index < 0x300; lookup_slot_index++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_id == source_entity_id) {
					break;
				}
			}
			if (lookup_slot_index >= 0x300 ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[lookup_slot_index].entity_index == 0xffff) {
				return 1;
			}
			if (kind == 2) {
				relation_value = (signed char) gm_EntityRelationMatrix[lookup_slot_index][target_slot_index];
				gm_RelationDeltaMatrix[lookup_slot_index][target_slot_index] = 0;
				relation_value += cmd->delta;
				if (relation_value >= -0x7f) {
					if (relation_value >= 0x7f) {
						relation_value = 0x7f;
					}
				}
				else {
					relation_value = -0x7f;
				}
				gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
			}
			else if (kind == 1) {
				relation_value =
					(signed char) gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] + cmd->delta;
				if (relation_value >= -0x7f) {
					if (relation_value >= 0x7f) {
						relation_value = 0x7f;
					}
				}
				else {
					relation_value = -0x7f;
				}
				gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
				if (cmd->delta >= 0) {
					relation_value = relation_value / 2;
				}
				relation_value += (signed char) gm_RelationDeltaMatrix[lookup_slot_index][target_slot_index];
				if (relation_value >= -0x7f) {
					if (relation_value >= 0x7f) {
						relation_value = 0x7f;
					}
				}
				else {
					relation_value = -0x7f;
				}
				gm_RelationDeltaMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
			}
			else if (kind == 0) {
				relation_value =
					(signed char) gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] + cmd->delta;
				if (relation_value >= -0x7f) {
					if (relation_value >= 0x7f) {
						relation_value = 0x7f;
					}
				}
				else {
					relation_value = -0x7f;
				}
				gm_EntityRelationMatrix[lookup_slot_index][target_slot_index] = (signed char) relation_value;
			}
		}
	}
	if (changed == 0) {
		return 0;
	}
	*changed = 1;
	return 0;
}
