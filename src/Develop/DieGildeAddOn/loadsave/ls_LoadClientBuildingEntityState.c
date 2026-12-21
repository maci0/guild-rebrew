#include "Develop/DieGildeAddOn/auxillary/bk_box.h"
/* Client building-table reader. Stream is an opaque VFS pointer, not a VFS_FILE. */

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
void gm_ResetAllEntities(void);
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

int ahm_AllocAhmInfo(void* stream, int entity);
int gv_AllocGraveyardField(unsigned char* entity);
void* realloc(void* p, unsigned int size);
void* memset(void* dst, int value, unsigned int count);

extern unsigned char* g_entity_ptr;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x0051d580 */
/* ADDRESS: GOLDTL 0x00522510 */
/* ADDRESS: GOLDDETL 0x0050b7e0 */
/* ADDRESS: GOLDDE 0x0051d550 */
int ls_LoadClientBuildingEntityState(void* stream)
{
	int entityCount;
	int entityIndex;
	char* entityRecord;
	int load_result;
	int* stateField;
	int legacyData;
	register int invalid_value;

	gm_ResetAllEntities();

	if (!ls_ReadVfsDataChecked(&entityCount, 4, 1, stream)) {
		return 0;
	}

	entityIndex = 0;
	if (0 < entityCount) {
		invalid_value = -1;
		while (entityIndex < entityCount) {
			entityRecord = (char*) (g_entity_ptr + entityIndex * 0xa9);

			if (!ls_ReadVfsDataChecked(entityRecord, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x01, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x05, 0x20, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x25, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x27, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x29, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x2b, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x2f, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x34, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x35, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x39, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x3d, 4, 1, stream)) {
				return 0;
			}

			stateField = (int*) (entityRecord + 0x41);
			if (!ls_ReadVfsDataChecked(stateField, 4, 1, stream)) {
				return 0;
			}
			if (*stateField > 4) {
				*stateField = 2;
			}

			if (!ls_ReadVfsDataChecked(entityRecord + 0x45, 4, 1, stream)) {
				return 0;
			}

			if (ls_SaveVersion >= 0x10028) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x49, 4, 1, stream)) {
					return 0;
				}
			}

			if (ls_SaveVersion < 0x10032) {
				if (!ls_ReadVfsDataChecked(&legacyData, 4, 1, stream)) {
					return 0;
				}
			}

			if (ls_SaveVersion >= 0x10057) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x4d, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(entityRecord + 0x51, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(entityRecord + 0x55, 4, 1, stream)) {
					return 0;
				}
			}

			if (!ls_ReadVfsDataChecked(entityRecord + 0x5a, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(entityRecord + 0x5c, 1, 1, stream)) {
				return 0;
			}

			if (entityRecord[0] == 0x1e) {
				((BUILDING_RECORD*) entityRecord)->plant_map.s32 = (int) m_alloc(0x600, "f3g:PlantMap");
				for (load_result = 0; load_result < 0x40; load_result++) {
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 4),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 8),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 9),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xa),
							2,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0x10),
							4,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xc),
							1,
							1,
							stream
						)) {
						return 0;
					}
					if (!ls_ReadVfsDataChecked(
							(void*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0xd),
							1,
							1,
							stream
						)) {
						return 0;
					}
					*(int*) (((BUILDING_RECORD*) entityRecord)->plant_map.s32 + load_result * 0x18 + 0x14) = 0;
				}
			}
			else if (entityRecord[0] == 0x48 || entityRecord[0] == 0x49 || entityRecord[0] == 0x4a) {
				if (ls_SaveVersion >= 0x10047) {
					load_result = ls_LoadGraveyardData(stream, (unsigned char*) entityRecord);
				}
				else {
					if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
						return 0;
					}
					((BUILDING_RECORD*) entityRecord)->f_65.s32 = gv_AllocGraveyardField((unsigned char*) entityRecord);
					goto label_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else if (entityRecord[0] == 0x4b || entityRecord[0] == 0x4c || entityRecord[0] == 0x4d) {
				if (ls_SaveVersion >= 0x10049) {
					load_result = ahm_AllocAhmInfo(stream, (int) entityRecord);
				}
				else {
					int* ahm_info;
					if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
						return 0;
					}
					ahm_info = m_alloc(0x3c, "AHM_INFO");
					((BUILDING_RECORD*) entityRecord)->f_65.s32 = (int) ahm_info;
					*ahm_info = invalid_value;
					goto label_tail;
				}
				if (load_result == 0) {
					return 0;
				}
			}
			else {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x65, 0x30, 1, stream)) {
					return 0;
				}
			}

		label_tail:
			if (ls_SaveVersion >= 0x10043) {
				if (!ls_ReadVfsDataChecked(entityRecord + 0x99, 0x10, 1, stream)) {
					return 0;
				}
			}
			else {
				memset(entityRecord + 0x99, 0, 0x10);
				((BUILDING_RECORD*) entityRecord)->f_99 |= 1;
				((BUILDING_RECORD*) entityRecord)->f_a5 = invalid_value;
			}

			((BUILDING_RECORD*) entityRecord)->f_30 = 0x1388;
			((BUILDING_RECORD*) entityRecord)->smoke_script_id = invalid_value;
			entityIndex++;
		}
	}

	if (!ls_ReadVfsDataChecked(&g_aux_entity_count, 4, 1, stream)) {
		return 0;
	}

	g_aux_entity_buffer = realloc((void*) g_aux_entity_buffer, g_aux_entity_count * 0x60);
	for (load_result = 0; load_result < g_aux_entity_count; load_result++) {
		if (!ls_ReadVfsDataChecked((void*) ((char*) g_aux_entity_buffer + load_result * 0x60), 0x40, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) g_aux_entity_buffer + load_result * 0x60 + 0x40),
				0x10,
				1,
				stream
			)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(
				(void*) ((char*) g_aux_entity_buffer + load_result * 0x60 + 0x50),
				0x10,
				1,
				stream
			)) {
			return 0;
		}
	}

	return 1;
}
