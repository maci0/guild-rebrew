/* Gold native settings/labels and two-button UI verified at 0x005d6120. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned char dd_HasMode1024x768;
extern unsigned char dd_HasMode1152x864;
extern char d3_GfxDetails[];
extern char gm_InWorldHud;
extern char io_LastKeyScancode;
extern char* txt_TextEntries[];
#if defined(REBREW_GOLD)
#define GFX_OPTIONS_FRAME_FLAGS (((int) &main_LoopFlags))
#define GFX_OPTIONS_WINDOW_ID (((int) &d2_CurrentWindowId))
#define GFX_OPTIONS_SCENE_DETAIL_SETTING (((int) d3_GfxDetails))
#define GFX_OPTIONS_TEXTURE_DETAIL_SETTING (((int) d3_GfxDetails + 0x1))
#define GFX_OPTIONS_LOD_SETTING (((int) d3_GfxDetails + 0x2))
#define GFX_OPTIONS_SHADOW_QUALITY_SETTING (((int) d3_GfxDetails + 0x3))
#define GFX_OPTIONS_FLOOR_MIPMAP_SETTING (((int) &d3_OptFloorMipmapping))
#define GFX_OPTIONS_CAMERA_LIMITS_SETTING (((int) &d3_OptCameraLimits))
#define GFX_OPTIONS_TERRAIN_DETAIL_SETTING (((int) &d3_TerrainDetailSetting))
#define GFX_OPTIONS_FOG_SETTING (((int) &d3_FogDensitySetting))
#define GFX_OPTIONS_RESOLUTION_LOCK (((int) &gm_InWorldHud))
#define GFX_OPTIONS_ACCEPT_TEXT (((int) txt_TextEntries + 0x7288))
#define GFX_OPTIONS_CANCEL_TEXT (((int) txt_TextEntries + 0x728c))
#define GFX_OPTIONS_ADVANCED_TEXT (0x0)
#define GFX_OPTIONS_CLOSE_INPUT (((int) &io_RightButtonReleased))
#define GFX_OPTIONS_CLOSE_KEY (((int) &io_LastKeyScancode))
#define GFX_OPTIONS_CLOSE_STATE (((int) &d2_DialogCloseRequested))
#define GFX_OPTIONS_SELECTED_ACTION (((int) &d2_CurrentElementId))
#define GFX_OPTIONS_RESET_STATE (((int) &main_QuitAppFlag))
#define GFX_OPTIONS_RELOAD_STATE (((int) &main_ExitGameLoopFlag))
#define GFX_OPTIONS_APPLY_STATE (((int) &main_PendingGfxApply))
#define GFX_OPTIONS_COMMON_STEP0 (((int) txt_TextEntries + 0x71c0))
#define GFX_OPTIONS_COMMON_STEP1 (((int) txt_TextEntries + 0x71c4))
#define GFX_OPTIONS_COMMON_STEP2 (((int) txt_TextEntries + 0x71c8))
#define GFX_OPTIONS_RESOLUTION_STEP0 (((int) txt_TextEntries + 0x71cc))
#define GFX_OPTIONS_RESOLUTION_STEP1 (((int) txt_TextEntries + 0x71d0))
#define GFX_OPTIONS_RESOLUTION_STEP2 (((int) txt_TextEntries + 0x71d4))
#define GFX_OPTIONS_TOGGLE_STEP0 (((int) txt_TextEntries + 0x71ec))
#define GFX_OPTIONS_TOGGLE_STEP1 (((int) txt_TextEntries + 0x71f0))
#define GFX_OPTIONS_RESOLUTION_LABEL (((int) txt_TextEntries + 0x719c))
#define GFX_OPTIONS_SCENE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a0))
#define GFX_OPTIONS_TEXTURE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a4))
#define GFX_OPTIONS_TERRAIN_DETAIL_LABEL (((int) txt_TextEntries + 0x71a8))
#define GFX_OPTIONS_FLOOR_MIPMAP_LABEL (((int) txt_TextEntries + 0x71ac))
#define GFX_OPTIONS_LOD_LABEL (((int) txt_TextEntries + 0x71b0))
#define GFX_OPTIONS_SHADOW_QUALITY_LABEL (((int) txt_TextEntries + 0x71b4))
#define GFX_OPTIONS_FOG_LABEL (((int) txt_TextEntries + 0x71b8))
#define GFX_OPTIONS_CAMERA_LIMITS_LABEL (((int) txt_TextEntries + 0x71bc))
#define GFX_OPTIONS_BUTTON_COUNT 2
#define GFX_OPTIONS_HAS_ADVANCED 0
#define GFX_OPTIONS_HIDE_CONTROL3 0
#define GFX_OPTIONS_RESOLUTION_LIMIT (dd_HasMode1152x864 ? 2 : (dd_HasMode1024x768 ? 1 : 0))
#elif defined(REBREW_GOLDDETL)
#define GFX_OPTIONS_FRAME_FLAGS (((int) &main_LoopFlags))
#define GFX_OPTIONS_WINDOW_ID (((int) &d2_CurrentWindowId))
#define GFX_OPTIONS_SCENE_DETAIL_SETTING (((int) d3_GfxDetails))
#define GFX_OPTIONS_TEXTURE_DETAIL_SETTING (((int) d3_GfxDetails + 0x1))
#define GFX_OPTIONS_LOD_SETTING (((int) d3_GfxDetails + 0x2))
#define GFX_OPTIONS_SHADOW_QUALITY_SETTING (((int) d3_GfxDetails + 0x3))
#define GFX_OPTIONS_FLOOR_MIPMAP_SETTING (((int) &d3_OptFloorMipmapping))
#define GFX_OPTIONS_CAMERA_LIMITS_SETTING (((int) &d3_OptCameraLimits))
#define GFX_OPTIONS_TERRAIN_DETAIL_SETTING (((int) &d3_TerrainDetailSetting))
#define GFX_OPTIONS_FOG_SETTING (((int) &d3_FogDensitySetting))
#define GFX_OPTIONS_RESOLUTION_LOCK (((int) &gm_InWorldHud))
#define GFX_OPTIONS_ACCEPT_TEXT (((int) txt_TextEntries + 0x7288))
#define GFX_OPTIONS_CANCEL_TEXT (((int) txt_TextEntries + 0x728c))
#define GFX_OPTIONS_ADVANCED_TEXT (((int) "Gamma"))
#define GFX_OPTIONS_CLOSE_INPUT (((int) &io_RightButtonReleased))
#define GFX_OPTIONS_CLOSE_KEY (((int) &io_LastKeyScancode))
#define GFX_OPTIONS_CLOSE_STATE (((int) &d2_DialogCloseRequested))
#define GFX_OPTIONS_SELECTED_ACTION (((int) &d2_CurrentElementId))
#define GFX_OPTIONS_RESET_STATE (((int) &main_QuitAppFlag))
#define GFX_OPTIONS_RELOAD_STATE (((int) &main_ExitGameLoopFlag))
#define GFX_OPTIONS_APPLY_STATE (((int) &main_PendingGfxApply))
#define GFX_OPTIONS_RESOLUTION_LABEL (((int) txt_TextEntries + 0x719c))
#define GFX_OPTIONS_SCENE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a0))
#define GFX_OPTIONS_TEXTURE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a4))
#define GFX_OPTIONS_TERRAIN_DETAIL_LABEL (((int) txt_TextEntries + 0x71a8))
#define GFX_OPTIONS_FLOOR_MIPMAP_LABEL (((int) txt_TextEntries + 0x71ac))
#define GFX_OPTIONS_LOD_LABEL (((int) txt_TextEntries + 0x71b0))
#define GFX_OPTIONS_SHADOW_QUALITY_LABEL (((int) txt_TextEntries + 0x71b4))
#define GFX_OPTIONS_FOG_LABEL (((int) txt_TextEntries + 0x71b8))
#define GFX_OPTIONS_CAMERA_LIMITS_LABEL (((int) txt_TextEntries + 0x71bc))
#define GFX_OPTIONS_COMMON_STEP0 (((int) txt_TextEntries + 0x71c0))
#define GFX_OPTIONS_RESOLUTION_STEP0 (((int) txt_TextEntries + 0x71cc))
#define GFX_OPTIONS_COMMON_STEP1 (((int) txt_TextEntries + 0x71c4))
#define GFX_OPTIONS_RESOLUTION_STEP1 (((int) txt_TextEntries + 0x71d0))
#define GFX_OPTIONS_COMMON_STEP2 (((int) txt_TextEntries + 0x71c8))
#define GFX_OPTIONS_RESOLUTION_STEP2 (((int) txt_TextEntries + 0x71d4))
#define GFX_OPTIONS_TOGGLE_STEP0 (((int) txt_TextEntries + 0x71ec))
#define GFX_OPTIONS_TOGGLE_STEP1 (((int) txt_TextEntries + 0x71f0))
#else
#define GFX_OPTIONS_FRAME_FLAGS (((int) &main_LoopFlags))
#define GFX_OPTIONS_WINDOW_ID (((int) &d2_CurrentWindowId))
#define GFX_OPTIONS_SCENE_DETAIL_SETTING (((int) d3_GfxDetails))
#define GFX_OPTIONS_TEXTURE_DETAIL_SETTING (((int) d3_GfxDetails + 0x1))
#define GFX_OPTIONS_LOD_SETTING (((int) d3_GfxDetails + 0x2))
#define GFX_OPTIONS_SHADOW_QUALITY_SETTING (((int) d3_GfxDetails + 0x3))
#define GFX_OPTIONS_FLOOR_MIPMAP_SETTING (((int) &d3_OptFloorMipmapping))
#define GFX_OPTIONS_CAMERA_LIMITS_SETTING (((int) &d3_OptCameraLimits))
#define GFX_OPTIONS_TERRAIN_DETAIL_SETTING (((int) &d3_TerrainDetailSetting))
#define GFX_OPTIONS_FOG_SETTING (((int) &d3_FogDensitySetting))
#define GFX_OPTIONS_RESOLUTION_LOCK (((int) &gm_InWorldHud))
#define GFX_OPTIONS_ACCEPT_TEXT (((int) txt_TextEntries + 0x7288))
#define GFX_OPTIONS_CANCEL_TEXT (((int) txt_TextEntries + 0x728c))
#define GFX_OPTIONS_ADVANCED_TEXT (((int) "Gamma"))
#define GFX_OPTIONS_CLOSE_INPUT (((int) &io_ActiveCursorX + 0x20))
#define GFX_OPTIONS_CLOSE_KEY (((int) &io_LastKeyScancode))
#define GFX_OPTIONS_CLOSE_STATE (((int) &d2_DialogCloseRequested))
#define GFX_OPTIONS_SELECTED_ACTION (((int) &d2_CurrentElementId))
#define GFX_OPTIONS_RESET_STATE (((int) &main_QuitAppFlag))
#define GFX_OPTIONS_RELOAD_STATE (((int) &main_ExitGameLoopFlag))
#define GFX_OPTIONS_APPLY_STATE (((int) &main_PendingGfxApply))
#define GFX_OPTIONS_RESOLUTION_LABEL (((int) txt_TextEntries + 0x719c))
#define GFX_OPTIONS_SCENE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a0))
#define GFX_OPTIONS_TEXTURE_DETAIL_LABEL (((int) txt_TextEntries + 0x71a4))
#define GFX_OPTIONS_TERRAIN_DETAIL_LABEL (((int) txt_TextEntries + 0x71a8))
#define GFX_OPTIONS_FLOOR_MIPMAP_LABEL (((int) txt_TextEntries + 0x71ac))
#define GFX_OPTIONS_LOD_LABEL (((int) txt_TextEntries + 0x71b0))
#define GFX_OPTIONS_SHADOW_QUALITY_LABEL (((int) txt_TextEntries + 0x71b4))
#define GFX_OPTIONS_FOG_LABEL (((int) txt_TextEntries + 0x71b8))
#define GFX_OPTIONS_CAMERA_LIMITS_LABEL (((int) txt_TextEntries + 0x71bc))
#define GFX_OPTIONS_COMMON_STEP0 (((int) txt_TextEntries + 0x71c0))
#define GFX_OPTIONS_RESOLUTION_STEP0 (((int) txt_TextEntries + 0x71cc))
#define GFX_OPTIONS_COMMON_STEP1 (((int) txt_TextEntries + 0x71c4))
#define GFX_OPTIONS_RESOLUTION_STEP1 (((int) txt_TextEntries + 0x71d0))
#define GFX_OPTIONS_COMMON_STEP2 (((int) txt_TextEntries + 0x71c8))
#define GFX_OPTIONS_RESOLUTION_STEP2 (((int) txt_TextEntries + 0x71d4))
#define GFX_OPTIONS_TOGGLE_STEP0 (((int) txt_TextEntries + 0x71ec))
#define GFX_OPTIONS_TOGGLE_STEP1 (((int) txt_TextEntries + 0x71f0))
#endif

#if !defined(REBREW_GOLD)
#define GFX_OPTIONS_BUTTON_COUNT 3
#define GFX_OPTIONS_HAS_ADVANCED 1
#define GFX_OPTIONS_HIDE_CONTROL3 1
#define GFX_OPTIONS_RESOLUTION_LIMIT 2
#endif

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetSlotVisibility(int, int);
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#else
void d2_SetValueGaugeLabel(int, int);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, ...);
#endif
void d2_CreateButtonRow(int, int, int*, int, ...);
int main_RunFrameLoop(void*, int);
void d2_SetFormVisibility(int, int);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

extern char d3_GfxDetails[];
/* ADDRESS: GOLDTL 0x005e2b60 */
/* ADDRESS: GOLDDETL 0x005c40b0 */
/* ADDRESS: GOLD 0x005d6120 */
/* ADDRESS: GOLDDE 0x005d5fd0 */
void d2_ShowGraphicsOptions(void)
{
	int apply_settings, button_ids[4];
	unsigned char selected_resolution_index, fog_slider_value;
	unsigned int dialog_id, detail_control, texture_detail_control, terrain_detail_control, floor_mipmap_control,
		lod_control, shadow_quality_control, fog_control, camera_limits_control, frame_flags_or_resolution,
		resolution_control;
	int max_resolution_index, accept_button_id, cancel_button_id, clicked_control_id;
#if !defined(REBREW_GOLD)
	int advanced_button_id;
#endif
	apply_settings = 0;
	frame_flags_or_resolution = *(unsigned int*) GFX_OPTIONS_FRAME_FLAGS & ~0x2000;
	dialog_id = d2_LoadForm(0, 0, "menu\\options_gfx");
	d2_UpdateViewportCenter(frame_flags_or_resolution);
	d2_PositionFormWindows(dialog_id, 1);
	d2_CenterForm(dialog_id, 2);
	d2_SetForm(dialog_id, 0);
	d2_InitWindowBounds(*(unsigned int*) GFX_OPTIONS_WINDOW_ID);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog_id, 2);
	io_AppendText((char*) 0x1c5a);
	d2_SetForm(dialog_id, 1);
	resolution_control = d2_GetWindowListItem(dialog_id, 1, 0);
	detail_control = d2_GetWindowListItem(dialog_id, 1, 1);
	texture_detail_control = d2_GetWindowListItem(dialog_id, 1, 2);
	terrain_detail_control = d2_GetWindowListItem(dialog_id, 1, 3);
	floor_mipmap_control = d2_GetWindowListItem(dialog_id, 1, 4);
	lod_control = d2_GetWindowListItem(dialog_id, 1, 5);
	if (GFX_OPTIONS_HIDE_CONTROL3) {
		d2_SetSlotVisibility(terrain_detail_control, 0);
	}
	shadow_quality_control = d2_GetWindowListItem(dialog_id, 1, 6);
	fog_control = d2_GetWindowListItem(dialog_id, 1, 7);
	camera_limits_control = d2_GetWindowListItem(dialog_id, 1, 8);
#if defined(REBREW_GOLD)
	if (dd_HasMode1024x768) {
		max_resolution_index = 1;
	}
	if (dd_HasMode1152x864) {
		max_resolution_index = 2;
	}
#else
	max_resolution_index = GFX_OPTIONS_RESOLUTION_LIMIT;
#endif
	d2_SetElementValue(resolution_control, 0, max_resolution_index, *(unsigned int*) &main_ResolutionIndex & 0xff);
	d2_SetValueGaugeFlags(resolution_control, 0x82);
	d2_SetValueGaugeLabel(resolution_control, *(unsigned int*) GFX_OPTIONS_RESOLUTION_LABEL);
	d2_SetValueGaugeStepLabels(
		resolution_control,
		3,
		*(unsigned int*) GFX_OPTIONS_RESOLUTION_STEP0,
		*(unsigned int*) GFX_OPTIONS_RESOLUTION_STEP1,
		*(unsigned int*) GFX_OPTIONS_RESOLUTION_STEP2
	);
	d2_SetElementValue(detail_control, 0, 2, *(unsigned int*) d3_GfxDetails & 0xff);
	d2_SetValueGaugeFlags(detail_control, 0x82);
	d2_SetValueGaugeLabel(detail_control, *(unsigned int*) GFX_OPTIONS_SCENE_DETAIL_LABEL);
	d2_SetValueGaugeStepLabels(
		detail_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(texture_detail_control, 0, 2, *(unsigned int*) d3_GfxDetails >> 8 & 0xff);
	d2_SetValueGaugeFlags(texture_detail_control, 0x82);
	d2_SetValueGaugeLabel(texture_detail_control, *(unsigned int*) GFX_OPTIONS_TEXTURE_DETAIL_LABEL);
	d2_SetValueGaugeStepLabels(
		texture_detail_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(terrain_detail_control, 0, 2, *(unsigned char*) GFX_OPTIONS_TERRAIN_DETAIL_SETTING);
	d2_SetValueGaugeFlags(terrain_detail_control, 0x82);
	d2_SetValueGaugeLabel(terrain_detail_control, *(unsigned int*) GFX_OPTIONS_TERRAIN_DETAIL_LABEL);
	d2_SetValueGaugeStepLabels(
		terrain_detail_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(floor_mipmap_control, 0, 1, *(unsigned int*) GFX_OPTIONS_FLOOR_MIPMAP_SETTING & 0xff);
	d2_SetValueGaugeFlags(floor_mipmap_control, 0x82);
	d2_SetValueGaugeLabel(floor_mipmap_control, *(unsigned int*) GFX_OPTIONS_FLOOR_MIPMAP_LABEL);
	d2_SetValueGaugeStepLabels(
		floor_mipmap_control,
		2,
		*(unsigned int*) GFX_OPTIONS_TOGGLE_STEP0,
		*(unsigned int*) GFX_OPTIONS_TOGGLE_STEP1
	);
	d2_SetElementValue(lod_control, 0, 1, *(unsigned char*) GFX_OPTIONS_LOD_SETTING);
	d2_SetValueGaugeFlags(lod_control, 0x82);
	d2_SetValueGaugeLabel(lod_control, *(unsigned int*) GFX_OPTIONS_LOD_LABEL);
	d2_SetValueGaugeStepLabels(
		lod_control,
		2,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(shadow_quality_control, 0, 2, *(unsigned int*) d3_GfxDetails >> 0x18);
	d2_SetValueGaugeFlags(shadow_quality_control, 0x82);
	d2_SetValueGaugeLabel(shadow_quality_control, *(unsigned int*) GFX_OPTIONS_SHADOW_QUALITY_LABEL);
	d2_SetValueGaugeStepLabels(
		shadow_quality_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	d2_SetElementValue(fog_control, 0x32, 100, 100 - (*(unsigned int*) GFX_OPTIONS_FOG_SETTING & 0xff));
	d2_SetValueGaugeFlags(fog_control, 0x882);
	d2_SetValueGaugeLabel(fog_control, *(unsigned int*) GFX_OPTIONS_FOG_LABEL);
	d2_SetElementValue(camera_limits_control, 0, 2, *(unsigned int*) GFX_OPTIONS_FLOOR_MIPMAP_SETTING >> 8 & 0xff);
	d2_SetValueGaugeFlags(camera_limits_control, 0x82);
	d2_SetValueGaugeLabel(camera_limits_control, *(unsigned int*) GFX_OPTIONS_CAMERA_LIMITS_LABEL);
	d2_SetValueGaugeStepLabels(
		camera_limits_control,
		3,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP0,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP1,
		*(unsigned int*) GFX_OPTIONS_COMMON_STEP2
	);
	if (*(unsigned char*) GFX_OPTIONS_RESOLUTION_LOCK) {
		d2_SetSlotVisibility(resolution_control, 0);
	}
	d2_SetForm(dialog_id, 3);
#if defined(REBREW_GOLD)
	d2_CreateButtonRow(
		*(unsigned int*) GFX_OPTIONS_WINDOW_ID,
		0,
		&button_ids[0],
		2,
		*(unsigned int*) GFX_OPTIONS_ACCEPT_TEXT,
		*(unsigned int*) GFX_OPTIONS_CANCEL_TEXT
	);
#else
	d2_CreateButtonRow(
		*(unsigned int*) GFX_OPTIONS_WINDOW_ID,
		0,
		&button_ids[0],
		3,
		*(unsigned int*) GFX_OPTIONS_ACCEPT_TEXT,
		*(unsigned int*) GFX_OPTIONS_CANCEL_TEXT,
		(char*) GFX_OPTIONS_ADVANCED_TEXT
	);
#endif
#if !defined(REBREW_GOLD)
	advanced_button_id = button_ids[2];
#endif
	accept_button_id = button_ids[0];
	cancel_button_id = button_ids[1];
	if (main_RunFrameLoop((void*) d2_ShowGraphicsOptions, frame_flags_or_resolution)) {
		do {
			if ((*(unsigned int*) GFX_OPTIONS_CLOSE_INPUT) || (*(unsigned char*) GFX_OPTIONS_CLOSE_KEY == 1)) {
				*(unsigned int*) GFX_OPTIONS_CLOSE_STATE = 1;
			}
			if (d2_DialogButtonAction != -1) {
				clicked_control_id = *(int*) GFX_OPTIONS_SELECTED_ACTION;
				if (clicked_control_id == accept_button_id) {
					apply_settings = 1;
					*(unsigned int*) GFX_OPTIONS_CLOSE_STATE = 1;
				}
				else if (clicked_control_id == cancel_button_id) {
					*(unsigned int*) GFX_OPTIONS_CLOSE_STATE = 1;
				}
#if !defined(REBREW_GOLD)
				else if (clicked_control_id == advanced_button_id) {
					d2_SetFormVisibility(dialog_id, 0);
					d2_RunAdvancedGfxOptionsDialog();
					d2_SetFormVisibility(dialog_id, 1);
					d2_SetSlotVisibility(terrain_detail_control, 0);
					if (*(unsigned char*) GFX_OPTIONS_RESOLUTION_LOCK) {
						d2_SetSlotVisibility(resolution_control, 0);
					}
				}
#endif
			}
		} while (main_RunFrameLoop((void*) d2_ShowGraphicsOptions, frame_flags_or_resolution));
		if (apply_settings) {
			*(unsigned char*) d3_GfxDetails = d2_GetControlValue(detail_control);
			*(unsigned char*) GFX_OPTIONS_TEXTURE_DETAIL_SETTING = d2_GetControlValue(texture_detail_control);
			*(unsigned char*) GFX_OPTIONS_LOD_SETTING = d2_GetControlValue(lod_control);
			*(unsigned char*) GFX_OPTIONS_SHADOW_QUALITY_SETTING = d2_GetControlValue(shadow_quality_control);
			*(unsigned char*) GFX_OPTIONS_FLOOR_MIPMAP_SETTING = d2_GetControlValue(floor_mipmap_control);
			*(unsigned char*) GFX_OPTIONS_CAMERA_LIMITS_SETTING = d2_GetControlValue(camera_limits_control);
			*(unsigned char*) GFX_OPTIONS_TERRAIN_DETAIL_SETTING = d2_GetControlValue(terrain_detail_control);
			fog_slider_value = d2_GetControlValue(fog_control);
			*(unsigned char*) GFX_OPTIONS_FOG_SETTING = 100 - fog_slider_value;
			io_SaveIniSettings();
			d3_ApplyGraphicsOptions();
		}
	}
	if ((d2_GetControlValue(resolution_control) != (*(unsigned int*) &main_ResolutionIndex & 0xff)) &&
		(apply_settings)) {
		selected_resolution_index = d2_GetControlValue(resolution_control);
		main_ResolutionIndex = selected_resolution_index;
		io_SaveIniSettings();
		*(unsigned int*) GFX_OPTIONS_RESET_STATE = 0;
		*(unsigned int*) GFX_OPTIONS_RELOAD_STATE = 1;
		*(unsigned int*) GFX_OPTIONS_APPLY_STATE = 1;
		io_LoadIniSettings();
	}
	d2_DestroyForm(dialog_id);
}
