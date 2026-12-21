#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
char* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(char*, int, ...);
#include "Develop/DieGildeAddOn/game/entity_record.h"
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
float gm_GetSeasonPrice(int, unsigned char);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void cm_RequestCopyEntityData(int, int, int, int);
#include "Develop/DieGildeAddOn/game/client_data.h"
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLD 0x00541d80 */
/* ADDRESS: GOLDDE 0x00541b40 */
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id)
{
	char text1[0x400];
	char* found[4];
	ENTITY_SLOT* slot;
	int n;
	int i;
	int j;
	int step;
	int total;
	float fh;
	float fy;

	n = 0;
	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)]);
	for (i = 0; i < 4; i++) {
		char* e;

		e = gm_LookupEntityRecordById(*(int*) (arr + 0x1c + i * 4));
		if (e != 0) {
			found[n] = e;
			n++;
		}
	}
	switch ((unsigned int) cmd) {
	case 0x6c656176: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189c, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if ((found[i][2] == 6 || found[i][2] == 7) && *(int*) (found[i] + 4) != *(int*) (e + 4)) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n - 1 == 0) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b1, 0x1895, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b2, 0x1897);
					io_FormatTextBuffer(text1, (int) "%s%s", b1, b2);
				}
				else {
					io_FormatTextBuffer(text1, 0x1895, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			if (n == 4) {
				int* p;

				io_FormatTextBuffer(text1, 0x1899, obj);
				p = (int*) &gm_EntityIdField;
				do {
					if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
						for (i = 0; i < 4; i++) {
							if (*p == *(int*) (found[i] + 4)) {
								if (i < 4) {
									he_MessageBoxQuickjump(
										*p,
										-1,
										text1,
										0,
										0x5ec,
										*(int*) (obj + 1),
										-1,
										0,
										str_empty
									);
								}
								break;
							}
						}
					}
					p = (int*) ((int) p + 0x87 * 4);
				} while ((int) p < (int) &gm_EntityIdField + 0x65400);
			}
		}
		break;
	}
	case 0x6a6f696e: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189b, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if (found[i][2] == 6 || found[i][2] == 7) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n + 1 == 4) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b2, 0x1894, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b1, 0x1896);
					io_FormatTextBuffer(text1, (int) "%s%s", b2, b1);
				}
				else {
					io_FormatTextBuffer(text1, 0x1894, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
				return;
			}
		}
		break;
	}
	case 0x636c6572: {
		io_FormatTextBuffer(text1, 0x189d, obj);
		for (i = 0; i < n; i++) {
			if (found[i][2] == 6 || found[i][2] == 7) {
				he_MessageBoxQuickjump(
					*(int*) (found[i] + 4),
					-1,
					text1,
					0,
					0x5ec,
					*(int*) (obj + 1),
					-1,
					0,
					str_empty
				);
			}
		}
		return;
		break;
	}
	case 0x65786563: {
		char* e;

		fh = gm_GetSeasonPrice(0x17a, gm_ActiveTownIndex);
		fy = gm_GetSeasonPrice(0x179, gm_ActiveTownIndex);
		step = (fh + fy);
		total = 0;
		io_FormatTextBuffer(text1, 0x189a, obj, step);
		for (i = 0; i < n; i++) {
			e = found[i];
			cm_RequestTransferCurrencyNoKill(slot->entity_id.s32, *(int*) (e + 4), gm_ActiveTownIndex, step);
			total += step;
			if (e[2] == 6 || e[2] == 7) {
				he_MessageBoxQuickjump(*(int*) (e + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			cm_RequestCopyEntityData(slot->entity_id.s32, *(int*) (e + 4), 3, 1);
			cm_RequestCopyEntityData(*(int*) (e + 4), slot->entity_id.s32, 3, 1);
		}
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_FormatTextBuffer(text1, 0x1893, obj, total);
			he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
		}
		for (i = 0; i < n; i++) {
			for (j = 0; j < n; j++) {
				if (i != j) {
					cm_RequestCopyEntityData(*(int*) (found[i] + 4), *(int*) (found[j] + 4), 3, 1);
					cm_RequestCopyEntityData(*(int*) (found[j] + 4), *(int*) (found[i] + 4), 3, 1);
				}
			}
		}
		return;
	}
	case 0x6e657720: {
		int* p;

		io_FormatTextBuffer(text1, 0x1898, obj);
		p = (int*) &gm_EntityIdField;
		do {
			if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
				he_MessageBoxQuickjump(*p, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			p = (int*) ((int) p + 0x87 * 4);
		} while ((int) p < (int) &gm_EntityIdField + 0x65400);
		return;
	}
	}
	return;
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(char*, int, ...);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
float gm_GetSeasonPrice(int, unsigned char);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void cm_RequestCopyEntityData(int, int, int, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_data.h"
/* clang-format on */
extern char str_empty[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* ADDRESS: GOLDTL 0x00549c50 */
/* ADDRESS: GOLDDETL 0x00530130 */
void gm_HandleAllianceCommand(int cmd, int obj, int arr, int id, int extra)
{
	char text1[0x400];
	char* found[4];
	ENTITY_SLOT* slot;
	int n;
	int i;
	int j;
	int step;
	int total;
	float fh;
	float fy;

	n = 0;
	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)]);
	for (i = 0; i < 4; i++) {
		char* e;

		e = gm_LookupEntityRecordById(*(int*) (arr + 0x1c + i * 4));
		if (e != 0) {
			found[n] = e;
			n++;
		}
	}
	switch ((unsigned int) cmd) {
	case 0x6c656176: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189c, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if ((found[i][2] == 6 || found[i][2] == 7) && *(int*) (found[i] + 4) != *(int*) (e + 4)) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n - 1 == 0) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b1, 0x1895, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b2, 0x1897);
					io_FormatTextBuffer(text1, (int) "%s%s", b1, b2);
				}
				else {
					io_FormatTextBuffer(text1, 0x1895, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			if (n == 4) {
				int* p;

				io_FormatTextBuffer(text1, 0x1899, obj);
				p = (int*) &gm_EntityIdField;
				do {
					if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
						for (i = 0; i < 4; i++) {
							if (*p == *(int*) (found[i] + 4)) {
								if (i < 4) {
									he_MessageBoxQuickjump(
										*p,
										-1,
										text1,
										0,
										0x5ec,
										*(int*) (obj + 1),
										-1,
										0,
										str_empty
									);
								}
								break;
							}
						}
					}
					p = (int*) ((int) p + 0x87 * 4);
				} while ((int) p < (int) &gm_EntityIdField + 0x65400);
			}
		}
		break;
	}
	case 0x6a6f696e: {
		char* e;

		e = gm_LookupEntityRecordById(id);
		if (e != 0) {
			io_FormatTextBuffer(text1, 0x189b, obj, *(unsigned short*) e);
			for (i = 0; i < n; i++) {
				if (found[i][2] == 6 || found[i][2] == 7) {
					he_MessageBoxQuickjump(
						*(int*) (found[i] + 4),
						-1,
						text1,
						0,
						0x5ec,
						*(int*) (obj + 1),
						-1,
						0,
						str_empty
					);
				}
			}
			if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
				if (n + 1 == 4) {
					char b1[0x100];
					char b2[0x100];

					io_FormatTextBuffer(b2, 0x1894, obj, *(unsigned short*) e);
					io_FormatTextBuffer(b1, 0x1896);
					io_FormatTextBuffer(text1, (int) "%s%s", b2, b1);
				}
				else {
					io_FormatTextBuffer(text1, 0x1894, obj, *(unsigned short*) e);
				}
				he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
				return;
			}
		}
		break;
	}
	case 0x636c6572: {
		io_FormatTextBuffer(text1, 0x189d, obj);
		for (i = 0; i < n; i++) {
			if (found[i][2] == 6 || found[i][2] == 7) {
				he_MessageBoxQuickjump(
					*(int*) (found[i] + 4),
					-1,
					text1,
					0,
					0x5ec,
					*(int*) (obj + 1),
					-1,
					0,
					str_empty
				);
			}
		}
		return;
		break;
	}
	case 0x65786563: {
		char* e;

		fh = gm_GetSeasonPrice(0x17a, gm_ActiveTownIndex);
		fy = gm_GetSeasonPrice(0x179, gm_ActiveTownIndex);
		step = (fh + fy);
		total = 0;
		io_FormatTextBuffer(text1, 0x189a, obj, step);
		for (i = 0; i < n; i++) {
			e = found[i];
			cm_RequestTransferCurrencyNoKill(slot->entity_id.s32, *(int*) (e + 4), gm_ActiveTownIndex, step);
			total += step;
			if (e[2] == 6 || e[2] == 7) {
				he_MessageBoxQuickjump(*(int*) (e + 4), -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			cm_RequestCopyEntityData(slot->entity_id.s32, *(int*) (e + 4), 3, 1);
			cm_RequestCopyEntityData(*(int*) (e + 4), slot->entity_id.s32, 3, 1);
		}
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_FormatTextBuffer(text1, 0x1893, obj, total);
			he_MessageBoxQuickjump(slot->entity_id.s32, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
		}
		for (i = 0; i < n; i++) {
			for (j = 0; j < n; j++) {
				if (i != j) {
					cm_RequestCopyEntityData(*(int*) (found[i] + 4), *(int*) (found[j] + 4), 3, 1);
					cm_RequestCopyEntityData(*(int*) (found[j] + 4), *(int*) (found[i] + 4), 3, 1);
				}
			}
		}
		return;
	}
	case 0x6e657720: {
		int* p;

		io_FormatTextBuffer(text1, 0x1898, obj);
		p = (int*) &gm_EntityIdField;
		do {
			if ((*(char*) ((int) p - 2) == 6 || *(char*) ((int) p - 2) == 7) && *p != slot->entity_id.s32) {
				he_MessageBoxQuickjump(*p, -1, text1, 0, 0x5ec, *(int*) (obj + 1), -1, 0, str_empty);
			}
			p = (int*) ((int) p + 0x87 * 4);
		} while ((int) p < (int) &gm_EntityIdField + 0x65400);
		return;
	}
	}
	return;
}
#endif
