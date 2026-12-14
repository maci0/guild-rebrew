#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_matrices.h"

/* Relation-matrix command body at +0x10: source/target ids, delta, kind,
 * float factor and mode. Offsets and widths are the indexed reads below. */
#pragma pack(push, 1)
typedef struct {
	char pad_0[0x10];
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
/* ADDRESS: GOLDDE 0x004b65c0 */
int cm_ExUpdateRelationMatrix(int* a, unsigned char* changed)
{
	CM_RELATION_MATRIX_CMD* cmd;
	char* p;
	int i;
	int j;
	int r1;
	int idx5;
	unsigned int idx4;
	unsigned int idx5idx;
	unsigned int mode;
	int kind;
	int e;
	int v;
	int hi;
	int lo;
	int hiadd;
	int loadd;

	cmd = (CM_RELATION_MATRIX_CMD*) a;
	r1 = cm_ResolveSpecialEntityId((int) cmd, cmd->source_id);
	cmd->source_id = r1;
	idx5 = cm_ResolveSpecialEntityId((int) cmd, cmd->target_id);
	cmd->target_id = idx5;
	kind = cmd->kind;

	if (kind == 4) {
		mode = (unsigned int) cmd->mode <= 0 ? 0 : (unsigned int) cmd->mode >= 4 ? 4 : cmd->mode;
		if (mode <= 0) {
			hi = 0x64;
			lo = -0x4b;
			hiadd = -5;
			loadd = 0xb;
		}
		else if (mode == 4) {
			hi = 0x28;
			lo = -0x73;
			hiadd = -0x14;
			loadd = 3;
		}
		else if (mode == 3) {
			hi = 0x37;
			lo = -0x69;
			hiadd = -0x10;
			loadd = 5;
		}
		else if (mode == 2) {
			hi = 0x46;
			lo = -0x5f;
			hiadd = -0xc;
			loadd = 7;
		}
		else if (mode == 1) {
			hi = 0x55;
			lo = -0x55;
			hiadd = -8;
			loadd = 9;
		}
		else {
			hi = 0x64;
			lo = -0x4b;
			hiadd = -5;
			loadd = 0xb;
		}
		for (i = 0; i < 0x300; i++) {
			for (j = 0; j < 0x300; j++) {
				v = (signed char) gm_EntityRelationMatrix[i][j];
				if (i != j && ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
					((ENTITY_RECORD*) gm_EntitySlotTable)[j].entity_index != 0xffff) {
					if (v > hi) {
						v += hiadd;
					}
					else if (v < lo) {
						v += loadd;
					}
					if (v <= -0x7f) {
						v = -0x7f;
					}
					else if (v >= 0x7f) {
						v = 0x7f;
					}
					gm_EntityRelationMatrix[i][j] = (signed char) v;
				}
			}
		}
	}
	else {
		for (idx4 = 0; idx4 < 0x300; idx4++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[idx4].entity_id == idx5) {
				break;
			}
		}
		if (idx4 >= 0x300 || ((ENTITY_RECORD*) gm_EntitySlotTable)[idx4].entity_index == 0xffff) {
			return 1;
		}
		if (kind == 3) {
			e = ((ENTITY_RECORD*) gm_EntitySlotTable)[idx4].relationship_id;
			p = &gm_RelationDeltaMatrix[0][idx4];
			for (i = 0; i < 0x300; i++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id != e) {
					*p = (int) ((float) *p * cmd->factor);
				}
				p += 0x300;
			}
		}
		else {
			idx5idx = idx4;
			for (idx4 = 0; idx4 < 0x300; idx4++) {
				if (((ENTITY_RECORD*) gm_EntitySlotTable)[idx4].entity_id == r1) {
					break;
				}
			}
			if (idx4 >= 0x300 || ((ENTITY_RECORD*) gm_EntitySlotTable)[idx4].entity_index == 0xffff) {
				return 1;
			}
			if (kind == 2) {
				v = (signed char) gm_EntityRelationMatrix[idx4][idx5idx];
				gm_RelationDeltaMatrix[idx4][idx5idx] = 0;
				v += cmd->delta;
				if (v >= -0x7f) {
					if (v >= 0x7f) {
						v = 0x7f;
					}
				}
				else {
					v = -0x7f;
				}
				gm_EntityRelationMatrix[idx4][idx5idx] = (signed char) v;
			}
			else if (kind == 1) {
				v = (signed char) gm_EntityRelationMatrix[idx4][idx5idx] + cmd->delta;
				if (v >= -0x7f) {
					if (v >= 0x7f) {
						v = 0x7f;
					}
				}
				else {
					v = -0x7f;
				}
				gm_EntityRelationMatrix[idx4][idx5idx] = (signed char) v;
				if (cmd->delta >= 0) {
					v = v / 2;
				}
				v += (signed char) gm_RelationDeltaMatrix[idx4][idx5idx];
				if (v >= -0x7f) {
					if (v >= 0x7f) {
						v = 0x7f;
					}
				}
				else {
					v = -0x7f;
				}
				gm_RelationDeltaMatrix[idx4][idx5idx] = (signed char) v;
			}
			else if (kind == 0) {
				v = (signed char) gm_EntityRelationMatrix[idx4][idx5idx] + cmd->delta;
				if (v >= -0x7f) {
					if (v >= 0x7f) {
						v = 0x7f;
					}
				}
				else {
					v = -0x7f;
				}
				gm_EntityRelationMatrix[idx4][idx5idx] = (signed char) v;
			}
		}
	}
	if (changed == 0) {
		return 0;
	}
	*changed = 1;
	return 0;
}
