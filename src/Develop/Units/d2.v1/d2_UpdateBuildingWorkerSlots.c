#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
extern char* g_entity_type_table;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_empty[];
extern int d2_PlayerBarFormId;
extern char d2_PlayerBarEntityFilterMode;

int d2_CreateChildWindow(D2_COORD x, D2_COORD y, D2_COORD cx, D2_COORD cy, int a5, int win);
void d2_CloseWindow(int id);
int d2_AddElementToWindow(D2_COORD x, D2_COORD y, int id, int win);
void d2_SetLabelText(int id, char* text);
void d2_SetElementEnabled(int id, int flag);
void d2_SetForm(int screen, int flag);
void d2_AddDisplayCounter(int key, int amt);
void d3snd_PlayObjectClickSound(char* entity);
int gm_MapEntityToCategorySlot(int key);
void gm_FormatEntityTitleAndName(int id, int a, int b, char* gear_icons);
#include "Develop/DieGildeAddOn/game/he_action.h"

#if defined(REBREW_GOLD)
extern char d2_PlayerBarWorkerSlots[];
#define WORKER_SLOTS_BASE ((int) d2_PlayerBarWorkerSlots)
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ENTITY_END ((int) gm_EntitySlotTable + 0x65565)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#define WORKER_PERCENT_SCALE ((int) &dbl_100_0)
#else
typedef struct {
	int a;
	int pad4;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	char pad20[8];
} WorkerRow;
extern WorkerRow d2_PlayerBarWorkerSlots[32];
#define WORKER_SLOTS_BASE ((int) d2_PlayerBarWorkerSlots)
#define WORKER_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WORKER_ENTITY_END (WORKER_ENTITY_BASE + 0x65565)
#define WORKER_ACTION_ADDRESS ((int) &d2_DialogButtonAction)
#define WORKER_SELECTION_ADDRESS ((int) &d2_SelectedPerson)
#define WORKER_PERCENT_SCALE ((int) &dbl_100_0)
#endif
#define ADDR_7E30D0 (WORKER_SLOTS_BASE + 0x10)
int* gm_GetEquippedCombatGear(char*);
#include "Develop/client_types.h"
extern s_7e2ac0 he_ActionJobNames[48];

/* ADDRESS: GOLD 0x00524940 */
/* ADDRESS: GOLDTL 0x00529800 */
/* ADDRESS: GOLDDETL 0x00512a10 */
/* ADDRESS: GOLDDE 0x00524900 */
int d2_GetEntityGearIcons(char* entity, int* out)
{
	int n;
	int i;
	unsigned char* s;
	int* p;

	n = 0;
	s = *(unsigned char**) (entity + 0x17c);
	if (s != 0 && *s != 0) {
		for (i = 0; i < 48; i++) {
			if (he_ActionJobNames[i].key == *s) {
				out[n++] = he_ActionJobNames[i].v;
				if (he_ActionJobNames[i].w != -1) {
					out[n++] = *(unsigned short*) (s + he_ActionJobNames[i].w) + 0xdf;
					break;
				}
			}
		}
	}
	p = gm_GetEquippedCombatGear(entity);
	if (p != 0 && *p != 0) {
		out[n++] = *p + 0xdf;
	}
	return n;
}

/* ADDRESS: GOLDTL 0x00529890 */
/* ADDRESS: GOLDDETL 0x00512aa0 */
/* ADDRESS: GOLDDE 0x00524990 */
void d2_UpdateBuildingWorkerSlots(char* building)
{
	register unsigned char* prototype_or_building_record;
	register char* worker_state_cursor;
	volatile char* building_prototype;
	register int label_control_or_second_gear_icon;
	register int* worker_slot_cursor;
	unsigned char worker_kind_or_building_category;
	int entity_slot_or_byte_offset;
	unsigned int frame_control_id;
	int row_y_or_gear_result;
	int slot_index_or_gear_value;
	unsigned int worker_selected;
	register unsigned int* selection_slot_cursor;
	int gear_icons[8];
	register int action_sentinel_or_row_y;
	unsigned int control_value_or_health_percent;
	char worker_title_and_name[256];
	char worker_health_text[128];

	if (d2_PlayerBarFormId != -1) {
		building_prototype = (g_entity_type_table + (unsigned int) (unsigned char) *building * 0x24d);
		d2_SetForm(d2_PlayerBarFormId, 1);
		ResetDisplayCounters();
		worker_slot_cursor = (int*) (WORKER_SLOTS_BASE + 0x10);
		do {
			if (worker_slot_cursor[0] != 0xffff) {
				entity_slot_or_byte_offset = worker_slot_cursor[0] * 0x21c;
				if (!*(int*) (entity_slot_or_byte_offset + (WORKER_ENTITY_BASE + 0x184)) ||
					!*(char*) (entity_slot_or_byte_offset + (WORKER_ENTITY_BASE + 0x8))) {
					if (worker_slot_cursor[-2] != -1) {
						d2_DestroyElement(worker_slot_cursor[-2]);
						worker_slot_cursor[-2] = -1;
					}
					if (worker_slot_cursor[-1] != -1) {
						d2_DestroyElement(worker_slot_cursor[-1]);
						worker_slot_cursor[-1] = -1;
					}
					d2_DestroyElement(worker_slot_cursor[-4]);
					worker_slot_cursor[-4] = -1;
					d2_DestroyElement(worker_slot_cursor[1]);
					worker_slot_cursor[1] = -1;
					d2_DestroyElement(worker_slot_cursor[-3]);
					worker_slot_cursor[-3] = -1;
					if (worker_slot_cursor[2] != -1) {
						d2_CloseWindow(worker_slot_cursor[2]);
					}
					worker_slot_cursor[2] = -1;
					worker_slot_cursor[0] = 0xffff;
				}
			}
			worker_slot_cursor = &worker_slot_cursor[10];
		} while ((int) worker_slot_cursor < (WORKER_SLOTS_BASE + 0x510));
		entity_slot_or_byte_offset = 0;
		worker_state_cursor = (char*) (WORKER_ENTITY_BASE + 0x184);
		do {
			if (*(char**) (worker_state_cursor - 0x18) == building && *(int*) worker_state_cursor &&
				worker_state_cursor[-0x17c]) {
				if (!(unsigned char) d2_PlayerBarEntityFilterMode) {
					prototype_or_building_record = (unsigned char*) building_prototype;
					worker_kind_or_building_category = worker_state_cursor[-0x1f];
					if ((worker_kind_or_building_category != prototype_or_building_record[0x22f] &&
						 worker_kind_or_building_category != prototype_or_building_record[0x230]) ||
						worker_state_cursor[-0x20]) {
						goto advance_entity_slot;
					}
				}
				else if ((unsigned char) d2_PlayerBarEntityFilterMode == 1) {
					slot_index_or_gear_value = (unsigned char) worker_state_cursor[-0x1f];
					slot_index_or_gear_value = gm_MapEntityToCategorySlot(slot_index_or_gear_value);
					if (worker_state_cursor[-0x20] ||
						(slot_index_or_gear_value != 10 && slot_index_or_gear_value != 0xb &&
						 slot_index_or_gear_value != 0xc)) {
						goto advance_entity_slot;
					}
				}
				slot_index_or_gear_value = 0;
				worker_slot_cursor = (int*) ADDR_7E30D0;
				do {
					if (*worker_slot_cursor == entity_slot_or_byte_offset) {
						if (slot_index_or_gear_value < 0x20) {
							goto advance_entity_slot;
						}
						break;
					}
					worker_slot_cursor = &worker_slot_cursor[10];
					slot_index_or_gear_value += 1;
				} while ((int) worker_slot_cursor < (WORKER_SLOTS_BASE + 0x510));
				slot_index_or_gear_value = 0;
				worker_slot_cursor = (int*) ADDR_7E30D0;
				do {
					if (*worker_slot_cursor == 0xffff) {
						break;
					}
					worker_slot_cursor = &worker_slot_cursor[10];
					slot_index_or_gear_value += 1;
				} while ((int) worker_slot_cursor < (WORKER_SLOTS_BASE + 0x510));
				if (slot_index_or_gear_value > 0x20) {
					break;
				}
				gm_FormatEntityTitleAndName(entity_slot_or_byte_offset, 1, 1, worker_title_and_name);
				d2_SetForm(d2_PlayerBarFormId, 1);
				row_y_or_gear_result = slot_index_or_gear_value * 0x4e;
				slot_index_or_gear_value *= 0x28;
				frame_control_id = d2_AddElementToWindow(6, row_y_or_gear_result, 0x5dc, d2_CurrentWindowId);
				control_value_or_health_percent = *(unsigned int*) (worker_state_cursor + 8);
				*(unsigned int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x4)) = frame_control_id;
				control_value_or_health_percent = d2_AddElementToWindow(
					8,
					row_y_or_gear_result + 0x11,
					control_value_or_health_percent,
					d2_CurrentWindowId
				);
				*(unsigned int*) (slot_index_or_gear_value + WORKER_SLOTS_BASE) = control_value_or_health_percent;
				label_control_or_second_gear_icon =
					d2_ShowTxt(0, row_y_or_gear_result + 4, str_empty, d2_CurrentWindowId);
				*(int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x14)) = label_control_or_second_gear_icon;
				*(unsigned int*) ((
					(char*) &((D2_GUI_CONTROL*) d2_Controls)[label_control_or_second_gear_icon].value_06c
				)) = 1;
				((D2_GUI_CONTROL*)
					 d2_Controls)[*(volatile int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x14))]
					.width = 0x5f;
				*(unsigned int*) (&(
									   (D2_GUI_CONTROL*) d2_Controls
				)[*(volatile int*) (slot_index_or_gear_value + WORKER_SLOTS_BASE)]
									   .value_058) = 1;
				*(char**) (&(
								(D2_GUI_CONTROL*) d2_Controls
				)[*(volatile int*) (slot_index_or_gear_value + WORKER_SLOTS_BASE)]
								.associated_object) = worker_state_cursor - 0x184;
				if (*(int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x18)) != -1) {
					d2_CloseWindow(*(int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x18)));
					*(unsigned int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x18)) = 0xffffffff;
				}
				*(int*) (slot_index_or_gear_value + ADDR_7E30D0) = entity_slot_or_byte_offset;
				*(unsigned int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x1c)) = 0;
				worker_kind_or_building_category = *building_prototype;
				if (worker_kind_or_building_category == 0x10 || worker_kind_or_building_category == 0x13 ||
					worker_kind_or_building_category == 0x04) {
					d2_SetForm(d2_PlayerBarFormId, 1);
					control_value_or_health_percent =
						d2_CreateChildWindow(6, row_y_or_gear_result + 0x3f, 0x50, 0xf, 0, d2_CurrentWindowId);
					*(unsigned int*) (slot_index_or_gear_value + (WORKER_SLOTS_BASE + 0x18)) =
						control_value_or_health_percent;
					d2_AddElementToWindow(4, 1, 0x5df, d2_CurrentWindowId);
					d2_DrawSkillBar(
						0x10,
						4,
						(char*) (*(volatile int*) (slot_index_or_gear_value + ADDR_7E30D0) * 0x21c +
								 WORKER_ENTITY_BASE),
						2,
						0x4f1
					);
					d2_AddElementToWindow(0x28, 1, 0x5e0, d2_CurrentWindowId);
					d2_DrawSkillBar(
						0x34,
						4,
						(char*) (*(volatile int*) (slot_index_or_gear_value + ADDR_7E30D0) * 0x21c +
								 WORKER_ENTITY_BASE),
						3,
						0x4f1
					);
				}
				if (worker_state_cursor[4] != '\0') {
					d2_SetElementValue(*(volatile unsigned int*) (slot_index_or_gear_value + WORKER_SLOTS_BASE), 1);
				}
				else {
					d2_SetElementValue(*(volatile unsigned int*) (slot_index_or_gear_value + WORKER_SLOTS_BASE), 0);
				}
			}
		advance_entity_slot:
			worker_state_cursor += 0x21c;
			entity_slot_or_byte_offset += 1;
		} while ((int) worker_state_cursor < WORKER_ENTITY_END + 0x1f);
		worker_slot_cursor = (int*) ADDR_7E30D0;
		prototype_or_building_record = (unsigned char*) building;
		action_sentinel_or_row_y = -1;
		do {
			if (*(int*) WORKER_ACTION_ADDRESS != action_sentinel_or_row_y) {
				entity_slot_or_byte_offset = *worker_slot_cursor;
				if (entity_slot_or_byte_offset == 0xffff) {
					goto disable_worker_control;
				}
				if (d2_CurrentElementId == worker_slot_cursor[-4]) {
					if (((D2_GUI_CONTROL*) d2_Controls)[worker_slot_cursor[-4]].value_038) {
						*(char*) (entity_slot_or_byte_offset * 0x21c + (WORKER_ENTITY_BASE + 0x188)) = 1;
						d3snd_PlayObjectClickSound((char*) (entity_slot_or_byte_offset * 0x21c + WORKER_ENTITY_BASE));
					}
					else {
						*(char*) (entity_slot_or_byte_offset * 0x21c + (WORKER_ENTITY_BASE + 0x188)) = 0;
					}
				}
			}
			if (*worker_slot_cursor == 0xffff) {
				goto disable_worker_control;
			}
			entity_slot_or_byte_offset = *worker_slot_cursor * 0x21c;
			if (*(int*) (*(int*) (entity_slot_or_byte_offset + (WORKER_ENTITY_BASE + 0x184)) + 0x2c) !=
					*(int*) (prototype_or_building_record + 1) ||
				(*(int*) (entity_slot_or_byte_offset + (WORKER_ENTITY_BASE + 0x1c8)) & 0x800) ||
				*(char*) (entity_slot_or_byte_offset + (WORKER_ENTITY_BASE + 0x180)) == 0x14) {
			disable_worker_control:
				d2_SetElementEnabled(worker_slot_cursor[-4], 0);
			}
			else {
				d2_SetElementEnabled(worker_slot_cursor[-4], 1);
			}
			worker_slot_cursor = &worker_slot_cursor[10];
		} while ((int) worker_slot_cursor < (WORKER_SLOTS_BASE + 0x510));
		action_sentinel_or_row_y = 0x28;
		worker_slot_cursor = (int*) WORKER_SLOTS_BASE;
		do {
			if (worker_slot_cursor[4] != 0xffff) {
				if (*(char*) (worker_slot_cursor[4] * 0x21c + (WORKER_ENTITY_BASE + 0x188))) {
					d2_AddDisplayCounter(
						*(unsigned int*) (&((D2_GUI_CONTROL*) d2_Controls)[worker_slot_cursor[0]].value_008),
						1
					);
					d2_SetElementValue(worker_slot_cursor[0], 1);
				}
				else {
					d2_SetElementValue(worker_slot_cursor[0], 0);
				}
				label_control_or_second_gear_icon = -1;
				if (worker_slot_cursor[2] != -1) {
					d2_DestroyElement(worker_slot_cursor[2]);
					worker_slot_cursor[2] = -1;
				}
				if (worker_slot_cursor[3] != -1) {
					d2_DestroyElement(worker_slot_cursor[3]);
					worker_slot_cursor[3] = -1;
				}
				d2_SetForm(d2_PlayerBarFormId, 1);
				if (worker_slot_cursor[5] != -1) {
					control_value_or_health_percent =
						(gm_GetEntityHealthRatio((char*) (worker_slot_cursor[4] * 0x21c + WORKER_ENTITY_BASE)) *
						 *(double*) WORKER_PERCENT_SCALE);
					sprintf(
						worker_health_text,
						"%s %i%%",
						(char*) (worker_slot_cursor[4] * 0x21c + (WORKER_ENTITY_BASE + 0x30)),
						control_value_or_health_percent
					);
					d2_SetLabelText(worker_slot_cursor[5], worker_health_text);
					((D2_GUI_CONTROL*) d2_Controls)[worker_slot_cursor[5]].width = 0x5f;
				}
				row_y_or_gear_result =
					d2_GetEntityGearIcons((char*) (worker_slot_cursor[4] * 0x21c + WORKER_ENTITY_BASE), gear_icons);
				if (row_y_or_gear_result) {
					if (1 < row_y_or_gear_result) {
						label_control_or_second_gear_icon = gear_icons[1];
					}
					slot_index_or_gear_value = gear_icons[0];
					if (slot_index_or_gear_value != -1) {
						row_y_or_gear_result = worker_slot_cursor[2];
						if (row_y_or_gear_result == -1) {
							if (slot_index_or_gear_value >= 0xdf && slot_index_or_gear_value <= 0x3bb) {
								worker_slot_cursor[2] = d2_AddWindowImage(
									0x38,
									action_sentinel_or_row_y - 0x18,
									slot_index_or_gear_value,
									d2_CurrentWindowId,
									-2
								);
							}
							else {
								worker_slot_cursor[2] = d2_AddElementToWindow(
									0x38,
									action_sentinel_or_row_y - 0x18,
									slot_index_or_gear_value,
									d2_CurrentWindowId
								);
							}
						}
						else {
							if (slot_index_or_gear_value ==
								*(&((D2_GUI_CONTROL*) d2_Controls)[row_y_or_gear_result].value_008)) {
								goto update_gear_control;
							}
							d2_DestroyElement(row_y_or_gear_result);
							worker_slot_cursor[2] = -1;
							if (slot_index_or_gear_value >= 0xdf && slot_index_or_gear_value <= 0x3bb) {
								worker_slot_cursor[2] = d2_AddWindowImage(
									0x38,
									action_sentinel_or_row_y - 0x18,
									slot_index_or_gear_value,
									d2_CurrentWindowId,
									-2
								);
							}
							else {
								worker_slot_cursor[2] = d2_AddElementToWindow(
									0x38,
									action_sentinel_or_row_y - 0x18,
									slot_index_or_gear_value,
									d2_CurrentWindowId
								);
							}
						}
					}
				update_gear_control:
					if (label_control_or_second_gear_icon != -1) {
						slot_index_or_gear_value = worker_slot_cursor[3];
						if (slot_index_or_gear_value == -1) {
							if (label_control_or_second_gear_icon >= 0xdf &&
								label_control_or_second_gear_icon <= 0x3bb) {
								worker_slot_cursor[3] = d2_AddWindowImage(
									0x38,
									action_sentinel_or_row_y,
									label_control_or_second_gear_icon,
									d2_CurrentWindowId,
									-2
								);
							}
							else {
								worker_slot_cursor[3] = d2_AddElementToWindow(
									0x38,
									action_sentinel_or_row_y,
									label_control_or_second_gear_icon,
									d2_CurrentWindowId
								);
							}
						}
						else {
							if (label_control_or_second_gear_icon ==
								*(&((D2_GUI_CONTROL*) d2_Controls)[slot_index_or_gear_value].value_008)) {
								goto advance_worker_row;
							}
							d2_DestroyElement(slot_index_or_gear_value);
							worker_slot_cursor[3] = -1;
							if (label_control_or_second_gear_icon != 0) {
								worker_slot_cursor[3] = d2_AddWindowImage(
									0x38,
									action_sentinel_or_row_y,
									label_control_or_second_gear_icon,
									d2_CurrentWindowId,
									-2
								);
							}
							else {
								worker_slot_cursor[3] =
									d2_AddElementToWindow(0x38, action_sentinel_or_row_y, 0, d2_CurrentWindowId);
							}
						}
					}
				}
			}
		advance_worker_row:
			action_sentinel_or_row_y += 0x4e;
			worker_slot_cursor = &worker_slot_cursor[10];
		} while (action_sentinel_or_row_y < 0x9e8);
		selection_slot_cursor = (unsigned int*) ADDR_7E30D0;
		do {
			if (*selection_slot_cursor != 0xffff) {
				worker_selected = (*(char*) (*selection_slot_cursor * 0x21c + (WORKER_ENTITY_BASE + 0x188)) != '\0');
				selection_slot_cursor[4] = worker_selected;
				*(unsigned int*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[selection_slot_cursor[-4]].value_038)) =
					worker_selected;
				*(unsigned int*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[selection_slot_cursor[-4]].value_03c)) =
					worker_selected;
			}
			selection_slot_cursor = &selection_slot_cursor[10];
		} while ((int) selection_slot_cursor < (WORKER_SLOTS_BASE + 0x510));
		if (*(int*) WORKER_ACTION_ADDRESS == 0x51d) {
			selection_slot_cursor = (unsigned int*) ADDR_7E30D0;
			do {
				if (selection_slot_cursor[4]) {
					((void (*)(char* obj, int a, int id, int b))
						 he_AssignActionSlot)(building, 0, *selection_slot_cursor, 0);
				}
				selection_slot_cursor = &selection_slot_cursor[10];
			} while ((int) selection_slot_cursor < (WORKER_SLOTS_BASE + 0x510));
			sv_ClearObjectSelection();
		}
		if (*(int*) WORKER_SELECTION_ADDRESS && !*(char*) (*(int*) WORKER_SELECTION_ADDRESS + 0x188)) {
			*(int*) WORKER_SELECTION_ADDRESS = 0;
		}
	}
	return;
}
