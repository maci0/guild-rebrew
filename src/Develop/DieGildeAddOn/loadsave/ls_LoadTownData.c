extern char* txt_TextEntries[];
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"

#include <string.h>
int sprintf(char* buf, const char* fmt, ...);
int txt_FindEntryIndex(const char* name);

/* ADDRESS: GOLD 0x0051f0b0 */
/* ADDRESS: GOLDTL 0x00524040 */
/* ADDRESS: GOLDDETL 0x0050d310 */
/* ADDRESS: GOLDDE 0x0051f080 */
int ls_LoadTownData(void* stream)
{
	char town_info_text_key[256];
	int season_entry_count;
	int town_header_cursor;
	int season_cursor_or_text_index;

	season_entry_count = 0x3e;
	if (ls_FileVersion >= 0x10048) {
		if (!ls_ReadVfsDataChecked(&season_entry_count, 4, 1, stream)) {
			return 0;
		}
	}

	for (season_cursor_or_text_index = (int) gm_SeasonTable + 8;
		 season_cursor_or_text_index < (int) gm_SeasonTable + 0xd4d8;
		 season_cursor_or_text_index += 0x2a90) {
		char* record_field_cursor;
		int i;
		char* season_header;

		season_header = (char*) (season_cursor_or_text_index - 8);
		if (!ls_ReadVfsDataChecked(season_header, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(season_header + 4, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(season_header + 8, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(season_header + 0xc, 4, 1, stream)) {
			return 0;
		}

		i = 0;
		if (season_entry_count > 0) {
			record_field_cursor = (char*) (season_cursor_or_text_index + 0x10);
			do {
				char* season_entry;

				season_entry = record_field_cursor - 8;
				if (!ls_ReadVfsDataChecked(season_entry, 2, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 4, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 8, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0xc, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x20, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x24, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x30, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x34, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x38, 4, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x3c, 2, 1, stream)) {
					return 0;
				}
				if (!ls_ReadVfsDataChecked(season_entry + 0x2c, 4, 1, stream)) {
					return 0;
				}
				i++;
				record_field_cursor += 0x80;
			} while (i < season_entry_count);
		}
	}

	town_header_cursor = (int) (gm_TownTable + 0x48);
	while (town_header_cursor < (int) (gm_TownTable + 0xc18)) {
		char* town_position_fields;
		char* town_record;
		char* record_field_cursor;
		int i;

		town_position_fields = (char*) (town_header_cursor - 8);
		town_record = (char*) (town_header_cursor - 0x48);
		if (!ls_ReadVfsDataChecked(town_position_fields - 0x40, 0x20, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields, 8, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 8, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0xc, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x10, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x14, 2, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x18, 8, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x20, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_position_fields + 0x21, 1, 1, stream)) {
			return 0;
		}

		i = 0;
		record_field_cursor = (char*) (town_header_cursor + 0x1c);
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 8, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 8;
		} while (i < 10);

		i = 0;
		record_field_cursor = town_record + 0xb4;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 8, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 8;
		} while (i < 10);

		if (!ls_ReadVfsDataChecked(town_record + 0x104, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x105, 1, 1, stream)) {
			return 0;
		}

		i = 0;
		record_field_cursor = town_record + 0x108;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 4, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 4;
		} while (i < 4);

		i = 0;
		record_field_cursor = town_record + 0x118;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 4, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 4;
		} while (i < 4);

		if (!ls_ReadVfsDataChecked(town_record + 0x128, 4, 1, stream)) {
			return 0;
		}

		for (i = 0; i < 0xb; i++) {
			if (!ls_ReadVfsDataChecked(town_record + 0x12c + i, 1, 1, stream)) {
				return 0;
			}
		}

		if (!ls_ReadVfsDataChecked(town_record + 0x137, 1, 1, stream)) {
			return 0;
		}

		for (i = 0; i < 7; i++) {
			if (!ls_ReadVfsDataChecked(town_record + 0x138 + i, 1, 1, stream)) {
				return 0;
			}
		}

		if (!ls_ReadVfsDataChecked(town_record + 0x13f, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x140, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x141, 1, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x142, 1, 1, stream)) {
			return 0;
		}

		i = 0;
		record_field_cursor = town_record + 0x144;
		do {
			if (!ls_ReadVfsDataChecked(record_field_cursor, 0x12, 1, stream)) {
				return 0;
			}
			i++;
			record_field_cursor += 0x12;
		} while (i < 8);

		if (!ls_ReadVfsDataChecked(town_record + 0x1d4, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x1d8, 4, 1, stream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(town_record + 0x1dc, 0xd0, 1, stream)) {
			return 0;
		}
		if (ls_FileVersion >= 0x10037) {
			if (!ls_ReadVfsDataChecked(town_record + 0x2ec, 8, 1, stream)) {
				return 0;
			}
		}
		town_header_cursor += 0x2f4;
	}

	sprintf(town_info_text_key, "_STADTAUSWAHL_%s_INFO+0", gm_TownTable);
	_strupr(town_info_text_key);
	season_cursor_or_text_index = txt_FindEntryIndex(town_info_text_key);
	if (season_cursor_or_text_index != -1) {
		int delta;
		char* s;
		char c;

		delta = (int) (gm_TownTable + 0x20);
		s = txt_TextEntries[season_cursor_or_text_index];
		delta = delta - (int) s;
		do {
			c = *s;
			*(char*) ((int) s + delta) = c;
			s++;
		} while (c != 0);
		return 1;
	}
	{
		char* s;
		char* d;

		s = gm_TownTable;
		d = s + 0x20;
		strcpy(d, s);
	}
	return 1;
}
