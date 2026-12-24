#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

extern int d2_ProdSettingsFocusMode;
extern char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int cm_PacketDeltaBase;

#include "Develop/Units/vfs/txt_text_ids.h"

typedef struct ProdSettingsConfig {
	unsigned int flags;
	int pad4;
	int pad8;
	int padc;
} ProdSettingsConfig;

int* hp_FindProdSetting(int a);
int* hp_AddProdSetting(int a);
void gm_AdjustProductionShare(int a, unsigned int b, unsigned int c);
void hp_SetProdSettingScale(int a, float v);
int d2_LoadForm(int a, int b, char* name);
void d2_SetForm(int a, int b);
void d2_InitWindowBounds(int a);
void d2_CenterDialogWindows(int a);
void d2_SetOverlayAnimation(int a, int b);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);
void d2_InitProdSettingControls(
	int id,
	int* out,
	int* value,
	int* slots,
	unsigned char* type,
	int text,
	ProdSettingsConfig cfg,
	int* handle,
	int source
);
void d2_CreateButtonRow(int a, int b, int* c, int d, int e, int f);
int d2_GetControlValue(int a);
void d2_SetElementEnabled(int a, int b);
void cm_BeginPacketFieldDelta(void* p, unsigned int value);
void cm_AppendPacketFieldDelta(int a, int b, int off, unsigned int* value);
void cm_AppendPacketFieldValue(int a, int b, int off, void* value);
void cm_RequestChangeAttribute(void);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int a);

/* ADDRESS: GOLDTL 0x005ceef0 */
/* ADDRESS: GOLDDETL 0x005b0910 */
/* ADDRESS: GOLDDE 0x005c2b90 */
void d2_RunProdSettingsDialog(int building, unsigned short* actor)
{
	int share_gauge_ids[7];
	int scale_gauge_id;
	int production_flag_control_ids[4];
	int budget_value;
	unsigned int budget_gauge_id;
	int share_lock_icon_ids[7];
	int button_ids_and_value_scratch[2];
	ProdSettingsConfig production_config;
	ProdSettingsConfig* actor_config;
	char previous_share_lock;
	int has_production_settings;
	char* share_lock_cursor;
	int share_index_or_flag_control_id;
	int share_index_or_control_id;
	unsigned int production_flag_index;
	unsigned char* share_value_cursor;
	int* production_settings;
	unsigned int dialog_form_id;
	int general_settings_button_id;
	int share_settings_button_id;
	unsigned int share_percent;
	int control_array_byte_offset;

	has_production_settings = 1;
	general_settings_button_id = -1;
	share_settings_button_id = -1;
	scale_gauge_id = -1;
	production_settings = hp_FindProdSetting(*(unsigned int*) ((char*) building + 1));
	memset(share_gauge_ids, -1, sizeof(share_gauge_ids));
	if (!production_settings) {
		production_settings = hp_AddProdSetting(building);
	}
	if (!production_settings) {
		d2_ProdSettingsFocusMode = 0;
		has_production_settings = 0;
	}
	else {
		hp_SyncProdSetting(building);
	}
	dialog_form_id = d2_LoadForm(0, 0, "berufe\\_meisterbrief_2");
	d2_SetForm(dialog_form_id, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dialog_form_id);
	d2_SetOverlayAnimation(0, 0);
	budget_value = gm_AmountToUnits(*(unsigned int*) ((char*) building + 0x39), gm_ActiveTownIndex);
	actor_config = (ProdSettingsConfig*) &actor[0xda];
	production_config = *actor_config;
	if (!d2_ProdSettingsFocusMode) {
		d2_InitProdSettingControls(
			dialog_form_id,
			&budget_gauge_id,
			&budget_value,
			production_flag_control_ids,
			(unsigned char*) building,
			*actor,
			*actor_config,
			&scale_gauge_id,
			(int) production_settings
		);
	}
	else {
		d2_PopulateProdSettingBars(dialog_form_id, production_settings, share_gauge_ids, share_lock_icon_ids);
	}
	if (has_production_settings) {
		d2_SetForm(dialog_form_id, 3);
		d2_CreateButtonRow(
			d2_CurrentWindowId,
			0,
			&button_ids_and_value_scratch[0],
			2,
			(int) txt_TextEntries[3936],
			(int) txt_TextEntries[16725]
		);
		general_settings_button_id = button_ids_and_value_scratch[0];
		share_settings_button_id = button_ids_and_value_scratch[1];
	}
	d2_DialogButtonAction = -1;
	for (;;) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (io_LeftButtonHeld) {
			if (d2_ProdSettingsFocusMode == 1) {
				share_index_or_control_id = 0;
				do {
					if (d2_CurrentElementId == share_gauge_ids[share_index_or_control_id]) {
						if (share_index_or_control_id < 7 && share_gauge_ids[share_index_or_control_id] != -1) {
							d2_DialogButtonAction = -1;
							share_percent = d2_GetControlValue(share_gauge_ids[share_index_or_control_id]);
							gm_AdjustProductionShare(
								building,
								*(unsigned int*) ((char*) production_settings + share_index_or_control_id * 8),
								share_percent
							);
							share_index_or_control_id = 0;
							share_value_cursor = (unsigned char*) production_settings + 4;
							do {
								if (share_gauge_ids[share_index_or_control_id] != -1) {
									d2_SetElementValue(
										share_gauge_ids[share_index_or_control_id],
										0,
										100,
										*share_value_cursor
									);
								}
								share_index_or_control_id += 1;
								share_value_cursor += 8;
							} while (share_index_or_control_id < 7);
						}
						break;
					}
					share_index_or_control_id += 1;
				} while (share_index_or_control_id < 7);
			}
			else if (!d2_ProdSettingsFocusMode && scale_gauge_id != -1 && d2_CurrentElementId == scale_gauge_id) {
				button_ids_and_value_scratch[0] = d2_GetControlValue(scale_gauge_id);
				hp_SetProdSettingScale(building, (float) button_ids_and_value_scratch[0] * 0.01f);
			}
		}
		if (io_LeftButtonPressed && d2_CurrentElementId != -1) {
			share_lock_cursor = (char*) production_settings + 5;
			control_array_byte_offset = 0;
			do {
				share_index_or_control_id = *(int*) ((char*) share_lock_icon_ids + control_array_byte_offset);
				if (d2_CurrentElementId == share_index_or_control_id) {
					previous_share_lock = *share_lock_cursor;
					*share_lock_cursor = (previous_share_lock == 0);
#if defined(REBREW_GOLD)
					*(unsigned int*) &d2_Controls[share_index_or_control_id].f28 = (*share_lock_cursor == 0);
#else
					*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[share_index_or_control_id].value_038 =
						(*share_lock_cursor == 0);
#endif
					d2_SetElementEnabled(
						*(unsigned int*) ((char*) share_gauge_ids + control_array_byte_offset),
						*share_lock_cursor == 0
					);
				}
				control_array_byte_offset += 4;
				share_lock_cursor += 8;
			} while (control_array_byte_offset < 0x1c);
		}
		share_index_or_control_id = d2_CurrentElementId;
		if (d2_DialogButtonAction != -1) {
			if (d2_ProdSettingsFocusMode == 1) {
				if (share_index_or_control_id == general_settings_button_id) {
					d2_InitProdSettingControls(
						dialog_form_id,
						&budget_gauge_id,
						&budget_value,
						production_flag_control_ids,
						(unsigned char*) building,
						*actor,
						production_config,
						&scale_gauge_id,
						(int) production_settings
					);
					d2_ProdSettingsFocusMode = 0;
					d2_CurrentElementId = -1;
				}
				else {
					share_index_or_flag_control_id = 0;
					do {
						if (share_index_or_control_id == share_gauge_ids[share_index_or_flag_control_id]) {
							if (share_index_or_flag_control_id < 7) {
								share_percent = d2_GetControlValue(share_gauge_ids[share_index_or_flag_control_id]);
								gm_AdjustProductionShare(
									building,
									*(unsigned int*) ((char*) production_settings + share_index_or_flag_control_id * 8),
									share_percent
								);
								share_index_or_control_id = 0;
								share_value_cursor = (unsigned char*) production_settings + 4;
								do {
									if (share_gauge_ids[share_index_or_control_id] != -1) {
										d2_SetElementValue(
											share_gauge_ids[share_index_or_control_id],
											0,
											100,
											*share_value_cursor
										);
									}
									share_index_or_control_id += 1;
									share_value_cursor += 8;
								} while (share_index_or_control_id < 7);
							}
							break;
						}
						share_index_or_flag_control_id += 1;
					} while (share_index_or_flag_control_id < 7);
				}
			}
			else if (!d2_ProdSettingsFocusMode) {
				budget_value = d2_GetControlValue(budget_gauge_id);
				if (d2_CurrentElementId == share_settings_button_id) {
					d2_PopulateProdSettingBars(
						dialog_form_id,
						production_settings,
						share_gauge_ids,
						share_lock_icon_ids
					);
					d2_ProdSettingsFocusMode = 1;
					d2_CurrentElementId = -1;
				}
				else {
					production_flag_index = 0;
					share_index_or_control_id = d2_CurrentElementId;
					do {
						if (share_index_or_control_id == -1) {
							break;
						}
						share_index_or_flag_control_id = production_flag_control_ids[production_flag_index];
						if (share_index_or_control_id == share_index_or_flag_control_id) {
							production_config = *(ProdSettingsConfig*) &actor[0xda];
							if (d2_GetControlValue(share_index_or_flag_control_id)) {
								switch (production_flag_index) {
								case 0:
									production_config.flags |= 1;
									break;
								case 1:
									production_config.flags |= 2;
									break;
								case 2:
									production_config.flags |= 4;
									break;
								case 3:
									production_config.flags |= 8;
									break;
								}
							}
							else {
								switch (production_flag_index) {
								case 0:
									production_config.flags &= ~1;
									break;
								case 1:
									production_config.flags &= ~2;
									break;
								case 2:
									production_config.flags &= ~4;
									break;
								case 3:
									production_config.flags &= ~8;
									break;
								}
							}
							cm_BeginPacketFieldDelta(actor, *(unsigned int*) ((char*) actor + 4));
							cm_AppendPacketFieldDelta(
								4,
								1,
								(int) ((char*) actor + 0x1b4 - cm_PacketDeltaBase),
								&production_config.flags
							);
							cm_RequestChangeAttribute();
							cm_BeginPacketFieldDelta(building, *(unsigned int*) ((char*) building + 1));
							cm_AppendPacketFieldDelta(
								4,
								1,
								(int) ((char*) building + 0x99 - cm_PacketDeltaBase),
								&production_config.flags
							);
							cm_RequestChangeAttribute();
							d2_InitProdSettingControls(
								dialog_form_id,
								&budget_gauge_id,
								&budget_value,
								production_flag_control_ids,
								(unsigned char*) building,
								*actor,
								production_config,
								&scale_gauge_id,
								(int) production_settings
							);
							share_index_or_control_id = -1;
							d2_CurrentElementId = -1;
						}
						production_flag_index += 1;
					} while ((int) production_flag_index < 4);
				}
			}
		}
		if (!main_RunFrameLoop((void*) d2_RunProdSettingsDialog, 0x677c7)) {
			if (!d2_ProdSettingsFocusMode) {
				budget_value = d2_GetControlValue(budget_gauge_id);
			}
			budget_value = gm_ConvertUnitsToAmount(budget_value, gm_ActiveTownIndex);
			cm_BeginPacketFieldDelta(building, *(unsigned int*) ((char*) building + 1));
			cm_AppendPacketFieldDelta(4, 1, (int) ((char*) building + 0x39 - cm_PacketDeltaBase), &budget_value);
			cm_RequestChangeAttribute();
			button_ids_and_value_scratch[0] = budget_value - *(int*) ((char*) building + 0x39);
			cm_BeginPacketFieldDelta(actor, *(unsigned int*) ((char*) actor + 4));
			cm_AppendPacketFieldValue(
				4,
				1,
				(int) ((char*) actor + 0x1b8 - cm_PacketDeltaBase),
				&button_ids_and_value_scratch[0]
			);
			cm_RequestChangeAttribute();
			d2_DestroyForm(dialog_form_id);
			return;
		}
	}
}
