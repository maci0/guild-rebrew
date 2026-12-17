#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
extern int he_MaxActiveEventIndex, he_ActiveActionCount;
#include "Develop/Units/m_alloc/m_alloc.h"
extern char str_messagebox[11];
extern char str_f3_alwin_t_d[13];
extern int he_ActionSlots;
extern int he_EventDeals;

/* ADDRESS: GOLD 0x0051fbc0 */
/* ADDRESS: GOLDTL 0x00524b50 */
/* ADDRESS: GOLDDETL 0x0050de20 */
int ls_LoadActionsAndEvents(void* stream)
{
	unsigned char *record_bytes, *message_data;
	int record_count, action_payload_size, slot_index, entry_index;

	he_FreeAllActions();
	if (!ls_ReadVfsDataChecked(&record_count, 4, 1, stream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked(&action_payload_size, 4, 1, stream)) {
		return 0;
	}
	slot_index = 0;
	he_LastEventSlot = 0;
	he_MaxActiveEventIndex = 0;
	he_ActiveActionCount = slot_index;
	if (record_count > 0) {
		do {
			record_bytes = (unsigned char*) (&he_ActionSlots + slot_index * 0x53);
			if (!ls_ReadVfsDataChecked(record_bytes + 0x00, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x04, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x08, 2, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x0c, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x10, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x14, 0x30, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x44, 0x0e, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x52, 0x0e, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x60, 0x0e, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x70, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x78, 1, 1, stream)) {
				return 0;
			}
			if (ls_SaveVersion >= 0x1002f) {
				for (entry_index = 0; entry_index < 8; entry_index++) {
					if (!ls_ReadVfsDataChecked(record_bytes + 0x8c + 4 * entry_index, 4, 1, stream)) {
						return 0;
					}
				}
			}
			*(int*) (record_bytes + 0x7c) = 0;
			*(int*) (record_bytes + 0x80) = 0;
			if (!ls_ReadVfsDataChecked(record_bytes + 0x80, 4, 1, stream)) {
				return 0;
			}
			if (*(int*) (record_bytes + 0x80) != 0) {
				message_data = m_alloc(0x400, str_messagebox);
				*(unsigned char**) (record_bytes + 0x7c) = message_data;
				if (!ls_ReadVfsDataChecked(message_data, *(int*) (record_bytes + 0x80), 1, stream)) {
					return 0;
				}
			}
			if (record_bytes[0x00] == 0x0c) {
				if (!ls_ReadVfsDataChecked(record_bytes + 0xac, action_payload_size, 1, stream)) {
					return 0;
				}
				*(unsigned char**) (record_bytes + 0xbc) = m_alloc(0x58, str_f3_alwin_t_d);
			}
			else if (record_bytes[0x00] == 0x0d) {
				if (!ls_ReadVfsDataChecked(record_bytes + 0xac, action_payload_size, 1, stream)) {
					return 0;
				}
				*(int*) (record_bytes + 0xbc) = -1;
				if (*(int*) (record_bytes + 0x70) == 6) {
					record_bytes[0xd0] = 0;
				}
			}
			else {
				if (!ls_ReadVfsDataChecked(record_bytes + 0xac, action_payload_size, 1, stream)) {
					return 0;
				}
			}
			if (record_bytes[0x78] & 8) {
				slot_index = he_MaxActiveEventIndex;
				*(unsigned char**) (0x7d1980 + 4 * slot_index) = record_bytes;
				he_MaxActiveEventIndex = slot_index + 1;
			}
			slot_index = ++he_ActiveActionCount;
		} while (slot_index < record_count);
	}
	he_LastEventSlot = slot_index;
	if (!ls_ReadVfsDataChecked(&record_count, 4, 1, stream)) {
		return 0;
	}
	{
		for (record_bytes = (unsigned char*) &he_EventDeals, slot_index = 0; slot_index < record_count;
			 slot_index++, record_bytes += 0xa4) {
			*(int*) record_bytes = 0;
			if (!ls_ReadVfsDataChecked(record_bytes + 0x00, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x04, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x08, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x0c, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x10, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x14, 0x0e, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x22, 0x80, 1, stream)) {
				return 0;
			}
		}
	}
	if (!ls_ReadVfsDataChecked(&record_count, 4, 1, stream)) {
		return 0;
	}
	if (0 < record_count) {
		record_bytes = (unsigned char*) 0x7dcae4;
		entry_index = 0;
		do {
			if (!ls_ReadVfsDataChecked(record_bytes - 4, 1, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x00, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x04, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x08, 4, 1, stream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(record_bytes + 0x0c, 0x40, 1, stream)) {
				return 0;
			}
			record_bytes += 0x50;
		} while (++entry_index < record_count);
	}
	return 1;
}
