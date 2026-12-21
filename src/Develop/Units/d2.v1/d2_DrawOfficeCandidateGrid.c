#include "Develop/DieGildeAddOn/game/game_data.h"
int d2_AddWindowValueGauge();
int d2_AddElementToWindow();
#include "d2_gui.h"
extern char str_1N7[5];
extern char str_s_1N7[8];
extern char str_1N5[5];
int d2_SetElementEnabled();
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int io_FormatTextBuffer();
int d2_ShowCenteredText();
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDTL 0x005c9f10 */
/* ADDRESS: GOLDDETL 0x005ab9a0 */
/* ADDRESS: GOLDDE 0x005bdb60 */
int d2_DrawOfficeCandidateGrid(
	int unused_window_id,
	int layout_mode,
	int target_filter_address,
	int candidate_count,
	int candidate_grid_address,
	unsigned short* reference_entity
)
{
	char v1;
	unsigned short* entity;
	int valid_layout;
	int v5;
	int card_center_x;
	int v10;
	int card_left_x;
	int v12;
	int* card_record_cursor;
	int card_index;
	char caption[256];

	if (layout_mode == 1 || layout_mode == 2 || layout_mode == 3) {
		*(int*) (candidate_grid_address + 0x80) = 0x65;
		*(int*) (candidate_grid_address + 0x10) = 0xca;
		*(int*) (candidate_grid_address + 0x48) = 0xca;
		*(int*) (candidate_grid_address + 0xb8) = 0x12f;
		*(int*) (candidate_grid_address + 0x14) = 0;
		*(int*) (candidate_grid_address + 0x4c) = 0x80;
		*(int*) (candidate_grid_address + 0x84) = 0x100;
	}
	else if (layout_mode == 4 || layout_mode == 5 || layout_mode == 6) {
		v5 = 0xca;
		*(int*) (candidate_grid_address + 0x10) = v5;
		*(int*) (candidate_grid_address + 0xf0) = v5;
		*(int*) (candidate_grid_address + 0x48) = 0x65;
		v5 = 0x80;
		*(int*) (candidate_grid_address + 0x4c) = v5;
		*(int*) (candidate_grid_address + 0x84) = v5;
		*(int*) (candidate_grid_address + 0x80) = 0x12f;
		v5 = 0;
		*(int*) (candidate_grid_address + 0xb8) = v5;
		*(int*) (candidate_grid_address + 0x128) = 0x194;
		*(int*) (candidate_grid_address + 0x14) = v5;
		v5 = 0x100;
		*(int*) (candidate_grid_address + 0xf4) = v5;
		*(int*) (candidate_grid_address + 300) = v5;
	}
	else if (layout_mode == 8) {
		*(int*) (candidate_grid_address + 0x10) = 0x12f;
		*(int*) (candidate_grid_address + 0x14) = 0;
		*(int*) (candidate_grid_address + 0x48) = 0x65;
		*(int*) (candidate_grid_address + 0xb8) = 0x12f;
		*(int*) (candidate_grid_address + 0x4c) = 0;
		*(int*) (candidate_grid_address + 0x80) = 0xca;
		*(int*) (candidate_grid_address + 0xf0) = 0x65;
		*(int*) (candidate_grid_address + 0x84) = 0x80;
		*(int*) (candidate_grid_address + 0xf4) = 0x100;
	}
	else {
		valid_layout = 0;
		goto start_candidate_cards;
	}
	*(int*) (candidate_grid_address + 0xbc) = 0x100;
	valid_layout = 1;
start_candidate_cards:
	card_index = 0;
	if (candidate_count <= 0) {
		return 0;
	}
	card_record_cursor = (int*) (candidate_grid_address + 0x18);
	do {
		if (!valid_layout) {
			return 0;
		}
		card_center_x = card_record_cursor[-2] + 0x65;
		v10 = card_record_cursor[-1] + 0x23;
		card_left_x = card_center_x - (int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) / 2;
		v5 = d2_AddElementToWindow(card_left_x, v10, 0x5da, d2_CurrentWindowId);
		card_record_cursor[-5] = v5;
		card_record_cursor[-4] = -1;
		if (card_record_cursor[-6]) {
			v1 = *(char*) (card_record_cursor[-6] + 2);
			if (v1 == 6 || v1 == 7 || v1 == 5) {
				d2_AddElementToWindow(
					card_left_x - 0x20,
					v10,
					*(unsigned int*) (card_record_cursor[-6] + 0x54),
					d2_CurrentWindowId
				);
			}
			v5 = d2_AddElementToWindow(
				((card_center_x -
				  (int) *(short*) ((int) d2_FileObjTable + 0x50 + *(int*) (card_record_cursor[-6] + 0x18c) * 0x54) /
					  2) -
				 3),
				v10 + 1,
				*(int*) (card_record_cursor[-6] + 0x18c),
				d2_CurrentWindowId
			);
			*card_record_cursor = v5;
			d2_AddElementToWindow(card_left_x + 3, v10 + 3, card_record_cursor[1], d2_CurrentWindowId);
			if (card_record_cursor[2]) {
				d2_AddElementToWindow(
					card_left_x + 3,
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebda) + -0x13 + v10,
					card_record_cursor[2],
					d2_CurrentWindowId
				);
			}
			if (card_record_cursor[3]) {
				d2_AddElementToWindow(
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) + -0x10 + card_left_x,
					v10 + 3,
					card_record_cursor[3],
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
				(int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) + -0x10 + card_left_x,
				(int) *(short*) ((int) d2_FileObjTable + 0x1ebda) + -0x13 + v10,
				card_record_cursor[4],
				d2_CurrentWindowId
			);
			if (layout_mode != 8) {
				entity = (unsigned short*) card_record_cursor[-6];
				v1 = *(char*) ((int) entity + 9);
				v12 = -(unsigned int) v1 & 10;
				v12 += 0x114;
				v12 += (unsigned int) *(unsigned char*) ((int) entity + 0xd);
				io_FormatTextBuffer(caption, (int) str_s_1N7, v12, *entity);
				d2_ShowCenteredText(caption, card_center_x, card_record_cursor[-1], 0xca, 0x56);
				io_FormatTextBuffer(caption, (int) str_1N5, *(unsigned short*) card_record_cursor[-6]);
				d2_ShowCenteredText(caption, card_center_x, card_record_cursor[-1] + 0xf, 0xca, 0x56);
			}
			else {
				v12 = *(int*) &((unsigned short*) card_record_cursor[-6])[0xe6];
				if (v12 & 0x1000) {
					v12 = 0x26;
				}
				else if (v12 & 0x2000) {
					v12 = 0x27;
				}
				else if (v12 & 0x800) {
					v12 = 0x25;
				}
				else if (v12 & 0x400) {
					v12 = 0x24;
				}
				else {
					v12 = (v12 & 0x200) ? -1 : 0;
					v12 &= 0x23;
				}
				io_FormatTextBuffer(caption, (int) str_1N7, *(unsigned short*) card_record_cursor[-6]);
				d2_ShowCenteredText(caption, card_center_x, card_record_cursor[-1], 0xca, 0x56);
				v1 = *(char*) (card_record_cursor[-6] + 9);
				v10 = -(unsigned int) v1 & 0x28;
				v10 += 0x253;
				v10 += v12;
				io_FormatTextBuffer(caption, "%s", v10);
				d2_ShowCenteredText(caption, card_center_x, card_record_cursor[-1] + 0xf, 0xca, 0x56);
			}
			entity = reference_entity;
			if ((unsigned short*) card_record_cursor[-6] != reference_entity &&
				*(char*) &((unsigned short*) card_record_cursor[-6])[1] != 6) {
				v5 = d2_AddWindowValueGauge(
					card_center_x - 0x23,
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebda) + 5 + v10,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				card_record_cursor[-4] = v5;
				if (*(char*) &((unsigned short*) card_record_cursor[-6])[1] == 7) {
					d2_SetElementValue(v5, 0, 100, 0);
				}
				else {
					v5 = gm_CalcEntityFavor(*entity, *(unsigned short*) card_record_cursor[-6], 1);
					d2_SetElementValue(card_record_cursor[-4], 0, 100, v5);
				}
				d2_SetElementEnabled(card_record_cursor[-4], 1);
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[card_record_cursor[-4]].value_04c = 1;
#else
				((D2_CONTROL_TL*) ((int) d2_Controls))[card_record_cursor[-4]].value_05c = 1;
#endif
			}
			if (entity != 0 && *(char*) &entity[1] == 6 &&
				*(int*) (card_record_cursor[-6] + 0x210) == *(int*) &entity[2]) {
				d2_AddElementToWindow(
					(int) *(short*) ((int) d2_FileObjTable + 0x1ebd8) + card_left_x,
					v10,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (target_filter_address == 0 || gm_MatchesTargetFilter(
												  gm_LocalPlayerSlot,
												  *(unsigned short*) card_record_cursor[-6],
												  (unsigned char*) target_filter_address,
												  0
											  ) != 0) {
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[card_record_cursor[-5]].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_Controls)[card_record_cursor[-5]].flags_1c0 = 3;
				*(int*) (&((D2_CONTROL_GOLD*) d2_Controls)[card_record_cursor[-5]].unknown_2e8) =
					card_record_cursor[-6];
#else
				((D2_CONTROL_TL*) ((int) d2_Controls))[card_record_cursor[-5]].value_05c = 1;
				((D2_CONTROL_TL*) ((int) d2_Controls))[card_record_cursor[-5]].flags_1d0 = 3;
				*(int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[card_record_cursor[-5]].associated_object) =
					card_record_cursor[-6];
#endif
			}
		}
		else {
			d2_AddElementToWindow(
				(card_center_x - (int) *(short*) ((int) d2_FileObjTable + 0x1a2ac) / 2) - 3,
				v10 + 1,
				0x4fb,
				d2_CurrentWindowId
			);
			io_FormatTextBuffer(caption, "%s", card_record_cursor[-3] + 0x253);
			d2_ShowCenteredText(caption, card_center_x, card_record_cursor[-1], 0xca, 0x56);
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_Controls)[card_record_cursor[-5]].value_04c = 1;
			*(int*) (&((D2_CONTROL_GOLD*) d2_Controls)[card_record_cursor[-5]].unknown_2e8) = 0;
#else
			((D2_CONTROL_TL*) ((int) d2_Controls))[card_record_cursor[-5]].value_05c = 1;
			*(int*) (&((D2_CONTROL_TL*) ((int) d2_Controls))[card_record_cursor[-5]].associated_object) = 0;
#endif
			d2_SetElementEnabled(card_record_cursor[-5], 0);
		}
		card_index += 1;
		card_record_cursor = &card_record_cursor[0xe];
	} while (card_index < candidate_count);
	return 0;
}
