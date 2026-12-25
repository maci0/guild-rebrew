/* clang-format off */
#include <stdio.h>
#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_production_rows.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/client_types.h"

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/Units/d2.v1/d2_training_rows.h"
#endif
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_form_window.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include <stdlib.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_win_view_tl.h"
#include "Develop/DieGildeAddOn/game/season_slots.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_gui_window.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
#include "Develop/DieGildeAddOn/game/he_message_23.h"
#include "Develop/Units/d2.v1/d2_entity_row.h"

#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity.h"
#endif
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/DieGildeAddOn/game/building_record.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
#endif

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_tl.h"
#endif
#include "Develop/Units/d3/client_scene_transform.h"
#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/vfs/txt_text_entries.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/sound.h"
#include "Develop/Units/d2.v1/d2_entered_building.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
/* clang-format on */

#define FRAME_TOKEN ((int) d2_RunMetalProduktionDialog)
#define PROD_ENTITY_ID_BASE ((int) gm_EntitySlotTable + 0x4)
#define PROD_ENTITY_SELECTED_BASE ((int) gm_EntitySlotTable + 0x188)
#define PROD_MESSAGE_FULL ((int) txt_TextEntries + 0x2fc)
#define PROD_MESSAGE_TYPE ((int) txt_TextEntries + 0x2f8)
#define PROD_MESSAGE_MATERIALS ((int) txt_TextEntries + 0x300)
#define PROD_WINDOW_OFFSET ((int) d2_Windows + 0x258)
#define PROD_WINDOW_SCROLL ((int) d2_Windows + 0x260)
#define PROD_WINDOW_LIMIT ((int) d2_Windows + 0x274)
#define PROD_ENTITY_INSTANCE ((int) (gm_EntitySlotTable + 0x17c))
#define PROD_ENTITY_FLAGS ((int) (gm_EntitySlotTable + 0x1c8))
#define PROD_ENTITY_UPDATE ((int) (gm_EntitySlotTable + 0x188))
#define PROD_ENTITY_ID ((int) (gm_EntitySlotTable + 4))
#define PROD_CLOCK_0 ((int) &gm_GameTime)
#define PROD_CLOCK_4 ((int) &gm_GameTimeHour)
#define PROD_CLOCK_8 ((int) &gm_GameTimeSliceDword)
#define PROD_CLOCK_12 ((int) &gm_GameTimeTailWord)
#define PROD_PLAYER_SELECTION ((int) &sv_SelectedBuilding)
#define PROD_WINDOW(window) (((PRODUCTION_WINDOW*) d2_Windows)[(window)])

#if defined(REBREW_GOLD)
#define D2_CTL_V1F4_BITS(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.bits)
#endif
#define D2_DESTROY_ELEM d2_DestroyElement

#if !defined(REBREW_GOLD)
#define D2_CTL_V1F4_BITS(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.bits)
#endif

#if defined(REBREW_GOLDDETL)
#define STOCK_ADDR(tl, de) (de)
#endif

#if !defined(REBREW_GOLDDETL)
#define STOCK_ADDR(tl, de) (tl)
#endif

#if defined(REBREW_GOLD)
#define D2_CTL_V008(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].resource_id)
#define ADDR_6AA164 "$C %i %ii %s zu$A %1S"
#define ADDR_6AA17C "$C %i %ii %1s$A %1S ab"
#define ADDR_6AA194 "$C %i %ii %1s$A %1S"
#endif

#if !defined(REBREW_GOLD)
#define D2_CTL_V008(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_008)
#define ADDR_6AA164 ((int) "$C %i %ii %s zu$A %1S")
#define ADDR_6AA17C ((int) "$C %i %ii %1s$A %1S ab")
#define ADDR_6AA194 ((int) "$C %i %ii %1s$A %1S")
#endif

#if defined(REBREW_GOLD)
#define GRID_PAGE_WINDOWS ((int*) (d2_Forms + 4))
#endif

#if !defined(REBREW_GOLD)
#define GRID_PAGE_WINDOWS d2_FormPageWindows
#endif
#define ADDR_778D40 ((int) d2_WareInputLanes)
#define ADDR_778D44 ((int) ((char*) d2_WareInputLanes + 0x04))
/* A raw address here lets MSVC fold k * 0x14 into a scaled lea; native keeps the relocated operand. */
#define ADDR_778D48 ((int) ((char*) d2_WareInputLanes + 0x08))
#define ADDR_778D4C ((int) ((char*) d2_WareInputLanes + 0x0c))
#define ADDR_778D50 ((int) ((char*) d2_WareInputLanes + 0x10))
#define ADDR_778D9C ((int) ((char*) d2_WareInputLanes + 0x5c))
#define ADDR_778DA0 ((int) d2_StockUiSlots)
#define ADDR_778DAC ((int) ((char*) d2_StockUiSlots + 0x0c))
#define ADDR_778DB0 ((int) ((char*) d2_StockUiSlots + 0x10))
#define ADDR_779120 ((int) ((char*) d2_WareInputLanes + 0x3e0))
#define ADDR_779124 ((int) ((char*) d2_WareInputLanes + 0x3e4))
#define ADDR_779128 ((int) d2_WareOutputLanes)
#define ADDR_77912C ((int) ((char*) d2_WareOutputLanes + 0x04))
#define ADDR_779130 ((int) ((char*) d2_WareOutputLanes + 0x08))
#define ADDR_779154 ((int) ((char*) d2_WareOutputLanes + 0x2c))
#define ADDR_779158 ((int) ((char*) d2_WareOutputLanes + 0x30))
#define ADDR_7796EC ((int) d2_TradeCartUiSlots + 0xc)
#define ADDR_7796F0 ((int) d2_TradeCartUiSlots + 0x10)
#define ADDR_7798AC ((int) d2_TradeCartUiSlots + 0x1cc)
#define ADDR_7798B0 ((int) d2_TradeCartUiSlots + 0x1d0)

#if defined(REBREW_GOLD)
#define LAYOUT_PAGE_WINDOWS (d2_Forms + 4)
#endif

#if !defined(REBREW_GOLD)
#define LAYOUT_PAGE_WINDOWS (&d2_FormPageWindows)
#endif

#if defined(REBREW_GOLD)
#define LAYOUT_WINDOWS ((int) d2_Windows)
#endif

#if !defined(REBREW_GOLD)
#define LAYOUT_WINDOWS ((int) &d2_Controls + 0xa0)
#endif

#if defined(REBREW_GOLD)
#define D2_WIN_TYPE GuiWin
#define D2_WIN_LEFT(w) ((w)->x)
#define D2_WIN_TOP(w) ((w)->y)
#define D2_FORM_PAGE_IDX(d, f) ((d) * 171 + (f))
#define D2_WIN_SLOT_ID(obj) (*(int*) (d2_Windows + (obj) * 0x3c4 + 0x26c))
#endif
#define D2_ADD_VALUE_GAUGE d2_AddWindowValueGauge
#define D2_SET_ELEM_FONT d2_SetElementFont
#define D2_POS_CONTROL d2_PositionControl

#if defined(REBREW_GOLD)
#define D2_CTL_V070(i) (*(int*) &((D2_CONTROL_GOLD*) (d2_Controls))[(i)].unk_060[0])
#define D2_CTL_V1F4_REAL(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.real)
#endif

#if !defined(REBREW_GOLD)
#define D2_WIN_TYPE D2_WIN
#define D2_WIN_LEFT(w) ((w)->left)
#define D2_WIN_TOP(w) ((w)->top)
#define D2_FORM_PAGE_IDX(d, f) ((d) * 175 + (f))
#define D2_WIN_SLOT_ID(obj) (*(int*) (d2_Windows + (obj) * 0x3cc + 0x27c))
#define D2_CTL_V070(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_070)
#define D2_CTL_V1F4_REAL(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.real)
#endif

#if defined(REBREW_GOLD)
#define D2_FORM_PAGE_STRIDE 0xab
#define D2_WIN_STRIDE 0x3c4
#define D2_CTL_STRIDE 0x2ec
#define D2_CTL_HIDE_OFF 0x38
#define D2_MOVE_SLOT(r, p)                                                                                             \
	d2_PositionControl((short) ((p)[-4] + ((short*) (r))[2]), (short) (((short*) (r))[3] + (p)[-3]), *(p))
#endif

#if !defined(REBREW_GOLD)
#define D2_FORM_PAGE_STRIDE 0xaf
#define D2_WIN_STRIDE 0x3cc
#define D2_CTL_STRIDE 0x2f4
#define D2_CTL_HIDE_OFF 0x48
#define D2_MOVE_SLOT(r, p) d2_PositionControl((r)[1] + (p)[-4], (r)[2] + (p)[-3], *(p))
#endif
#define lc_Collect lc_CollectVegetationObjects
#define lc_WalkScene d3_VisitSceneObjects

#if defined(REBREW_GOLD)
#define FIRST_CHILD 0x1f8
#define NEXT_OBJECT(object) (((D3_OBJECT_VIEW_GOLD*) (object))->f_1f0.p)
#endif

#if !defined(REBREW_GOLD)
#define FIRST_CHILD 0x1fc
#define NEXT_OBJECT(object) (((D3_OBJECT_VIEW_TL*) (object))->naechstes.p)
#endif
#define lc_RenderState d3_SelectSceneContext
#define lc_ScenePoint d3_TransformPoint
#define lc_SavedRender d3_CurrentContextIndex

#if defined(REBREW_GOLD)
#define CAM_VIS_OFF 0x211
#define SELBOX_TINT_OFF 0x212
#define NODE_FLAG_BIT 0x02
#endif

#if !defined(REBREW_GOLD)
#define CAM_VIS_OFF 0x214
#define SELBOX_TINT_OFF 0x215
#define NODE_FLAG_BIT 0x80
#endif
#define ADDR_67F0C0 ((int) "%sgebaeude/*%s_%c.ogr")
#define ADDR_6AA298 "BAUEN\\GEB_BAUEN"
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define BUILD_MENU_NAMES ((int) txt_TextEntries + 0x1238)
#define D2_GET_FORM_WIN d2_GetFormWindow
#define D2_CREATE_SCROLLBAR d2_CreateWindowScrollbar
#define GM_CAN_BUILD gm_CanBuildBuildingType

#if defined(REBREW_GOLD)
#define D2_CTL_V038(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_028)
#define D2_CTL_DISABLED(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].hidden)
#define D2_CTL_V058(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_048)
#define D2_CTL_V06C(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_05c)
#define D2_CTL_V1CC(id) (*(int*) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(id)] + 0x1bc))
#endif

#if !defined(REBREW_GOLD)
#define D2_CENTER_DLG d2_CenterDialogWindows
#define D2_DESTROY_FORM d2_DestroyForm
#define D2_CTL_V038(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_038)))
#define D2_CTL_DISABLED(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].disabled)))
#define D2_CTL_V058(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_058)))
#define D2_CTL_V06C(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_06c)))
#define D2_CTL_V1CC(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_1cc)))
#endif
#define PRODUCTION_FORM_PATH "Handel\\Handel_PRODUKTION"

#if defined(REBREW_GOLD)
#define D2_WIN_MARGIN(win, side) (d2_Windows[(win)].margin[(side)])
#endif

#if !defined(REBREW_GOLD)
#define D2_WIN_MARGIN(win, side) (((int (*)[243])((char*) d2_Windows + 0x3a0))[(win)][(side) + 2])
#define D2_INIT_PBAR d2_InitPlayerBar
#define D2_DRAW_FRAME d2_DrawPanelFrame
#endif
#define PROD_ENTITY_BASE ((int) gm_EntitySlotTable)

#if defined(REBREW_GOLDDETL)
#define BRIBERY_VA(tl, de) (de)
#endif

#if !defined(REBREW_GOLDDETL)
#define BRIBERY_VA(tl, de) (tl)
#endif

#if defined(REBREW_GOLD)
#define BRIBERY_ENTITY_BEGIN ((int) gm_EntitySlotTable + 0x4)
#define BRIBERY_ENTITY_END ((int) &gm_EntitySlotTable + 0x65404)
#endif

#if !defined(REBREW_GOLD)
#define BRIBERY_ENTITY_BEGIN BRIBERY_VA(((int) gm_EntitySlotTable + 0x4), ((int) gm_EntitySlotTable + 0x4))
#define BRIBERY_ENTITY_END BRIBERY_VA(((int) &gm_EntitySlotTable + 0x65404), ((int) &gm_EntitySlotTable + 0x65404))
#endif

#if defined(REBREW_GOLD)
#define SEARCH_ROW_Y (i * 0x50 + 0x19)
#endif

#if !defined(REBREW_GOLD)
#define SEARCH_ROW_Y dlg
#endif
#define ADDR_679060 ((int) str_fmt_s)
#define ADDR_14A79C0 ((int) txt_TextEntries + 0x26a0)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_85A0A4 ((int) g_entity_base + 0x4)
#define ADDR_14AB324 ((int) txt_TextEntries + 0x6004)
#define ADDR_774654 ((int) &d2_DialogCloseRequested)

#if !defined(REBREW_GOLD)
#define HE_ACTION_d2_RunHandelSuchenDialog HE_ACTION
#define ADDR_6A9750 "HANDEL\\HANDEL_SUCHEN"
#define D2_SET_ENABLED d2_SetElementEnabled
#endif

#if defined(REBREW_GOLD)
#define RESIDENCE_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#endif

#if !defined(REBREW_GOLD)
#define RESIDENCE_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif

#if defined(REBREW_GOLD)
#define MEISTER_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#define MEISTER_WINDOW_HEIGHT (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->height)
#endif
#define MEISTER_ADD_GAUGE d2_AddWindowValueGauge

#if defined(REBREW_GOLD)
#define MEISTER_CONFIRM_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define MEISTER_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define MEISTER_WINDOW_HEIGHT (*(int*) (d2_CurrentWindow + 0x10))
#define MEISTER_CONFIRM_ACTION 2
#endif

#if defined(REBREW_GOLD)
#define WEINKELLER_OK_ACTION 0
#endif

#if !defined(REBREW_GOLD)
#define WEINKELLER_OK_ACTION 2
#endif

#if defined(REBREW_GOLD)
#define WIRT_ENTITY_BASE ((int) g_slot_table)
#endif
#define WIRT_ENTITY_ACTIVE (WIRT_ENTITY_BASE + 8)
#define WIRT_INTRO_FORM ((int) "locations\\wirtshaus\\WSIntro")
#define WIRT_GAME_FORM ((int) "locations\\wirtshaus\\WS")
#define WIRT_FRAME_CALLBACK ((int) d2_ShowWirtshausDialog)
#define WIRT_CHOICE_ID ((int) &d2_CurrentElementId)
#define WIRT_EMPTY_TEXT ((int) str_dollar_C)

#if defined(REBREW_GOLD)
#define offer_fields_after_price ((int*) (frame + 0x04))
#define offer_price (*(unsigned int*) (frame + 0x00))
#define first_dice_option_text (*(char*) (dice_frame + 0x0c))
#define second_dice_option_text (*(char*) (dice_frame + 0x118))
#define third_dice_option_text (*(char*) (dice_frame + 0x224))
#define buyer_dice_player ((int*) (frame + 0x30))
#define dice_options ((int*) (dice_frame))
#define local_dice_player ((int*) decline_offer_item_id)
#define seller_dice_action (*(unsigned int*) (frame + 0x28))
#define buyer_dice_action (*(unsigned int*) (frame + 0x4c))
#define round_payout (*(unsigned int*) (frame + 0x54))
#define second_dice_option_item_id (*(unsigned int*) (dice_frame + 0x10c))
#define second_dice_option_action (*(unsigned int*) (dice_frame + 0x110))
#define second_dice_option_aux (*(unsigned int*) (dice_frame + 0x114))
#define third_dice_option_item_id (*(unsigned int*) (dice_frame + 0x218))
#define third_dice_option_action (*(unsigned int*) (dice_frame + 0x21c))
#define third_dice_option_aux (*(unsigned int*) (dice_frame + 0x220))
#endif

#if !defined(REBREW_GOLD)
#define WIRT_ENTITY_BASE ((int) gm_EntitySlotTable)
#define WIRT_LOCAL_ACTIVE (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE))
#endif
#define EVIDENCE_FORM "locations\\Wirtshaus\\DUNKLEECKE"

#if defined(REBREW_GOLD)
#define EVIDENCE_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#endif
#define EVIDENCE_LOG "buy dunkle ecke"
#define EVIDENCE_GONE_MESSAGE "$Z$NDiese Information steht nicht mehr zum verkauf!"

#if defined(REBREW_GOLD)
#define EVIDENCE_CALLBACK ((void*) d2_RunDunkleEckeOwnerDialog)
#endif
#define EVIDENCE_BOUNDS d2_InitWindowBounds

#if !defined(REBREW_GOLD)
#define EVIDENCE_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define EVIDENCE_CALLBACK d2_RunDunkleEckeOwnerDialog
#endif

#if defined(REBREW_GOLD)
#define TRADE_FORM_WINDOW d2_Forms[0xc]
#define TRADE_WINDOW_ALPHA 0x394
#define TRADE_WINDOW_MARGINS 0x398
#endif

#if !defined(REBREW_GOLD)
#define TRADE_FORM_WINDOW g_103814c
#define TRADE_WINDOW_ALPHA 0x3a4
#define TRADE_WINDOW_MARGINS 0x3a8
#endif

#if !defined(REBREW_GOLDDETL)
#define MARKER_FORMAT "dummy_%s"
#define MARKER_MODEL "sp_STADTPUNKT_K"
#define MARKER_ANIMATION "sonstiges\\STADTPUNKT_ANM_K.baf"
#endif

#if defined(REBREW_GOLD)
/* Parent and entity of a scene object. */
#define OBJECT_PARENT_OFF 0x1f8
#define OBJECT_ENTITY_OFF 0x200
#endif

#if !defined(REBREW_GOLD)
/* Parent and entity of a scene object. */
#define OBJECT_PARENT_OFF 0x1fc
#define OBJECT_ENTITY_OFF 0x204
#endif

#if defined(REBREW_GOLD)
#define DIALOG_BUTTON_OK 0
#endif

#if !defined(REBREW_GOLD)
#define DIALOG_BUTTON_OK 2
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define gm_SumContainerCredits gm_SumQueryEntryValues
#endif
#define VA_5A4030 ((int) d2_RunWeinschrankMenu)

#if defined(REBREW_GOLD)
#define CURRENT_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#endif

#if !defined(REBREW_GOLD)
#define CURRENT_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif

#if defined(REBREW_GOLD)
#define WINDOW_STYLE(w) (*(short*) d2_Windows[w].unk_010)
#endif

#if !defined(REBREW_GOLD)
#define WINDOW_STYLE(w) (d2_Windows[w].style)
#endif
#define FREIGABE_FORM "locations\\geldleihe\\geldleihe_KreditFreigabe"

#if defined(REBREW_GOLD)
#define FREIGABE_REGIONS ((int) gm_TownTable + 0x54)
#endif
#define FREIGABE_PENDING d2_PendingTradeCartCostDelta

#if defined(REBREW_GOLD)
#define FREIGABE_ACCEPT 0
#define FREIGABE_ENTITIES ((int) gm_EntitySlotTable)
#endif

#if !defined(REBREW_GOLD)
#define FREIGABE_REGIONS ((int) &gm_TownRegionTable)
#define FREIGABE_ACCEPT 2
#define FREIGABE_ENTITIES ((int) &gm_EntitySlotTable)
#endif
#define KREDIT_FRAME d2_DrawPanelFrame
#define KREDIT_WINDOW d2_GetFormWindow
#define KREDIT_SCROLL d2_CreateWindowScrollbar
#define KREDIT_FORM "locations\\geldleihe\\geldleihe_KreditGeber"

#if defined(REBREW_GOLD)
#define KREDIT_MARGIN(offset) (*(int*) (((int) d2_Windows + 0x398) + v + (offset)))
#define KREDIT_BUTTON (*(int*) ((char*) txt_TextEntries + 0x6374))
#define KREDIT_ENTITIES ((char*) gm_EntitySlotTable)
#define KREDIT_REGIONS ((char*) ((char*) gm_TownTable + 0x54))
#define KREDIT_ACCEPT 0
#endif

#if !defined(REBREW_GOLD)
#define KREDIT_MARGIN(offset) (*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[offset])
#define KREDIT_BUTTON ((int) txt_TextEntries[TXT_KREDIT_BUTTON])
#define KREDIT_ENTITIES gm_EntitySlotTable
#define KREDIT_REGIONS gm_TownRegionTable
#define KREDIT_ACCEPT 2
#endif

#if defined(REBREW_GOLD)
#define CONTROL_X(id) (d2_Controls[id].x)
#define WINDOW_Y (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->y)
#endif

#if !defined(REBREW_GOLD)
#define CONTROL_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define WINDOW_Y (*(int*) (d2_CurrentWindow + 8))
#endif
#define ADDR_7F4E18 ((int) (gm_EntitySlotTable + 0x178))
#define EXCH_TOOLTIP (*(char**) ((char*) txt_TextEntries + 0x63dc))
#define EXCH_SAME_CURRENCY (*(char**) ((char*) txt_TextEntries + 0x63f0))
#define EXCH_SUCCESS (*(char**) ((char*) txt_TextEntries + 0x63f8))
#define EXCH_FRAME d2_DrawPanelFrame
#define EXCH_VISIBLE d2_SetSlotVisibility

#if defined(REBREW_GOLD)
#define EXCH_CLEAR d2_ResetSelectedControl
#endif
#define EXCH_FORM "locations\\geldleihe\\geldleihe_Wechsel"

#if defined(REBREW_GOLD)
#define EXCH_EMPTY ""
#endif
#define EXCH_LOG "kredit"
#define EXCH_REGIONS ((int) (gm_TownTable + 0x54))

#if defined(REBREW_GOLD)
#define EXCH_PLAYER_ID (((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id.s32)
#define EXCH_PLAYER_LIST (((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot].linked_list_head)
#define EXCH_HOVER (*(char*) d2_HoverTextBuffer)
#define EXCH_CONTROLS (*(D2_CONTROL_GOLD**) &d2_Controls)
#define EXCH_X(id) (EXCH_CONTROLS[id].x)
#define EXCH_Y(id) (EXCH_CONTROLS[id].y)
#define EXCH_HEIGHT(id) (EXCH_CONTROLS[id].height)
#define EXCH_FONT(id) (EXCH_CONTROLS[id].font)
#define EXCH_VALUE54(id) (*(int*) &EXCH_CONTROLS[id].unk_044[0])
#define EXCH_WINDOW_X (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->x)
#define EXCH_WINDOW_Y (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->y)
#define EXCH_MARGIN(offset) (((GOLD_GUI_WINDOW*) ((char*) d2_Windows + offset_or_control_id))->margin[(offset) / 4])
#endif

#if !defined(REBREW_GOLD)
#define EXCH_CLEAR d2_ClearSelectedControl
#define EXCH_EMPTY str_empty
#define EXCH_PLAYER_ID (*(int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField))
#define EXCH_PLAYER_LIST (*(int*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4E18))
#define EXCH_HOVER (d2_HoverTextBuffer[0])
#define EXCH_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define EXCH_Y(id) (((D2_CONTROL_TL*) d2_Controls)[id].y)
#define EXCH_HEIGHT(id) (((D2_CONTROL_TL*) d2_Controls)[id].height)
#define EXCH_FONT(id) (((D2_CONTROL_TL*) d2_Controls)[id].font)
#define EXCH_VALUE54(id) (((D2_CONTROL_TL*) d2_Controls)[id].value_054)
#define EXCH_WINDOW_X (*(int*) (d2_CurrentWindow + 4))
#define EXCH_WINDOW_Y (*(int*) (d2_CurrentWindow + 8))
#define EXCH_MARGIN(offset) (*(int*) &((D2_WIN*) d2_Windows)[d2_CurrentWindowId].pad3a8[offset])
#endif

#if defined(REBREW_GOLD)
#define WECHSEL_ACCEPT 0
#endif
#define WECHSEL_VALUE d2_SetElementValue

#if !defined(REBREW_GOLD)
#define WECHSEL_ACCEPT 2
#endif
#define CONFIRM_FORM "locations\\geldleihe\\geldleihe_WechselGeldbote"
#define CONFIRM_FEE 0.03

#if defined(REBREW_GOLD)
#define CONFIRM_ACCEPT 0
#define CONFIRM_OWNER_ID (((ENTITY_SLOT*) g_slot_table)[((BUILDING_RECORD*) who)->slot_index.u16].entity_id.s32)
#endif

#if !defined(REBREW_GOLD)
#define CONFIRM_ACCEPT 2
#define CONFIRM_OWNER_ID (((ENTITY_RECORD*) gm_EntitySlotTable)[((BUILDING_RECORD*) who)->slot_index.u16].entity_id)
#endif
#define WECHSEL_EMPTY str_empty

#if defined(REBREW_GOLD)
#define WECHSEL_BUTTON1 (*(int*) ((char*) txt_TextEntries + 0x6418))
#define WECHSEL_BUTTON2 (*(int*) ((char*) txt_TextEntries + 0xff58))
#endif
#define WECHSEL_FRAME d2_DrawPanelFrame
#define WECHSEL_TEXT d2_ShowTxt
#define WECHSEL_VISIBLE d2_SetSlotVisibility

#if defined(REBREW_GOLD)
#define WECHSEL_CLEAR d2_ResetSelectedControl
#define WECHSEL_X(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].x)
#define WECHSEL_Y(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].y)
#define WECHSEL_HEIGHT(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].height)
#define WECHSEL_FONT(id) (((D2_CONTROL_GOLD*) d2_Controls)[id].font)
#define WECHSEL_WINDOW_X (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->x)
#define WECHSEL_WINDOW_Y (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->y)
#define WECHSEL_MARGIN(n) (((GOLD_GUI_WINDOW*) d2_Windows)[i].margin[n])
#endif

#if !defined(REBREW_GOLD)
#define WECHSEL_BUTTON1 ((int) txt_TextEntries[TXT_WECHSEL_BUTTON1])
#define WECHSEL_BUTTON2 ((int) txt_TextEntries[TXT_WECHSEL_BUTTON2])
#define WECHSEL_CLEAR d2_ClearSelectedControl
#define WECHSEL_X(id) (((D2_CONTROL_TL*) d2_Controls)[id].x)
#define WECHSEL_Y(id) (((D2_CONTROL_TL*) d2_Controls)[id].y)
#define WECHSEL_HEIGHT(id) (((D2_CONTROL_TL*) d2_Controls)[id].height)
#define WECHSEL_FONT(id) (((D2_CONTROL_TL*) d2_Controls)[id].font)
#define WECHSEL_WINDOW_X (*(int*) (d2_CurrentWindow + 4))
#define WECHSEL_WINDOW_Y (*(int*) (d2_CurrentWindow + 8))
#define WECHSEL_MARGIN(n) (*(int*) (((int) d2_Windows + 0x3a8) + i * 0x3cc + (n) * 4))
#endif
#define WECHSEL_SELF ((void*) d2_RunGeldleiheWechselDialog)

#if defined(REBREW_GOLDDETL)
#define WEALTH_VA(tl, de) (de)
#endif

#if !defined(REBREW_GOLDDETL)
#define WEALTH_VA(tl, de) (tl)
#endif

#if defined(REBREW_GOLD)
/* Offset of the four window insets. */
#define WINDOW_INSETS 0x398
#endif

#if !defined(REBREW_GOLD)
/* Offset of the four window insets. */
#define WINDOW_INSETS 0x3a8
#endif
#define VISIT_MSG ((int) &gm_VisitMessage)
#define VISIT_FLAGS ((int) &d3_Universes + 0x3d5)

#if !defined(REBREW_GOLD)
#define VISIT_STRIDE 0x3dc
#endif

#if defined(REBREW_GOLD)
#define VISIT_STRIDE 0x3e0
#endif
#define FLOOR_MODE_ADDRESS ((int) &d3_TerrainDetailSetting)
#define INTERIOR_RESET_ADDRESS ((int) &d3_LastSceneScriptTick)
#define ACTIVE_SKY_ADDRESS ((int) &d3_ActiveSky)

#if defined(REBREW_GOLD)
#define SCENE_CONTEXT_STRIDE 0x3e0
#define FLOOR_FLAGS_OFFSET 0x1c70
#endif

#if !defined(REBREW_GOLD)
#define SCENE_CONTEXT_STRIDE 0x3dc
#define FLOOR_FLAGS_OFFSET 0x8036
#endif
#define CONTEXT_SKY_BASE ((int) &d3_Universes + 0xb8)
#define CONTEXT_SLOT_FLAG_BASE ((int) &d3_Universes + 0x3d5)
#define OBJEKT_SCENE_DIRTY_FLAGS (((int) &d3_Universes + 0x3d5))

#if defined(REBREW_GOLD)
#define OBJEKT_SCENE_STRIDE 0x3e0
#endif

#if !defined(REBREW_GOLD)
#define OBJEKT_SCENE_STRIDE 0x3dc
#endif
#define HOUSES 768

#if defined(REBREW_GOLD)
#define AMT_ENTITIES ((ENTITY_RECORD*) g_slot_table)
#endif
#define AMT_FORM "locations\\rathaus\\amtsbewerbung2"

#if defined(REBREW_GOLD)
#define AMT_BUTTON1 ((int) txt_TextEntries[6664])
#define AMT_BUTTON2 ((int) txt_TextEntries[6665])
#define AMT_BUTTON3 ((int) txt_TextEntries[6666])
#define AMT_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#endif

#if !defined(REBREW_GOLD)
#define AMT_ENTITIES ((ENTITY_RECORD*) gm_EntitySlotTable)
#define AMT_BUTTON1 ((int) txt_TextEntries[TXT_AMT_BUTTON1])
#define AMT_BUTTON2 ((int) txt_TextEntries[TXT_AMT_BUTTON2])
#define AMT_BUTTON3 ((int) txt_TextEntries[TXT_AMT_BUTTON3])
#define AMT_WINDOW_WIDTH (((int*) d2_CurrentWindow)[3])
#endif

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define d2_NoopTargetPickerCallback am_RunBuergermeisterUpgrade
#endif
/* SIZE 0x14 */
#define MAX5AA1(a, b) ((a) > (b) ? (a) : (b))

#if defined(REBREW_GOLD)
#define ZUNFT_ENTITIES ((ENTITY_RECORD*) g_slot_table)
#endif
#define ZUNFT_FORM "LOCATIONS\\ZUNFTHAUS\\LEVEL1"

#if defined(REBREW_GOLD)
#define ZUNFT_ERROR ((int) txt_TextEntries[5766])
#endif
#define ZUNFT_BUTTON1 txt_TextEntries[5701]
#define ZUNFT_BUTTON2 txt_TextEntries[5702]
#define ZUNFT_BUTTON3 txt_TextEntries[5703]
#define ZUNFT_BOUNDS d2_InitWindowBounds

#if defined(REBREW_GOLD)
#define ZUNFT_CURRENT d2_CurrentElementId
#define ZUNFT_FLAG(id) ((*(D2_CONTROL_GOLD**) &d2_Controls)[id].value_04c)
#define ZUNFT_SELECTED(id) ((*(D2_CONTROL_GOLD**) &d2_Controls)[id].value_02c)
#define ZUNFT_GENDER(n) (((ENTITY_SLOT*) gm_EntitySlotTable)[n].gender.u8)
#define ZUNFT_GRADE(n) (((ENTITY_SLOT*) gm_EntitySlotTable)[n].grade.u8)
#endif

#if !defined(REBREW_GOLD)
#define ZUNFT_ENTITIES ((ENTITY_RECORD*) gm_EntitySlotTable)
#define ZUNFT_ERROR ((int) txt_TextEntries[TXT_ACTION_FAILED_MESSAGE])
#define ZUNFT_CURRENT (*(int*) &d2_CurrentElementId)
#define ZUNFT_FLAG(id) (((D2_CONTROL_TL*) *(void**) &d2_Controls)[id].value_05c)
#define ZUNFT_SELECTED(id) (((D2_CONTROL_TL*) *(void**) &d2_Controls)[id].value_03c)
#define ZUNFT_GENDER(n) (((ENTITY_RECORD*) gm_EntitySlotTable)[n].gender)
#define ZUNFT_GRADE(n) (((ENTITY_RECORD*) gm_EntitySlotTable)[n].role_flags[4])
#endif
#define DISMISS_FORM "LOCATIONS\\ZUNFTHAUS\\LEVEL3"

#if defined(REBREW_GOLD)
#define DISMISS_ACCEPT 0
#define DISMISS_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#endif
#define DISMISS_BOUNDS d2_InitWindowBounds

#if defined(REBREW_GOLD)
#define DISMISS_EXECUTE(e, r) amt_HandleOfficeAction(e, (unsigned int*) (r))
#endif

#if !defined(REBREW_GOLD)
#define DISMISS_ACCEPT 2
#define DISMISS_ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define DISMISS_EXECUTE(e, r) amt_HandleOfficeAction(e, r)
#endif
#define DISCORD_FORM "LOCATIONS\\ZUNFTHAUS\\LEVEL3"

#if defined(REBREW_GOLD)
#define DISCORD_ACCEPT 0
#define DISCORD_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#endif
#define DISCORD_BOUNDS d2_InitWindowBounds

#if defined(REBREW_GOLD)
#define DISCORD_EXECUTE(e, r) amt_HandleOfficeAction(e, (unsigned int*) (r))
#endif

#if !defined(REBREW_GOLD)
#define DISCORD_ACCEPT 2
#define DISCORD_ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define DISCORD_EXECUTE(e, r) amt_HandleOfficeAction(e, r)
#endif
#define FEUD_FORM "LOCATIONS\\ZUNFTHAUS\\LEVEL3"

#if defined(REBREW_GOLD)
#define FEUD_ACCEPT 0
#define FEUD_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#endif
#define FEUD_BOUNDS d2_InitWindowBounds

#if defined(REBREW_GOLD)
#define FEUD_EXECUTE(e, r) amt_HandleOfficeAction(e, (unsigned int*) (r))
#endif

#if !defined(REBREW_GOLD)
#define FEUD_ACCEPT 2
#define FEUD_ENTITIES ((ENTITY_SLOT*) gm_EntitySlotTable)
#define FEUD_EXECUTE(e, r) amt_HandleOfficeAction(e, r)
#endif
#define SPEND_FORM "Locations\\Kirche\\Spenden"
#define SPEND_FORMAT "%s%s"
#define SPEND_BOUNDS d2_InitWindowBounds
#define SPEND_VALUE d2_SetElementValue

#if defined(REBREW_GOLD)
#define SPEND_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#define SPEND_ENTITY(n) ((char*) &SPEND_ENTITIES[n])
#define SPEND_ID(n) (SPEND_ENTITIES[n].entity_id.s32)
#define SPEND_SIDE(n) (SPEND_ENTITIES[n].side.u8)
#endif
#define SPEND_ID_BASE gm_EntityIdField

#if defined(REBREW_GOLD)
#define SPEND_REGIONS g_7e3f94
#endif

#if !defined(REBREW_GOLD)
#define SPEND_ENTITY(n) ((char*) ((n) * 0x21c + (int) gm_EntitySlotTable))
#define SPEND_ID(n) (*(int*) ((n) * 0x21c + (int) gm_EntityIdField))
#define SPEND_SIDE(n) (*(unsigned char*) (gm_EntityIdField + (n) * 0x21c + 8))
#define SPEND_REGIONS gm_TownRegionTable
#endif
#define ABLASS_FORM "Locations\\Kirche\\Ablass2"

#if defined(REBREW_GOLD)
#define ABLASS_ENTITY(n) (&((ENTITY_SLOT*) gm_EntitySlotTable)[n])
#define ABLASS_ID(n) (ABLASS_ENTITY(n)->entity_id.s32)
#endif
#define ABLASS_BOUNDS d2_InitWindowBounds

#if !defined(REBREW_GOLD)
#define ABLASS_ENTITY(n) (&((ENTITY_RECORD*) gm_EntitySlotTable)[n])
#define ABLASS_ID(n) (*(int*) ((char*) ABLASS_ENTITY(n) + 4))
#endif
#define ABLASS_OWNER (((BUILDING_RECORD*) churchBuilding)->slot_index.u16)
#define TAUFE_FORM "Locations\\Kirche\\Taufe"
#define TAUFE_BOUNDS d2_InitWindowBounds

#if defined(REBREW_GOLD)
#define TAUFE_TABLE g_slot_table
#define TAUFE_YEAR g_770ae0
#endif

#if !defined(REBREW_GOLD)
#define TAUFE_TABLE gm_EntitySlotTable
#define TAUFE_YEAR gm_GameTime
#endif
#define TAUFE_OWNER (((BUILDING_RECORD*) e)->slot_index.u16)
#define SERMON_FORM "Locations\\Kirche\\Predigt"
#define SERMON_BOUNDS d2_InitWindowBounds
#define SERMON_ENABLED d2_SetElementEnabled
#define SERMON_TIME gm_GameTime
#define SERMON_CITY_ID (*(int*) (gm_CityEntity + 4))
#define SERMON_CLEAR str_dollar_C
/* Preserve the existing volatile clock contract at Gold's native address. */
#define SERMON_TICKS gm_GameTicks

#if defined(REBREW_GOLD)
#define SERMON_WIDTH ((*(GOLD_GUI_WINDOW**) &d2_CurrentWindow)->width)
#endif
#define SERMON_FILES d2_FileObjTable

#if defined(REBREW_GOLD)
#define SERMON_PLAYER ((char*) &((ENTITY_SLOT*) gm_EntitySlotTable)[gm_LocalPlayerSlot])
#endif
#define SERMON_PLAYER_ID (((ENTITY_RECORD*) (gm_EntityIdField - 4))[gm_LocalPlayerSlot].entity_id)
#define SERMON_MASK *(int*) &gm_TargetPersonTypeMask
#define SERMON_FILTER ((int*) &gm_TargetPersonTypeMask)[1]

#if !defined(REBREW_GOLD)
#define SERMON_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define SERMON_PLAYER ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot])
#endif
#define SERMON_BUILDING_ID (((BUILDING_RECORD*) building)->entity_id.s32)
#define SERMON_OWNER (((BUILDING_RECORD*) building)->slot_index.u16)
#define SERMON_INVENTORY (((BUILDING_RECORD*) building)->object_list_head.s32)
#define SERMON_OBJECT_ID (((OBJECT_INSTANCE*) obj)->entity_id.s32)
#define KERKERPLAN_END ((int) g_entity_base)

#if defined(REBREW_GOLD)
#define KERKERPLAN_FORM ((char*) "locations\\kerker\\kerkerplan")
#define KERKERPLAN_TABLE ((char*) g_slot_table)
#endif

#if !defined(REBREW_GOLD)
#define KERKERPLAN_FORM "locations\\kerker\\kerkerplan"
#define KERKERPLAN_TABLE gm_EntitySlotTable
#endif
#define SOUND_FLAG (*(unsigned char*) (gm_EntitySlotTable + 0x1b1 + gm_LocalPlayerSlot * 0x21c))
#define GUILD_FORM "locations\\diebesgilde\\diebesgilde_informationen"
#define GUILD_CLEAR str_dollar_C
#define GUILD_WINDOW d2_CurrentWindowId
#define GUILD_CHILD d2_GetFormWindow

#if defined(REBREW_GOLD)
#define GUILD_CONTROL(i) (((D2_CONTROL_GOLD*) d2_Controls)[i])
#define GUILD_OBJECT(i) (*(unsigned char**) GUILD_CONTROL(i).unknown_2e8)
#define GUILD_SHOWN(i) GUILD_CONTROL(i).value_028
#define GUILD_ACTIVE(i) GUILD_CONTROL(i).value_02c
#define GUILD_SELECTION(i) (((D2_RADIO_GROUP*) ((char*) d2_RadioGroups + 0x4))[i].sel)
#endif

#if !defined(REBREW_GOLD)
#define GUILD_OBJECT(i) (*(unsigned char**) &((D2_CONTROL_TL*) d2_Controls)[i].associated_object)
#define GUILD_SHOWN(i) (((D2_CONTROL_TL*) d2_Controls)[i].value_038)
#define GUILD_ACTIVE(i) (((D2_CONTROL_TL*) d2_Controls)[i].value_03c)
#define GUILD_SELECTION(i) (g_102cbc4[i].sel)
#endif

#if defined(REBREW_GOLD)
#define RANSOM_MISSING txt_TextEntries[6600]
#define RANSOM_NO_ACTION txt_TextEntries[6602]
#endif
#define RANSOM_FORM "locations\\diebesgilde\\diebesgilde_loesegeld"
#define RANSOM_OFFSET 0.75
#define RANSOM_LIMIT 1600000.0

#if defined(REBREW_GOLD)
#define RANSOM_ENTITY_ID(i) (((ENTITY_SLOT*) g_slot_table)[i].entity_id.s32)
#endif
#define RANSOM_DELTA_BASE cm_PacketDeltaBase

#if !defined(REBREW_GOLD)
#define RANSOM_MISSING (txt_TextEntries[6600])
#define RANSOM_NO_ACTION (txt_TextEntries[6602])
#define RANSOM_ENTITY_ID(i) (*(int*) (gm_EntityIdField + (i) * 0x21c))
#endif

typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
} Pair;

typedef Slot_778da0 Slot;

typedef struct {
	int kind;
	char flag4;
	char pad5[3];
	int f8;
	int f12;
	int f16;
	int f20;
	char pad18[0x10];
	int game_time;
	int game_time_hour;
	int game_time_slice_dword;
	unsigned short game_time_tail_word;
	char flag36;
	char pad37[0x21];
	unsigned short id;
	char pad5a[2];
	int neg5c;
	char pad60[8];
	int f68;
	int f6c;
	char pad70[0x88];
} Req_59c000;

typedef struct {
	unsigned char kind;
	unsigned char unknown01[0x24c];
} BUILDING_ROW;

typedef struct {
	int product_id;
	int ingredient_ids[4];
	int ingredient_amounts[4];
	int unknown24[4];
	int control_id;
	int unknown38[6];
	int producible;
	int stock;
} PRODUCTION_PANEL;

#if defined(REBREW_GOLD)
typedef struct {
	char unknown000[0x248];
	int offset;
	int unknown24c;
	int scroll;
	int unknown254[4];
	int step;
	char unknown268[0x15c];
} PRODUCTION_WINDOW;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	char unknown000[0x258];
	int offset;
	int unknown25c;
	int scroll;
	int unknown264[4];
	int step;
	char unknown278[0x154];
} PRODUCTION_WINDOW;

#endif
typedef struct {
	int product_id;
	int ingredient_item_ids[4];
	char pad14[0x24 - 0x14];
	int window_x;
	int window_y;
	int element_ids[4];
	int ingredient_image_ids[4];
	int detail_window_id;
	char pad50[0x58 - 0x50];
} Panel_d2_UpdateProduktionPanels;

/* Stock list filled by gm_CollectBuildingStock (0xb8 bytes). */
typedef struct {
	int f_0;
	int n;
	char pad8[0x48 - 0x8];
	unsigned short ids[16];
	int vals[20];
} Stock;

/* One stock row as produced by gm_CollectBuildingStock. */
typedef struct Stock_d2_RenderProduktionStockRows {
	int max;                /* 0x00 */
	int n;                  /* 0x04 */
	int caps[16];           /* 0x08 */
	unsigned short ids[16]; /* 0x48 */
	int vals[16];           /* 0x68 */
	char pada8[0xc];        /* 0xa8 */
	char* store;            /* 0xb4 */
} Stock_d2_RenderProduktionStockRows;

typedef struct {
	int kind;
	char pad4[0x10];
} Lane;

/* SIZE 0x14 */
typedef struct {
	int item_type_id;
	char pad4[0xc];
	int ent;
	char pad14[0x2c - 0x14];
	int f2c;
	int item_quantity;
	int storage_capacity;
} Watch;

/* SIZE 0x38 */
typedef struct {
	char pad0[0x20];
	int type;
	char pad24[0x2f4 - 0x24];
} Ent;

/* Private layout views inferred from native accesses; they allocate no
 * storage and are visible only to this translation unit. */
/* SIZE 0x38 */
typedef struct {
	int item_type_id;
	int f04;
	int x;
	int y;
	int icon;
	int icon2;
	int text1;
	int text2;
	int title;
	int obj;
	int f28;
	int f2c;
	int item_quantity;
	int storage_capacity;
} PRODUKTION_SLOT_ROW;

typedef struct {
	int kind;
	char pad4[0x10];
} SyncLane;

typedef struct {
	int itemType;
	int x4;
	int x8;
	int xc;
	int controlId;
	int x14;
	int x18;
	int x1c;
	int fillElementId;
	int x24;
	int x28;
	int scaledCapacity;
	int fieldValue;
	int capacity;
} SyncSlot;

typedef unsigned char u8;

typedef unsigned short u16;

typedef unsigned int u32;

/* SIZE 0x50 */
typedef struct {
	char name[0x20];
	int ids[12];
} Entry;

/* Key4 view: d3_ChangeObjectTransparency takes the 4-byte colour key by value. */
typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Bits8_5988b0;

typedef struct {
	unsigned char id;
	unsigned char b;
	Bits8_5988b0 f;
	unsigned char d;
} Key4_5988b0;

/* lpGebaeudePROT row (0x24d bytes); the price at +0x243 is an unaligned int. */
typedef struct {
	unsigned char category;
	char name[0x242];
	unsigned char preis[4];
	unsigned char rest[6];
} GebRow_5988b0;

typedef struct {
	unsigned char kind;
	unsigned char remaining[0x24c];
} BuildingProto599350;

typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int player_entity_id;
	int building_owner_entity_id;
	char pad10[0x18];
	int game_time;
	int game_time_hour;
	int game_time_slice;
	unsigned short game_time_tail_word;
	unsigned char f36;
	char pad37[0x21];
	int context_entity_id;
	int building_type;
	int building_cost;
	char pad64[0x1c];
	float pos[3];
	char pad8c[4];
	float rot[3];
	char name[0x3f];
	char pad_db[0x1d];
} Msg_599350;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	unsigned char kind, unknown01[0x24c];
} D2_STADT_BAUEN_PROTO;

typedef struct {
	char unknown00[4];
	unsigned char kind;
	char unknown05[3];
	int actor, target;
	char unknown10[0x18];
	pos14_7f4c00 pos;
	unsigned char mode;
	char unknown37[0x21];
	int owner, category, cost;
	char unknown64[0x1c];
	float location[3];
	char unknown8c[4];
	float rotation[3];
	char name[0x3f], unknowndb[0x1d];
} D2_STADT_BAUEN_MSG;

typedef struct {
	char pad0[0x3a8];
	int sz[4];
	char pad3b8[0x3cc - 0x3b8];
} D2_WIN_3CC;

#endif
typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
	char pad14[0x38];
	int x4c;
} Query;

typedef struct {
	char type;
	char pad1[64];
} Rec65;

typedef struct {
	void* fn;
	int arg;
} Mode59a2;

typedef struct {
	unsigned short f0;
	int f2;
	int f4;
	char pad8[0x18c];
	int f194;
} House;

typedef struct Msg59b {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int f08;
	int f0c;
	int f10;
	int f14;
	int f18;
	char pad1c[0xc];
	pos14_7f4c00 timestamp;
	unsigned char f36;
	char pad37[1];
	unsigned short f38;
	char pad3a[0x1e];
	int f58;
	int f5c;
	int f60;
	int f64;
	char pad68[0x90];
} Msg59b;

typedef struct PanelRow59b {
	int product_id;
	int ingredient_ids[4];
	int ingredient_amounts[4];
	char pad24[0x2c];
	int producible;
	int stock;
} PanelRow59b;

typedef struct {
	int kind;
	char flag4;
	char pad5[3];
	int owner_entity_id;
	int building_entity_id;
	int f16;
	int f20;
	char pad24[0x10];
	int game_time;
	int game_time_hour;
	int game_time_slice_dword;
	unsigned short game_time_tail_word;
	char flag36;
	char pad37[0x21];
	unsigned short id;
	char pad5a[0xa];
	int building_entity_id_copy;
	int store_slot_entity_id;
	int craft_slot_entity_id;
	char pad74[0x88];
} PRODUCTION_TRADE_REQUEST;

/* SIZE 0xe */
typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37;
	int ids[8];
	char str[0x20];
	char pad78[0x80];
} Packet;

/* SIZE 0xf8 */
typedef struct {
	int x0;
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} Player;

/* SIZE 0xe */
typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet_d2_RunTaschendiebstahlDialog;

/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} Player_d2_RunTaschendiebstahlDialog;

typedef struct {
	int a;
	int size;
	int c;
	int d;
	int kind;
	int pad[14];
	int id;
} Req;

typedef struct {
	int f0;           /* +0x00 */
	unsigned char b4; /* +0x04 */
	char pad5[3];
	int f8; /* +0x08 */
	int fc; /* +0x0c */
	char pad10[0x18];
	pos14_7f4c00 pos28; /* +0x28 */
	unsigned char b36;  /* +0x36 */
	char pad37[0x21];
	int f58; /* +0x58 */
	int f5c; /* +0x5c */
	char pad60[8];
	int f68; /* +0x68 */
	int f6c; /* +0x6c */
	char pad70[0x88];
} Msg_59d380;

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	char padc[0x2a];
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	char pad60[0x98];
} Packet_d2_OpenRaubzugDialog;

typedef struct {
	int x0;
	int x4;
	unsigned int x8;
	int xc;
	int x10;
	char pad14[0x38];
	int x4c;
} Query_d2_StartRaubzugTargetSelect;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	char pad_00[4];
	unsigned char v04;
	char pad_05[3];
	int v08;
	int v0c;
	char pad_10[0x18];
	pos14_7f4c00 v28;
	unsigned char v36;
	char pad_37[0x21];
	int v58;
	char pad_5c[0x14];
	int v70;
	char pad_74[0x84];
} D2_HEILEN_MSG;

/* SIZE 0x3cc */
typedef struct {
	char pad0[0xc];
	int slot;
	char pad10[0x2ac];
} Dlg;

/* SIZE 0x2bc */
typedef struct {
	char pad0[0x4c];
	int x4c;
	char pad50[0x10];
	int x60;
	char pad64[0x290];
} City;

/* SIZE 0x2f4 */
typedef struct {
	int x0;
	int a;
	int b;
	char padc[0x14];
} Pick;

#endif
/* SIZE 0xf8 */
typedef struct {
	char pad0[4];
	unsigned char kind; /* +0x04 */
	char pad5[3];
	int owner; /* +0x08 */
	int self;  /* +0x0c */
	char pad10[0x18];
	int date0;          /* +0x28 */
	int date1;          /* +0x2c */
	int date2;          /* +0x30 */
	short date3;        /* +0x34 */
	unsigned char flag; /* +0x36 */
	char pad37;
	int list[6]; /* +0x38 */
	char pad50[8];
	unsigned char count; /* +0x58 */
	char pad59;
	unsigned short good; /* +0x5a */
	int extra;           /* +0x5c */
	char pad60[0x98];
} HANDEL_SEARCH_REQ;

#if defined(REBREW_GOLD)
typedef struct {
	unsigned char pad00[0xac];
	unsigned char f_ac;
	unsigned char padad;
	unsigned short f_ae;
} HE_ACTION_d2_RunHandelSuchenDialog;

typedef struct {
	unsigned char pad00[0x4c];
	int f4c;
	unsigned char pad50[0x24];
	short f74;
	unsigned char pad76[0x14a];
	int f1c0;
	unsigned char pad1c4[8];
	int f1cc;
	int f1d0;
	unsigned char pad1d4[0x118];
} D2_CONTROL;

typedef struct {
	int a;
	int b;
	int c;
	short d;
} POS14;

typedef struct {
	int f00;
	unsigned char kind;
	unsigned char pad05[3];
	int f08;
	int f0c;
	unsigned char pad10[0x18];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	unsigned char f36;
	unsigned char pad37;
	unsigned int list[6];
	unsigned char pad50[8];
	unsigned char f58;
	unsigned char pad59;
	unsigned short f5a;
	unsigned char pad5c[4];
	int f60;
	unsigned char pad64[0x94];
} D2_HANDEL_SUCHEN_REQ;

#endif

#if !defined(REBREW_GOLD)
typedef struct D2_HANDEL_SUCHEN_REQ {
	int f00;            /* 0x00 */
	unsigned char kind; /* 0x04 */
	unsigned char pad05[3];
	int f08;                   /* 0x08 */
	int f0c;                   /* 0x0c */
	unsigned char pad10[0x18]; /* 0x10 */
	int f28;                   /* 0x28 */
	int f2c;                   /* 0x2c */
	int f30;                   /* 0x30 */
	unsigned short f34;        /* 0x34 */
	unsigned char f36;         /* 0x36 */
	unsigned char pad37;
	unsigned int list[6];
	unsigned char pad50[8];
	unsigned char f58; /* 0x58 */
	unsigned char pad59;
	unsigned short f5a; /* 0x5a */
	unsigned char pad5c[4];
	int f60; /* 0x60 */
	unsigned char pad64[0x94];
} D2_HANDEL_SUCHEN_REQ;

#endif
typedef struct {
	char p0[4];
	int f4;
	char p8;
	unsigned char b9;
	char pa[0x21c - 0xa];
} D2_RESIDENCE_ENTITY;

typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} Query_d2_OpenSpionageTargetPicker;

#if !defined(REBREW_GOLD)
/* SIZE 0x24 */
typedef struct WirtDicePlayer {
	int entity;  /* +0x00 */
	int f_04[6]; /* +0x04 */
	int action;  /* +0x1c */
	int f_20;    /* +0x20 */
} WirtDicePlayer;

/* SIZE 0x58 */
typedef struct WirtDeal {
	unsigned int price;    /* +0x00 */
	int stake;             /* +0x04 */
	int state;             /* +0x08 */
	WirtDicePlayer seller; /* +0x0c */
	WirtDicePlayer buyer;  /* +0x30 */
	unsigned int payout;   /* +0x54 */
} WirtDeal;

/* SIZE 0x10c */
typedef struct WirtDiceOption {
	int item_id;    /* +0x00 */
	int action;     /* +0x04 */
	int aux;        /* +0x08 */
	char text[256]; /* +0x0c */
} WirtDiceOption;

#endif
typedef struct PersonCard {
	int entity;
	int unknown_04[3];
	int x;
	int y;
	int unknown_18[6];
	int active;
	int unknown_34;
} PersonCard;

/* Slot row passed to d2_BuildPersonStatusDesc/d2_DrawPersonCard. */
struct sel {
	char* who; /* 0x00 */
	char pad4[0x0c];
	int x10; /* 0x10 */
	int x14; /* 0x14 */
	char pad18[0x18];
	int used; /* 0x30 */
	char pad34[4];
};

/* SIZE 0x38 */
/* Item record passed to cm_SendCopyEntityData. */
typedef struct Rec {
	char pad0[4];
	unsigned char kind; /* 0x04 */
	char pad5[3];
	int x8; /* 0x08 */
	int xc; /* 0x0c */
	char pad10[0x18];
	int x28;           /* 0x28 */
	int x2c;           /* 0x2c */
	int x30;           /* 0x30 */
	short x34;         /* 0x34 */
	unsigned char x36; /* 0x36 */
	char pad37[0x25];
	int x5c; /* 0x5c */
	int x60; /* 0x60 */
	char pad64[0x94];
} Rec;

#pragma pack(push, 2)
typedef struct Msg5a2db0 {
	int pad0;
	unsigned char type;
	char pad5[3];
	int seed;
	int id;
	char pad10[0x28 - 0x10];
	pos14_7f4c00 pos;
	unsigned char flag;
	char pad37[0x58 - 0x37];
	unsigned char mode;
	char pad59[3];
	int target;
	int from;
	char pad64[0xf8 - 0x64];
} Msg5a2db0;

#pragma pack(pop)

#if !defined(REBREW_GOLDDETL)
typedef struct {
#if defined(REBREW_GOLD)
	char pad0[0x211];
	unsigned char flags_211;
	unsigned char flags_212;
	char pad213[0x0d];
#else
	char pad0[0x215];
	unsigned char a0 : 1;
	unsigned char a1 : 7;
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 6;
	char pad217[9];
#endif
	int x220;
	int x224;
} Obj;

#endif
/* SIZE 0xc */
struct want {
	int n;
	int x;
	int y;
};

/* SIZE 0x14 */
struct line {
	int n;
	int x;
	int y;
	int handle;
	int slot;
};

struct loan_offer {
	int image;
	int text;
	char* line;
};

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[0x10];
	short style;
	char pad12[0x27c - 0x12];
	short font;
	char pad27e[0x398 - 0x27e];
	int margin[4];
	char pad3a8[0x3c4 - 0x3a8];
} LOAN_WIN;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	char pad0[0x18];
	int style;
	char pad1c[0x28c - 0x1c];
	int font;
	char pad290[0x3a8 - 0x290];
	int margin[4];
	char pad3b8[0x3cc - 0x3b8];
} LOAN_WIN;

/* SIZE 0x3cc */
typedef struct {
	char unk_000[0x18];
	int style;
	char unk_01c[0x270];
	int font;
	char unk_290[0x118];
	int margin[4];
	char unk_3b8[0x14];
} BORROWER_WINDOW;

#endif
typedef struct {
	int window;
	int element;
	char* kredit;
} BORROWER_ROW;

typedef struct {
	char pad0[0x18];
	int f18;
	char pad1c[0x4c - 0x1c];
	int f4c;
	char pad50[4];
	int f54;
	char pad58[0x6c - 0x58];
	int f6c;
	char pad70[0x2f4 - 0x70];
} Ent_d2_PopulateInventoryGrid;

/* SIZE 0x2f4 */
/* SIZE 0x10 */
typedef struct {
	int name;
	int pad4;
} Name;

#if defined(REBREW_GOLD)
typedef struct {
	char pad0[0x14];
	short x14;
	char pad16[0x44 - 0x16];
	int x44;
	char pad48[4];
	int x4c;
	char pad50[0xc];
	int x5c;
	char pad60[0x2ec - 0x60];
} Ctl;

#endif
/* SIZE 0x2ec */
typedef struct {
	int icon;
	int name;
	int info;
	int id;
	unsigned char owner;
	char pad11[0xb];
} Row;

#if defined(REBREW_GOLD)
/* SIZE 0x1c */
typedef struct {
	char pad0[8];
	short width;
} Screen;

#endif

#if !defined(REBREW_GOLD)
typedef struct {
	char pad0[0x18];
	int x18;
	char pad1c[0x38];
	int x54;
	char pad58[4];
	int x5c;
	char pad60[0xc];
	int x6c;
	char pad70[0x2f4 - 0x70];
} Ctl;

/* SIZE 0x1c */
typedef struct {
	int x0;
	char pad4[8];
	int width;
} Screen;

#endif
/* SIZE 0x1c */
typedef struct {
	int id;
	int pad[6];
} Slot_d2_FindSelectedListRow;

/* Dialog pump at 0x005a59d0. */
typedef struct {
	int icon_control_id;
	int pad4[2];
	int currency_id;
	int pad10[1];
	int selected_units;
	int available_units;
} EXCHANGE_INVENTORY_ROW;

typedef struct {
	char b[0x2f4];
} D2_GOODS_PROTO_ROW;

typedef struct {
	int sel;
	int pad4[2];
	int id;
	int idx;
	int ent;
	int count;
} ListRow;

typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} Query_d2_SelectWealthOverviewTarget;

/* SIZE 0x21c */
typedef struct {
	char pad0[0x1b1];
	unsigned char f1b1;
	char pad1b2[0x6a];
} House5a74;

typedef void (*InteriorEnterCallback)(int scene, int event_code, int event_data, int a3);

typedef void (*InteriorExitCallback)(int scene, int event_code, int event_data, int a3);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
struct CAMERA_SAVE {
	float offset[4];
	float target[4];
	float saveA[4];
	float saveB[3];
};

#endif
typedef struct {
	int btn;
	char* rel;
	char* obj;
	int flags;
} Row_d2_OpenRathausGebInfo;

/* SIZE 0x10 */
typedef struct {
	char pad[0x21c];
} Player_d2_OpenRathausGebInfo;

typedef struct {
	char b[0x2f4];
} Row5a92;

/* SIZE 0x38 */
typedef struct {
	ENTITY_RECORD* house;
	char pad4[0xc];
	int x;
	int y;
	char pad18[0x18];
	int f30;
	int pad34;
} Item5a96;

typedef struct {
	int x0;
	int x4;
	int x8;
} Ent_d2_ShowOfficeApplicationDialog;

typedef struct {
	char pad0[0xd];
	unsigned char xd;
	char pade[0x1ba];
	int x1c8;
	char pad1cc[0x50];
} Player_d2_RunRathausCouncilMenu;

typedef struct {
	unsigned short id;
	char pad2[7];
	unsigned char b9;
	char pada[0x15f];
	unsigned char b169;
	char pad16a[0xb2];
} ZUNFT_ENTITY_VIEW;

/* SIZE 0x21c */
typedef struct {
	int kind;
	int who;
	int cost;
	int pad[2];
} ZUNFT_LEVEL2_REQUEST;

typedef struct {
	char b[0x21c];
} ZUNFT_UPGRADE_ENTITY_VIEW;

typedef struct {
	int x0;
	int x4;
	char pad8[0xc];
} Req_d2_RunOfficeDismissalDialog;

typedef struct {
	int x0;
	int x4;
	char pad8[0xc];
} Req_d2_RunOfficeDiscordDialog;

typedef struct {
	int x0;
	int x4;
	char pad8[0xc];
} Req_d2_RunOfficeFeudDialog;

typedef struct {
	int x0;
	int x4;
	int x8;
	int xc;
	int x10;
	int x14;
	int x18;
	char pad1c[0x34];
} Query_d2_RunHighOfficePrivilegeDialog;

typedef struct {
	int d;
	int pad4;
	unsigned char f8;
	char rest[0x213];
} Entry5aa;

/* Entity slot, stride 0x21c. */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[4];
	unsigned char state;
	char pad_d[0x4f];
	int ref_table[8];
	char pad_7c[0x1a0];
};

typedef struct {
	void* x0;
	char pad4[0xc];
	int x10;
	int x14;
	char pad18[0x18];
	int x30;
	int x34;
} Item;

typedef struct {
	char pad[0x21c];
} Player_d2_ShowKircheTop5;

#pragma pack(push, 1)
typedef struct tag7 {
	char a;
	char b;
	int id;
	char c;
} tag7;

#pragma pack(pop)
/* SIZE 0x7 */
/* packet body built for cm_SendCopyEntityData: church sermon (type 0x2b) */
typedef struct SERMON_ACTION_PKT {
	int f0;
	char b4;
	char pad5[3];
	int f8;
	int fc;
	char pad10[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad37[0x25];
	char b5c;
	char pad5d[0x9b];
} SERMON_ACTION_PKT;

/* SIZE 0xf8 */
/* picture/text description passed to d2_BuildPersonStatusDesc and d2_DrawPersonCard */
typedef struct SERMON_TARGET_SEL {
	char* e;
	char pad4[0xc];
	int x;
	int y;
	char pad18[0x18];
	int f30;
	char pad34[4];
} SERMON_TARGET_SEL;

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x26];
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet_d2_RunKerkermeisterBribeDialog;

typedef struct {
	unsigned char id;
	char pad1[3];
	int x4;
	unsigned char type;
	char pad9[3];
	int xc;
	unsigned char x10;
	char pad11[7];
} Rec18;

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	char padc[0x2a];
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	char pad60[0x98];
} Packet_d2_ConfirmEinbruch;

typedef struct Ent_d2_ShowThievesGuildSpyDialog {
	unsigned short id;     /* +0x00 */
	char pad2[2];          /* +0x02 */
	int field4;            /* +0x04 */
	char pad8[0x180];      /* +0x08 .. +0x187 */
	unsigned char flag188; /* +0x188 */
	char pad189[0x21c - 0x189];
} Ent_d2_ShowThievesGuildSpyDialog;

/* SIZE 0x21c */
/* unit type record, 0x24d stride, table g_868050 */
typedef struct TypeRec {
	char pad[0x247];
	unsigned char maxcount; /* +0x247 */
	char pad248[0x24d - 0x248];
} TypeRec;

/* SIZE 0x24d */
/* message handed to cm_SendCopyEntityData; the trailing object list is filled first and
   scanned before the message is posted, so it is modelled as part of the same
   stack object (the split between +0x60 and +0xf8 has no native evidence). */
typedef struct ObjMsg {
	char pad0[4];            /* +0x00 */
	unsigned char type;      /* +0x04: 0x40 */
	char pad5[3];            /* +0x05 */
	int value;               /* +0x08 */
	char pad0c[0x2a];        /* +0x0c */
	unsigned char flag;      /* +0x36: 1 */
	char pad37[1];           /* +0x37 */
	int ids[8];              /* +0x38 */
	int owner;               /* +0x58 */
	int owner2;              /* +0x5c */
	char pad60[0x98];        /* +0x60 */
	unsigned char* objs[16]; /* +0xf8 */
} ObjMsg;

typedef D2_RADIO_GROUP Group;

/* SIZE 0x8c */
/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x38];
	int shown;
	int active;
	char pad40[0x2b0];
	unsigned char* obj;
} Slot5ada;

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	char pad60[0x98];
} Packet_d2_OpenTaschendiebstahlDialog;

/* SIZE 0xf8 */
typedef struct {
	unsigned short x0;
	char pad2[2];
	int x4;
	char pad8[0x180];
	unsigned char x188;
	char pad189[0x93];
} Player_d2_OpenTaschendiebstahlDialog;

typedef struct {
	char pad0[0x247];
	unsigned char x247;
	char pad248[5];
} Shop;

typedef struct F8 {
	int mask;
	int b;
} F8;

typedef struct EntityIdRecord {
	int id;
	char rest[0x218];
} EntityIdRecord;

typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	char padc[0x2a];
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	char pad60[0x10];
	int ids[4];
	char pad80[0x78];
} Packet_ConfirmProductionSelection;

typedef struct {
	char b[14];
} Name14;

/* SIZE 0xe */
typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	Name14 name;
	unsigned char x36;
	char pad37;
	int ids[8];
	int x58;
	int x5c;
	int x60;
	char pad64[0x94];
} Packet_d2_RunStadtwacheDispatchDialog;

/* SIZE 0xe */
typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37;
	int ids[6];
	char pad50[8];
	char str[0x20];
	int x78;
	int x7c;
	char pad80[0x78];
} Packet_d2_ConfirmPatrol;

/* SIZE 0xe */
typedef struct {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	pos14_7f4c00 name;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	int x5c;
	int x60;
	int x64;
	char pad68[0x90];
} Packet_d2_SelectBetriebsPruefungTarget;

extern int d2_RunMetalProduktionDialog(char* building);
/* SIZE 0x38 */
extern Pair g_778d48[4];
extern Pair d2_WareOutputLanes[2];
extern int d2_ProduktionCategoryFilter;
extern Slot d2_WareProdSlots[16];
extern Slot_778da0 d2_StockUiSlots[16];
extern Slot_778da0 d2_TradeCartUiSlots[8];
extern char g_7f4e1c[];
extern char g_7f4e28[];
extern int g_10162e0[][243];
extern char g_770cfc[];
extern char g_770d08[];
extern int g_f8f4b0[][241];
int d2_CheckOwnerBlocked(int);
void d2_InitPlayerBar(char*, int);
void d2_ResetBuildingUiSlots(void);
int gm_QueryEntities(int, int, ...);
int he_StartHandlungSearch(int, int, int, int, int);
int he_fn_Handlung(void);
int cm_SendCopyEntityData(void*);
int cm_GetCommandResult(int);
void gm_CollectTradeItemsByKind(char*);
int gm_GetMsgField(int, int);
void d2_SetLabelText(int, char*);
int d2_SyncWareProduktionSlotGrid(char* building, char* a1);
void d2_DispatchTutorialInput(int, int, int, int);
void d2_SetOverlayAnimation(int, int);
int gm_eval_SlotVoll(int, int, int);
void d2_ShowModalMessageBox(int, int);
int d2_CanCloseWindowDuringTutorial(void);
int gm_NextEntityQueryMatch(void);
int gm_CollectBuildingStock(char* o, void* out, int producers);

#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short x, short y, short width, short height, int flags, int parent);
int d2_AddElementToWindow(short x, short y, int image, int window);
#endif

#if !defined(REBREW_GOLD)
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win);
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif
int gm_GetElapsedMinutes(void* a, void* b);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int g_10161cc[];
#endif
void d2_SetControlText(int, int);
void d2_SetElementFont(int, int);
int gm_GetSeason(int*);
extern int d2_SelectedEntityUiFlags;
extern char* cm_PacketDeltaBase;
int gm_GetStorageSlotCapacity(char*, int);
int cm_AppendCommandSyncField(int, int, int, int*);

#if defined(REBREW_GOLD)
extern char d2_Forms[];
#endif
int d2_PositionControl(D2_COORD x, D2_COORD y, int slot);
extern Pair d2_WareInputLanes[4];
extern Lane g_778d4c[4];
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
int d2_AddWindowField(int, int, int, int, int);
void d2_CloseWindow(int);
void d2_FormatCurrencyString(int, unsigned char, char*);
char* gm_FindSlotById(int, int);
extern int sv_ClickedObjekt;
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(char*);
void d3_TransformPoint(char* src, char* pos, float* out);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, int context);
extern int d3_GfxDetails;
/* 0x442d50 / Gold 0x447300 keeps a numeric object context. */
char d3_SetSubtreeVisible(int, unsigned char);
void d3_SelectSceneContext(int, int);
extern float d3_UnitAxisVectors[3];
void d3_TransformDirection(int, float*, float*);
void d3_SetNodePosition(char*, float*);
extern int vfs_RootDir;
extern char* d2_CityScrollMapObjects;
extern char io_LastKeyScancode;
extern char str_empty;
int gm_RandomMod(int);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
int vfs_ResolvePath(char*, int, int, char*);
void d3_SetObjectRotation(char*, float*);
void d3_ApplyObjectAnimation(char*, char*, int);
void d3_InflateObjectTree(char*);
void d3_ChangeObjectTransparency(char*, char*, Key4_5988b0);
void d2_ShowStatusBanner(char*);
void UpdateSceneLighting(unsigned char);
int gm_CalcBuildingCost(int, int);
char d3sm_RaycastScreenPoint(int, int, int, int*, int*);
char d3_GridPointToWorld(char*, int, int, float*);
void* d2_RunCityScrollMapDialog(int, char*, int, void*, int);

#if defined(REBREW_GOLD)
char d3_UpdateObjectLighting(char*);
#endif
extern unsigned char gm_EntityOccupationCode[1];
int d2_CheckFundsAndNotify(int, int, int, int);
int gm_CheckEntityStock(void*, int, int);
void d2_SetFormVisibility(int, int);
void d3_ComputeObjectYawToTarget(float*, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void* gm_GetGuildHall(int building_slot);
#endif
int gm_CheckEntityType(unsigned char*);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void d3_FocusCameraOnEntity();
void d3_SetupInteriorScene(unsigned char*, int);
void d3_AnimateObjectTransform(char*, float*, float*, int, int);
extern char gm_InWorldHud;
extern int d2_InfoPanelBuildBtnId;
extern int d2_SelectedBuilding;
void d3_SnapCameraToEntity(int entity);
void tb_SetCallbackPaused(int callback, int paused);
EVT_SCRIPT_RECORD* evt_FindScriptById(int recordId);
int evt_RequestScriptExit(int script);
void gm_UpdateBuildingSmokeEffect(int building);
void d3_FocusCameraOnEntity(int entity);
int gm_IsWarehouse(void* building);
void d2_SetMouseTooltip(char* a);
void io_SetMouseCursorPos(int x, int y);
extern char g_7f3f24[];
int d2_OpenDependencyDiagram(char*, char*, void*);
void d2_ShowTechTreeEffects(char*);
void d2_UpdateDependencyDiagram(char*, char*);
float eval_ObjektPreis2Credits(int, int);
char* gm_FindBuildingTreasury(char*);
void cm_RequestMoveCredits(int, int, char, int);
void d2_RunTechTreeDialog(char* a0, int a1);
void d2_OpenMeisterbriefDialog(int);
void d2_ShowPersonalbuch(int, char*);
void d2_RunSoeldnerbuchDialog();
void d2_RunEquipmentDialog(int);
unsigned int d2_RunProduktionDialog();
void d2_UpdateProduktionPanels(int, int, int, char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_RunWorkerTrainingDialog(unsigned char* obj);
extern int d2_InfoPanelPlantingBtnId;
extern int he_HasNoActiveAction0x62(char*);
void gm_ModifyHealth(int, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d2_CreateButtonRow(int, int, Pick*, int, int, char*, char*);
#endif
extern char* g_entity_type_table;
extern unsigned char g_entity_base[];

#if defined(REBREW_GOLD)
extern unsigned char g_f8f128[];
extern unsigned char g_770b84[];
extern POS14 g_770ae0;
extern int g_14673a0;
#endif
int d2_OpenTargetPicker(Req*, char*, int, void*);
void d2_RunTalenteDialog(int, int, int);
void d2_OpenPaymentTargetPicker(int);
int d2_RunSabotageDialog();
extern int gm_AllEntitiesControllable;
extern char* d2_CurrentWindow;

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
void d2_CreateButtonRow(int screen, int a, int* out, int count, int b, int c);
#endif
void d2_BuildPersonStatusDesc(void* desc);
void d2_DrawPersonCard(int x, int y, int screen, int id, void* desc, int flag);
int gm_LookupEntityRecordById(unsigned int id);
int d2_CheckActionBlocker(void* p, int flag);
float gm_CalcActionCompletionTime(int, int*);
void gm_AddTime(void*, int, int, int);
int gm_CountChildren(char* e, int* out_count);
int gm_ResolveWirtshausOffer();
int gm_IsDiceStageValid();
int gm_ExecuteDiceStage();
int ai_EvalBlackjackAction();
int gm_UpdateDiceGameState();
int gm_AmountToUnits();
void d2_ShowWirtshausDiceStep(
	unsigned char* a0,
	unsigned char* a1,
	int mode,
	int windowId,
	int formId,
	int duration,
	int a6
);
int d2_ShowWirtshausRoundResult();
int d2_ShowWirtshausRoundResultTail();
float gm_RandomFloat01(void);
int d3_FreeObjectAnimation();
void d2_RunStammtischDialog(int gebaeude, int* objekt);
int cm_RequestJoinLeaveElection(int*);
void d2_RunPlayerStammtischDialog(int building, int table);
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode);
void d2_ShowWrappedText(char* buf, int x, int y, int a, int b);
extern unsigned char g_slot_table[];
void cm_RequestElectionOrTrade(void* msg);

#if !defined(REBREW_GOLD)
extern char g_103814c[];
#endif

#if defined(REBREW_GOLD)
int d2_AddTradeGoodPriceTile(int x, int y, int layer, int itemId, int a5);
#endif

#if !defined(REBREW_GOLDDETL)
Obj* d3_CreateSceneModelObject(int, float*, float*, char*);
#endif
extern char g_868354[][0x2f4];
extern int d2_BuildingUiRefreshNeeded;
int gm_AccumulateTyped2(ENTITY_RECORD*);
int gm_ConvertUnitsToAmount(int, char);

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int gm_SumQueryEntryValues(int containerId);
#endif
extern void d2_RunWeinschrankMenu(void);
void gm_GenerateLoanOffers(char*, ENTITY_RECORD*, int, struct want*);
void he_FreeAction(char*);
int d2_CreateRadioGroup(int, ...);
extern int d2_PendingTradeCartCostDelta;
int gm_QueryEntitySum(int a, unsigned char b);
void d2_AddDisplayCounter(int key, int amt);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int d2_PopulateOwnerBuildingList(int, int, int);
int d2_PopulateKreditCards(int, int, int, int, int);
void sb_PlayVoice(int, char*, int, int, int, int, int);
void d2_ShowGreenMessageBox(char*, char*, int);
void init_LoadObjektScene(int objectTypeIndex);
void d3_InitUniverse(int);
int d3_TraverseSceneObjects(void*, int, int, void*);
void ch_PreloadBuildingMotions(char*);
void d3_CleanupBuildingScene(char*);
void d2_RunKerkerplanHotspot(int, void*);
void d2_RunKerkerZelleMenu(char*, char*);
void d2_RunAlchemistMenu(int, void*);
void d2_RunSchneiderMenu(int, void*);
void d2_RunDomizilKabinettMenu(int, void*);
void d2_RunDomizilKanoneMenu(int, void*);
extern char d3_Universes[];
extern int gm_VisitMessage;
int gm_CanEnterGebaeude(unsigned char* building);
int init_AllocateGebaeudeSceneSlot(unsigned char* building);
void d3_HideSubtreeEntries(int slots);
void d2_RunFriedhofKapelleMenu(void*);
void d2_RunFriedhofSeanceMenu(void*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_SetObjectVisible(char* object, int flag);
#endif
extern char s_6b5c60[];

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int gm_SumQueryEntryValues(int, char);
#endif
extern trade_868080 gm_CityDisplayNames[];
extern unsigned char gm_PlayerCount;
void cm_RequestChangeBits(int, int, int, int, int);
int amt_FindOfficeSlotByType(int, void*);
void cm_StepCommandQueue(void);
void d2_RunOfficeListDialog(int, int, int, int, void*);
void d2_ShowAmtInfo(int, int);
int d2_RunAmtsbewerbungDialog(ENTITY_RECORD*, int);
int amt_RankAvailableOffices(ENTITY_RECORD*, int, Ent_d2_ShowOfficeApplicationDialog*, int*);
int amt_SelectOfficeCandidates(ENTITY_RECORD*, int, Ent_d2_ShowOfficeApplicationDialog*);
void d2_ClampAmountToRange(int, int, int, int*);
void gm_ExecZunftAufruhr(ZUNFT_ENTITY_VIEW*, ZUNFT_LEVEL2_REQUEST*);
int amt_CanUpgradeBuildingTier2(ZUNFT_UPGRADE_ENTITY_VIEW* e);

#if !defined(REBREW_GOLD)
void amt_HandleOfficeAction(char*, Req_d2_RunOfficeDismissalDialog*);
#endif

#if defined(REBREW_GOLD)
unsigned int amt_HandleOfficeAction(char*, unsigned int*);
#endif
int amt_CheckHighOfficeEligibility(char*);

#if defined(REBREW_GOLD)
extern char g_7e3f94[];
#endif
void gs_ClearTargetStraftaten(int a, int b);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_HasActiveSpecialObject(char*, int);
void he_NotifyAblassPurchase(char*, char*, char*, int, int);
int cm_PollCommandQueue(void);
int cm_ExecCommand(void);
int cm_RequestAllocThemaPredigt(int entity_id, tag7 key);
int gm_HasLevelFor(char*, char*);
extern D2_RADIO_GROUP g_102cbc4[8];
int gm_EvalEntityInventoryValue(unsigned char* o, int* out);
void cm_RequestFreeEntity(int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d2_ResetTrainingRows(char*);
void d2_UpdateTrainingRows(int, int);
#endif
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int ch_StartMovement(int, int, int, char*, int, char*);
extern int ch_SpawnEntityCharacter(char*, int, int, int, int, char*);
extern void d2_StartEntfuehrungDialog(char*);
extern void d2_RunLoesegeldDialog(char*);
extern void d2_AttemptThiefRescue(char*);
void d2_RefreshWorkshopInventoryGrids(int dialog, int form, int make_icon, unsigned int building_address);

#if !defined(REBREW_GOLD)
int d2_BuildProduktionSlotGrid(char* msg, char* src);
#endif
void d2_UpdateProduktionSlotTile(int dialog, int form, void* rArg, int makeIcon, unsigned char flags, unsigned char* p);

#if !defined(REBREW_GOLD)
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel);
void d2_RunDefaultBuildingInterior(void);
void d3_CollectUnusedSceneObjects(int name_prefix, char** list);
void d2_ShowWirtshausDialog(void);
#endif
int gm_RunGebaeudeVisit(char* o, int p2);
void d2_EnterGebaeudeInterior(unsigned char* building);
void d2_RunStadtkasseMenu(int building);
void d2_RunRathausMenu(void);
void d2_RunRathausCouncilMenu(int building);
void d2_RunZunftMenu(char* e);
void d2_RunZunftPreismanipMenu(int a);
void d2_RunBeichtstuhlMenu(int building);
void d2_RunSchreibstubeMenu(char* e);
void d2_RunKircheMenu(char* e, int msg);
void d2_RunKircheAltarMenu(int building, int msg);
void d2_RunKerkermeisterMenu(char* obj);
void d2_RunIdleBuildingInterior0xbb(void);
void d2_RunRaeuberlagerMenu(unsigned char* building);
void d2_RunIdleBuildingInterior0x4d(void);
void d2_RunWachstubeMenu(char* e);
void d2_RunWachstubeRegenMenu(int building);
void d2_RunZollamtMenu(char* building);
void d2_RunRazziaWacheMenu(int building);
void d2_RunWachhofRegenMenu(int building);
char str_dollar_C[] = "$C";

Entry lc_BauplatzPrefixes[15] = {
	{"bk_BRUNNEN", {8, 9, 10}},
	{"bk_GEFAENGNIS", {17, 18, 19}},
	{"bk_HANDWERK", {11, 12, 13, 14, 15, 16, 23, 24, 25, 26, 27, 28}},
	{"bk_HANDWERK", {41, 42, 43, 47, 48, 49, 50, 51, 52, 33, 34, 35}},
	{"bk_HANDWERK", {72, 73, 74, 81, 82, 83, 78, 79, 80}},
	{"bk_KIRCHE_KL", {20}},
	{"bk_KIRCHE_GR", {22, 21}},
	{"bk_RATHAUS", {36, 37, 38}},
	{"bk_STADTWACHE", {44, 45, 46}},
	{"bk_WIRTSHAUS_GR", {53, 54, 55}},
	{"bk_WOHNSITZ_KL", {4, 5, 1, 2, 3}},
	{"bk_WOHNSITZ_GR", {6, 7}},
	{"bk_ZUNFTHAUS", {56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67}},
	{"bk_STATUEN", {84, 85, 86}},
	{"bk_DOMIZIL", {75, 76, 77}},
};
int d2_BuildMenuSelectedCategory = 6;
/* ADDRESS: GOLDTL 0x006aa0b0 */
/* ADDRESS: GOLD 0x0062afa0 */
/* ADDRESS: GOLDDETL 0x00654258 */
BuildingHours gm_BuildingHoursTable[19] = {
	{5, 9, 20, 0},  {6, 7, 22, 0},  {8, 9, 20, 0},  {9, 9, 20, 0},   {14, 9, 20, 0}, {15, 6, 22, 0}, {18, 9, 20, 0},
	{19, 9, 20, 0}, {20, 9, 20, 0}, {21, 9, 20, 0}, {22, 12, 23, 0}, {23, 7, 22, 0}, {24, 7, 22, 0}, {25, 7, 22, 0},
	{26, 7, 22, 0}, {32, 9, 20, 0}, {31, 9, 20, 0}, {29, 9, 20, 0},  {0, 0, 0, 0},
};

#if !defined(REBREW_GOLD)
char str_Handel_Handel_Transport[] = "Handel\\Handel_Transport";
#endif
int d3_PrefixObjectCount = 0;
Pair d2_WareInputLanes[4];
Pair g_778d48[4];
Lane g_778d4c[4];
Slot_778da0 d2_StockUiSlots[16];
Pair d2_WareOutputLanes[2];
char** d3_PrefixObjectList;
Panel d2_ProductionPanels[16];
Slot_778da0 d2_TradeCartUiSlots[8];
int d2_ProduktionCategoryFilter;
Slot d2_WareProdSlots[16];

/* ADDRESS: GOLDDETL 0x00579e00 */
/* ADDRESS: GOLDDE 0x0058bbd0 */
void d2_ResetBuildingUiSlots(void)
{
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		g_778d48[i].x0 = -1;
		g_778d48[i].x8 = -1;
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x0 = 0;
		d2_WareOutputLanes[i].x8 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_ProductionPanels[i].product_id = 0;
		for (j = 0; j < 4; j++) {
			d2_ProductionPanels[i].ingredient_item_ids[j] = 0;
			d2_ProductionPanels[i].ingredient_quantities[j] = -1;
		}
		d2_ProductionPanels[i].window_x = 16;
		d2_ProductionPanels[i].window_y = i * 120 + 8;
		d2_ProductionPanels[i].element_ids[0] = -1;
		d2_ProductionPanels[i].element_ids[1] = -1;
		d2_ProductionPanels[i].element_ids[2] = -1;
		d2_ProductionPanels[i].element_ids[3] = -1;
		for (j = 0; j < 4; j++) {
			d2_ProductionPanels[i].ingredient_image_ids[j] = -1;
		}
		d2_ProductionPanels[i].detail_window_id = -1;
	}
	d2_ProduktionCategoryFilter = 0;
	for (i = 0; i < 16; i++) {
		d2_WareProdSlots[i].x0 = 0;
		d2_WareProdSlots[i].x4 = -1;
		d2_WareProdSlots[i].x8 = 26;
		d2_WareProdSlots[i].xc = i * 69 + 16;
		d2_WareProdSlots[i].x10 = -1;
		d2_WareProdSlots[i].x14 = -1;
		d2_WareProdSlots[i].x18 = -1;
		d2_WareProdSlots[i].x1c = -1;
		d2_WareProdSlots[i].x28 = -1;
		d2_WareProdSlots[i].x20 = -1;
		d2_WareProdSlots[i].x24 = -1;
		d2_WareProdSlots[i].x34 = -1;
	}
	for (i = 0; i < 16; i++) {
		d2_StockUiSlots[i].x0 = 0;
		d2_StockUiSlots[i].x4 = -1;
		d2_StockUiSlots[i].x8 = i % 4 * 64 + 16;
		d2_StockUiSlots[i].xc = i / 4 * 64 + 16;
		d2_StockUiSlots[i].x10 = -1;
		d2_StockUiSlots[i].x14 = -1;
		d2_StockUiSlots[i].x18 = -1;
		d2_StockUiSlots[i].x1c = -1;
		d2_StockUiSlots[i].x28 = -1;
		d2_StockUiSlots[i].x20 = -1;
		d2_StockUiSlots[i].x24 = -1;
		d2_StockUiSlots[i].x34 = -1;
	}
	for (i = 0; i < 8; i++) {
		d2_TradeCartUiSlots[i].x0 = 0;
		d2_TradeCartUiSlots[i].x4 = -1;
		d2_TradeCartUiSlots[i].x8 = i % 4 * 64 + 16;
		d2_TradeCartUiSlots[i].xc = i / 4 * 64 + 208;
		d2_TradeCartUiSlots[i].x10 = -1;
		d2_TradeCartUiSlots[i].x14 = -1;
		d2_TradeCartUiSlots[i].x18 = -1;
		d2_TradeCartUiSlots[i].x1c = -1;
		d2_TradeCartUiSlots[i].x28 = -1;
		d2_TradeCartUiSlots[i].x20 = -1;
		d2_TradeCartUiSlots[i].x24 = -1;
		d2_TradeCartUiSlots[i].x34 = -1;
	}
}

static char str_Handel_Handel_PRODUKTION[] = "Handel\\Handel_PRODUKTION";

#define PANEL_ROW(row) (((PRODUCTION_PANEL*) d2_ProductionPanels)[(row)])
#define PANEL_PROTO(row) (((OBJECT_PROTOTYPE*) lpObjektePROT)[PANEL_ROW(row).product_id])
#define gm_GameTime (*(int*) &gm_GameTime)
#define d2_Windows (*(char (*)[1]) d2_Windows)
/* ADDRESS: GOLDTL 0x005944d0 */
/* ADDRESS: GOLD 0x0058be40 */
/* ADDRESS: GOLDDE 0x0058bd60 */
/* ADDRESS: GOLDDETL 0x00579f90 */
unsigned int d2_RunProduktionDialog(unsigned char* building)
{
	int window;
	int item;
	int entry;
	int count;
	int idx;
	int limit;
	int i;
	int panel;
	unsigned int id;

	unsigned int v34;

	int listControl;
	int rect1;
	int rect2;
	int list[1];
	char tmpl[0xf8];

	idx = 1;
	if (d2_CheckOwnerBlocked(building)) {
		return 0;
	}
	d2_DispatchTutorialInput(0x1f, 0, 0, 0);
	window = ((int (*)(D2_COORD, D2_COORD, char*)) d2_LoadForm)(0, 0, str_Handel_Handel_PRODUKTION);
	d2_CenterDialogWindows(window);
	if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category == 0x1e) {
		d2_InitPlayerBar(building, 2);
	}
	else {
		d2_InitPlayerBar(building, 0);
	}
	d2_SetForm(window, 3);
	io_AppendText((char*) (0xb7));
	d2_ResetBuildingUiSlots();
	count = 0;
	d2_SetForm(window, 0);
	id = 0x70b;
	{
		char* t;

		t = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building];
		if (*t == 0x13 || *t == 0x04 || *t == 0x10) {
			id = 0x72f;
		}
		else if (*t == 0x08 || *t == 0x0e) {
			id = 0x70f;
		}
		else if (*t == 0x06) {
			id = 0x713;
		}
		else if (*t == 0x16) { /* NOLINT(bugprone-branch-clone): the native chain sets this id in two arms. */
			id = 0x717;
		}
		else if (*t == 0x0d || *t == 0x0c || *t == 0x0b) {
			id = 0x717;
		}
	}
	d2_DrawPanelFrame(d2_CurrentWindowId, id, 0x742);
	d2_CreateWindowScrollbar(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		d2_GetFormWindow(window, 2),
		0x78,
		&rect2,
		&rect1,
		&listControl
	);
	((D2_GUI_CONTROL*) d2_Controls)[listControl].font = 0x54;
	d2_SetOverlayAnimation(0, 0);
	do {
		int any;
		int* r;

		d2_SetForm(window, 2);
		limit = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!limit) {
			return 0;
		}
		entry = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!entry) {
			return 0;
		}
		if (d2_DialogButtonAction != -1 && he_ActivePromptActorId == window) {
			any = 0;
			r = (int*) PROD_WORKER_SELECTED;
			do {
				if ((int) r >= PROD_WORKER_SELECTED_END || r[-4] == 0xffff) {
					break;
				}
				if (*r) {
					any = 1;
				}
				r += 10;
			} while (!any);
			{
				for (panel = 0; panel < count; panel++) {
					if (d2_CurrentElementId == PANEL_ROW(panel).control_id) {
						if (!(any)) {
							r = (int*) PROD_WORKER_IDS;
							do {
								int base;
								unsigned char* obj;

								if (*r == 0xffff) {
									break;
								}
								base = *r * 0x21c;
								obj = *(unsigned char**) (base + PROD_ENTITY_INSTANCE);
								if (obj && *obj == 0x04 && *(int*) (obj + 0x10) == *(int*) (building + 1) &&
									!(*(unsigned int*) (base + PROD_ENTITY_FLAGS) & 0x800) &&
									*(unsigned short*) (obj + 0xac) == PANEL_ROW(panel).product_id) {
									*(unsigned char*) (base + PROD_ENTITY_UPDATE) = 1;
								}
								r += 10;
							} while ((int) r < PROD_WORKER_END);
						}
						else {
							int ok;
							int rec;
							unsigned char* slot;

							ok = 1;
							item = PANEL_ROW(panel).product_id;
							rec = (int) lpObjektePROT + item * 0x40;
							slot = (unsigned char*) (item + rec);
							if (!(gm_eval_SlotVoll(entry, item, *(unsigned short*) (slot + 0x36)))) {
								unsigned char kind;

								kind = *slot;
								if (kind != '%' && kind != 0x17) {
									d2_ShowModalMessageBox(*(int*) PROD_MESSAGE_FULL, 0);
								}
								else {
									d2_ShowModalMessageBox(*(int*) PROD_MESSAGE_TYPE, 0);
								}
							}
							else {
								int k;
								unsigned short* q;

								k = 0;
								q = (unsigned short*) (slot + 0x2e);
								do {
									unsigned short val;

									val = *q;
									if (!val) {
										break;
									}
									if (val != 0xffff) {
										int got;

										got = gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, val);
										if (!got || ((OBJECT_INSTANCE*) got)->quantity < (int) q[-4]) {
											ok = 0;
										}
									}
									k++;
									q++;
								} while (k < 4);
								if (!(ok)) {
									d2_ShowModalMessageBox(*(int*) PROD_MESSAGE_MATERIALS, 0);
								}
								else {
									int found;

									ok = 0;
									found = he_StartHandlungSearch(2, ok, 4, 3, *(int*) (building + 1));
									do {
										if (found == ok) {
											break;
										}
										if (*(unsigned short*) (found + 0xac) == PANEL_ROW(panel).product_id) {
											goto found_row;
										}
										found = he_fn_Handlung();
									} while (found != ok);
									if (d2_DispatchTutorialEvent(
											0x20,
											(int) building,
											ok,
											PANEL_ROW(panel).product_id
										) == 1) {
										for (i = 0; i < 0x3e; i++) {
											*(int*) (tmpl + i * 4) = 0;
										}
										tmpl[0x04] = 4;
										if (*(unsigned short*) (building + 0x27) != 0xffff) {
											((HE_MESSAGE_HEADER*) tmpl)->f_8.u32 =
												*(unsigned int*) (*(unsigned short*) (building + 0x27) * 0x21c +
																  PROD_ENTITY_ID);
										}
										else {
											((HE_MESSAGE_HEADER*) tmpl)->f_8.u32 =
												*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + PROD_ENTITY_ID);
										}
										v34 = *(unsigned int*) (building + 1);
										((HE_MESSAGE_HEADER*) tmpl)->game_time = *(int*) PROD_CLOCK_0;
										((HE_MESSAGE_HEADER*) tmpl)->game_time_hour.s32 = *(int*) PROD_CLOCK_4;
										((HE_MESSAGE_HEADER*) tmpl)->game_time_slice = *(int*) PROD_CLOCK_8;
										((HE_MESSAGE_HEADER*) tmpl)->game_time_tail.u16 =
											*(unsigned short*) PROD_CLOCK_12;
										*(unsigned short*) (tmpl + 0x58) = PANEL_ROW(panel).product_id;
										((HE_MESSAGE_HEADER*) tmpl)->f_c.s32 = v34;
										((HE_MESSAGE_HEADER*) tmpl)->f_10 = ok;
										((HE_MESSAGE_HEADER*) tmpl)->f_14 = ok;
										tmpl[0x36] = 1;
										*(int*) (tmpl + 0x5c) = 0xffffffff;
										*(int*) (tmpl + 0x68) = v34;
										*(int*) (tmpl + 0x6c) = ((OBJECT_INSTANCE*) entry)->entity_id.s32;
										found = cm_SendCopyEntityData(tmpl);
										if (found != -1) {
											do {
												if (cm_GetCommandStatus(found)) {
													break;
												}
												main_RunFrameLoop((void*) ok, 0x20007);
											} while (1);
										}
										found = cm_GetCommandResult(found);
										d2_DispatchTutorialInput(0x20, ok, ok, ok);
									}
								found_row:
									d3snd_PlayWorkerOrderVoice();
									r = (int*) PROD_WORKER_IDS;
									do {
										if (*r == 0xffff) {
											break;
										}
										if (r[4] != ok) {
											slot = (unsigned char*) *r;
											((void (*)(void*, int, int, int)) he_AssignActionSlot)(
												building,
												*(int*) PROD_PLAYER_SELECTION,
												(int) slot,
												found
											);
											*(unsigned char*) (*r * 0x21c + PROD_ENTITY_UPDATE) = 0;
										}
										r += 10;
									} while ((int) r < PROD_WORKER_END);
									if (found != ok && *(int*) (found + 0x70) == ok) {
										*(unsigned int*) (found + 0x70) = 1;
									}
								}
							}
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			any = 0;
			r = (int*) PROD_WORKER_SELECTED;
			while (!any) {
				if ((int) r >= PROD_WORKER_SELECTED_END || r[-4] == 0xffff) {
					break;
				}
				if (*r) {
					any = 1;
				}
				r += 10;
			}
			if (any) {
				r = (int*) PROD_WORKER_IDS;
				do {
					int slot;

					slot = *r;
					if (slot == 0xffff) {
						break;
					}
					r += 10;
					*(unsigned char*) (slot * 0x21c + PROD_ENTITY_UPDATE) = 0;
				} while ((int) r < PROD_WORKER_END);
			}
			else if (d2_CanCloseWindowDuringTutorial() == 1) {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		{
			OBJECT_INSTANCE* shop;
			int* cell;

			shop = (OBJECT_INSTANCE*) gm_QueryEntities(((OBJECT_INSTANCE*) limit)->children, 1, 5);
			if (shop) {
				cell = &PANEL_ROW(count).product_id;
				do {
					int k;

					if (shop->quantity > 1) {
						int dup;

						dup = 1;
						for (k = 0; dup && k < count; k++) {
							if (PANEL_ROW(k).product_id == shop->type.u16) {
								dup = 0;
							}
						}
						if (dup && (int) cell < PROD_ROW_LAST + 1) {
							count++;
							*cell = shop->type.u16;
							cell += 0x16;
						}
					}
					shop = (OBJECT_INSTANCE*) gm_NextEntityQueryMatch();
				} while (shop);
			}
			{
				int p;
				int k;
				int got;

				for (p = 0; p < count; p++) {
					PANEL_ROW(p).producible = 0x7fffffff;
					for (k = 0; k < 4; k++) {
						PANEL_ROW(p).ingredient_ids[k] = PANEL_PROTO(p).ingredient_ids[k];
						PANEL_ROW(p).ingredient_amounts[k] = PANEL_PROTO(p).ingredient_amounts[k];
						if (PANEL_ROW(p).ingredient_ids[k] != 0) {
							got = gm_QueryEntities(
								((OBJECT_INSTANCE*) entry)->children,
								1,
								0,
								PANEL_ROW(p).ingredient_ids[k]
							);
							if (got == 0) {
								PANEL_ROW(p).producible = 0;
							}
							else {
								PANEL_ROW(p).producible =
									(PANEL_ROW(p).producible <
									 gm_GetMsgField(entry, got) / PANEL_PROTO(p).ingredient_amounts[k])
										? PANEL_ROW(p).producible
										: gm_GetMsgField(entry, got) / PANEL_PROTO(p).ingredient_amounts[k];
							}
						}
					}
					PANEL_ROW(p).producible = PANEL_PROTO(p).value_036 * PANEL_ROW(p).producible;
					got = gm_QueryEntities(((OBJECT_INSTANCE*) entry)->children, 1, 0, PANEL_ROW(p).product_id);
					if (got) {
						PANEL_ROW(p).stock = gm_GetMsgField(entry, got);
					}
					else {
						PANEL_ROW(p).stock = 0;
					}
				}
			}
			itoa(count, list, 10);
			d2_SetLabelText(listControl, list);
			((D2_GUI_CONTROL*) d2_Controls)[listControl].value_06c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[listControl].width = 0x30;
			d2_RenderProduktionStockRows(window, 2, count, entry, 0);
			if (idx) {
				d2_SetForm(window, 2);
				PROD_WINDOW(d2_CurrentWindowId).offset =
					PROD_WINDOW(d2_CurrentWindowId).step * (signed char) building[0x59];
				idx = 0;
			}
			d2_SyncWareProduktionSlotGrid(building, entry);
			d2_RefreshWorkshopInventoryGrids(window, 1, 0, building);
		}
	} while (main_RunFrameLoop((void*) d2_RunProduktionDialog, 0x677c7));
	d2_SetForm(window, 2);
	building[0x59] = (PROD_WINDOW(d2_CurrentWindowId).scroll + PROD_WINDOW(d2_CurrentWindowId).offset) /
					 PROD_WINDOW(d2_CurrentWindowId).step;
	d2_DestroyForm(window);
	d2_RestoreHudAfterDialog();
	d2_DispatchTutorialInput(0x1f, 0, 1, 0);
	return 0;
}
#undef d2_Windows
#undef gm_GameTime
#undef PANEL_PROTO
#undef PANEL_ROW

#if defined(REBREW_GOLD)
#define lpObjektePROT g_item_def_table
#endif
#if defined(REBREW_GOLD)
#define D2_WIN_FONT(w) (d2_Windows[(w)].font)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V05C(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_04c)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_resource_id)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_offset_x)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_offset_y)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1F4(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.real)
#endif
#if defined(REBREW_GOLDDETL)
#define D2_WIN_FONT(w) (*(int*) (((int) d2_Windows + 0x28c) + (w) * 0x3cc))
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define D2_WIN_FONT(w) (g_10161cc[(w) * 243])
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V05C(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_05c)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_resource_id)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_offset_x)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_offset_y)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1F4(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.real)
#endif
#define PANEL_PROTO(i) (((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[i].product_id])
#define d2_ProductionPanels (*(Panel_d2_UpdateProduktionPanels(*)[16]) d2_ProductionPanels)
/* ADDRESS: GOLDTL 0x00594de0 */
/* ADDRESS: GOLD 0x0058c760 */
/* ADDRESS: GOLDDE 0x0058c680 */
/* ADDRESS: GOLDDETL 0x0057a8a0 */
void d2_UpdateProduktionPanels(int formIdArg, int formTabArg, int panelCountArg, char* unusedArg)
{
	Stock stock;
	unsigned char* obj;
	HE_ACTION_RECORD* row;
	float t1;
	int amount;
	int font;
	int w;
	int status;
	int n;
	int j;
	int i;

	obj = 0;
	if (d2_VisitedBuilding != 0) {
		obj = (unsigned char*) d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		obj = d2_InteriorBuilding;
	}
	d2_SetForm(formIdArg, 0);
	d2_SetForm(formIdArg, formTabArg);
	gm_CollectBuildingStock((char*) obj, &stock, 1);

	for (i = 0; i < panelCountArg; i++) {
		if (d2_ProductionPanels[i].element_ids[1] < 0) {
			w = d2_CreateChildWindow(
				d2_ProductionPanels[i].window_x,
				d2_ProductionPanels[i].window_y,
				0xcd,
				0x57,
				0x10,
				d2_CurrentWindowId
			);
			d2_ProductionPanels[i].element_ids[1] = w;
			font = 0x54;
			D2_WIN_FONT(w) = font;
			d2_AddElementToWindow(0, 0, 0x749, w);
			if (i == 0) {
				d2_ProductionPanels[0].element_ids[2] =
					d2_AddElementToWindow(0xd, 5, 0x74a, d2_ProductionPanels[0].element_ids[1]);
			}
			else {
				d2_ProductionPanels[i].element_ids[2] = d2_AddElementToWindow(
					0xd,
					5,
					d2_ProductionPanels[i].product_id + 0xdf,
					d2_ProductionPanels[i].element_ids[1]
				);
			}
			D2_CTL_V05C(d2_ProductionPanels[i].element_ids[2]) = 1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].element_ids[2]) = -1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].element_ids[2]) = -1;
			for (j = 0; j < 4; j++) {
				if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
					d2_ProductionPanels[i].ingredient_image_ids[j] = d2_AddWindowImage(
						j * 0x31 + 0x11,
						0x3a,
						d2_ProductionPanels[i].ingredient_item_ids[j] + 0xdf,
						d2_ProductionPanels[i].element_ids[1],
						-2
					);
					D2_CTL_V05C(d2_ProductionPanels[i].ingredient_image_ids[j]) = 1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
				}
			}
			w = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].detail_window_id = w;
			D2_WIN_FONT(w) = font;
		}

		status = 0;
		for (j = 0; j < 4; j++) {
			if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
				for (n = 0; n < stock.n; n++) {
					if (stock.ids[n] == d2_ProductionPanels[i].ingredient_item_ids[j]) {
						break;
					}
				}
				if (n >= stock.n) {
					status = 2;
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74f;
				}
				else if (stock.vals[n] < PANEL_PROTO(i).ingredient_amounts[j]) {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
				}
				else {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74d;
				}
			}
		}
		D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].element_ids[2]) = status + 0x750;

		if (i == 0) {
			row = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (obj + 1));
		}
		else {
			row = he_StartHandlungSearch(2, 0, 8, 3, *(int*) (obj + 1));
			while (row != 0) {
				if (row->f_ac.u16 == d2_ProductionPanels[i].product_id) {
					break;
				}
				row = he_fn_Handlung();
			}
		}
		if (row != 0 && (row->f_14 || row->f_18)) {
			if (d2_ProductionPanels[i].element_ids[3] < 0) {
				d2_ProductionPanels[i].element_ids[3] =
					d2_AddElementToWindow(0xd, 5, 0x4fd, d2_ProductionPanels[i].element_ids[1]);
			}
			amount = row->f_14 + row->f_18;
			t1 = gm_GetElapsedMinutes(((char*) row + 0x44), ((char*) row + 0x52));
			D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) =
				gm_GetElapsedMinutes(((char*) row + 0x44), ((char*) &gm_GameTime)) / t1;
		}
		else {
			if (d2_ProductionPanels[i].element_ids[3] != -1) {
				D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[3]);
				d2_ProductionPanels[i].element_ids[3] = -1;
			}
			if (d2_ProductionPanels[i].element_ids[2] != -1) {
				D2_CTL_V1F4_BITS(d2_ProductionPanels[i].element_ids[2]) = 0;
			}
			amount = 0;
		}

		if (i == 0) {
			d2_CurrentWindowId = d2_ProductionPanels[0].detail_window_id;
			io_AppendText((char*) (0xc8), amount, 0x51e);
		}
		else {
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			io_AppendText((char*) (0xc9), amount, 0x51e, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
		}
		d2_SetForm(formIdArg, formTabArg);
	}

	/* Tear down the remaining entries. */
	for (; i < 16; i++) {
		if (d2_ProductionPanels[i].element_ids[1] >= 0) {
			d2_ProductionPanels[i].element_ids[0] = -1;
			D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].element_ids[1] = -1;
			d2_ProductionPanels[i].element_ids[2] = -1;
			d2_ProductionPanels[i].element_ids[3] = -1;
			for (j = 0; j < 4; j++) {
				d2_ProductionPanels[i].ingredient_image_ids[j] = -1;
			}
			d2_ProductionPanels[i].detail_window_id = -1;
		}
	}
}
#undef d2_ProductionPanels
#undef PANEL_PROTO
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1F4
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_Y
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_X
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_RESOURCE_ID
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef D2_WIN_FONT
#endif
#if defined(REBREW_GOLDDETL)
#undef D2_WIN_FONT
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1F4
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_Y
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_X
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_RESOURCE_ID
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if defined(REBREW_GOLD)
#undef D2_WIN_FONT
#endif
#if defined(REBREW_GOLD)
#undef lpObjektePROT
#endif

#if defined(REBREW_GOLD)
#define lpObjektePROT g_item_def_table
#endif
#if defined(REBREW_GOLD)
#define D2_WIN_FONT(idx) (d2_Windows[(idx)].font)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V03C(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_02c)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V05C(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_04c)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1DC(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_1cc)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1E0(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_1d0)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].overlay_sprite_resource_id)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].overlay_sprite_offset_x)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].overlay_sprite_offset_y)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1F4(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_1e4.real)
#endif
#if !defined(REBREW_GOLD)
#define D2_WIN_FONT(idx) (*(int*) ((idx) * 0x3cc + STOCK_ADDR(((int) d2_Windows + 0x28c), ((int) d2_Windows + 0x28c))))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V03C(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_03c)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V05C(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_05c)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1DC(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_1dc)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1E0(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_1e0)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].overlay_sprite_resource_id)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].overlay_sprite_offset_x)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].overlay_sprite_offset_y)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1F4(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_1f4.real)
#endif
#define PANEL_PROTO(i) (((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[i].product_id])
#if defined(REBREW_GOLD)
#define gm_GameTimeHour (*(int*) &gm_GameTimeHour)
#endif
/* ADDRESS: GOLDTL 0x00595330 */
/* ADDRESS: GOLD 0x0058ccf0 */
/* ADDRESS: GOLDDE 0x0058cc10 */
/* ADDRESS: GOLDDETL 0x0057adf0 */
void d2_RenderProduktionStockRows(int windowId, int formId, int rowCount, int filterId, int mode)
{
	char numbuf[32];
	Stock_d2_RenderProduktionStockRows stock;
	char* ent;
	HE_ACTION_RECORD* found;
	int category;
	int delta;
	int state;
	int key;
	int handle;
	int status;
	int idx;
	int j;
	int i;

	ent = 0;
	if (d2_VisitedBuilding != 0) {
		ent = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		ent = (char*) d2_InteriorBuilding;
	}
	category = gm_GetBuildingTypeCategory((unsigned char) *ent);
	d2_SetForm(windowId, 0);
	d2_SetForm(windowId, formId);
	gm_CollectBuildingStock(ent, &stock, 1);

	for (i = 0; i < rowCount; i++) {
		d2_ProductionPanels[i].element_ids[0] = -1;
		if (d2_ProduktionCategoryFilter) {
			for (j = 0; j < 4; j++) {
				if (d2_ProductionPanels[i].ingredient_item_ids[j] == d2_ProduktionCategoryFilter) {
					d2_ProductionPanels[i].element_ids[0] = j;
				}
			}
		}
	}

	for (i = 0; i < rowCount; i++) {
		delta = 0;
		if (d2_ProductionPanels[i].element_ids[1] < 0) {
			handle = d2_CreateChildWindow(
				d2_ProductionPanels[i].window_x,
				d2_ProductionPanels[i].window_y,
				0xcd,
				0x57,
				0x10,
				d2_CurrentWindowId
			);
			d2_ProductionPanels[i].element_ids[1] = handle;
			D2_WIN_FONT(handle) = 0x54;
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (category == 3) {
				d2_AddElementToWindow(0, 0, 0x74c, handle);
			}
			else {
				d2_AddElementToWindow(0, 0, 0x74c, handle);
			}
			d2_ProductionPanels[i].element_ids[2] = d2_AddElementToWindow(
				0xd,
				5,
				d2_ProductionPanels[i].product_id + 0xdf,
				d2_ProductionPanels[i].element_ids[1]
			);
			D2_CTL_V05C(d2_ProductionPanels[i].element_ids[2]) = 1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].element_ids[2]) = -1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].element_ids[2]) = -1;
			for (j = 0; j < 4; j++) {
				if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
					d2_ProductionPanels[i].ingredient_image_ids[j] = d2_AddWindowImage(
						j * 0x31 + 0x11,
						0x3a,
						d2_ProductionPanels[i].ingredient_item_ids[j] + 0xdf,
						d2_ProductionPanels[i].element_ids[1],
						-2
					);
					D2_CTL_V05C(d2_ProductionPanels[i].ingredient_image_ids[j]) = 1;
					d2_SetElementFont(d2_ProductionPanels[i].ingredient_image_ids[j], 0x54);
					itoa(PANEL_PROTO(i).ingredient_amounts[j], numbuf, 10);
					d2_SetControlText(d2_ProductionPanels[i].ingredient_image_ids[j], (int) numbuf);
					D2_CTL_V1DC(d2_ProductionPanels[i].ingredient_image_ids[j]) = -8;
					D2_CTL_V1E0(d2_ProductionPanels[i].ingredient_image_ids[j]) = 6;
					D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
				}
			}
			handle = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].detail_window_id = handle;
			D2_WIN_FONT(handle) = 0x54;
		}

		status = 0;
		for (j = 0; j < 4; j++) {
			if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
				for (idx = 0; idx < stock.n; idx++) {
					if (stock.ids[idx] == d2_ProductionPanels[i].ingredient_item_ids[j]) {
						break;
					}
				}
				if (idx >= stock.n) {
					status = 2;
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74f;
					if (d2_ProductionPanels[i].element_ids[0] == j) {
						delta = PANEL_PROTO(i).ingredient_amounts[j];
					}
				}
				else if (stock.vals[idx] < PANEL_PROTO(i).ingredient_amounts[j]) {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
					delta = PANEL_PROTO(i).ingredient_amounts[j] - stock.vals[idx];
				}
				else {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74d;
				}
			}
		}
		D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].element_ids[2]) = status + 0x750;

		found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (ent + 1));
		while (found != 0) {
			if (found->f_ac.u16 == d2_ProductionPanels[i].product_id) {
				break;
			}
			found = he_fn_Handlung();
		}
		if (found == 0) {
			found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (ent + 1));
			while (found != 0) {
				if (found->f_ac.u16 == d2_ProductionPanels[i].product_id) {
					break;
				}
				found = he_fn_Handlung();
			}
		}

		if (found != 0 && (found->f_14 || found->f_18)) {
			state = 0;
			idx = gm_GetSeason(((int*) &gm_GameTime));
			key = *(int*) &gm_GameTimeHour & 0xffff;
			if ((float) key >= gm_BuildingOpenHours[idx] && (float) key < gm_BuildingCloseHours[idx] &&
				found->kind.c == 4 && found->f_c8.s32 == 0) {
				state = 0x4fc;
			}
			else if (found->kind.c == 4) {
				state = 0x50b;
			}
			else if (found->kind.c == 3) {
				state = 0x50c;
			}
			if (d2_ProductionPanels[i].element_ids[3] >= 0 &&
				D2_CTL_V008(d2_ProductionPanels[i].element_ids[3]) != state) {
				D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[3]);
				d2_ProductionPanels[i].element_ids[3] = -1;
			}
			if (d2_ProductionPanels[i].element_ids[3] < 0) {
				d2_ProductionPanels[i].element_ids[3] =
					d2_AddElementToWindow(0xd, 5, state, d2_ProductionPanels[i].element_ids[1]);
			}
			state = found->f_18 + found->f_14;
			if (found->kind.c == 4) {
				D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) =
					1.0 - found->f_b4.f32 / *(float*) (((char*) found) + 0xb8);
			}
			else if (found->kind.c == 3) {
				D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) = 1.0 - found->f_b0 / found->f_b4.f32;
			}
		}
		else {
			if (d2_ProductionPanels[i].element_ids[3] != -1) {
				D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[3]);
				d2_ProductionPanels[i].element_ids[3] = -1;
			}
			if (d2_ProductionPanels[i].element_ids[2] != -1) {
				D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) = 0.0f;
			}
			state = 0;
		}

		for (j = 0; j < 4; j++) {
			if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
				D2_CTL_V03C(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0;
			}
		}

		if (d2_ProductionPanels[i].element_ids[0] < 0) {
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			if (mode == 0) {
				io_AppendText((char*) (ADDR_6AA194), state, 0x51e, 0xb8, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
			}
			else if (mode == 1) {
				io_AppendText((char*) (ADDR_6AA17C), state, 0x51e, 0xba, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
			}
			else {
				io_AppendText((char*) (ADDR_6AA164), state, 0x51e, 0xbb, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
			}
		}
		else if (delta != 0) {
			D2_CTL_V03C(d2_ProductionPanels[i].ingredient_image_ids[d2_ProductionPanels[i].element_ids[0]]) = 1;
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			if (PANEL_PROTO(i).value_036 == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc1),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc1),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc2),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc2),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			if (d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]] == 1) {
				io_AppendText(
					(char*) (0xc3),
					1,
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
			else {
				io_AppendText(
					(char*) (0xc4),
					d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]],
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
			if (delta == 1) {
				io_AppendText((char*) (0xc5));
			}
			else {
				io_AppendText((char*) (0xc6), delta);
			}
		}
		else {
			D2_CTL_V03C(d2_ProductionPanels[i].ingredient_image_ids[d2_ProductionPanels[i].element_ids[0]]) = 1;
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			if (PANEL_PROTO(i).value_036 == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc1),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc1),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc2),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc2),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			if (d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]] == 1) {
				io_AppendText(
					(char*) (0xc3),
					1,
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
			else {
				io_AppendText(
					(char*) (0xc4),
					d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]],
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
		}

		d2_SetForm(windowId, formId);
	}

	for (; i < 16; i++) {
		if (d2_ProductionPanels[i].element_ids[1] >= 0) {
			d2_ProductionPanels[i].element_ids[0] = -1;
			D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].element_ids[1] = -1;
			d2_ProductionPanels[i].element_ids[2] = -1;
			d2_ProductionPanels[i].element_ids[3] = -1;
			for (j = 0; j < 4; j++) {
				d2_ProductionPanels[i].ingredient_image_ids[j] = -1;
			}
			d2_ProductionPanels[i].detail_window_id = -1;
		}
	}
}
#if defined(REBREW_GOLD)
#undef gm_GameTimeHour
#endif
#undef PANEL_PROTO
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1F4
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_Y
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_X
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_RESOURCE_ID
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1DC
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V03C
#endif
#if !defined(REBREW_GOLD)
#undef D2_WIN_FONT
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1F4
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_Y
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_OFFSET_X
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_OVERLAY_SPRITE_RESOURCE_ID
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1DC
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V03C
#endif
#if defined(REBREW_GOLD)
#undef D2_WIN_FONT
#endif
#if defined(REBREW_GOLD)
#undef lpObjektePROT
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((OBJECT_INSTANCE * (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, void*)) gm_GetMsgField)
#endif
#if defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((int (*)(int, int)) cm_BeginPacketFieldDelta)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((OBJECT_INSTANCE * (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if !defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, void*)) gm_GetMsgField)
#endif
#if !defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((int (*)(int, int)) cm_BeginPacketFieldDelta)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
/* ADDRESS: GOLD 0x0058d800 */
/* ADDRESS: GOLDDE 0x0058d720 */
int d2_SyncWareProduktionSlotGrid(char* building, char* a1)
{
	unsigned int tbl1[9][4] = {{2, 0}, {2, 0}, {2, 0}, {3, 0}, {4, 0}, {3, 2}, {4, 2}, {4, 3}, {4, 4}};
	unsigned int tbl2[9][2] = {{0, 2}, {0, 2}, {0, 2}, {0, 3}, {0, 4}, {2, 3}, {2, 4}, {3, 4}, {4, 4}};
	int cat;
	register int found;
	int i;
	OBJECT_INSTANCE* ent;

	cat = gm_GetBuildingTypeCategory(*(unsigned char*) building);

	for (i = 0; i < 4; i++) {
		g_778d48[i].x4 = tbl1[*(unsigned char*) (a1 + 0x1c)][i];
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x4 = tbl2[*(unsigned char*) (a1 + 0x1d)][i];
	}

	ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 5);
	while (ent != 0) {
		if ((cat == 2 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17) ||
			(cat != 2 && (((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17 ||
						  ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x25))) {
			for (i = 0; i < 16; i++) {
				if (d2_StockUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 16) {
				for (i = 0; i < 16; i++) {
					if (d2_StockUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 16) {
					d2_StockUiSlots[i].x0 = ent->type.u16;
					d2_StockUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_StockUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		else {
			for (i = 0; i < 8; i++) {
				if (d2_TradeCartUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 8) {
				for (i = 0; i < 8; i++) {
					if (d2_TradeCartUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 8) {
					d2_TradeCartUiSlots[i].x0 = ent->type.u16;
					d2_TradeCartUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_TradeCartUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0)) {
			d2_StockUiSlots[i].x0 = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0)) {
			d2_TradeCartUiSlots[i].x0 = 0;
		}
	}

	found = 0;
	for (i = 0; !found && i < 16; i++) {
		if (d2_StockUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_GOLD*) d2_Controls)[d2_StockUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_StockUiSlots[i].x10)) {
			found = 1;
		}
	}
	for (i = 0; !found && i < 8; i++) {
		if (d2_TradeCartUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_GOLD*) d2_Controls)[d2_TradeCartUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_TradeCartUiSlots[i].x10)) {
			found = 1;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) != 0 && io_LeftButtonPressed != 0 && !CountDisplayCounters()) {
		for (i = 0; i < 16; i++) {
			if (d2_StockUiSlots[i].x20 == -1 || d2_StockUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
		for (i = 0; i < 8; i++) {
			if (d2_TradeCartUiSlots[i].x20 == -1 || d2_TradeCartUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
	}
	return found;
}
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if !defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if !defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((OBJECT_INSTANCE * (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, void*)) gm_GetMsgField)
#endif
#if defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((int (*)(int, int)) cm_BeginPacketFieldDelta)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, int, int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((OBJECT_INSTANCE * (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if !defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, void*)) gm_GetMsgField)
#endif
#if !defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((int (*)(int, int)) cm_BeginPacketFieldDelta)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
/* ADDRESS: GOLDTL 0x00595e20 */
/* ADDRESS: GOLDDETL 0x0057b8e0 */
int d2_SyncWareProduktionSlotGrid(char* building, char* a1)
{
	unsigned int tbl1[9][4] = {{2, 0}, {2, 0}, {2, 0}, {3, 0}, {4, 0}, {3, 2}, {4, 2}, {4, 3}, {4, 4}};
	unsigned int tbl2[9][2] = {{0, 2}, {0, 2}, {0, 2}, {0, 3}, {0, 4}, {2, 3}, {2, 4}, {3, 4}, {4, 4}};
	int cat;
	register int found;
	int i;
	OBJECT_INSTANCE* ent;

	cat = gm_GetBuildingTypeCategory(*(unsigned char*) building);

	for (i = 0; i < 4; i++) {
		g_778d48[i].x4 = tbl1[*(unsigned char*) (a1 + 0x1c)][i];
	}
	for (i = 0; i < 2; i++) {
		d2_WareOutputLanes[i].x4 = tbl2[*(unsigned char*) (a1 + 0x1d)][i];
	}

	ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 5);
	while (ent != 0) {
		if ((cat == 2 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17) ||
			(cat != 2 && (((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x17 ||
						  ((OBJECT_PROTOTYPE*) lpObjektePROT)[ent->type.u16].kind == 0x25))) {
			for (i = 0; i < 16; i++) {
				if (d2_StockUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 16) {
				for (i = 0; i < 16; i++) {
					if (d2_StockUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 16) {
					d2_StockUiSlots[i].x0 = ent->type.u16;
					d2_StockUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_StockUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_StockUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_StockUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		else {
			for (i = 0; i < 8; i++) {
				if (d2_TradeCartUiSlots[i].x0 == ent->type.u16) {
					break;
				}
			}
			if (i >= 8) {
				for (i = 0; i < 8; i++) {
					if (d2_TradeCartUiSlots[i].x0 == 0) {
						break;
					}
				}
				if (i < 8) {
					d2_TradeCartUiSlots[i].x0 = ent->type.u16;
					d2_TradeCartUiSlots[i].x2c =
						(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
					d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
					d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
				}
			}
			else {
				d2_TradeCartUiSlots[i].x2c =
					(unsigned int) (gm_GetStorageSlotCapacity(a1, ent->type.u16) * ent->f_1c.s32) >> 2;
				d2_TradeCartUiSlots[i].x30 = gm_GetMsgField(a1, ent);
				d2_TradeCartUiSlots[i].x34 = gm_GetStorageSlotCapacity(a1, ent->type.u16);
			}
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0)) {
			d2_StockUiSlots[i].x0 = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (!gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0)) {
			d2_TradeCartUiSlots[i].x0 = 0;
		}
	}

	found = 0;
	for (i = 0; !found && i < 16; i++) {
		if (d2_StockUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_StockUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_StockUiSlots[i].x10)) {
			found = 1;
		}
	}
	for (i = 0; !found && i < 8; i++) {
		if (d2_TradeCartUiSlots[i].x10 != -1 &&
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[d2_TradeCartUiSlots[i].x10].kind)) == 0x41 &&
			d2_GetControlValue(d2_TradeCartUiSlots[i].x10)) {
			found = 1;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) != 0 && io_LeftButtonPressed != 0 && !CountDisplayCounters()) {
		for (i = 0; i < 16; i++) {
			if (d2_StockUiSlots[i].x20 == -1 || d2_StockUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_StockUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
		for (i = 0; i < 8; i++) {
			if (d2_TradeCartUiSlots[i].x20 == -1 || d2_TradeCartUiSlots[i].x20 != d2_CurrentElementId) {
				continue;
			}
			ent = gm_QueryEntities(*(int*) (a1 + 0x14), 1, 0, d2_TradeCartUiSlots[i].x0);
			if (ent == 0) {
				break;
			}
			if (ent->f_1c.u32 >= 4) {
				cat = 0;
			}
			else {
				cat = ent->f_1c.u32 + 1;
			}
			cm_BeginPacketFieldDelta((int) ent, ent->entity_id.s32);
			cm_AppendCommandSyncField(4, 1, (((char*) ent) - cm_PacketDeltaBase) + 0x1c, &cat);
			cm_SendSetAttribute();
			ent->f_1c.s32 = cat;
		}
	}
	return found;
}
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if !defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if !defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif

#endif
#if !defined(REBREW_GOLD)
#define d2_FormPageWindows (*(int (*)[1]) d2_FormPageWindows)
#endif
/* ADDRESS: GOLDTL 0x005963f0 */
/* ADDRESS: GOLD 0x0058dde0 */
/* ADDRESS: GOLDDE 0x0058dd00 */
/* ADDRESS: GOLDDETL 0x0057beb0 */
void d2_RefreshWorkshopInventoryGrids(int dialog, int form, int make_icon, unsigned int building_address)
{
	D2_GUI_WINDOW* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	Pair* lane;
	int value;
	char* tbl;

	r = (D2_GUI_WINDOW*) (GRID_PAGE_WINDOWS[form + dialog * (D2_FORM_SIZE / 4)] * D2_WINDOW_SIZE +
						  (int) ((char*) d2_Windows));
	width = r->width;
	d2_SetForm(dialog, form);

	p = (int*) ADDR_778D50;
	do {
		if (*p == -1) {
			*p = ((int (*)(D2_COORD, D2_COORD, int, int)) d2_AddElementToWindow)(0, 0, 0x743, d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ADDR_778DA0);

	d2_SetForm(dialog, form);

	p = (int*) ADDR_779130;
	do {
		if (*p == -1) {
			*p = ((int (*)(D2_COORD, D2_COORD, int, int)) d2_AddElementToWindow)(0, 0, 0x743, d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ADDR_779158);

	tbl = d2_FileObjTable;
	i = 0;
	p = (int*) ADDR_778D4C;
	do {
		if (p[-1] != *p) {
			d2_SetElementImage(p[1], *p + 0x741);
			tbl = d2_FileObjTable;
		}
		p[-1] = *p;
		if (*p >= 2) {
			p[-3] = (width - *(short*) (tbl + 0x261a4 + *p * 0x54)) >> 1;
			p[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i;
		}
		p += 5;
		i++;
	} while ((int) p < ADDR_778D9C);

	tbl = d2_FileObjTable;
	i = 0;
	p = (int*) ADDR_77912C;
	do {
		if (p[-1] != *p) {
			d2_SetElementImage(p[1], *p + 0x741);
			tbl = d2_FileObjTable;
		}
		p[-1] = *p;
		if (*p >= 2) {
			p[-3] = (width - *(short*) (tbl + 0x261a4 + *p * 0x54)) >> 1;
			p[-2] = (*(short*) (tbl + 0x2624e) + 0x16) * i + 0xb6;
		}
		p += 5;
		i++;
	} while ((int) p < ADDR_779154);

	d2_SetForm(dialog, form);

	p = (int*) ADDR_778D50;
	do {
		if (p[-2] >= 2) {
			((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048 = 0;
			d2_PositionControl(r->x + p[-4], r->y + p[-3], *p);
		}
		else {
			((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048 = 1;
		}
		p += 5;
	} while ((int) p < ADDR_778DA0);

	col = 0;
	i = 0;
	p = (int*) d2_StockUiSlots;
	/* n carries the slot's +0xc address, the loop's induction base */
	n = (int) (p + 3);
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ADDR_778D48)) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ADDR_778D48) < 1);
		}
		p[2] = *(int*) (i * 0x14 + ADDR_778D40) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ADDR_778D44);
		((void (*)(int, int, int*, int, int, unsigned int))
			 d2_UpdateProduktionSlotTile)(dialog, form, p, make_icon, 2, building_address);
		p += 0xe;
		n += 0x38;
	} while (n < ADDR_77912C);

	d2_SetForm(dialog, form);

	lane = (Pair*) ADDR_779120;
	for (i = 0; i < 2; i++) {
		if (lane[i].x8 != lane[i].xc) {
			d2_SetElementImage(lane[i].x10, lane[i].xc + 0x741);
		}
		lane[i].x8 = lane[i].xc;
		if (lane[i].xc >= 2) {
			((D2_GUI_CONTROL*) d2_Controls)[lane[i].x10].value_048 = 0;
			d2_PositionControl(lane[i].x0 + r->x, lane[i].x4 + r->y, lane[i].x10);
		}
		else {
			((D2_GUI_CONTROL*) d2_Controls)[lane[i].x10].value_048 = 1;
		}
	}

	col = 0;
	i = 0;
	p = (int*) d2_TradeCartUiSlots;
	n = (int) (p + 3);
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ADDR_779128)) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ADDR_779128) < 1);
		}
		p[2] = *(int*) (i * 0x14 + ADDR_779120) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ADDR_779124);
		((void (*)(int, int, int*, int, int, unsigned int))
			 d2_UpdateProduktionSlotTile)(dialog, form, p, make_icon, 2, building_address);
		p += 0xe;
		n += 0x38;
	} while (n < ADDR_7798AC);

	if (!make_icon) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ADDR_778DB0;
	do {
		if (*p != -1) {
			value = ((int (*)(int)) d2_GetControlValue)(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ADDR_779130);

	p = (int*) ADDR_7796F0;
	do {
		if (*p != -1) {
			value = ((int (*)(int)) d2_GetControlValue)(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ADDR_7798B0);
}
#if !defined(REBREW_GOLD)
#undef d2_FormPageWindows
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0058e210 */
/* ADDRESS: GOLDDE 0x0058e130 */
int d2_BuildProduktionSlotGrid(char* arg0, char* arg1)
{
	int tbl[17][4] = {
		{2, 0, 0, 0},
		{2, 0, 0, 0},
		{2, 0, 0, 0},
		{3, 0, 0, 0},
		{4, 0, 0, 0},
		{3, 2, 0, 0},
		{4, 2, 0, 0},
		{4, 3, 0, 0},
		{4, 4, 0, 0},
		{4, 3, 2, 0},
		{4, 3, 3, 0},
		{4, 4, 3, 0},
		{4, 4, 4, 0},
		{4, 4, 3, 2},
		{4, 4, 3, 3},
		{4, 4, 4, 3},
		{4, 4, 4, 4}
	};
	int i;
	int found;
	int idx;
	int id;
	unsigned short* ent;
	int dst;

	for (i = 0, dst = ((int) &d2_WareInputLanes + 0xc); dst < ((int) &d2_WareInputLanes + 0x5c); i++, dst += 0x14) {
		*(int*) dst = tbl[(unsigned char) arg0[0x1c]][i];
	}

	ent = gm_QueryEntities(*(int*) (arg1 + 0x14), 1, 5);
	while (ent != 0) {
		for (i = 0, id = *ent; i < 16; i++) {
			if (*(int*) (((int) d2_StockUiSlots) + i * 0x38) == id) {
				break;
			}
		}
		if (i >= 16) {
			for (i = 0; i < 16; i++) {
				if (*(int*) (((int) d2_StockUiSlots) + i * 0x38) == 0) {
					break;
				}
			}
			if (i < 16) {
				*(int*) (((int) d2_StockUiSlots) + i * 0x38) = id;
				*(int*) (((int) d2_StockUiSlots + 0x2c) + i * 0x38) = 0;
				*(int*) (((int) d2_StockUiSlots + 0x30) + i * 0x38) = 0;
				*(int*) (((int) d2_StockUiSlots + 0x34) + i * 0x38) = 0;
			}
		}
		else {
			*(int*) (((int) d2_StockUiSlots + 0x30) + i * 0x38) = 0;
		}
		ent = gm_NextEntityQueryMatch();
	}

	for (i = 0; i < 16; i++) {
		ent = gm_QueryEntities(*(int*) (arg0 + 0x14), 1, 0, *(int*) (((int) d2_StockUiSlots) + i * 0x38));
		if (ent != 0) {
			*(int*) (((int) d2_StockUiSlots + 0x30) + i * 0x38) = gm_GetMsgField(arg0, ent);
			*(int*) (((int) d2_StockUiSlots + 0x34) + i * 0x38) = gm_GetStorageSlotCapacity(arg0, *ent);
		}
	}

	found = 0;
	for (i = 0; found == 0 && i < 16; i++) {
		idx = *(int*) (((int) d2_StockUiSlots + 0x10) + i * 0x38);
		if (idx != -1 && d2_Controls[idx].kind == 0x41 && ((int (*)(int)) d2_GetControlValue)(idx) != 0) {
			found = 1;
		}
	}
	return found;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0057c2d0 */
int d2_BuildProduktionSlotGrid(char* msg, char* src)
{
	int tbl[17][4];
	unsigned short* p;
	unsigned short* q;
	int key;
	int i;
	int id;
	int result;

	tbl[0][0] = 2;
	tbl[0][1] = 0;
	tbl[0][2] = 0;
	tbl[0][3] = 0;
	tbl[1][0] = 2;
	tbl[1][1] = 0;
	tbl[1][2] = 0;
	tbl[1][3] = 0;
	tbl[2][0] = 2;
	tbl[2][1] = 0;
	tbl[2][2] = 0;
	tbl[2][3] = 0;
	tbl[3][0] = 3;
	tbl[3][1] = 0;
	tbl[3][2] = 0;
	tbl[3][3] = 0;
	tbl[4][0] = 4;
	tbl[4][1] = 0;
	tbl[4][2] = 0;
	tbl[4][3] = 0;
	tbl[5][0] = 3;
	tbl[5][1] = 2;
	tbl[5][2] = 0;
	tbl[5][3] = 0;
	tbl[6][0] = 4;
	tbl[6][1] = 2;
	tbl[6][2] = 0;
	tbl[6][3] = 0;
	tbl[7][0] = 4;
	tbl[7][1] = 3;
	tbl[7][2] = 0;
	tbl[7][3] = 0;
	tbl[8][0] = 4;
	tbl[8][1] = 4;
	tbl[8][2] = 0;
	tbl[8][3] = 0;
	tbl[9][0] = 4;
	tbl[9][1] = 3;
	tbl[9][2] = 2;
	tbl[9][3] = 0;
	tbl[10][0] = 4;
	tbl[10][1] = 3;
	tbl[10][2] = 3;
	tbl[10][3] = 0;
	tbl[11][0] = 4;
	tbl[11][1] = 4;
	tbl[11][2] = 3;
	tbl[11][3] = 0;
	tbl[12][0] = 4;
	tbl[12][1] = 4;
	tbl[12][2] = 4;
	tbl[12][3] = 0;
	tbl[13][0] = 4;
	tbl[13][1] = 4;
	tbl[13][2] = 3;
	tbl[13][3] = 2;
	tbl[14][0] = 4;
	tbl[14][1] = 4;
	tbl[14][2] = 3;
	tbl[14][3] = 3;
	tbl[15][0] = 4;
	tbl[15][1] = 4;
	tbl[15][2] = 4;
	tbl[15][3] = 3;
	tbl[16][0] = 4;
	tbl[16][1] = 4;
	tbl[16][2] = 4;
	tbl[16][3] = 4;
	for (i = 0; i < 4; i++) {
		g_778d4c[i].kind = tbl[(unsigned char) msg[0x1c]][i];
	}
	p = gm_QueryEntities(*(int*) (src + 0x14), 1, 5);
	while (p != 0) {
		for (i = 0, key = *p; i < 16; i++) {
			if (((Watch*) d2_StockUiSlots)[i].item_type_id == key) {
				break;
			}
		}
		if (i >= 16) {
			for (i = 0; i < 16; i++) {
				if (((Watch*) d2_StockUiSlots)[i].item_type_id == 0) {
					break;
				}
			}
			if (i < 16) {
				((Watch*) d2_StockUiSlots)[i].item_type_id = key;
				((Watch*) d2_StockUiSlots)[i].f2c = 0;
				((Watch*) d2_StockUiSlots)[i].item_quantity = 0;
				((Watch*) d2_StockUiSlots)[i].storage_capacity = 0;
			}
		}
		else {
			((Watch*) d2_StockUiSlots)[i].item_quantity = 0;
		}
		p = gm_NextEntityQueryMatch();
	}
	for (i = 0; i < 16; i++) {
		q = gm_QueryEntities(*(int*) (msg + 0x14), 1, 0, ((Watch*) d2_StockUiSlots)[i].item_type_id);
		if (q != 0) {
			((Watch*) d2_StockUiSlots)[i].item_quantity = gm_GetMsgField(msg, q);
			((Watch*) d2_StockUiSlots)[i].storage_capacity = gm_GetStorageSlotCapacity(msg, *q);
		}
	}
	result = 0;
	for (i = 0; result == 0 && i < 16; i++) {
		id = ((Watch*) d2_StockUiSlots)[i].ent;
		if (id != -1 && ((D2_CONTROL_TL*) d2_Controls)[id].kind == 0x41 &&
			((int (*)(int)) d2_GetControlValue)(id) != 0) {
			result = 1;
		}
	}
	return result;
}

#endif
#if !defined(REBREW_GOLD)
#define d2_FormPageWindows (*(char (*)[1]) d2_FormPageWindows)
#endif
/* ADDRESS: GOLDTL 0x00596b10 */
/* ADDRESS: GOLD 0x0058e520 */
/* ADDRESS: GOLDDE 0x0058e440 */
/* ADDRESS: GOLDDETL 0x0057c5d0 */
void d2_LayoutProduktionSlotGrid(int dialog, int form, int make_icon, unsigned int building_address)
{
	D2_GUI_WINDOW* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	int value;

	r = (D2_GUI_WINDOW*) (*(int*) ((form + dialog * (D2_FORM_SIZE / 4)) * 4 + (int) LAYOUT_PAGE_WINDOWS) *
							  D2_WINDOW_SIZE +
						  LAYOUT_WINDOWS);
	width = r->width;
	d2_SetForm(dialog, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (*p == -1) {
			*p = ((int (*)(D2_COORD, D2_COORD, int, int)) d2_AddElementToWindow)(0, 0, 0x743, *&d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ((int) &d2_WareInputLanes + 0x60));

	i = 0;
	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	n = *(int*) &d2_FileObjTable;
	/* col carries the 0x778d4c lane address; it is the loop's induction base */
	col = (int) (p - 1);
	do {
		if (p[-2] != p[-1]) {
			d2_SetElementImage(p[0], p[-1] + 0x741);
			n = *(int*) &d2_FileObjTable;
		}
		value = p[-1];
		p[-2] = value;
		if (value >= 2) {
			p[-4] = (width - *(short*) (n + 0x261a4 + value * 0x54)) >> 1;
			p[-3] = (*(short*) (n + 0x2624e) + 0x1c) * i;
		}
		p += 5;
		i += 1;
		col += 0x14;
	} while (col < ((int) &d2_WareInputLanes + 0x5c));

	d2_SetForm(dialog, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (p[-2] >= 2) {
			*(unsigned int*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048)) = 0;
			d2_PositionControl(r->x + p[-4], r->y + p[-3], *p);
		}
		else {
			*(unsigned int*) (((char*) &((D2_GUI_CONTROL*) d2_Controls)[p[0]].value_048)) = 1;
		}
		p += 5;
	} while ((int) p < ((int) &d2_WareInputLanes + 0x60));

	col = 0;
	i = 0;
	p = (int*) &d2_StockUiSlots;
	/* n carries the 0x778dac lane address, the second loop's induction base */
	n = (int) (p + 3);
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8))) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8)) < 1);
		}
		p[2] = *(int*) (i * 0x14 + (int) &d2_WareInputLanes) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x4));
		((void (*)(int, int, int*, int, int, unsigned int))
			 d2_UpdateProduktionSlotTile)(dialog, form, p, make_icon, 3, building_address);
		p += 0xe;
		n += 0x38;
	} while (n < ((int) &d2_WareInputLanes + 0x3ec));

	if (!make_icon) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ((int) &d2_WareInputLanes + 0x70);
	do {
		if (*p != -1) {
			value = ((int (*)(int)) d2_GetControlValue)(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_WareInputLanes + 0x3f0));

	p = (int*) ((int) &d2_WareInputLanes + 0x9b0);
	do {
		if (*p != -1) {
			value = ((int (*)(int)) d2_GetControlValue)(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_WareInputLanes + 0xb70));
}
#if !defined(REBREW_GOLD)
#undef d2_FormPageWindows
#endif

#if defined(REBREW_GOLD)
#define D2_CTL_V05C(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_04c)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_WIDTH(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].width)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_FONT(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].font)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V060(i) (*(int*) &((D2_CONTROL_GOLD*) (d2_Controls))[(i)].unk_050[0])
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_FLAGS1D0(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].flags_1c0)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1DC(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1cc)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1E0(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1d0)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_NAME(i) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(i)] + 0xbc)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V05C(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_05c)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_WIDTH(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].width)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_FONT(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].font)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V060(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_060)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_FLAGS1D0(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].flags_1d0)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1DC(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1dc)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1E0(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1e0)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_NAME(i) ((char*) &((D2_CONTROL_TL*) d2_Controls)[(i)] + 0xcc)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(short, short, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(short, short, int)) d2_PositionControl)
#endif
#define d2_Windows (*(char (*)[1]) d2_Windows)
/* ADDRESS: GOLDTL 0x00596d70 */
/* ADDRESS: GOLDDE 0x0058e6a0 */
/* ADDRESS: GOLDDETL 0x0057c830 */
/* ADDRESS: GOLD 0x0058e780 */
void d2_UpdateProduktionSlotTile(int dialog, int form, void* rArg, int makeIcon, unsigned char flags, unsigned char* p)
{
	PRODUKTION_SLOT_ROW* r = (PRODUKTION_SLOT_ROW*) rArg;
	D2_WIN_TYPE* w;
	char text[0x20];
	HE_ACTION_RECORD* obj;
	double f;
	int v;
	int n;
	char* proto;

	d2_SetForm(dialog, form);
	w = &((D2_WIN_TYPE*) d2_Windows)[((int*) d2_FormPageWindows)[D2_FORM_PAGE_IDX(dialog, form)]];
	if (r->item_type_id != 0) {
		if (r->title == -1) {
			r->title = D2_ADD_VALUE_GAUGE(r->x + 6, r->y, 0x30, 0, 100, 0x6a, 0x3d, d2_CurrentWindowId);
		}
		if (r->icon == -1) {
			if (makeIcon) {
				v = 0x8a;
				if (((unsigned int) d2_SelectedEntityUiFlags) & 0x200) {
					v = 0xca;
				}
				r->icon = d2_AddWindowField(r->x + 0xf, r->y + 6, r->item_type_id + 0xdf, v, d2_CurrentWindowId);
				D2_SET_ELEM_FONT(r->icon, 0x54);
			}
			else {
				r->icon = d2_AddElementToWindow(r->x + 0xf, r->y + 6, r->item_type_id + 0xdf, d2_CurrentWindowId);
				D2_CTL_V05C(r->icon) = 1;
			}
		}
		if (r->icon2 == -1) {
			if (flags & 1) {
				r->icon2 = d2_AddElementToWindow(r->x + 0xf, r->y + 0x3a, 0x747, d2_CurrentWindowId);
			}
			else if (flags & 2) {
				r->icon2 = d2_AddElementToWindow(r->x + 0xf, r->y + 0x3a, 0x746, d2_CurrentWindowId);
			}
		}
		if (flags & 2) {
			proto = (char*) &((BUILDING_PROTOTYPE*) ((char*) lpGebaeudePROT))[*p];
			if (*p == 0x47) {
				f = gm_GetSeasonPrice(r->item_type_id, p[0x65]);
			}
			else if (*proto == '\n') {
				f = gm_GetSeasonPrice(r->item_type_id, gm_ActiveTownIndex) * 1.1;
			}
			else {
				f = gm_GetSeasonPrice(r->item_type_id, gm_ActiveTownIndex) * *(float*) (p + 0x49);
			}
			d2_FormatCurrencyString(f, gm_ActiveTownIndex, text);
			if (r->text1 == -1) {
				r->text1 = d2_ShowTxt(r->x + 0x10, r->y + 0x40, text, d2_CurrentWindowId);
			}
			else {
				d2_SetLabelText(r->text1, text);
			}
			D2_CTL_WIDTH(r->text1) = 0x2d;
			D2_CTL_FONT(r->text1) = 0x54;
			D2_CTL_V070(r->text1) = 1;
		}
		if (flags & 1) {
			if (*p == 0x47) {
				f = gm_GetSeasonPrice(r->item_type_id, p[0x65]);
			}
			else {
				f = gm_GetSeasonPrice(r->item_type_id, gm_ActiveTownIndex) * 0.9;
			}
			d2_FormatCurrencyString(f, gm_ActiveTownIndex, text);
			if (r->text2 == -1) {
				r->text2 = d2_ShowTxt(r->x + 0x10, r->y + 0x49, text, d2_CurrentWindowId);
			}
			else {
				d2_SetLabelText(r->text2, text);
			}
			D2_CTL_WIDTH(r->text2) = 0x2d;
			D2_CTL_FONT(r->text2) = 0x54;
			D2_CTL_V070(r->text2) = 1;
		}
		obj = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (p + 1));
		while (obj != 0) {
			if (obj->f_ac.u16 == r->item_type_id) {
				break;
			}
			obj = he_fn_Handlung();
		}
		if (obj == 0) {
			obj = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (p + 1));
			while (obj != 0) {
				if (obj->f_ac.u16 == r->item_type_id) {
					break;
				}
				obj = he_fn_Handlung();
			}
		}
		if (obj != 0 && (obj->f_14 != 0 || obj->f_18 != 0)) {
			if (obj->kind.c == 4) {
				f = obj->f_b4.f32 / *(float*) (((char*) obj) + 0xb8);
				D2_CTL_V1F4_REAL(r->icon) = 1.0 - f;
			}
			else if (obj->kind.c == 3) {
				f = obj->f_b0 / obj->f_b4.f32;
				D2_CTL_V1F4_REAL(r->icon) = 1.0 - f;
			}
		}
		else if (r->icon != -1) {
			D2_CTL_V1F4_BITS(r->icon) = 0;
		}
		if (makeIcon) {
			v = ((int (*)(int)) d2_GetControlValue)(r->icon);
			if (v > r->item_quantity) {
				v = r->item_quantity;
			}
			n = r->item_quantity;
			if (!(((unsigned int) d2_SelectedEntityUiFlags) & 0x200)) {
				n -= r->f2c;
			}
			d2_SetElementValue(r->icon, 0, n < 0 ? 0 : n, v);
			if (r->item_quantity) {
				D2_CTL_V060(r->icon) = 0;
			}
			else {
				D2_CTL_V060(r->icon) = 1;
			}
			n = r->storage_capacity;
			v = ((int (*)(int)) d2_GetControlValue)(r->icon);
			d2_SetElementValue(r->title, 0, n, r->item_quantity - (v < 0 ? 0 : v), r->f2c);
		}
		else {
			if (r->item_quantity) {
				D2_CTL_V060(r->icon) = 0;
			}
			else {
				D2_CTL_V060(r->icon) = 1;
			}
			d2_SetElementValue(r->title, 0, r->storage_capacity, r->item_quantity, r->f2c);
		}
		D2_CTL_FLAGS1D0(r->icon) = 0x22;
		D2_CTL_V1DC(r->icon) = 4;
		D2_CTL_V1E0(r->icon) = 0;
		sprintf(
			D2_CTL_NAME(r->icon),
			"%s~ %li %s",
			((unsigned int*) &txt_TextEntries[TXT_OBJEKT_NAMES])[r->item_type_id * 2],
			r->item_quantity,
			txt_TextEntries[16360]
		);
		if (r->icon >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0xf, D2_WIN_TOP(w) + r->y + 6, r->icon);
		}
		if (r->icon2 >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0xf, D2_WIN_TOP(w) + r->y + 0x3a, r->icon2);
		}
		if (r->text1 >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0x12, D2_WIN_TOP(w) + r->y + 0x3f, r->text1);
		}
		if (r->text2 >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0x12, D2_WIN_TOP(w) + r->y + 0x49, r->text2);
		}
		if (r->title >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 6, D2_WIN_TOP(w) + r->y, r->title);
		}
		if (r->obj >= 0) {
			D2_POS_CONTROL(D2_WIN_LEFT(w) + r->x + 0xf, D2_WIN_TOP(w) + r->y + 6, D2_WIN_SLOT_ID(r->obj));
		}
		return;
	}
	if (r->icon != -1) {
		D2_DESTROY_ELEM(r->icon);
		r->icon = -1;
	}
	if (r->icon2 != -1) {
		D2_DESTROY_ELEM(r->icon2);
		r->icon2 = -1;
	}
	if (r->text1 != -1) {
		D2_DESTROY_ELEM(r->text1);
		r->text1 = -1;
	}
	if (r->text2 != -1) {
		D2_DESTROY_ELEM(r->text2);
		r->text2 = -1;
	}
	if (r->title != -1) {
		D2_DESTROY_ELEM(r->title);
		r->title = -1;
	}
	if (r->obj != -1) {
		d2_CloseWindow(r->obj);
		r->obj = -1;
	}
}
#undef d2_Windows
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if !defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_NAME
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1DC
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_FLAGS1D0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V060
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_FONT
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_WIDTH
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_NAME
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1DC
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_FLAGS1D0
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V060
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_FONT
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_WIDTH
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, char*)) gm_GetMsgField)
#endif
#if defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((void (*)(void*, int)) cm_BeginPacketFieldDelta)
#endif
#if defined(REBREW_GOLD)
#define cm_AppendCommandSyncField ((void (*)(int, int, int, void*)) cm_AppendCommandSyncField)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if defined(REBREW_GOLD)
#define g_778d4c (*(SyncLane(*)[4]) g_778d4c)
#endif
#if defined(REBREW_GOLD)
#define d2_StockUiSlots (*(SyncSlot(*)[16]) d2_StockUiSlots)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, char*)) gm_GetMsgField)
#endif
#if !defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if !defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((void (*)(void*, int)) cm_BeginPacketFieldDelta)
#endif
#if !defined(REBREW_GOLD)
#define cm_AppendCommandSyncField ((void (*)(int, int, int, void*)) cm_AppendCommandSyncField)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if !defined(REBREW_GOLD)
#define g_778d4c (*(SyncLane(*)[4]) g_778d4c)
#endif
#if !defined(REBREW_GOLD)
#define d2_StockUiSlots (*(SyncSlot(*)[16]) d2_StockUiSlots)
#endif
/* ADDRESS: GOLD 0x0058ef10 */
/* ADDRESS: GOLDDE 0x0058ee30 */
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel)
{
	unsigned int next_slot_fill_level;
	int layoutValues[68] = {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 3, 2, 0,
							0, 4, 2, 0, 0, 4, 3, 0, 0, 4, 4, 0, 0, 4, 3, 2, 0, 4, 3, 3, 0, 4, 4,
							3, 0, 4, 4, 4, 0, 4, 4, 3, 2, 4, 4, 3, 3, 4, 4, 4, 3, 4, 4, 4, 4};
	unsigned short* slot_object;
	char* storage_record;
	int itemType;
	int controlId;
	int i, j, emptySlot, existingSlot, layoutIndex, hasActiveControl;

	for (i = 0; i < 4; i++) {
		layoutIndex = *(unsigned char*) (storage_panel + 0x1c);
		g_778d4c[i].kind = layoutValues[i + layoutIndex * 4];
	}

	slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 5);
	if (slot_object != 0) {
		do {
			existingSlot = 0;
			itemType = *slot_object;
			for (; existingSlot < 16; existingSlot++) {
				if (d2_StockUiSlots[existingSlot].itemType == itemType) {
					break;
				}
			}
			if (existingSlot >= 16) {
				for (emptySlot = 0; emptySlot < 16; emptySlot++) {
					if (d2_StockUiSlots[emptySlot].itemType == 0) {
						break;
					}
				}
				if (emptySlot < 16) {
					if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
						storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), itemType);
						if (storage_record != 0 && *(int*) (storage_record + 4) == 0) {
							goto next;
						}
					}
					d2_StockUiSlots[emptySlot].itemType = *slot_object;
					d2_StockUiSlots[emptySlot].scaledCapacity = 0;
					d2_StockUiSlots[emptySlot].fieldValue = 0;
					d2_StockUiSlots[emptySlot].capacity = 0;
				}
			}
			else {
				d2_StockUiSlots[existingSlot].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
			}
		next:
			slot_object = gm_NextEntityQueryMatch();
		} while (slot_object != 0);
	}

	for (j = 0; j < 16; j++) {
		slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
		if (slot_object != 0) {
			if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
				storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), *slot_object);
				if (storage_record != 0 && *(int*) (storage_record + 4) != 0) {
					d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
					d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
				}
			}
			else {
				d2_StockUiSlots[j].scaledCapacity =
					(unsigned int) (gm_GetStorageSlotCapacity(storage_panel, *slot_object) *
									*(int*) (slot_object + 0xe)) >>
					2;
				d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
				d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
			}
		}
		else {
			d2_StockUiSlots[j].itemType = 0;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) && io_LeftButtonPressed && !CountDisplayCounters()) {
		for (j = 0; j < 16; j++) {
			if (d2_StockUiSlots[j].fillElementId != -1 && d2_StockUiSlots[j].fillElementId == d2_CurrentElementId) {
				slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
				if (slot_object == 0) {
					break;
				}
				if (*(unsigned int*) (slot_object + 0xe) >= 4) {
					next_slot_fill_level = 0;
				}
				else {
					next_slot_fill_level = *(unsigned int*) (slot_object + 0xe) + 1;
				}
				cm_BeginPacketFieldDelta(slot_object, *(int*) (slot_object + 1));
				cm_AppendCommandSyncField(4, 1, (char*) slot_object - cm_PacketDeltaBase + 0x1c, &next_slot_fill_level);
				cm_SendSetAttribute();
				*(unsigned int*) (slot_object + 0xe) = next_slot_fill_level;
			}
		}
	}

	hasActiveControl = 0;
	for (j = 0; hasActiveControl == 0 && j < 16; j++) {
		controlId = d2_StockUiSlots[j].controlId;
		if (controlId != -1) {
			if (((D2_CONTROL_GOLD*) d2_Controls)[controlId].kind == 0x41) {
				if (d2_GetControlValue(controlId)) {
					hasActiveControl = 1;
				}
			}
		}
	}
	return hasActiveControl;
}
#if !defined(REBREW_GOLD)
#undef d2_StockUiSlots
#endif
#if !defined(REBREW_GOLD)
#undef g_778d4c
#endif
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef cm_AppendCommandSyncField
#endif
#if !defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if !defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if !defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_StockUiSlots
#endif
#if defined(REBREW_GOLD)
#undef g_778d4c
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef cm_AppendCommandSyncField
#endif
#if defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, char*)) gm_GetMsgField)
#endif
#if defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((void (*)(void*, int)) cm_BeginPacketFieldDelta)
#endif
#if defined(REBREW_GOLD)
#define cm_AppendCommandSyncField ((void (*)(int, int, int, void*)) cm_AppendCommandSyncField)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if defined(REBREW_GOLD)
#define g_778d4c (*(SyncLane(*)[4]) g_778d4c)
#endif
#if defined(REBREW_GOLD)
#define d2_StockUiSlots (*(SyncSlot(*)[16]) d2_StockUiSlots)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define gm_GetMsgField ((int (*)(char*, char*)) gm_GetMsgField)
#endif
#if !defined(REBREW_GOLD)
#define gm_NextEntityQueryMatch ((void* (*)(void) ) gm_NextEntityQueryMatch)
#endif
#if !defined(REBREW_GOLD)
#define cm_BeginPacketFieldDelta ((void (*)(void*, int)) cm_BeginPacketFieldDelta)
#endif
#if !defined(REBREW_GOLD)
#define cm_AppendCommandSyncField ((void (*)(int, int, int, void*)) cm_AppendCommandSyncField)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if !defined(REBREW_GOLD)
#define g_778d4c (*(SyncLane(*)[4]) g_778d4c)
#endif
#if !defined(REBREW_GOLD)
#define d2_StockUiSlots (*(SyncSlot(*)[16]) d2_StockUiSlots)
#endif
/* ADDRESS: GOLDTL 0x005974e0 */
/* ADDRESS: GOLDDETL 0x0057cfa0 */
int d2_SyncProduktionSlotGrid(int market_context, char* storage_panel)
{
	unsigned int next_slot_fill_level;
	int layoutValues[68] = {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 3, 2, 0,
							0, 4, 2, 0, 0, 4, 3, 0, 0, 4, 4, 0, 0, 4, 3, 2, 0, 4, 3, 3, 0, 4, 4,
							3, 0, 4, 4, 4, 0, 4, 4, 3, 2, 4, 4, 3, 3, 4, 4, 4, 3, 4, 4, 4, 4};
	unsigned short* slot_object;
	char* storage_record;
	int itemType;
	int controlId;
	int i, j, emptySlot, existingSlot, layoutIndex, hasActiveControl;

	for (i = 0; i < 4; i++) {
		layoutIndex = *(unsigned char*) (storage_panel + 0x1c);
		g_778d4c[i].kind = layoutValues[i + layoutIndex * 4];
	}

	slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 5);
	if (slot_object != 0) {
		do {
			existingSlot = 0;
			itemType = *slot_object;
			for (; existingSlot < 16; existingSlot++) {
				if (d2_StockUiSlots[existingSlot].itemType == itemType) {
					break;
				}
			}
			if (existingSlot >= 16) {
				for (emptySlot = 0; emptySlot < 16; emptySlot++) {
					if (d2_StockUiSlots[emptySlot].itemType == 0) {
						break;
					}
				}
				if (emptySlot < 16) {
					if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
						storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), itemType);
						if (storage_record != 0 && *(int*) (storage_record + 4) == 0) {
							goto next;
						}
					}
					d2_StockUiSlots[emptySlot].itemType = *slot_object;
					d2_StockUiSlots[emptySlot].scaledCapacity = 0;
					d2_StockUiSlots[emptySlot].fieldValue = 0;
					d2_StockUiSlots[emptySlot].capacity = 0;
				}
			}
			else {
				d2_StockUiSlots[existingSlot].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
			}
		next:
			slot_object = gm_NextEntityQueryMatch();
		} while (slot_object != 0);
	}

	for (j = 0; j < 16; j++) {
		slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
		if (slot_object != 0) {
			if (*(short*) storage_panel == 0x1db || *(short*) storage_panel == 0x1dc) {
				storage_record = gm_FindSlotById(*(int*) (market_context + 0x65), *slot_object);
				if (storage_record != 0 && *(int*) (storage_record + 4) != 0) {
					d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
					d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
				}
			}
			else {
				d2_StockUiSlots[j].scaledCapacity =
					(unsigned int) (gm_GetStorageSlotCapacity(storage_panel, *slot_object) *
									*(int*) (slot_object + 0xe)) >>
					2;
				d2_StockUiSlots[j].fieldValue = gm_GetMsgField(storage_panel, (char*) slot_object);
				d2_StockUiSlots[j].capacity = gm_GetStorageSlotCapacity(storage_panel, *slot_object);
			}
		}
		else {
			d2_StockUiSlots[j].itemType = 0;
		}
	}

	if ((d2_SelectedEntityUiFlags & 0x200) && io_LeftButtonPressed && !CountDisplayCounters()) {
		for (j = 0; j < 16; j++) {
			if (d2_StockUiSlots[j].fillElementId != -1 && d2_StockUiSlots[j].fillElementId == d2_CurrentElementId) {
				slot_object = gm_QueryEntities(*(int*) (storage_panel + 0x14), 1, 0, d2_StockUiSlots[j].itemType);
				if (slot_object == 0) {
					break;
				}
				if (*(unsigned int*) (slot_object + 0xe) >= 4) {
					next_slot_fill_level = 0;
				}
				else {
					next_slot_fill_level = *(unsigned int*) (slot_object + 0xe) + 1;
				}
				cm_BeginPacketFieldDelta(slot_object, *(int*) (slot_object + 1));
				cm_AppendCommandSyncField(4, 1, (char*) slot_object - cm_PacketDeltaBase + 0x1c, &next_slot_fill_level);
				cm_SendSetAttribute();
				*(unsigned int*) (slot_object + 0xe) = next_slot_fill_level;
			}
		}
	}

	hasActiveControl = 0;
	for (j = 0; hasActiveControl == 0 && j < 16; j++) {
		controlId = d2_StockUiSlots[j].controlId;
		if (controlId != -1) {
			if (((D2_CONTROL_TL*) d2_Controls)[controlId].kind == 0x41) {
				if (d2_GetControlValue(controlId)) {
					hasActiveControl = 1;
				}
			}
		}
	}
	return hasActiveControl;
}
#if !defined(REBREW_GOLD)
#undef d2_StockUiSlots
#endif
#if !defined(REBREW_GOLD)
#undef g_778d4c
#endif
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef cm_AppendCommandSyncField
#endif
#if !defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if !defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if !defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_StockUiSlots
#endif
#if defined(REBREW_GOLD)
#undef g_778d4c
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef cm_AppendCommandSyncField
#endif
#if defined(REBREW_GOLD)
#undef cm_BeginPacketFieldDelta
#endif
#if defined(REBREW_GOLD)
#undef gm_NextEntityQueryMatch
#endif
#if defined(REBREW_GOLD)
#undef gm_GetMsgField
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define D2_WIN_WIDTH(r) (((short*) (r))[4])
#endif
#if !defined(REBREW_GOLD)
#define D2_WIN_WIDTH(r) ((r)[3])
#endif
#if defined(REBREW_GOLD)
#define d2_FormPageWindows (*(char (*)[1]) d2_FormPageWindows)
#endif
#if defined(REBREW_GOLD)
#define d2_FileObjTable (*(char (*)[1]) & d2_FileObjTable)
#endif
#if defined(REBREW_GOLD)
#define d2_Controls (*(char (*)[1]) & d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define d2_AddElementToWindow ((int (*)(int, int, int, int)) d2_AddElementToWindow)
#endif
#if defined(REBREW_GOLD)
#define d2_UpdateProduktionSlotTile ((void (*)(int, int, int*, int, int, int)) d2_UpdateProduktionSlotTile)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(short, short, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define d2_FormPageWindows (*(char (*)[1]) d2_FormPageWindows)
#endif
#if !defined(REBREW_GOLD)
#define d2_FileObjTable (*(char (*)[1]) & d2_FileObjTable)
#endif
#if !defined(REBREW_GOLD)
#define d2_Controls (*(char (*)[1]) & d2_Controls)
#endif
#if !defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define d2_UpdateProduktionSlotTile ((void (*)(int, int, int*, int, int, int)) d2_UpdateProduktionSlotTile)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
/* ADDRESS: GOLD 0x0058f370 */
/* ADDRESS: GOLDDE 0x0058f290 */
void d2_DrawProduktionSlotGrid(int win, int form, int refreshCounters, int extra, short* modePtr)
{
	int* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	int value;

	r = (int*) (*(int*) ((form + win * D2_FORM_PAGE_STRIDE) * 4 + (int) &d2_FormPageWindows) * D2_WIN_STRIDE +
				((int) &d2_Controls + 0xa0));
	width = D2_WIN_WIDTH(r);
	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, d2_CurrentWindowId);
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	/* col carries the lane 0x778d4c address for the loop bound only */
	i = 0;
	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	n = *(int*) &d2_FileObjTable;
	col = (int) (p - 1);
	do {
		if (p[-2] != p[-1]) {
			d2_SetElementImage(p[0], p[-1] + 0x741);
			n = *(int*) &d2_FileObjTable;
		}
		value = p[-1];
		p[-2] = value;
		if (value >= 2) {
			p[-4] = (width - *(short*) (n + 0x261a4 + value * 0x54)) >> 1;
			p[-3] = (*(short*) (n + 0x2624e) + 0x23) * i;
		}
		p += 5;
		i += 1;
		col += 0x14;
	} while (col < ((int) &d2_WareInputLanes + 0x5c));

	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (p[-2] >= 2) {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 0;
			D2_MOVE_SLOT(r, p);
		}
		else {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 1;
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	col = 0;
	i = 0;
	p = (int*) &d2_StockUiSlots;
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8))) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8)) < 1);
		}
		p[2] = *(int*) (i * 0x14 + (int) &d2_WareInputLanes) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x4));
		if (*modePtr == 0x1db) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 1, extra);
		}
		else if (*modePtr == 0x1dc) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 2, extra);
		}
		else {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 3, extra);
		}
		p = (int*) ((char*) p + 0x38);
	} while ((int) p < ((int) &d2_StockUiSlots + 0x380));

	if (!refreshCounters) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ((int) &d2_StockUiSlots + 0x10);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0x390));

	p = (int*) ((int) &d2_StockUiSlots + 0x950);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0xb10));
}
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef d2_UpdateProduktionSlotTile
#endif
#if !defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if !defined(REBREW_GOLD)
#undef d2_Controls
#endif
#if !defined(REBREW_GOLD)
#undef d2_FileObjTable
#endif
#if !defined(REBREW_GOLD)
#undef d2_FormPageWindows
#endif
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef d2_UpdateProduktionSlotTile
#endif
#if defined(REBREW_GOLD)
#undef d2_AddElementToWindow
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif
#if defined(REBREW_GOLD)
#undef d2_FileObjTable
#endif
#if defined(REBREW_GOLD)
#undef d2_FormPageWindows
#endif
#if !defined(REBREW_GOLD)
#undef D2_WIN_WIDTH
#endif
#if defined(REBREW_GOLD)
#undef D2_WIN_WIDTH
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define D2_WIN_WIDTH(r) (((short*) (r))[4])
#endif
#if !defined(REBREW_GOLD)
#define D2_WIN_WIDTH(r) ((r)[3])
#endif
#if defined(REBREW_GOLD)
#define d2_FormPageWindows (*(char (*)[1]) d2_FormPageWindows)
#endif
#if defined(REBREW_GOLD)
#define d2_FileObjTable (*(char (*)[1]) & d2_FileObjTable)
#endif
#if defined(REBREW_GOLD)
#define d2_Controls (*(char (*)[1]) & d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define d2_AddElementToWindow ((int (*)(int, int, int, int)) d2_AddElementToWindow)
#endif
#if defined(REBREW_GOLD)
#define d2_UpdateProduktionSlotTile ((void (*)(int, int, int*, int, int, int)) d2_UpdateProduktionSlotTile)
#endif
#if defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
#if defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(short, short, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define d2_FormPageWindows (*(char (*)[1]) d2_FormPageWindows)
#endif
#if !defined(REBREW_GOLD)
#define d2_FileObjTable (*(char (*)[1]) & d2_FileObjTable)
#endif
#if !defined(REBREW_GOLD)
#define d2_Controls (*(char (*)[1]) & d2_Controls)
#endif
#if !defined(REBREW_GOLD)
#define d2_PositionControl ((void (*)(int, int, int)) d2_PositionControl)
#endif
#if !defined(REBREW_GOLD)
#define d2_UpdateProduktionSlotTile ((void (*)(int, int, int*, int, int, int)) d2_UpdateProduktionSlotTile)
#endif
#if !defined(REBREW_GOLD)
#define d2_GetControlValue ((int (*)(int)) d2_GetControlValue)
#endif
/* ADDRESS: GOLDTL 0x00597940 */
/* ADDRESS: GOLDDETL 0x0057d400 */
void d2_DrawProduktionSlotGrid(int win, int form, int refreshCounters, int extra, short* modePtr)
{
	int* r;
	int width;
	int* p;
	int n;
	int i;
	int col;
	int value;

	r = (int*) (*(int*) ((form + win * D2_FORM_PAGE_STRIDE) * 4 + (int) &d2_FormPageWindows) * D2_WIN_STRIDE +
				((int) &d2_Controls + 0xa0));
	width = D2_WIN_WIDTH(r);
	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (*p == -1) {
			*p = d2_AddElementToWindow(0, 0, 0x743, *(int*) ((int) &d2_FileObjTable + 0x14));
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	/* col carries the lane 0x778d4c address for the loop bound only */
	i = 0;
	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	n = *(int*) &d2_FileObjTable;
	col = (int) (p - 1);
	do {
		if (p[-2] != p[-1]) {
			d2_SetElementImage(p[0], p[-1] + 0x741);
			n = *(int*) &d2_FileObjTable;
		}
		value = p[-1];
		p[-2] = value;
		if (value >= 2) {
			p[-4] = (width - *(short*) (n + 0x261a4 + value * 0x54)) >> 1;
			p[-3] = (*(short*) (n + 0x2624e) + 0x23) * i;
		}
		p += 5;
		i += 1;
		col += 0x14;
	} while (col < ((int) &d2_WareInputLanes + 0x5c));

	d2_SetForm(win, form);

	p = (int*) ((int) &d2_WareInputLanes + 0x10);
	do {
		if (p[-2] >= 2) {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 0;
			D2_MOVE_SLOT(r, p);
		}
		else {
			*(int*) (*(int*) &d2_Controls + p[0] * D2_CTL_STRIDE + D2_CTL_HIDE_OFF) = 1;
		}
		p += 5;
	} while ((int) p < ((int) &d2_StockUiSlots));

	col = 0;
	i = 0;
	p = (int*) &d2_StockUiSlots;
	do {
		col += 1;
		if (col > *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8))) {
			col = 1;
			do {
				i += 1;
			} while (*(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x8)) < 1);
		}
		p[2] = *(int*) (i * 0x14 + (int) &d2_WareInputLanes) - 0x44 + col * 0x44;
		p[3] = *(int*) (i * 0x14 + ((int) &d2_WareInputLanes + 0x4));
		if (*modePtr == 0x1db) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 1, extra);
		}
		else if (*modePtr == 0x1dc) {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 2, extra);
		}
		else {
			d2_UpdateProduktionSlotTile(win, form, p, refreshCounters, 3, extra);
		}
		p = (int*) ((char*) p + 0x38);
	} while ((int) p < ((int) &d2_StockUiSlots + 0x380));

	if (!refreshCounters) {
		return;
	}
	ResetDisplayCounters();

	p = (int*) ((int) &d2_StockUiSlots + 0x10);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0x390));

	p = (int*) ((int) &d2_StockUiSlots + 0x950);
	do {
		if (*p != -1) {
			value = d2_GetControlValue(*p);
			d2_SetDisplayCounter(p[-4] + 0xdf, value);
		}
		p += 0xe;
	} while ((int) p < ((int) &d2_StockUiSlots + 0xb10));
}
#if !defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if !defined(REBREW_GOLD)
#undef d2_UpdateProduktionSlotTile
#endif
#if !defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if !defined(REBREW_GOLD)
#undef d2_Controls
#endif
#if !defined(REBREW_GOLD)
#undef d2_FileObjTable
#endif
#if !defined(REBREW_GOLD)
#undef d2_FormPageWindows
#endif
#if defined(REBREW_GOLD)
#undef d2_PositionControl
#endif
#if defined(REBREW_GOLD)
#undef d2_GetControlValue
#endif
#if defined(REBREW_GOLD)
#undef d2_UpdateProduktionSlotTile
#endif
#if defined(REBREW_GOLD)
#undef d2_AddElementToWindow
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif
#if defined(REBREW_GOLD)
#undef d2_FileObjTable
#endif
#if defined(REBREW_GOLD)
#undef d2_FormPageWindows
#endif
#if !defined(REBREW_GOLD)
#undef D2_WIN_WIDTH
#endif
#if defined(REBREW_GOLD)
#undef D2_WIN_WIDTH
#endif

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00597bb0 */
int d2_UpdateProduktionSlotGrid(char* ep)
{
	int tbl[68] = {2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 3, 2, 0,
				   0, 4, 2, 0, 0, 4, 3, 0, 0, 4, 4, 0, 0, 4, 3, 2, 0, 4, 3, 3, 0, 4, 4,
				   3, 0, 4, 4, 4, 0, 4, 4, 3, 2, 4, 4, 3, 3, 4, 4, 4, 3, 4, 4, 4, 4};
	u16* q;
	int b;
	int id;
	int i, j, slot, idx;

	for (i = 0; i < 4; i++) {
		b = *(u8*) (ep + 0x1c);
		g_778d4c[i].kind = tbl[i + b * 4];
	}

	q = gm_QueryEntities(*(int*) (ep + 0x14), 1, 5);
	if (q != 0) {
		do {
			idx = 0;
			id = *q;
			for (; idx < 16; idx++) {
				if (d2_StockUiSlots[idx].x0 == id) {
					break;
				}
			}
			if (idx >= 16) {
				for (slot = 0; slot < 16; slot++) {
					if (d2_StockUiSlots[slot].x0 == 0) {
						break;
					}
				}
				if (slot < 16) {
					d2_StockUiSlots[slot].x0 = id;
					d2_StockUiSlots[slot].x2c = 0;
					d2_StockUiSlots[slot].x30 = 0;
					d2_StockUiSlots[slot].x34 = 0;
				}
			}
			else {
				d2_StockUiSlots[idx].x30 = gm_GetMsgField(ep, (char*) q);
			}
			q = gm_NextEntityQueryMatch();
		} while (q != 0);
	}

	for (j = 0; j < 16; j++) {
		q = gm_QueryEntities(*(int*) (ep + 0x14), 1, 0, d2_StockUiSlots[j].x0);
		if (q != 0) {
			d2_StockUiSlots[j].x30 = gm_GetMsgField(ep, (char*) q);
			d2_StockUiSlots[j].x34 = gm_GetStorageSlotCapacity(ep, *q);
		}
	}

	b = 0;
	for (j = 0; b == 0 && j < 16; j++) {
		id = d2_StockUiSlots[j].x10;
		if (id != -1) {
			if (((D2_CONTROL_TL*) ((int) d2_Controls))[id].kind == 0x41) {
				if (((int (*)(int)) d2_GetControlValue)(id)) {
					b = 1;
				}
			}
		}
	}
	return b;
}

#endif
#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, char*)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDDETL 0x0057d670 */
/* ADDRESS: GOLDDE 0x0058f510 */
void d2_OpenContactEinkaufPanel(char* e)
{
	int r;

	r = 0;
	if (gm_LocalPlayerSlot != *(unsigned short*) (e + 0x27)) {
		if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF")) {
			r = RegisterStatusText("contact_EINKAUF", (int) txt_TextEntries[8048], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_METALL")) {
			r = RegisterStatusText("contact_EINKAUF_METALL", (int) txt_TextEntries[8124], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_SKRIPTE")) {
			r = RegisterStatusText("contact_EINKAUF_SKRIPTE", (int) txt_TextEntries[8106], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_HOLZ")) {
			r = RegisterStatusText("contact_EINKAUF_HOLZ", (int) txt_TextEntries[8152], 0x10);
		}
		else if ((int) d3_FindSceneObject(0, 0x60, 0, "contact_EINKAUF_STEIN")) {
			r = RegisterStatusText("contact_EINKAUF_STEIN", (int) txt_TextEntries[8126], 0x10);
		}
	}
	if (gm_LocalPlayerSlot != *(unsigned short*) (e + 0x27) && sv_ClickedObjekt != 0 && sv_ClickedObjekt == r) {
		d2_OpenTransportPanel(e);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0058f700 */
/* ADDRESS: GOLDDE 0x0058f620 */
void d2_RunDefaultBuildingInterior(void)
{
	int r;
	do {
		r = main_RunFrameLoop((void*) d2_RunDefaultBuildingInterior, 0x67fff);
	} while (r != 0);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00597fd0 */
/* ADDRESS: GOLDDETL 0x0057d780 */
void d2_RunDefaultBuildingInterior(void)
{
	int r;
	do {
		r = main_RunFrameLoop((void*) d2_RunDefaultBuildingInterior, 0x67fff);
	} while (r != 0);
}

#endif
/* ADDRESS: GOLDDETL 0x0057d7a0 */
/* ADDRESS: GOLDDE 0x0058f640 */
int lc_GetBauplatzPrefix(int key, char* out)
{
	int i;
	int j;
	int* p;

	for (i = 0; i < 15; i++) {
		for (j = 0, p = lc_BauplatzPrefixes[i].ids; j < 12; j++, p++) {
			if (*p == key) {
				strcpy(out, lc_BauplatzPrefixes[i].name);
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0057d800 */
/* ADDRESS: GOLDDE 0x0058f6a0 */
char d3_CollectPrefixSceneObjects(char* e, char* pfx)
{
	float pa[4];
	float pb[4];
	BUILDING_RECORD* p;
	char* q;

	if (pfx == 0) {
		if (strnicmp(e, "bk_", 3) != 0 && strnicmp(e + 1, "bk_", 3) != 0) {
			return 1;
		}
	}
	else {
		if (strnicmp(e, pfx, strlen(pfx)) != 0 && strnicmp(e + 1, pfx, strlen(pfx)) != 0) {
			return 1;
		}
	}
	d3_TransformPoint(e, e + 0x4c, pa);
	p = gm_StartFilteredEntitySearch(1, 6);
	while (p != 0) {
		q = p->scene_object.p;
		if (q != 0) {
			d3_TransformPoint(q, q + 0x4c, pb);
			if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
				return 1;
			}
		}
		p = gm_FindNextFilteredEntity();
	}
	d3_PrefixObjectList[d3_PrefixObjectCount] = e;
	d3_PrefixObjectCount++;
	return 1;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0058f880 */
/* ADDRESS: GOLDDE 0x0058f7a0 */
void d3_CollectUnusedSceneObjects(int name_prefix, char** list)
{
	float pa[4];
	float pb[4];
	int i;
	char* e;
	char* o;
	BUILDING_RECORD* p;
	char* q;

	d3_PrefixObjectCount = 0;
	d3_PrefixObjectList = list;
	d3_VisitSceneObjects((int) d3_ActiveScene, 0, 0x180, (void*) d3_CollectPrefixSceneObjects, name_prefix);
	for (i = 0; i < d3_PrefixObjectCount; i++) {
		e = d3_PrefixObjectList[i];
		if (e == 0) {
			continue;
		}
		o = *(char**) (e + 0x1f8);
		if (o != 0) {
			d3_TransformPoint(o, o + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->scene_object.p;
				if (q != 0) {
					d3_TransformPoint(q, q + 0x4c, pb);
					if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
						d3_PrefixObjectList[i] = 0;
						break;
					}
				}
				p = gm_FindNextFilteredEntity();
			}
		}
		for (e = *(char**) (e + 0x1fc); e != 0; e = *(char**) (e + 0x1f0)) {
			if (strncmp(e, "bk_", 3) == 0) {
				d3_TransformPoint(e, e + 0x4c, pa);
				p = gm_StartFilteredEntitySearch(1, 6);
				while (p != 0) {
					q = p->scene_object.p;
					if (q != 0) {
						d3_TransformPoint(q, q + 0x4c, pb);
						if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
							d3_PrefixObjectList[i] = 0;
							goto next;
						}
					}
					p = gm_FindNextFilteredEntity();
				}
			}
		}
	next:;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00598150 */
/* ADDRESS: GOLDDETL 0x0057d900 */
void d3_CollectUnusedSceneObjects(int name_prefix, char** list)
{
	float pa[4];
	float pb[4];
	int i;
	char* e;
	char* o;
	BUILDING_RECORD* p;
	char* q;

	d3_PrefixObjectCount = 0;
	d3_PrefixObjectList = list;
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x180, (void*) d3_CollectPrefixSceneObjects, name_prefix);
	for (i = 0; i < d3_PrefixObjectCount; i++) {
		e = d3_PrefixObjectList[i];
		if (e == 0) {
			continue;
		}
		o = *(char**) (e + 0x1fc);
		if (o != 0) {
			d3_TransformPoint(o, o + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->scene_object.p;
				if (q != 0) {
					d3_TransformPoint(q, q + 0x4c, pb);
					if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
						d3_PrefixObjectList[i] = 0;
						break;
					}
				}
				p = gm_FindNextFilteredEntity();
			}
		}
		for (e = *(char**) (e + 0x200); e != 0; e = *(char**) (e + 0x1f4)) {
			if (strncmp(e, "bk_", 3) == 0) {
				d3_TransformPoint(e, e + 0x4c, pa);
				p = gm_StartFilteredEntitySearch(1, 6);
				while (p != 0) {
					q = p->scene_object.p;
					if (q != 0) {
						d3_TransformPoint(q, q + 0x4c, pb);
						if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
							d3_PrefixObjectList[i] = 0;
							goto next;
						}
					}
					p = gm_FindNextFilteredEntity();
				}
			}
		}
	next:;
	}
}

#endif
/* ADDRESS: GOLDDETL 0x0057da80 */
/* ADDRESS: GOLD 0x0058fa00 */
/* ADDRESS: GOLDDE 0x0058f920 */
char lc_CollectVegetationObjects(char* obj, void* list)
{
	D3_OBJECT* parent;

	if (strstr(obj, "vg_") != 0) {
		parent = ((D3_OBJECT*) obj)->eltern;
		if (parent == 0 || parent->scene_kind != 1) {
			((LC_OBJECT_LIST*) list)->objects[((LC_OBJECT_LIST*) list)->count] = obj;
			((LC_OBJECT_LIST*) list)->count = ((LC_OBJECT_LIST*) list)->count + 1;
		}
	}
	return ((LC_OBJECT_LIST*) list)->count < 0x20;
}

#if defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((char (*)(char*, char*, unsigned int, void*, void*)) d3_VisitSceneObjects)
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((char (*)(char*, char*, unsigned int, void*, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x0057dae0 */
/* ADDRESS: GOLDDE 0x0058f980 */
void lc_SetVegetationVisible(char* node, int flag)
{
	LC_OBJECT_LIST list;
	int i;
	char* object;

	memset(&list, 0, sizeof(list));
	lc_WalkScene((char*) d3_ActiveScene, node, 0x2c0, lc_Collect, &list);
	for (i = 0; i < list.count; i++) {
		object = list.objects[i];
		if (flag != 0 && (i < (d3_GfxDetails & 0xff) || (char) d3_GfxDetails == 2)) {
			d3_SetSubtreeVisible((int) object, 1);
		}
		else {
			d3_SetSubtreeVisible((int) object, 0);
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif

/* ADDRESS: GOLDTL 0x005983d0 */
/* ADDRESS: GOLDDETL 0x0057db80 */
/* ADDRESS: GOLD 0x0058fb00 */
/* ADDRESS: GOLDDE 0x0058fa20 */
void lc_UpdateBuildingVegetation(char* e)
{
	float pa[4];
	float pb[4];
	int ok;
	char* o;
	char* s;
	BUILDING_RECORD* p;
	char* q;

	ok = 1;
	o = *(char**) (e + FIRST_CHILD);
	if (o != 0) {
		d3_TransformPoint(o, o + 0x4c, pa);
		p = gm_StartFilteredEntitySearch(1, 6);
		while (p != 0) {
			q = p->scene_object.p;
			if (q != 0) {
				d3_TransformPoint(q, q + 0x4c, pb);
				if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
					ok = 0;
					break;
				}
			}
			p = gm_FindNextFilteredEntity();
		}
	}
	for (s = *(char**) (e + FIRST_CHILD + 4); s != 0; s = NEXT_OBJECT(s)) {
		if (strncmp(s, "bk_", 3) == 0 || strncmp(s, "!bk_", 4) == 0) {
			d3_TransformPoint(s, s + 0x4c, pa);
			p = gm_StartFilteredEntitySearch(1, 6);
			while (p != 0) {
				q = p->scene_object.p;
				if (q != 0) {
					d3_TransformPoint(q, q + 0x4c, pb);
					if (CompareVector3WithinTolerance(pb, pa, 100.0f)) {
						ok = 0;
						goto done;
					}
				}
				p = gm_FindNextFilteredEntity();
			}
		}
	}
done:
	lc_SetVegetationVisible(e, ok);
}

/* ADDRESS: GOLDDETL 0x0057dcc0 */
/* ADDRESS: GOLDDE 0x0058fb60 */
void d3_ReleaseUnusedSceneObjects(void)
{
	int ids[0x100];
	int n;
	int i;

	n = ((int (*)(int, int*)) d3_CollectUnusedSceneObjects)(0, ids);
	for (i = 0; i < n; i++) {
		if (ids[i] != 0) {
			lc_UpdateBuildingVegetation((char*) ids[i]);
		}
	}
}

#if defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
/* ADDRESS: GOLDTL 0x00598550 */
/* ADDRESS: GOLDDETL 0x0057dd00 */
/* ADDRESS: GOLDDE 0x0058fba0 */
char lc_MatchGebaeudeBauplatzNode(char* object, void* context)
{
	float position[4];
	LC_GEBAEUDE_BAUPLATZ* result;
	char* name;

	result = context;
	if (strnicmp(object, "bk_", 3) == 0 || strnicmp(object + 1, "bk_", 3) == 0) {
#ifdef REBREW_GOLD
		d3_TransformPoint(object, (float*) (object + 0x4c), position);
#else
		d3_TransformPoint(object, (float*) (object + 0x4c), position);
#endif
		if (CompareVector3WithinTolerance(result->position, position, 100.0f)) {
			result->node = object;
			name = strstr(object, "bk_");
			if (name != 0) {
				strcpy(result->name, name);
			}
			return 0;
		}
	}
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif

#if defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((char (*)(char*, char*, unsigned int, void*, void*)) d3_VisitSceneObjects)
#endif
#if !defined(REBREW_GOLD)
#define d3_TransformPoint ((void (*)(char*, float*, float*)) d3_TransformPoint)
#endif
#if !defined(REBREW_GOLD)
#define d3_VisitSceneObjects ((char (*)(char*, char*, unsigned int, void*, void*)) d3_VisitSceneObjects)
#endif
/* ADDRESS: GOLDDETL 0x0057dda0 */
/* ADDRESS: GOLDDE 0x0058fc40 */
int lc_GetGebaeudeBauplatz(LC_GEBAEUDE_BAUPLATZ* out, unsigned char* obj)
{
	char buf[0x100];
	int old;

	if (((BUILDING_RECORD*) obj)->scene_object.p == 0) {
		return 0;
	}
	old = lc_SavedRender;
	lc_RenderState(0, 1);
	*(int*) out->name = 0;
	if (lc_GetBauplatzPrefix(obj[0], out->name) == 0) {
		lc_RenderState(old, 1);
		return 0;
	}
	lc_ScenePoint(
		((BUILDING_RECORD*) obj)->scene_object.p,
		(float*) (((BUILDING_RECORD*) obj)->scene_object.p + 0x4c),
		out->position
	);
	sprintf(
		buf,
		"lc_GetGebaeudeBauplatz(): FindPos->Pos:%f  %f  %f",
		out->position[0],
		out->position[1],
		out->position[2]
	);
	out->node = 0;
	lc_WalkScene((char*) d3_ActiveScene, 0, 0x180, lc_MatchGebaeudeBauplatzNode, out);
	if (out->node == 0) {
		lc_RenderState(old, 1);
		return 0;
	}
	lc_RenderState(old, 1);
	return 1;
}
#if !defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if !defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif
#if defined(REBREW_GOLD)
#undef d3_VisitSceneObjects
#endif
#if defined(REBREW_GOLD)
#undef d3_TransformPoint
#endif

/* ADDRESS: GOLDDETL 0x0057dea0 */
/* ADDRESS: GOLDDE 0x0058fd40 */
void d3_GetObjectWorldPosition(float* result, char* object)
{
	float v[4];
	int saved;

	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	d3_TransformToObjectSpace(object, v, result);
	d3_SelectSceneContext(saved, 1);
}

/* ADDRESS: GOLDDETL 0x0057def0 */
/* ADDRESS: GOLDDE 0x0058fd90 */
void d3_ComputeObjectYawToTarget(float* out, int obj)
{
	float v[3];
	int save;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	out[0] = 0;
	out[1] = 0;
	out[2] = 0;
	d3_TransformDirection(obj, d3_UnitAxisVectors, v);
	out[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, v);
	d3_SelectSceneContext(save, 1);
}

/* ADDRESS: GOLDDETL 0x0057df70 */
/* ADDRESS: GOLDDE 0x0058fe10 */
int d3_FindNearestSceneObject(float* pos, int* list)
{
	float best;
	float v[4];
	float p[4];
	float dx;
	float dy;
	float dz;
	float d;
	int res;
	int i;

	res = 0;
	best = 1.0e8f;
	p[0] = pos[0];
	p[1] = 0;
	p[2] = pos[2];
	for (i = 0; i < 256; i++) {
		if (list[i] != 0) {
			d3_TransformPoint(list[i], list[i] + 0x4c, v);
			v[1] = 0;
			dx = v[0] - p[0];
			dy = v[1] - p[1];
			dz = v[2] - p[2];
			d = sqrt(dx * dx + dy * dy + dz * dz);
			if (d < best && d < 100.0) {
				best = d;
				res = list[i];
			}
		}
	}
	return res;
}

/* ADDRESS: GOLDDETL 0x0057e010 */
/* ADDRESS: GOLDDE 0x0058feb0 */
void d3_SetObjectGroundPosition(char* obj, float* pos)
{
	float v[4];

	d3_SetNodePosition(obj, pos);
	d3_AlignObjectToTerrain(obj, 1, 0);
	d3_TransformPoint(obj, obj + 0x4c, v);
	if (v[1] < pos[1]) {
		d3_SetNodePosition(obj, pos);
	}
}

/* ADDRESS: GOLD 0x0058ffe0 */
/* ADDRESS: GOLDDE 0x0058ff00 */
/* ADDRESS: GOLDTL 0x005988b0 */
/* ADDRESS: GOLDDETL 0x0057e060 */
int lc_GebaeudeAusrichten(int gebaeudetyp, char* name_aus)
{
	int iRot;
	float fPruef;
	char* pPrev;
	int iKennung;
	int iAnzahl;
	float fAbstand;
	float fPos[4];
	int iTreffer;
	int iErgebnis;
	float fObjektPos[3];
	int iFlag48;
	int iFlag44;
#if !defined(REBREW_GOLD)
	int iKennung2;
#endif
	float fVec[3];
	char* pKontext;
	float fAusrichtung[3];
	float fMin[4];
	float fMax[4];
	char cName[0x100];
	char cPfad[0x100];
	char cOgrName[0x40];
	float fMatrix[16];
	char cBafPfad[0x104];
	char* pListe[256];
	char* pObjekte[256];
	char cTmp[0x100];
	char cText[0x400];
	char cGruppen[128][0x60];
	float dx;
	float dy;
	float dz;
	float fDistanz;
	char* pNaechster;
	char* pCandidate;
	char* pTemp;
	char* pAktuell;
	GebRow_5988b0* pRow;
	BUILDING_RECORD* pSuch;
	int i;
	int iFrei;
#if defined(REBREW_GOLD)
	char cTreffer;
#endif
	unsigned char cTyp;
	unsigned char cFlag;

	pAktuell = 0;
#if defined(REBREW_GOLD)
	pKontext = *(char**) (d3_ActiveScene + 0xb0);
	iErgebnis = 0;
	iRot = 0;
	iAnzahl = 0;
	iFlag48 = 1;
	pCandidate = 0;
	pPrev = 0;
	fAbstand = 1.0e9f;
	cTyp = ((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].category;
	iFlag44 = 1;
#else
	iFlag48 = 1;
	pKontext = *(char**) (d3_ActiveScene + 0xb0);
	iFlag44 = 1;
	pCandidate = 0;
	iErgebnis = 0;
	iRot = 0;
	iAnzahl = 0;
	pPrev = 0;
	cTyp = ((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].category;
	fAbstand = 1.0e9f;
#endif
	if (cTyp == 2) {
		pSuch = ((BUILDING_RECORD * (*)(int, ...)) gm_StartFilteredEntitySearch)(2, 4, gm_LocalPlayerSlot, 5, 2);
		while (pSuch != 0) {
			if (pSuch->type.u8 == gebaeudetyp) {
				char cFrage[0x400];

				io_FormatTextBuffer(cFrage, 0x17f2, gebaeudetyp * 14 + 0x48e);
				if (((int (*)(char*, int)) d2_ShowModalMessageBox)(cFrage, 1) == 0) {
					goto ret0_5988b0;
				}
				break;
			}
			pSuch = gm_FindNextFilteredEntity();
		}
	}
	memset(pListe, 0, sizeof(pListe));
	memset(pObjekte, 0, sizeof(pObjekte));
	*(int*) cName = *(int*) "gb_";
	strcat(cName, ((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].name);
	strupr(cName + 2);
	for (fPruef = 0.0f; fPruef < 128.0f; fPruef += 1.0f) {
		if (fPruef != 0.0f) {
			sprintf(cPfad, (char*) ADDR_67F0C0, d3_GroupsPath, cName, (char) (fPruef + 65.0f - 1.0f));
		}
		else {
			sprintf(cPfad, "%sgebaeude/*%s.ogr", d3_GroupsPath, cName);
		}
		if (vfs_ResolvePath(cPfad, vfs_RootDir, vfs_RootDir, cTmp) != 0) {
			strcpy(cGruppen[iAnzahl++], cPfad);
		}
		else {
			if (fPruef != 0.0f) {
				break;
			}
		}
	}
	if (iAnzahl == 0) {
		sprintf(cName, "lc_GebaeudeAusrichten(): Could not find any 3D-Object-Group fitting this building...", cPfad);
		ReportMessage(cName);
		return 0;
	}
	iKennung = (unsigned short) gm_RandomMod(iAnzahl);
	if (((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp].category == 0x21) {
		iKennung = (*(unsigned char*) (gm_EntitySlotTable + 9 + gm_LocalPlayerSlot * 0x21c) != 1);
	}
	if (lc_GetBauplatzPrefix(gebaeudetyp, cOgrName) == 0) {
		goto ret0_5988b0;
	}
	iTreffer = ((int (*)(char*, void**)) d3_CollectUnusedSceneObjects)(cOgrName, (void**) pListe);
	fObjektPos[0] = 0.0f;
	fObjektPos[1] = 0.0f;
	fObjektPos[2] = 0.0f;
	d2_CityScrollMapObjects = (char*) pListe;
	i = 0;
	if (iTreffer > 0) {
		do {
			pNaechster = pListe[i];
			if (pNaechster != 0) {
				Key4_5988b0 key;

				d3_TransformPoint(pNaechster, (float*) (pNaechster + 0x4c), fPos);
				sprintf(cBafPfad, "%s*sp_BAU_WIMPEL.ogr", d3_GroupsPath);
				pObjekte[i] = (char*) d3_LoadObjectFile(cBafPfad, 0, 0);
				d3_InflateObjectTree(pObjekte[i]);
				d3_SetNodePosition(pObjekte[i], fPos);
				*(unsigned char*) (pObjekte[i] + CAM_VIS_OFF) &= ~NODE_FLAG_BIT;
				*(int*) &key = 0;
				key.f.b1 = 0;
				key.f.b0 = 1;
				key.id = 0x80;
				d3_ChangeObjectTransparency(pObjekte[i], *(char**) (pObjekte[i] + 0x1cc), key);
				d3_SetSubtreeColor(pObjekte[i], 0xc0, 0xa0, 0x80);
				dx = fPos[0] - *(float*) (((int) d3_ActiveCamera) + 0x4c);
				dy = fPos[1] - *(float*) (((int) d3_ActiveCamera) + 0x50);
				dz = fPos[2] - *(float*) (((int) d3_ActiveCamera) + 0x54);
				fDistanz = sqrt(dx * dx + dy * dy + dz * dz);
				if (fDistanz < fAbstand) {
					fAbstand = fDistanz;
					pCandidate = pObjekte[i];
					pPrev = pCandidate;
				}
				d3_ApplyObjectAnimation(pObjekte[i], "sonstiges\\sp_WIMPEL.baf", 1);
			}
			i++;
		} while (i < iTreffer);
		if (pCandidate != 0) {
			UpdateSceneLighting(1);
			io_ClearInputButtonFlags(2);
			io_LastKeyScancode = 0x32;
			for (;;) {
				if (iFlag48 != 0) {
					fPruef = 0.0f;
					if (pAktuell != 0) {
						fPos[0] = *(float*) (pAktuell + 0x4c);
						fPos[1] = *(float*) (pAktuell + 0x50);
						fPos[2] = *(float*) (pAktuell + 0x54);
						fObjektPos[0] = *(float*) (pAktuell + 0x84);
						fObjektPos[1] = *(float*) (pAktuell + 0x88);
						fObjektPos[2] = *(float*) (pAktuell + 0x8c);
						d3_DestroyObject((D3_OBJECT*) pAktuell);
					}
					strcpy(cPfad, cGruppen[(unsigned short) gm_RandomMod(iAnzahl)]);
					pAktuell = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(cPfad, 0, 0);
					if (pAktuell == 0) {
						goto laden_fehlgeschlagen;
					}
					*(unsigned char*) (pAktuell + CAM_VIS_OFF) &= ~NODE_FLAG_BIT;
					d3_SetNodePosition(pAktuell, fPos);
					d3_AlignObjectToTerrain(pAktuell, 1, 0);
					pNaechster = d3_FindNearestSceneObject(fPos, (void**) pListe);
					pPrev = pNaechster;
					if (pNaechster != 0) {
						d3_ComputeObjectYawToTarget(fObjektPos, pNaechster);
						d3_SetObjectRotation(pAktuell, fObjektPos);
						d3_AlignObjectToTerrain(pAktuell, 1, 0);
						d2_ShowStatusBanner(" ");
						if (iRot != 1) {
							d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
							iRot = 1;
						}
					}
					else {
						d2_ShowStatusBanner(txt_TextEntries[6129]);
						if (iRot != 2) {
							d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
							iRot = 2;
						}
					}
					*(int*) (pAktuell + 0x84) = 0;
					*(int*) (pAktuell + 0x88) = 0;
					*(int*) (pAktuell + 0x8c) = 0;
					*(int*) (pAktuell + 0x4c) = 0;
					*(int*) (pAktuell + 0x50) = 0;
					*(int*) (pAktuell + 0x54) = 0;
					d3_ComputeObjectWorldBounds(fMin, fMax, pAktuell);
					*(float*) (pAktuell + 0x4c) = fPos[0];
					*(float*) (pAktuell + 0x50) = fPos[1];
					*(float*) (pAktuell + 0x54) = fPos[2];
					*(float*) (pAktuell + 0x84) = fObjektPos[0];
					*(float*) (pAktuell + 0x88) = fObjektPos[1];
					*(float*) (pAktuell + 0x8c) = fObjektPos[2];
					iFlag48 = 0;
				}
				if (io_LastKeyScancode != 0x32) {
					if (io_LeftButtonPressed == 0) {
						goto platzieren;
					}
					if (d2_CurrentElementId != d2_HudCityMapButtonId && d2_CurrentElementId != d2_HudCompassButtonId) {
						goto platzieren;
					}
				}
				pTemp = d2_RunCityScrollMapDialog(8, 0, (int) txt_TextEntries[6124], 0, 0);
				if (pTemp != 0) {
					d3_AnimateCameraToObject(pTemp);
					d3_TransformPoint(pTemp, (float*) (pTemp + 0x4c), fPos);
					d3_SetObjectGroundPosition(pAktuell, fPos);
				}
				else {
					if (iFlag44 != 0) {
						d2_DialogCloseRequested = 1;
					}
				}
				iFlag44 = 0;
			platzieren:
				pNaechster = d3_FindNearestSceneObject((float*) (pAktuell + 0x4c), (void**) pListe);
				if (pNaechster != 0) {
					if (pNaechster != pPrev) {
						pPrev = pNaechster;
						d3_TransformPoint(pNaechster, (float*) (pNaechster + 0x4c), fPos);
						d3_SetNodePosition(pAktuell, fPos);
						d3_ComputeObjectYawToTarget(fAusrichtung, pNaechster);
						d3_SetObjectRotation(pAktuell, fAusrichtung);
					}
					iFrei = 1;
					d2_ShowStatusBanner(" ");
					if (iRot != 1) {
						d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
						iRot = 1;
					}
				}
				else {
					pPrev = 0;
					iFrei = 0;
					d2_ShowStatusBanner(txt_TextEntries[6129]);
					if (iRot != 2) {
						d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
						iRot = 2;
					}
				}
				if (io_RightButtonReleased != 0) {
					d2_DialogCloseRequested = 1;
				}
				if (pAktuell != 0) {
					if (fPruef < 90.0f) {
						Key4_5988b0 key;

						cFlag = *(unsigned char*) (pAktuell + SELBOX_TINT_OFF) & ~NODE_FLAG_BIT;
						memset(&key, 0, sizeof(key));
						*((unsigned char*) &key + 2) = 1;
						*(unsigned char*) &key = 0xdd;
						*(unsigned char*) (pAktuell + SELBOX_TINT_OFF) = cFlag;
						d3_ChangeObjectTransparency(pAktuell, *(char**) (pAktuell + 0x1cc), key);
						*(unsigned char*) (pAktuell + SELBOX_TINT_OFF) |= NODE_FLAG_BIT;
						if (iFrei != 0) {
							if (iRot != 1) {
								d3_SetSubtreeColor(pAktuell, 0x40, 0xc0, 0x40);
								iRot = 1;
							}
						}
						else {
							if (iRot != 2) {
								d3_SetSubtreeColor(pAktuell, 0xc0, 0x40, 0x40);
								iRot = 2;
							}
						}
						fPruef = 90.0f;
					}
				}
				if (d3_UpdateCameraController() == 0) {
#if defined(REBREW_GOLD)
					int iKennung2;
#endif
					int iGitterZ;

#if defined(REBREW_GOLD)
					cTreffer = d3sm_RaycastScreenPoint(
						(int) pKontext,
						io_ActiveCursorX,
						io_ActiveCursorY,
						&iKennung2,
						&iGitterZ
					);
					if (cTreffer != 0) {
						cTreffer = d3_GridPointToWorld(pKontext, iKennung2, iGitterZ, fPos);
					}
					if (cTreffer != 0) {
						d3_SetNodePosition(pAktuell, fPos);
						d3_AlignObjectToTerrain(pAktuell, 1, 0);
					}
					d3_UpdateObjectLighting(pAktuell);
#else
					if (d3sm_RaycastScreenPoint(
							(int) pKontext,
							io_ActiveCursorX,
							io_ActiveCursorY,
							&iKennung2,
							&iGitterZ
						) != 0 &&
						d3_GridPointToWorld(pKontext, iKennung2, iGitterZ, fPos) != 0) {
						d3_SetNodePosition(pAktuell, fPos);
						d3_AlignObjectToTerrain(pAktuell, 1, 0);
					}
#endif
					fVec[0] = *(float*) (pAktuell + 0x84);
					fVec[1] = *(float*) (pAktuell + 0x88);
					fVec[2] = *(float*) (pAktuell + 0x8c);
					fVec[1] = fVec[1] + 3.1415927f;
					d3_BuildEulerRotationMatrix(fVec, fMatrix);
				}
				if (io_LeftButtonClicked != 0 && iFrei != 0) {
					pRow = &((GebRow_5988b0*) lpGebaeudePROT)[gebaeudetyp];
					i = gm_CalcBuildingCost((int) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), gebaeudetyp);
					io_FormatTextBuffer(cText, 0x17ef, i, gebaeudetyp * 14 + 0x48e, *(int*) pRow->preis);
					if (((int (*)(char*, int)) d2_ShowModalMessageBox)(cText, 1) != 0) {
						d2_DialogCloseRequested = 1;
						iErgebnis = (int) pPrev;
					}
					else {
						d2_DialogCloseRequested = 1;
						iErgebnis = 0;
					}
				}
				if (main_RunFrameLoop((int) lc_GebaeudeAusrichten, 0x657c7) == 0) {
					goto ende_5988b0;
				}
			}

		laden_fehlgeschlagen:
			sprintf(cName, "lc_GebaeudeAusrichten(): Could not load 3D-Object-Group '%s'...", cPfad);
			ReportMessage(cName);
			i = 0;
			do {
				if (pObjekte[i] != 0) {
					d3_DestroyObject((D3_OBJECT*) pObjekte[i]);
				}
				i++;
			} while (i < iTreffer);
			return 0;

		ende_5988b0:
			if (iErgebnis == 0) {
				d3_DestroyObject((D3_OBJECT*) pAktuell);
				*name_aus = str_empty;
				pAktuell = 0;
			}
			else {
				strcpy(name_aus, cGruppen[iKennung]);
			}
			i = 0;
			do {
				if (pObjekte[i] != 0) {
					d3_DestroyObject((D3_OBJECT*) pObjekte[i]);
				}
				i++;
			} while (i < iTreffer);
			if (pAktuell != 0) {
				d3_DestroyObject((D3_OBJECT*) pAktuell);
			}
			return iErgebnis;
		}
	}
	d2_ShowModalMessageBox(txt_TextEntries[6128], 0);
ret0_5988b0:
	return 0;
}

#if defined(REBREW_GOLD)
#define ADDR_10162E8 ((int) d2_Windows + 0x398)
#endif
#if defined(REBREW_GOLD)
#define ADDR_10162EC ((int) d2_Windows + 0x39c)
#endif
#if defined(REBREW_GOLD)
#define ADDR_10162F0 ((int) d2_Windows + 0x3a0)
#endif
#if defined(REBREW_GOLD)
#define ADDR_10162F4 ((int) d2_Windows + 0x3a4)
#endif
#if defined(REBREW_GOLD)
#define D2_CENTER_DLG d2_CenterDialogWindows
#endif
#if defined(REBREW_GOLD)
#define D2_DESTROY_FORM d2_DestroyForm
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V03C(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_02c)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V05C(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_04c)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V060(id) (*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[(id)].unk_050[0])
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_WIDTH(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].width)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_NAME(id) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(id)] + 0x0bc)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_FLAGS1D0(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].flags_1c0)
#endif
#if defined(REBREW_GOLD)
#define D2_CTL_V1E0(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_1d0)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162EC ((int) d2_Windows + 0x3ac)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162F0 ((int) d2_Windows + 0x3b0)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162F4 ((int) d2_Windows + 0x3b4)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ADDR_10162EC ((int) d2_Windows + 0x3ac)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ADDR_10162F0 ((int) d2_Windows + 0x3b0)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ADDR_10162F4 ((int) d2_Windows + 0x3b4)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V03C(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_03c)))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V05C(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_05c)))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V060(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_060)))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_WIDTH(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].width)))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_NAME(id) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)] + 0x0cc))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_FLAGS1D0(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].flags_1d0)))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1E0(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_1e0)))
#endif
#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
#if defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
#if defined(REBREW_GOLD)
#define d2_SetElementFont ((int (*)(int, int)) d2_SetElementFont)
#endif
#if !defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetElementFont ((int (*)(int, int)) d2_SetElementFont)
#endif
/* ADDRESS: GOLDTL 0x00599350 */
/* ADDRESS: GOLDDETL 0x0057eb00 */
/* ADDRESS: GOLDDE 0x005909a0 */
/* ADDRESS: GOLD 0x00590a80 */
void d2_ShowBuildingMenu(void)
{
	int gm_CheckEntityStock(void*, int, unsigned char);
	int d2_CheckFundsAndNotify(int, int, int, unsigned char);
	char path[0x104];
	char buf[0x80];
	Msg_599350 msg;
	int ids[10];
	int flag;
	int count;
	int i;
	int ida;
	int idb;
	int idc;
	int hwnd;
	int prevIdx;
	int off;
	BUILDING_PROTOTYPE* p;
	char* mode;
	int prev;
	int id;
	int idx;
	int txt;
	char* obj;
	unsigned char v;
	unsigned int avail;

	prevIdx = -1;
	prev = -1;
	mode = 0;
	flag = 0;
	if (!d2_TutorialAllowsFlag(0x40)) {
		return;
	}
	d2_DispatchTutorialInput(0xe, 0, 0, 0);
	hwnd = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, (char*) ADDR_6AA298);
	D2_CENTER_DLG(hwnd);
	d2_SetForm(hwnd, 0);
	i = d2_CurrentWindowId * D2_WIN_STRIDE;
	*(int*) (i + ADDR_10162E8) = 0x18;
	*(int*) (i + ADDR_10162EC) = 0x18;
	*(int*) (i + ADDR_10162F0) = 0x18;
	*(int*) (i + ADDR_10162F4) = 0x18;
	D2_CREATE_SCROLLBAR(0x20c, 0x168, d2_CurrentWindowId, D2_GET_FORM_WIN(hwnd, 3), 0x5a, &ida, &idc, &idb);
	d2_SetForm(hwnd, 1);
	io_AppendText((char*) (0x17eb));
	d2_SetForm(hwnd, 2);
	i = 1;
	count = 0;
	flag = 0;
	while (i < 10) {
		int disabled;

		if (i == 2 || i == 5) {
			i++;
			continue;
		}
		if (i == 3) {
			v = *(unsigned char*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4E06);
			if (v != 0x0f && v != 0x0a) {
				flag = 1;
			}
		}
		else {
			if (i == 7) {
				v = gm_EntityOccupationCode[gm_LocalPlayerSlot * 0x21c];
				if (v >= 0x34 && v <= 0x39) {
				}
				else {
					flag = 1;
				}
			}
		}
		disabled = flag;
		id = d2_AddElementToWindow((count % 2) * 0x46 + 0x30, (count / 2) * 0x5a + 0x0f, i + 0x6d4, d2_CurrentWindowId);
		ids[i] = id;
		if (disabled == 0) {
			D2_CTL_V05C(id) = 1;
			strcpy(D2_CTL_NAME(id), txt_TextEntries[2398 + i]);
			D2_CTL_FLAGS1D0(id) = 3;
			D2_CTL_V1CC(id) = 0x54;
			D2_CTL_V1E0(id) = -1;
			count++;
			flag = 0;
			i++;
		}
		else {
			D2_CTL_DISABLED(id) = 1;
			D2_CTL_V060(id) = 1;
			count++;
			flag = 0;
			i++;
		}
	}
	i = 1;
	D2_CTL_V038(ids[d2_BuildMenuSelectedCategory]) = i;
	while (1) {
		if (0x6d4 <= d2_DialogButtonAction && d2_DialogButtonAction < 0x6de) {
			d2_BuildMenuSelectedCategory = d2_DialogButtonAction - 0x6d4;
			D2_CTL_V038(ids[d2_BuildMenuSelectedCategory]) = i;
			if (prev != -1) {
				D2_CTL_V038(ids[prev]) = flag;
			}
		}
		if (d2_BuildMenuSelectedCategory != prev) {
			d2_SetForm(hwnd, 3);
			d2_ClearWindowChildren(d2_CurrentWindowId, i);
			mode = flag;
			if (d2_BuildMenuSelectedCategory == 3) {
				d2_HudTreasuryCitySlot = i;
				mode = gm_FindPublicTreasury(i);
			}
			else {
				d2_HudTreasuryCitySlot = flag;
			}
			count = 0;
			off = 0;
			idx = flag;
			do {
				if (gm_GetBuildingTypeCategory(idx) == d2_BuildMenuSelectedCategory) {
					p = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[off];
					avail = GM_CAN_BUILD(idx, gm_LocalPlayerSlot);
					if (avail == 1) {
						if (p->category != 0x0f && p->category != 6) {
							id = d2_AddElementToWindow(
								(count % 3) * 0x46 + 0x30,
								(count / 3) * 0x5a + 0x0f,
								idx + 0x427,
								d2_CurrentWindowId
							);
							D2_CTL_V058(id) = 1;
							strcpy(D2_CTL_NAME(id), *(char**) (BUILD_MENU_NAMES + off * 0x38));
							D2_CTL_FLAGS1D0(id) = 3;
							D2_CTL_V1CC(id) = 0x54;
							d2_FormatCurrencyString(
								gm_CalcBuildingCost(
									(unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c],
									idx
								),
								gm_ActiveTownIndex,
								buf
							);
							txt = d2_ShowTxt(
								(count % 3) * 0x46 + 2,
								(count / 3) * 0x5a + 0x3f,
								((char*) &str_empty),
								d2_CurrentWindowId
							);
							D2_SET_ELEM_FONT(txt, 0x54);
							d2_SetLabelText(txt, buf);
							D2_CTL_WIDTH(txt) = 0x8c;
							D2_CTL_V06C(txt) = 1;
							count++;
						}
					}
					else {
						if (avail == 2) {
							id = d2_AddElementToWindow(
								(count % 3) * 0x46 + 0x30,
								(count / 3) * 0x5a + 0x0f,
								0x4fb,
								d2_CurrentWindowId
							);
							*(D2_CTL_NAME(id)) = ((char*) &str_empty)[0];
							D2_CTL_FLAGS1D0(id) = 3;
							D2_CTL_V1CC(id) = 0x54;
							count++;
						}
					}
				}
				idx++;
				off++;
			} while (off < 88);
			flag = off - 88;
			prev = d2_BuildMenuSelectedCategory;
		}
		if (0x427 <= d2_DialogButtonAction && d2_DialogButtonAction <= 0x47f) {
			i = d2_DialogButtonAction - 0x427;
			if (prevIdx != -1) {
				D2_CTL_V038(prevIdx) = flag;
				D2_CTL_V03C(prevIdx) = flag;
			}
			prevIdx = d2_CurrentElementId;
			if ((int) mode != flag) {
				if (d2_CheckFundsAndNotify(
						(int) mode,
						((OBJECT_INSTANCE*) mode)->children,
						gm_CalcBuildingCost((unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c], i),
						gm_ActiveTownIndex
					)) {
					goto do_place;
				}
				goto skip_place;
			}
			else {
				if (!gm_CheckEntityStock(
						&gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c],
						gm_CalcBuildingCost((unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c], i),
						gm_ActiveTownIndex
					)) {
					goto skip_place;
				}
			}
		do_place:
			d2_SetFormVisibility(hwnd, flag);
			obj = (char*) lc_GebaeudeAusrichten(i, path);
			if (obj != 0) {
				msg.game_time = (*(int*) &gm_GameTime);
				id = *(int*) (&gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c] + 4);
				msg.type = 0x0d;
				msg.game_time_hour = (*(int*) &gm_GameTimeHour);
				msg.game_time_slice = gm_GameTimeSliceDword;
				msg.f36 = 2;
				msg.game_time_tail_word = gm_GameTimeTailWord;
				msg.player_entity_id = id;
				msg.building_owner_entity_id = id;
				if (d2_BuildMenuSelectedCategory == 3) {
					msg.context_entity_id = *(int*) (gm_CityEntity + 4);
				}
				else {
					msg.context_entity_id = id;
				}
				msg.building_type = i;
				msg.building_cost =
					gm_CalcBuildingCost((unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c], i);
				d3_TransformPoint(obj, (float*) (obj + 0x4c), msg.pos);
				d3_ComputeObjectYawToTarget(msg.rot, (int) obj);
				strncpy(msg.name, path, 0x3f);
				cm_SendCopyEntityData((char*) &msg);
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetFormVisibility(hwnd, 1);
			}
			flag = 0;
		}
	skip_place:
		i = 1;
		if (io_RightButtonReleased != flag) {
			d2_DialogCloseRequested = i;
		}
		if (main_RunFrameLoop(d2_ShowBuildingMenu, 0x657c7) == 0) {
			break;
		}
	}
	if (hwnd != -1) {
		D2_DESTROY_FORM(hwnd);
	}
	d2_HudTreasuryCitySlot = flag;
	d2_DispatchTutorialInput(0xe, flag, i, flag);
}
#if !defined(REBREW_GOLD)
#undef d2_SetElementFont
#endif
#if !defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif
#if defined(REBREW_GOLD)
#undef d2_SetElementFont
#endif
#if defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_FLAGS1D0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_NAME
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_WIDTH
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V060
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V03C
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef ADDR_10162F4
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef ADDR_10162F0
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef ADDR_10162EC
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef ADDR_10162E8
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162F4
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162F0
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162EC
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162E8
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_FLAGS1D0
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_NAME
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_WIDTH
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V060
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_V03C
#endif
#if defined(REBREW_GOLD)
#undef D2_DESTROY_FORM
#endif
#if defined(REBREW_GOLD)
#undef D2_CENTER_DLG
#endif
#if defined(REBREW_GOLD)
#undef ADDR_10162F4
#endif
#if defined(REBREW_GOLD)
#undef ADDR_10162F0
#endif
#if defined(REBREW_GOLD)
#undef ADDR_10162EC
#endif
#if defined(REBREW_GOLD)
#undef ADDR_10162E8
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00599b00 */
void d2_RunStadtBauenDialog(void)
{
	int cats[5];
	int i;
	char name[260];
	char key[128];
	D2_STADT_BAUEN_MSG msg;
	int query, cost, selected;
	int raw;
	int dlg;
	int row;
	int ofs;
	int cat;
	int last;
	int ent;
	D2_STADT_BAUEN_PROTO* rec;
	char* src;
	char* dst;
	char c;

	last = -1;
	selected = -1;
	cats[0] = 8;
	cats[1] = 9;
	cats[2] = 10;
	cats[3] = 1;
	cats[4] = 0;
	raw = (int) gm_GetGuildHall(1);
	query = (int) gm_QueryEntities(*(int*) (raw + 0x5d), 2, 6, 0, 0x115);
	dlg = (int) d2_LoadForm(0, 0, "BAUEN\\STADT_BAUEN");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	ofs = d2_CurrentWindowId;
	d2_HudTreasuryCitySlot = 1;
	((D2_WIN_3CC*) d2_Windows)[ofs].sz[0] = 0x18;
	((D2_WIN_3CC*) d2_Windows)[ofs].sz[1] = 0x18;
	((D2_WIN_3CC*) d2_Windows)[ofs].sz[2] = 0x18;
	((D2_WIN_3CC*) d2_Windows)[ofs].sz[3] = 0x18;
	d2_SetForm(dlg, 1);
	io_AppendText((void*) 0x17f3);
	d2_SetForm(dlg, 2);
	ofs = 0;
	row = 0;
	for (i = 0; cats[i] != 0; i++) {
		rec = &((D2_STADT_BAUEN_PROTO*) lpGebaeudePROT)[cats[i]];
		if (rec->kind != last && last != -1) {
			row += 0x50;
			ofs = 0;
		}
		cost = gm_CalcBuildingCost(
			(unsigned char*) gm_EntitySlotTable + gm_LocalPlayerSlot * sizeof(ENTITY_RECORD),
			cats[i]
		);
		last = rec->kind;
		raw = d2_AddElementToWindow(ofs + 0x30, row + 0x10, cats[i] + 0x427, d2_CurrentWindowId);
		/* raw is the control index. */
		((D2_CONTROL_TL*) d2_Controls)[raw].value_05c = 1;
		((D2_CONTROL_TL*) d2_Controls)[raw].flags_1d0 = 3;
		src = *(char**) (cats[i] * 0x38 + ((int) txt_TextEntries + 0x1238));
		dst = ((char*) &((D2_CONTROL_TL*) d2_Controls)[raw] + 0xcc);
		do {
			c = *src++;
			*dst++ = c;
		} while (c != 0);
		((D2_CONTROL_TL*) d2_Controls)[raw].value_1cc = 0x54;
		d2_FormatCurrencyString(cost, gm_ActiveTownIndex, key);
		ent = d2_ShowTxt(ofs + 2, row + 0x40, ((char*) &str_empty), d2_CurrentWindowId);
		d2_SetElementFont(ent, 0x54);
		d2_SetLabelText(ent, key);
		ofs += 0x60;
		((D2_CONTROL_TL*) (d2_Controls))[ent].width = 0x8c;
		((D2_CONTROL_TL*) (d2_Controls))[ent].value_06c = 1;
	}
	for (;;) {
		if (d2_DialogButtonAction >= 0x427 && d2_DialogButtonAction <= 0x47f) {
			cat = d2_DialogButtonAction - 0x427;
			if (selected != -1) {
				((D2_CONTROL_TL*) (d2_Controls))[selected].value_038 = 0;
				((D2_CONTROL_TL*) (d2_Controls))[selected].value_03c = 0;
			}
			selected = d2_CurrentElementId;
			ent = ((int (*)(int, int, int, char)) d2_CheckFundsAndNotify)(
				query,
				((OBJECT_INSTANCE*) query)->children,
				gm_CalcBuildingCost(
					(unsigned char*) gm_EntitySlotTable + gm_LocalPlayerSlot * sizeof(ENTITY_RECORD),
					cat
				),
				gm_ActiveTownIndex
			);
			if (ent != 0) {
				d2_SetFormVisibility(dlg, 0);
				ent = lc_GebaeudeAusrichten(cat, name);
				if (ent != 0) {
					msg.kind = 0x0d;
					msg.actor = *(int*) ((char*) gm_EntitySlotTable + gm_LocalPlayerSlot * sizeof(ENTITY_RECORD) + 4);
					msg.target = msg.actor;
					msg.pos.a = gm_GameTime.a;
					msg.pos.b = *(int*) &gm_GameTimeHour;
					msg.pos.c = gm_GameTimeSliceDword;
					msg.pos.d = gm_GameTimeTailWord;
					msg.mode = 2;
					msg.owner = *(int*) (gm_CityEntity + 4);
					msg.category = cat;
					msg.cost = gm_CalcBuildingCost(
						(unsigned char*) gm_EntitySlotTable + gm_LocalPlayerSlot * sizeof(ENTITY_RECORD),
						cat
					);
					d3_TransformPoint(ent, ent + 0x4c, msg.location);
					d3_ComputeObjectYawToTarget(msg.rotation, ent);
					{
						int k = 0;
						do {
							c = name[k];
							msg.name[k++] = c;
						} while (c != 0);
					}
					cm_SendCopyEntityData(&msg);
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_SetFormVisibility(dlg, 1);
				}
			}
		}
		if (d2_DialogButtonAction == 3) {
			d2_SetForm(dlg, 3);
			d2_ScrollWindow(0, -0x46, d2_CurrentWindowId);
		}
		else if (d2_DialogButtonAction == 4) {
			d2_SetForm(dlg, 3);
			d2_ScrollWindow(0, 0x46, d2_CurrentWindowId);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((void*) d2_RunStadtBauenDialog, 0x657c7) == 0) {
			if (dlg != -1) {
				d2_DestroyForm(dlg);
			}
			d2_HudTreasuryCitySlot = 0;
			return;
		}
	}
}

#endif
/* ADDRESS: GOLDDETL 0x0057f2b0 */
/* ADDRESS: GOLDDE 0x00591170 */
void d2_HandleEntityChooser(void)
{
	Query q;
	unsigned char* e;

	if (io_LastKeyScancode != 0x32) {
		if (io_LeftButtonPressed == 0) {
			return;
		}
		if (d2_CurrentElementId != d2_HudCityMapButtonId && d2_CurrentElementId != d2_HudCompassButtonId) {
			return;
		}
	}
	memset(&q, 0, sizeof(q));
	q.x10 = 0;
	q.x8 = 0;
	q.x4c = 0x71f;
	e = d2_RunCityScrollMapDialog(1, &q, 0, 0, 0);
	if (e == 0 || sv_SelectionGuardFlag != 0) {
		return;
	}
	if ((*(int*) &d2_InteriorBuilding) != 0) {
		if (gm_CheckEntityType(e) && *e == 0x47) {
			d2_EnterBuildingObjekt(e, 0xfd, "");
			return;
		}
		d2_EnterBuildingObjekt(e, -1, "");
		return;
	}
	if (gm_CheckEntityType(e) && *e == 0x47) {
		if (((unsigned char (*)(int, unsigned char*, int, int)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, e, 0, 0) & 1) {
			d2_EnterBuildingObjekt(e, 0xfd, "");
		}
		return;
	}
	if ((*(int*) &d2_InteriorBuilding) == 0 && (*(int*) &d2_VisitedBuilding) == 0) {
		d3_FocusCameraOnEntity(e);
		return;
	}
	d2_EnterBuildingObjekt(e, ((BUILDING_RECORD*) e)->interior_object_id, "");
}

/* ADDRESS: GOLDDETL 0x0057f400 */
/* ADDRESS: GOLDDE 0x005912c0 */
void d3_UpdateBuildingInteriorState(void)
{
	int x;
	unsigned char* e;
	char* r;

	if (sv_SelectedObjekt != 0) {
		r = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*sv_SelectedObjekt].kind;
		if ((*r == 6 || *r == 2) &&
			(gm_GetEntityUiFlags(gm_LocalPlayerSlot, d2_InteriorBuilding, sv_SelectedObjekt, 0) & 0x4000)) {
			x = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd);
			d2_EnterObjektInterior((void*) sv_SelectedObjekt);
			d3_UpdateBuildingView(d2_InteriorBuilding, 0xfd);
			d3_SetupInteriorScene(d2_InteriorBuilding, x);
			main_BaseFrameLoopDepth = main_FrameLoopDepth;
		}
	}
	if (d2_InsideBuildingActive != 0 && d2_EnteredBuilding.objekt != 0 &&
		(unsigned char*) d2_EnteredBuilding.entity == d2_InteriorBuilding) {
		x = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd);
		if (d2_EnteredBuilding.objekt != (char*) x) {
			d2_EnterObjektInterior((void*) d2_EnteredBuilding.objekt);
			d3_UpdateBuildingView(d2_InteriorBuilding, 0xfd);
			d3_SetupInteriorScene(d2_InteriorBuilding, x);
		}
		else {
			d2_InsideBuildingActive = 0;
			d2_EnteredBuilding.objekt = 0;
			d2_EnteredBuilding.entity = 0;
		}
	}
	if (sv_SelectedInteriorItem != 0 && sv_SelectedPersonCount == 0) {
		x = gm_QueryEntities(*(int*) (d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd);
		d2_EnterObjektInterior((void*) sv_SelectedInteriorItem);
		d3_UpdateBuildingView(d2_InteriorBuilding, 0xfd);
		d3_SetupInteriorScene(d2_InteriorBuilding, x);
	}
	e = d2_InteriorBuilding;
	r = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*e];
	if (*e == 0x20 || *e == 0x1f || *e == 0x1e || ((char) ((BUILDING_PROTOTYPE*) r)->category) == 0x1f ||
		((char) ((BUILDING_PROTOTYPE*) r)->category) == 0x1d) {
		d2_OpenContactEinkaufPanel(e);
	}
}

/* ADDRESS: GOLDDETL 0x0057f5c0 */
/* ADDRESS: GOLDDE 0x00591480 */
void d3_HandleCameraLevelKey(void)
{
	float v[3];
	float x;

	if (io_LastKeyScancode == '1' && d3_ActiveCamera != 0 &&
		((Mode59a2*) main_FrameHandlerStack)[main_FrameLoopDepth].fn == (void*) d2_RunWorldHudLoop) {
		d2_DispatchTutorialInput(0x16, 0, 0, 0);
		x = *(float*) (d3_ActiveCamera + 0x84);
		v[0] = x;
		v[1] = 0;
		x = *(float*) (d3_ActiveCamera + 0x8c);
		v[2] = x;
		if (CompareVector3WithinTolerance(v, (float*) (d3_ActiveCamera + 0x84), 0.1f) == 0) {
			d3_AnimateObjectTransform(d3_ActiveCamera, (float*) (d3_ActiveCamera + 0x4c), v, 0x1e, 0x28);
		}
	}
}

/* ADDRESS: GOLDTL 0x0059a340 */
/* ADDRESS: GOLDDETL 0x0057f660 */
/* ADDRESS: GOLDDE 0x00591520 */
void d2_RunWorldHudLoop(void)
{
	int season;
	int savedRight;
	int savedBottom;
	int savedLeft;
	int savedTop;
	int uiFlags;
	int entityTypeMatch;
	BUILDING_RECORD* building;
	int v9;
	int state;
	int i;
	char c;

	season = gm_GetSeason((char*) &gm_GameTime);
	g_677508 = -1;
	d3_ResetWorldSceneState();
	if (d3_FloorGeometryDirty) {
		d3_BuildFloorGeometry((int*) d3_CurrentFloor);
		d3_FloorGeometryDirty = 0;
	}
	savedRight = io_MouseRightBound;
	savedBottom = io_MouseBottomBound;
	savedLeft = io_MouseLeftBound;
	savedTop = io_MouseTopBound;
	d3snd_AmbientEnabled = 1;
	gm_InWorldHud = 1;
	if (gm_ClientModeFlags & 4) {
		for (i = 0; i < 768; i++) {
			ENTITY_RECORD* rec = &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
			if (rec->entity_index != 0xffff &&
				((ENTITY_SLOT*) rec)->f_54 ==
					*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x54) &&
				rec->entity_index != gm_LocalPlayerSlot && (c = rec->entity_state, c == 6 || c == 7 || c == 5) &&
				(unsigned int) rec->entity_id >
					*(unsigned int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x4)) {
				d2_ChooseWappen();
				break;
			}
		}
	}
	if ((gm_ClientModeFlags & 1) && gm_TurnTickCounter == 1) {
		building = ((BUILDING_RECORD * (*)(int, int, ...)) gm_StartFilteredEntitySearch)(1, 4, gm_LocalPlayerSlot);
		while (building) {
			if (((int) building) !=
				*(int*) (((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]) + 0x170)) {
				d3_SnapCameraToEntity((int) building);
				break;
			}
			building = gm_FindNextFilteredEntity();
		}
	}
	snd_PlayMarketAmbient();
	state = 0;
	tb_SetCallbackPaused((int) gm_AdvanceGameClock, 0);
	v9 = main_RunFrameLoop((int) d2_RunWorldHudLoop, 0x67fff);
	while (v9) {
		main_BaseFrameLoopDepth = main_FrameLoopDepth;
		if (*(unsigned char*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].unk_198[0x19]) > 0) {
			lc_PlayerInJail();
		}
		d3_UpdateCameraController();

		if (state == 0) {
			if ((float) ((*(int*) &gm_GameTimeHour) & 0xffff) < *(float*) (season * 4 + (int) gm_BuildingOpenHours) ||
				*(float*) (season * 4 + (int) gm_BuildingCloseHours) <= (float) ((*(int*) &gm_GameTimeHour) & 0xffff)) {
				building = gm_StartFilteredEntitySearch(1, 6);
				while (building) {
					if (building->smoke_script_id != -1) {
						v9 = (int) evt_FindScriptById(building->smoke_script_id);
						if (v9) {
							evt_RequestScriptExit(v9);
						}
						building->smoke_script_id = -1;
					}
					building = gm_FindNextFilteredEntity();
				}
				state = 1;
			}
		}
		else if (state == 1) {
			if ((float) ((*(int*) &gm_GameTimeHour) & 0xffff) >= *(float*) (season * 4 + (int) gm_BuildingOpenHours) &&
				(float) ((*(int*) &gm_GameTimeHour) & 0xffff) < *(float*) (season * 4 + (int) gm_BuildingCloseHours)) {
				building = gm_StartFilteredEntitySearch(1, 6);
				while (building) {
					if (building->smoke_script_id == -1) {
						gm_UpdateBuildingSmokeEffect((int) building);
					}
					building = gm_FindNextFilteredEntity();
				}
				state = 2;
			}
		}
		else if (state == 2) {
			if ((float) ((*(int*) &gm_GameTimeHour) & 0xffff) < *(float*) (season * 4 + (int) gm_BuildingOpenHours) ||
				*(float*) (season * 4 + (int) gm_BuildingCloseHours) <= (float) ((*(int*) &gm_GameTimeHour) & 0xffff)) {
				building = gm_StartFilteredEntitySearch(1, 6);
				while (building) {
					if (building->smoke_script_id != -1) {
						v9 = (int) evt_FindScriptById(building->smoke_script_id);
						if (v9) {
							evt_RequestScriptExit(v9);
						}
						building->smoke_script_id = -1;
					}
					building = gm_FindNextFilteredEntity();
				}
				state = 3;
			}
		}
		d3_HandleCameraLevelKey();
		if (io_LeftButtonDoubleClicked && !io_RightButtonHeld && ((int) sv_HoveredBuilding) &&
			!d3_ActiveCameraAnimation) {
			d3_FocusCameraOnEntity(((int) sv_HoveredBuilding));
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_InfoPanelBuildBtnId) {
			d2_ShowBuildingMenu();
		}
		if (d2_SelectedBuilding) {
			uiFlags = ((int (*)(int a, int b, int c, int d))
						   gm_GetEntityUiFlags)(gm_LocalPlayerSlot, d2_SelectedBuilding, 0, 0);
			v9 = d2_SelectedBuilding;
			if (v9 && ((int) sv_HoveredBuilding) == v9 &&
				(io_LeftButtonDragLock || (io_LeftButtonClicked && (*(unsigned short*) &d2_CursorStateId) == 0xb)) &&
				(uiFlags & 1) && !(*(unsigned char*) (v9 + 0x5a) & 1)) {
				entityTypeMatch = gm_CheckEntityType((void*) v9);
				if (entityTypeMatch && d2_DispatchTutorialEvent(0x1b, v9, 0, 0) == 1) {
					d2_EnterGebaeudeInterior(v9);
				}
				else if (
					!gm_IsWarehouse((void*) v9) &&
					d2_DispatchTutorialEvent(0x19, v9, 0, *(unsigned short*) (v9 + 0x29)) == 1
				) {
					gm_RunGebaeudeVisit(v9, *(unsigned short*) (v9 + 0x29));
				}
			}
		}
		if (gm_MarketEntity) {
			d2_HandleMarketSquareObjects((int) gm_MarketEntity);
		}
		if (d2_InsideBuildingActive) {
			v9 = (int) d2_EnteredBuilding.entity;
			if (d2_EnteredBuilding.objekt) {
				*(unsigned short*) (v9 + 0x29) = *(unsigned short*) d2_EnteredBuilding.objekt;
				if (!(*(unsigned char*) (v9 + 0x5a) & 1)) {
					if (*(int*) (v9 + 0x61) && !gm_IsWarehouse((void*) v9)) {
						d3_SnapCameraToEntity(v9);
					}
					if (gm_CheckEntityType((void*) v9)) {
						d2_EnterGebaeudeInterior(v9);
						goto run_next_hud_frame;
					}
					if (!gm_IsWarehouse((void*) v9)) {
						gm_RunGebaeudeVisit(v9, *(unsigned short*) (v9 + 0x29));
						goto run_next_hud_frame;
					}
					if (gm_IsWarehouse((void*) v9)) {
						d3_FocusCameraOnEntity(v9);
						goto clear_interior_flag;
					}
					goto run_next_hud_frame;
				}
			}
			else {
				d3_FocusCameraOnEntity(v9);
			}
		clear_interior_flag:
			d2_InsideBuildingActive = 0;
		}
	run_next_hud_frame:
		v9 = main_RunFrameLoop((int) d2_RunWorldHudLoop, 0x67fff);
	}
	d3snd_AmbientEnabled = 0;
	gm_InWorldHud = 0;
	snd_StopMarketAmbient();
	d2_SetMouseTooltip(((char*) &str_empty));
	d2_ShowStatusBanner(((char*) &str_empty));
	sv_ResetSelectionState();
	(*(unsigned short*) &d2_CursorStateId) = 0;
	d2_SuppressOverlay = 0;
	CursorOsBypass = 1;
#ifdef REBREW_GOLD
	io_SetMouseCursorPos((short) d2_MouseX, (short) d2_MouseY);
#else
	io_SetMouseCursorPos(d2_MouseX, d2_MouseY);
#endif
	io_MouseRightBound = savedRight;
	io_MouseBottomBound = savedBottom;
	io_MouseLeftBound = savedLeft;
	io_MouseTopBound = savedTop;
	main_RunFrameLoop(0, 0x67fff);
}

/* ADDRESS: GOLDDETL 0x0057fc10 */
/* ADDRESS: GOLDDE 0x00591ad0 */
void lc_PlayerInJail(void)
{
	char* p;
	char* e;
	char* d;

	for (p = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x3d); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_ac.s32 ==
			(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->entity_id) {
			for (e = ((char* (*)(int, int, int) ) gm_StartFilteredEntitySearch)(1, 5, 4); e != 0;
				 e = gm_FindNextFilteredEntity()) {
				if (((BUILDING_RECORD*) e)->f_65.s32 ==
					(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->entity_id) {
					d = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0x65);
					if (d != 0 && sv_SelectedBuilding != d) {
						d2_EnterBuildingObjekt(e, ((OBJECT_INSTANCE*) d)->entity_id.s32, "");
					}
					return;
				}
			}
			ReportMessage("lc_PlayerInJail(): Could not find ob_DIEBESGILDE_GEFAENGNIS...");
			return;
		}
	}
	e = ((char* (*)(int, int, int) ) gm_StartFilteredEntitySearch)(1, 5, 6);
	if (e == 0) {
		ReportMessage("lc_PlayerInJail(): Could not find a jail...");
		return;
	}
	d = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0xba);
	if (d != 0 && sv_SelectedBuilding != d) {
		d2_EnterBuildingObjekt(e, ((OBJECT_INSTANCE*) d)->entity_id.s32, "");
	}
}

/* ADDRESS: GOLDTL 0x0059aa10 */
/* ADDRESS: GOLD 0x00591cd0 */
/* ADDRESS: GOLDDETL 0x0057fd30 */
/* ADDRESS: GOLDDE 0x00591bf0 */
void d2_RunTechTreeDialog(char* a0, int a1)
{
	char msg[0xf8];
	char buf[0x100];
	char name[0x80];
	char text[0x80];
	ENTITY_SLOT* house;
	OBJECT_INSTANCE* q;
	int h;
	int i;
	int sel;
	int ok;
	int item;
	float f;
	int n;
	int amount;
	int req;
	char* p;
	char* proto;
	int s;

	if (a0 == d2_VisitedBuilding) {
		if (!d2_TutorialAllowsFlag(0x200)) {
			return;
		}
		d2_DispatchTutorialInput(0x11, (int) a0, 0, a1);
	}
	house = (ENTITY_SLOT*) ((char*) gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c);
	q = gm_QueryEntities(*(int*) (a0 + 0x5d), 1, 0, a1);
	if (!q) {
		q = gm_QueryEntities(*(int*) (a0 + 0x5d), 1, 4, 2);
		if (!q) {
			return;
		}
	}
	h = d2_OpenDependencyDiagram("techtree\\TechTree", a0, q);
	if (h < 0) {
		d2_ShowModalMessageBox(txt_TextEntries[30], 0);
		return;
	}
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 4);
	h = d2_GetWindowListItem(h, 4, io_AppendText((char*) (0x17e2)));
	gm_CollectGebaeudeUpgrades(a0);
	while (main_RunFrameLoop((void*) d2_RunTechTreeDialog, 0x657c7)) {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == h) {
			d2_ShowTechTreeEffects(a0);
		}
		if (d2_DialogButtonAction >= 0xdf && d2_DialogButtonAction <= 0x3bb) {
			for (i = 0; i < d2_DependencyNodeCount; i++) {
				p = &g_7f3f24[i * 0x34];
				if (*(int*) p != -1 && d2_CurrentElementId == *(int*) p) {
					break;
				}
			}
			if (i < d2_DependencyNodeCount) {
				memset(msg, 0, sizeof msg);
				sel = d2_DialogButtonAction - 0xdf;
				if (!d2_DispatchTutorialEvent(0x2b, (int) a0, 0, sel)) {
					continue;
				}
				{
					proto = (char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[sel];
					if (q) {
						item = (int) gm_QueryEntities(q->children, 1, 0, sel);
					}
					else {
						item = (int) gm_QueryEntities(*(int*) (a0 + 0x5d), 2, 6, 0, sel);
					}
					if (!item) {
						if (*(unsigned char*) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[sel]) == 6) {
							((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
							((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x0c;
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (a0 + 1);
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) gm_EntitySlotTable
										 )[(unsigned int) *(unsigned short*) (a0 + 0x25)] +
										 4);
							*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
							*(int*) (msg + 0x5c) = ((HE_MESSAGE_HEADER*) msg)->f_8.s32;
							*(int*) (msg + 0x58) = *(int*) (a0 + 1);
							*(int*) (msg + 0x60) = sel;
						}
						else {
							((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
							((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 2;
							((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
								*(int*) ((char*) &(
											 (ENTITY_RECORD*) gm_EntitySlotTable
										 )[(unsigned int) *(unsigned short*) (a0 + 0x25)] +
										 4);
							((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (a0 + 1);
							*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
							*(int*) (msg + 0x5c) = q->entity_id.s32;
							*(short*) (msg + 0x58) = sel;
						}
						req = *(unsigned char*) (proto + 0x40);
						if (req == 0) {
							ok = 0;
							f = (gm_DifficultyLevel * 0.25 + 0.5);
							n = eval_ObjektPreis2Credits(sel, 100);
							amount = (n * f);
							if (*(unsigned short*) (a0 + 0x27) != *(unsigned short*) gm_CityEntity) {
								if (((int (*)(char*, int, char)) gm_CheckEntityStock)(
										(char*) &((ENTITY_RECORD*)
													  gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot],
										amount,
										gm_ActiveTownIndex
									)) {
									ok = 1;
								}
								io_FormatTextBuffer(buf, 0x1a, amount, a0, sel * 2 + 0x9a8);
							}
							else {
								p = gm_FindBuildingTreasury(a0);
								if (((int (*)(char*, int, int, char))
										 d2_CheckFundsAndNotify)(p, *(int*) (p + 0x14), amount, gm_ActiveTownIndex)) {
									ok = 1;
								}
								io_FormatTextBuffer(buf, 0x1c, amount, a0, sel * 2 + 0x9a8);
							}

							if (ok && ((int (*)(char*, int)) d2_ShowModalMessageBox)(buf, 1)) {
								d2_DispatchTutorialInput(0x2b, (int) a0, 0, sel);
								cm_SendLogAction("upgrade");
								if (*(unsigned short*) (a0 + 0x27) != *(unsigned short*) gm_CityEntity) {
									cm_RequestMoveCredits(
										-1,
										*(int*) ((char*) &(
													 (ENTITY_RECORD*) gm_EntitySlotTable
												 )[(unsigned int) *(unsigned short*) (a0 + 0x27)] +
												 4),
										gm_ActiveTownIndex,
										amount
									);
									p = gm_GetEntityTableEntry((char*) &(
										(ENTITY_RECORD*) gm_EntitySlotTable
									)[(unsigned int) gm_LocalPlayerSlot]);
									if (p) {
										*(int*) (p + 0x40) += amount;
									}
								}
								else {
									p = gm_FindBuildingTreasury(a0);
									if (p) {
										cm_RequestTransferCurrencyNoKill(
											-1,
											*(int*) (p + 2),
											gm_ActiveTownIndex,
											amount
										);
									}
								}
								s = cm_SendCopyEntityData(msg);
								cm_SendTraceEnd("upgrade");
								goto wait;
							}
						}
						else {
							io_FormatTextBuffer(buf, 0x1b, req, a0, sel * 2 + 0x9a8);
							if (((int (*)(char*, int)) d2_ShowModalMessageBox)(buf, 1)) {
								if (req > house->f_194.s32) {
									io_FormatTextBuffer(buf, 0x74, req);
									d2_ShowModalMessageBox(buf, 0);
								}
								else {
									cm_SendLogAction("upgrade");
									cm_RequestModifyHealth(house->entity_id.s32, -req);
									s = cm_SendCopyEntityData(msg);
									cm_SendTraceEnd("upgrade");
									goto wait;
								}
							}
						}
					}
					else {
						if (q) {
							if (((q->type.u16 == 0) == 0xfd) || ((int) d2_InteriorBuilding)) {
								strcpy(name, proto + 1);
								strupr(name);
								sprintf(text, "ob_%s", name);
								d2_EnterBuildingObjekt(a0, q->entity_id.s32, text);
							}
						}
					}
				}
			}
		}
		goto tail;
	wait:
		if (s != -1) {
			while (1) {
				if (cm_GetCommandStatus(s) != 0) {
					break;
				}
				main_RunFrameLoop(0, 0x657c7);
			}
		}
	tail:
		d2_UpdateDependencyDiagram(a0, (void*) q);
	}
	d2_CloseDependencyDiagram();
	d2_HudTreasuryCitySlot = 0;
	if (a0 == d2_VisitedBuilding) {
		d2_DispatchTutorialInput(0x11, (int) a0, 1, a1);
	}
}

/* ADDRESS: GOLDDETL 0x00580370 */
/* ADDRESS: GOLDDE 0x00592230 */
void d2_RunUpgradeTechTreeHud(int a)
{
	while (main_RunFrameLoop(d2_RunUpgradeTechTreeHud, 0x67fff)) {
		if (sv_ClickedObjekt != 0 && strcmpi("UPGRADE", sv_ClickedObjekt) == 0) {
			d2_RunTechTreeDialog((char*) a, 0x2c);
		}
	}
}

/* ADDRESS: GOLDDETL 0x005803d0 */
/* ADDRESS: GOLDDE 0x00592290 */
void d2_RunWorkshopBookHud(int a)
{
	int x;
	int y;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWorkshopBookHud, 0x67fff) != 0) {
		x = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
		y = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenMeisterbriefDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_ShowPersonalbuch(a, "ob_PERSONALBUCH");
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00580460 */
/* ADDRESS: GOLDDE 0x00592320 */
void d2_RunWacheInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWacheInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("ob_SOELDNERBUCH", (int) txt_TextEntries[138], 0xc);
			y = RegisterStatusText("ub_STAENDER_WAFFEN", (int) txt_TextEntries[8062], 0xd);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_RunSoeldnerbuchDialog(a, "ob_SOELDNERBUCH");
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunEquipmentDialog(a);
			}
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void gm_FormatProductionTree(char* node, int depth)
{
	char buf[0x200];
	char* c;

	if (node != 0) {
		memset(buf, ' ', sizeof(buf));
		sprintf(
			buf + depth * 2,
			"%s (%li)",
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) node]) + 1,
			*(int*) (node + 0xe)
		);
		for (c = *(char**) (node + 0x14); c != 0; c = *(char**) (c + 0x3f)) {
			gm_FormatProductionTree(c, depth + 1);
		}
	}
}

#endif
#define PANEL_ROW(row) (((PanelRow59b*) d2_ProductionPanels)[(row)])
#define PANEL_PROTO(row) (((OBJECT_PROTOTYPE*) g_item_def_table)[PANEL_ROW(row).product_id])
#if defined(REBREW_GOLD)
#define D2_CTL_FONT(item) (((D2_CONTROL_GOLD*) d2_Controls)[(item)].font)
#endif
#if defined(REBREW_GOLD)
#define D2_CENTER_DLG d2_CenterDialogWindows
#endif
#if defined(REBREW_GOLD)
#define D2_INIT_PBAR d2_InitPlayerBar
#endif
#if defined(REBREW_GOLD)
#define D2_DRAW_FRAME d2_DrawPanelFrame
#endif
#if defined(REBREW_GOLD)
#define D2_DESTROY_FORM d2_DestroyForm
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_FONT(item) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(item)].font)))
#endif
#define d2_InitPlayerBar ((void (*)(int, int)) d2_InitPlayerBar)
/* ADDRESS: GOLD 0x005924a0 */
/* ADDRESS: GOLDTL 0x0059b260 */
/* ADDRESS: GOLDDETL 0x00580500 */
/* ADDRESS: GOLDDE 0x005923c0 */
int d2_ShowProductionDialog(char* building)
{
	Msg59b msg;
	char buf[4];
	char* e;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	int i;
	int panel_count;
	int has_selected_worker;
	int n;
	int k;
	int form_id;
	char* p2;
	OBJECT_INSTANCE* p1;
	char* p3;
	char* p;
	char* q;
	int v;

	if (d2_CheckOwnerBlocked((int) building) != 0) {
		return 0;
	}
	form_id = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, (char*) PRODUCTION_FORM_PATH);
	D2_CENTER_DLG(form_id);
	D2_INIT_PBAR((int) building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xc7));
	d2_ResetBuildingUiSlots();
	d2_ProductionPanels[0].product_id = 0;
	panel_count = 1;
	d2_SetForm(form_id, 0);
	D2_WIN_MARGIN(d2_CurrentWindowId, 0) = 0xe;
	D2_WIN_MARGIN(d2_CurrentWindowId, 1) = 0xe;
	D2_WIN_MARGIN(d2_CurrentWindowId, 2) = 0xe;
	D2_WIN_MARGIN(d2_CurrentWindowId, 3) = 0xe;
	D2_DRAW_FRAME(d2_CurrentWindowId, 0x70b, 0x742);
	D2_WINDOW_SCROLLBAR(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 2),
		0x78,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	D2_CTL_FONT(count_label_id) = 0x54;
	d2_SetOverlayAnimation(0, 0);
	do {
		d2_SetForm(form_id, 2);
		p1 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (p1 == 0) {
			return 0;
		}
		p2 = gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (p2 == 0) {
			return 0;
		}
		p3 = gm_QueryEntities(*(int*) (building + 0x5d), 1, 0, 0xfe);
		if (p3 == 0) {
			return 0;
		}
		if (d2_DialogButtonAction != -1) {
			if (he_ActivePromptActorId == form_id) {
				has_selected_worker = 0;
				q = (char*) PROD_WORKER_SELECTED;
				do {
					if ((int) q >= (int) PROD_WORKER_SELECTED_END) {
						break;
					}
					if (*(int*) (q - 0x10) == 0xffff) {
						break;
					}
					if (*(int*) q != 0) {
						has_selected_worker = 1;
					}
					q += 0x28;
				} while (has_selected_worker == 0);
				i = 0;
				if (panel_count > 0) {
					do {
						e = (char*) &d2_ProductionPanels[i];
						if (d2_CurrentElementId == d2_ProductionPanels[i].element_ids[2]) {
							if (has_selected_worker == 0) {
								q = (char*) PROD_WORKER_IDS;
								do {
									n = *(int*) q;
									if (n == 0xffff) {
										break;
									}
									if (i == 0) {
										p = *(char**) ((char*) gm_EntitySlotTable + n * 540 + 0x17c);
										if (p != 0 && *p == 9 && *(int*) (p + 0x10) == *(int*) (building + 1)) {
											*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 0;
										}
									}
									else {
										p = *(char**) ((char*) gm_EntitySlotTable + n * 540 + 0x17c);
										if (p != 0 && *p == 8 && *(int*) (p + 0x10) == *(int*) (building + 1) &&
											*(unsigned short*) (p + 0xac) == *(int*) e) {
											*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 1;
										}
									}
									q += 0x28;
								} while ((int) q < (int) PROD_WORKER_END);
							}
							else {
								if (i == 0) {
									d3snd_PlayWorkerOrderVoice();
									p = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (building + 1));
									if (p == 0) {
										memset(&msg, 0, 0xf8);
										msg.type = 9;
										msg.f08 = ((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned) gm_LocalPlayerSlot]
													  .entity_id;
										msg.f0c = *(int*) (building + 1);
										msg.f10 = 0;
										msg.f14 = 0;
										msg.timestamp.a = gm_GameTime.a;
										msg.timestamp.b = (*(int*) &gm_GameTimeHour);
										msg.timestamp.c = gm_GameTimeSliceDword;
										msg.timestamp.d = (unsigned short) gm_GameTimeTailWord;
										msg.f36 = 1;
										msg.f58 = *(int*) (building + 1);
										msg.f5c = p1->entity_id.s32;
										msg.f60 = ((OBJECT_INSTANCE*) p3)->entity_id.s32;
										k = cm_SendCopyEntityData((char*) &msg);
										e = (char*) cm_GetCommandStatus(k);
										while (e == 0) {
											main_RunFrameLoop(0, 0x20007);
											e = (char*) cm_GetCommandStatus(k);
										}
										p = cm_GetCommandResult(k);
									}
								}
								else {
									d3snd_PlayWorkerOrderVoice();
									p = he_StartHandlungSearch(2, 0, 8, 3, *(int*) (building + 1));
									while (p != 0) {
										if (*(unsigned short*) (p + 0xac) == *(int*) e) {
											break;
										}
										p = he_fn_Handlung();
									}
									if (p == 0) {
										memset(&msg, 0, 0xf8);
										msg.type = 8;
										msg.f08 = ((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned) gm_LocalPlayerSlot]
													  .entity_id;
										msg.f0c = *(int*) (building + 1);
										msg.f10 = 0;
										msg.f14 = 0;
										msg.timestamp.a = gm_GameTime.a;
										msg.timestamp.b = (*(int*) &gm_GameTimeHour);
										msg.timestamp.c = gm_GameTimeSliceDword;
										msg.timestamp.d = (unsigned short) gm_GameTimeTailWord;
										msg.f36 = 1;
										*(unsigned short*) &msg.f58 = *(int*) e;
										msg.f5c = *(int*) (building + 1);
										msg.f60 = ((OBJECT_INSTANCE*) p3)->entity_id.s32;
										k = cm_SendCopyEntityData((char*) &msg);
										e = (char*) cm_GetCommandStatus(k);
										while (e == 0) {
											main_RunFrameLoop(0, 0x20007);
											e = (char*) cm_GetCommandStatus(k);
										}
										p = cm_GetCommandResult(k);
									}
								}
								if (p != 0) {
									q = (char*) PROD_WORKER_IDS;
									do {
										n = *(int*) q;
										if (n == 0xffff) {
											break;
										}
										if (*(int*) (q + 0x10) != 0) {
											((void (*)(char*, char*, int, char*))
												 he_AssignActionSlot)(building, sv_SelectedBuilding, n, p);
											*(unsigned char*) ((char*) gm_EntitySlotTable + *(int*) q * 540 + 0x188) =
												0;
										}
										q += 0x28;
									} while ((int) q < (int) PROD_WORKER_END);
									if (*(int*) (p + 0x70) == 0) {
										*(int*) (p + 0x70) = 1;
									}
								}
							}
						}
						i++;
					} while (i < panel_count);
				}
			}
		}
		if (io_RightButtonReleased != 0) {
			has_selected_worker = 0;
			q = (char*) PROD_WORKER_SELECTED;
			while (has_selected_worker == 0) {
				if ((int) q >= (int) PROD_WORKER_SELECTED_END) {
					break;
				}
				if (*(int*) (q - 0x10) == 0xffff) {
					break;
				}
				if (*(int*) q != 0) {
					has_selected_worker = 1;
				}
				q += 0x28;
			}
			if (has_selected_worker != 0) {
				q = (char*) PROD_WORKER_IDS;
				do {
					n = *(int*) q;
					if (n == 0xffff) {
						break;
					}
					*(unsigned char*) ((char*) gm_EntitySlotTable + n * 540 + 0x188) = 0;
					q += 0x28;
				} while ((int) q < (int) PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		e = gm_QueryEntities(p1->children, 1, 4, 0x17);
		if (e != 0) {
			p = (char*) &d2_ProductionPanels[panel_count];
			do {
				if (1 < *(int*) (e + 0xe)) {
					v = 1;
					n = 1;
					do {
						if (n >= panel_count) {
							break;
						}
						i = *(unsigned short*) e;
						if (d2_ProductionPanels[n].product_id == i) {
							v = 0;
						}
						n++;
					} while (v != 0);
					if (v != 0 && (int) p < (int) &d2_ProductionPanels[16]) {
						panel_count++;
						*(int*) p = *(unsigned short*) e;
						p += 0x58;
					}
				}
				e = gm_NextEntityQueryMatch();
			} while (e != 0);
		}
		for (n = 1; n < panel_count; n++) {
			PANEL_ROW(n).producible = 0x7fffffff;
			for (k = 0; k < 4; k++) {
				PANEL_ROW(n).ingredient_ids[k] = PANEL_PROTO(n).ingredient_ids[k];
				PANEL_ROW(n).ingredient_amounts[k] = PANEL_PROTO(n).ingredient_amounts[k];
				if (PANEL_ROW(n).ingredient_ids[k] != 0) {
					e = gm_QueryEntities(((OBJECT_INSTANCE*) p2)->children, 1, 0, PANEL_ROW(n).ingredient_ids[k]);
					if (e == 0) {
						PANEL_ROW(n).producible = 0;
					}
					else {
						PANEL_ROW(n).producible =
							(PANEL_ROW(n).producible < gm_GetMsgField(p2, e) / PANEL_PROTO(n).ingredient_amounts[k])
								? PANEL_ROW(n).producible
								: gm_GetMsgField(p2, e) / PANEL_PROTO(n).ingredient_amounts[k];
					}
				}
			}
			PANEL_ROW(n).producible = PANEL_PROTO(n).value_036 * PANEL_ROW(n).producible;
			e = gm_QueryEntities(((OBJECT_INSTANCE*) p2)->children, 1, 0, PANEL_ROW(n).product_id);
			if (e != 0) {
				PANEL_ROW(n).stock = gm_GetMsgField(p2, e);
			}
			else {
				PANEL_ROW(n).stock = 0;
			}
		}
		itoa(panel_count - 1, buf, 10);
		d2_SetLabelText(count_label_id, buf);
		d2_UpdateProduktionPanels(form_id, 2, panel_count, p3);
		d2_SyncWareProduktionSlotGrid(building, p2);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, (int) building);
	} while (main_RunFrameLoop(d2_RunProduktionDialog, 0x677c7) != 0);
	D2_DESTROY_FORM(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}
#undef d2_InitPlayerBar
#if !defined(REBREW_GOLD)
#undef D2_CTL_FONT
#endif
#if defined(REBREW_GOLD)
#undef D2_DESTROY_FORM
#endif
#if defined(REBREW_GOLD)
#undef D2_DRAW_FRAME
#endif
#if defined(REBREW_GOLD)
#undef D2_INIT_PBAR
#endif
#if defined(REBREW_GOLD)
#undef D2_CENTER_DLG
#endif
#if defined(REBREW_GOLD)
#undef D2_CTL_FONT
#endif
#undef PANEL_PROTO
#undef PANEL_ROW

#if defined(REBREW_GOLDDETL)
#define ADDR_10162E8 ((int) d2_Windows + D2_WINDOW_MARGINS)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162EC ((int) d2_Windows + D2_WINDOW_MARGINS + 4)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162F0 ((int) d2_Windows + D2_WINDOW_MARGINS + 8)
#endif
#if defined(REBREW_GOLDDETL)
#define ADDR_10162F4 ((int) d2_Windows + D2_WINDOW_MARGINS + 12)
#endif
#if !defined(REBREW_GOLDDETL)
#define ADDR_10162E8 ((int) d2_Windows + D2_WINDOW_MARGINS)
#endif
#if !defined(REBREW_GOLDDETL)
#define ADDR_10162EC ((int) d2_Windows + D2_WINDOW_MARGINS + 4)
#endif
#if !defined(REBREW_GOLDDETL)
#define ADDR_10162F0 ((int) d2_Windows + D2_WINDOW_MARGINS + 8)
#endif
#if !defined(REBREW_GOLDDETL)
#define ADDR_10162F4 ((int) d2_Windows + D2_WINDOW_MARGINS + 12)
#endif
#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
/* ADDRESS: GOLDTL 0x0059ba40 */
/* ADDRESS: GOLD 0x00592c70 */
/* ADDRESS: GOLDDE 0x00592b90 */
/* ADDRESS: GOLDDETL 0x00580ce0 */
int d2_RunProductionTradeDialog(char* building)
{
	PRODUCTION_TRADE_REQUEST req;
	int count_label_id;
	int up_button_id;
	int t;
	char buf[4];
	int down_button_id;
	int q;
	int form_id;
	int r;
	int has_selected_worker;
	int panel_count;
	int found;
	int i;
	int k;
	int m;
	int* p;
	int* acc;
	char* row;

	if (d2_CheckOwnerBlocked((int) building)) {
		return 0;
	}
	form_id = ((int (*)(D2_COORD, D2_COORD, char*)) d2_LoadForm)(0, 0, "Handel\\Handel_PRODUKTION");
	d2_CenterDialogWindows(form_id);
	d2_InitPlayerBar(building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xca));
	d2_ResetBuildingUiSlots();
	panel_count = 0;
	d2_SetForm(form_id, 0);
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162E8) = 0xe;
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162EC) = 0xe;
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162F0) = 0xe;
	*(int*) (d2_CurrentWindowId * D2_WINDOW_SIZE + ADDR_10162F4) = 0xe;
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x742);
	D2_WINDOW_SCROLLBAR(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 2),
		0x78,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	((D2_GUI_CONTROL*) d2_Controls)[count_label_id].font = 0x54;
	do {
		d2_SetForm(form_id, 2);
		t = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!t) {
			return 0;
		}
		q = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 1, 0, 0xfe);
		if (!q) {
			return 0;
		}
		r = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!r) {
			return 0;
		}
		if ((d2_DialogButtonAction != -1) && (he_ActivePromptActorId == form_id)) {
			has_selected_worker = 0;
			p = (int*) PROD_WORKER_SELECTED;
			do {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
				p += 10;
			} while (!has_selected_worker);
			if (panel_count > 0) {
				for (k = 0; k < panel_count; k++) {
					if (d2_CurrentElementId == d2_ProductionPanels[k].element_ids[2]) {
						if (!has_selected_worker) {
							p = (int*) PROD_WORKER_IDS;
							do {
								if (*p == 0xffff) {
									break;
								}
								row = *(char**) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].assigned_action;
								if (row && (*row == 3) && (*(int*) (row + 0x10) == *(int*) (building + 1)) &&
									(*(unsigned short*) (row + 0xac) ==
									 (unsigned int) d2_ProductionPanels[k].product_id)) {
									*(char*) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].selected = 1;
								}
								p += 10;
							} while ((int) p < PROD_WORKER_END);
						}
						else {
							d3snd_PlayWorkerOrderVoice();
							found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (building + 1));
							while (found) {
								if (*(unsigned short*) (found + 0xac) ==
									(unsigned int) d2_ProductionPanels[k].product_id) {
									goto located;
								}
								found = he_fn_Handlung();
							}
							memset(&req, 0, sizeof(req));
							req.flag4 = 3;
							req.f16 = 0;
							req.f20 = 0;
							req.flag36 = 1;
							req.owner_entity_id = *(unsigned int*) &(
													   (ENTITY_RECORD*) PROD_ENTITY_BASE
							)[*(unsigned short*) (building + 0x27)]
													   .entity_id;
							req.building_entity_id = *(unsigned int*) (building + 1);
							req.game_time = (*(int*) &gm_GameTime);
							req.game_time_hour = (*(int*) &gm_GameTimeHour);
							req.game_time_slice_dword = gm_GameTimeSliceDword;
							req.game_time_tail_word = gm_GameTimeTailWord;
							req.id = (unsigned short) d2_ProductionPanels[k].product_id;
							req.building_entity_id_copy = req.building_entity_id;
							req.craft_slot_entity_id = ((OBJECT_INSTANCE*) r)->entity_id.u32;
							req.store_slot_entity_id = ((OBJECT_INSTANCE*) q)->entity_id.u32;
							m = cm_SendCopyEntityData(&req);
							while (!cm_GetCommandStatus(m)) {
								main_RunFrameLoop(0, 0x20007);
							}
							found = cm_GetCommandResult(m);
						located:
							p = (int*) PROD_WORKER_IDS;
							do {
								if (*p == 0xffff) {
									break;
								}
								if (p[4]) {
									((void (*)(char*, int, int, int))
										 he_AssignActionSlot)(building, ((int) sv_SelectedBuilding), *p, found);
									*(char*) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].selected = 0;
								}
								p += 10;
							} while ((int) p < PROD_WORKER_END);
							if (!*(int*) (found + 0x70)) {
								*(int*) (found + 0x70) = 1;
							}
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			has_selected_worker = 0;
			for (p = (int*) PROD_WORKER_SELECTED; !has_selected_worker; p += 10) {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
			}
			if (has_selected_worker) {
				p = (int*) PROD_WORKER_IDS;
				do {
					if (*p == 0xffff) {
						break;
					}
					*(char*) &((ENTITY_RECORD_VIEW*) PROD_ENTITY_BASE)[*p].selected = 0;
					p += 10;
				} while ((int) p < PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		m = gm_QueryEntities(*(unsigned int*) (t + 0x14), 1, 4, 0x17);
		if (m) {
			acc = &d2_ProductionPanels[panel_count].product_id;
			do {
				if (*(int*) (m + 0xe) > 1) {
					found = 1;
					i = 0;
					p = &d2_ProductionPanels[0].product_id;
					while (1) {
						if (i >= panel_count) {
							break;
						}
						k = *(unsigned short*) m;
						if (*(unsigned int*) p == k) {
							found = 0;
						}
						i++;
						p += 0x16;
						if (!found) {
							break;
						}
					}
					if (found) {
						if ((int) acc < (int) &d2_ProductionPanels[16]) {
							panel_count++;
							*acc = *(unsigned short*) m;
							acc += 0x16;
						}
					}
				}
				m = (int) gm_NextEntityQueryMatch();
			} while (m);
		}
		if (panel_count > 0) {
			for (i = 0; i < panel_count; i++) {
				m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, d2_ProductionPanels[i].product_id);
				if (m) {
					d2_ProductionPanels[i].x50 = *(int*) (m + 0xe);
				}
				else {
					d2_ProductionPanels[i].x50 = 0;
				}
				m = gm_QueryEntities(*(unsigned int*) (r + 0x14), 1, 0, d2_ProductionPanels[i].product_id);
				if (m) {
					d2_ProductionPanels[i].x54 = gm_GetMsgField(r, m);
				}
				else {
					d2_ProductionPanels[i].x54 = 0;
				}
				memset(
					d2_ProductionPanels[i].ingredient_item_ids,
					0,
					sizeof(d2_ProductionPanels[i].ingredient_item_ids)
				);
			}
		}
		itoa(panel_count, buf, 10);
		d2_SetLabelText(count_label_id, buf);
		d2_RenderProduktionStockRows(form_id, 2, panel_count, r, 1);
		d2_SyncWareProduktionSlotGrid(building, r);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, building);
	} while (main_RunFrameLoop((int) d2_RunProductionTradeDialog, 0x677c7));
	d2_DestroyForm(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif
#if !defined(REBREW_GOLDDETL)
#undef ADDR_10162F4
#endif
#if !defined(REBREW_GOLDDETL)
#undef ADDR_10162F0
#endif
#if !defined(REBREW_GOLDDETL)
#undef ADDR_10162EC
#endif
#if !defined(REBREW_GOLDDETL)
#undef ADDR_10162E8
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162F4
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162F0
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162EC
#endif
#if defined(REBREW_GOLDDETL)
#undef ADDR_10162E8
#endif

/* ADDRESS: GOLDTL 0x0059c000 */
/* ADDRESS: GOLD 0x00593230 */
/* ADDRESS: GOLDDE 0x00593150 */
/* ADDRESS: GOLDDETL 0x005812a0 */
int d2_RunMetalProduktionDialog(char* building)
{
	Req_59c000 req;
	int up_button_id;
	int down_button_id;
	int count_label_id;
	char count_text[4];
	int form_id;
	int t;
	int found;
#if !defined(REBREW_GOLD)
	int i;
#endif
	int k;
	int j;
	int m;
	int* existing_panel;
	int* action_product_row;
	int has_selected_worker;
#if defined(REBREW_GOLD)
	int i;
#endif
	int panel_count;
	int q;
	int sel;
	int* p;
	int* ep;
	int* acc;
	char* row;

	if (d2_CheckOwnerBlocked((int) building)) {
		return 0;
	}
	form_id = ((int (*)(D2_COORD, D2_COORD, char*)) d2_LoadForm)(0, 0, "Handel\\Handel_PRODUKTION");
	d2_CenterDialogWindows(form_id);
	d2_InitPlayerBar(building, 0);
	d2_SetForm(form_id, 3);
	io_AppendText((char*) (0xcb));
	d2_ResetBuildingUiSlots();
	panel_count = 0;
	d2_SetForm(form_id, 0);
#if defined(REBREW_GOLD)
	g_f8f4b0[d2_CurrentWindowId][2] = 0xe;
	g_f8f4b0[d2_CurrentWindowId][3] = 0xe;
	g_f8f4b0[d2_CurrentWindowId][4] = 0xe;
	g_f8f4b0[d2_CurrentWindowId][5] = 0xe;
#else
	g_10162e0[d2_CurrentWindowId][2] = 0xe;
	g_10162e0[d2_CurrentWindowId][3] = 0xe;
	g_10162e0[d2_CurrentWindowId][4] = 0xe;
	g_10162e0[d2_CurrentWindowId][5] = 0xe;
#endif
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x742);
	D2_WINDOW_SCROLLBAR(
		0x270,
		0x15e,
		d2_CurrentWindowId,
		D2_GET_FORM_WINDOW(form_id, 2),
		0x78,
		&down_button_id,
		&up_button_id,
		&count_label_id
	);
	((D2_GUI_CONTROL*) (d2_Controls))[count_label_id].font = 0x54;
	do {
		d2_SetForm(form_id, 2);
		t = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0xff);
		if (!t) {
			return 0;
		}
		q = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 2, 6, 0, 0x2a);
		if (!q) {
			return 0;
		}
		if ((d2_DialogButtonAction != -1) && (he_ActivePromptActorId == form_id)) {
			has_selected_worker = 0;
			p = (int*) PROD_WORKER_SELECTED;
			do {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
				p += 10;
			} while (!has_selected_worker);
			for (k = 0; k < panel_count; k++) {
				if (d2_CurrentElementId == d2_ProductionPanels[k].element_ids[2]) {
					if (has_selected_worker == 0) {
						p = (int*) PROD_WORKER_IDS;
						do {
							if (*p == 0xffff) {
								break;
							}
#if defined(REBREW_GOLD)
							row = *(char**) (g_770cfc + *p * 0x21c);
#else
							row = *(char**) (g_7f4e1c + *p * 0x21c);
#endif
							if (row && (*row == 4) && (*(int*) (row + 0x10) == *(int*) (building + 1)) &&
								(*(unsigned short*) (row + 0xac) == d2_ProductionPanels[k].product_id)) {
#if defined(REBREW_GOLD)
								g_770d08[*p * 0x21c] = 1;
#else
								g_7f4e28[*p * 0x21c] = 1;
#endif
							}
							p += 10;
						} while ((int) p < PROD_WORKER_END);
					}
					else {
						found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (building + 1));
						ep = &d2_WareProdSlots[k].x0;
						while (found) {
							if (*(unsigned short*) (found + 0xac) == *ep) {
								goto located;
							}
							found = he_fn_Handlung();
						}
						d3snd_PlayWorkerOrderVoice();
						memset(&req, 0, sizeof(req));
						req.flag4 = 4;
						if (*(unsigned short*) (building + 0x27) != 0xffff) {
							req.f8 =
								*(unsigned int*) (*(unsigned short*) (building + 0x27) * 0x21c + PROD_ENTITY_ID_BASE);
						}
						else {
							req.f8 = *(unsigned int*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + PROD_ENTITY_ID_BASE);
						}
						m = *(unsigned int*) (building + 1);
#if defined(REBREW_GOLD)
						req.f12 = m;
						req.f16 = 0;
						req.f20 = 0;
#endif
						req.game_time = (*(int*) &gm_GameTime);
						req.game_time_hour = (*(int*) &gm_GameTimeHour);
						req.game_time_slice_dword = gm_GameTimeSliceDword;
						req.game_time_tail_word = gm_GameTimeTailWord;
						req.id = d2_ProductionPanels[k].product_id;
#if !defined(REBREW_GOLD)
						req.f12 = m;
						req.f16 = 0;
						req.f20 = 0;
#endif
						req.flag36 = 1;
						req.neg5c = -1;
						req.f68 = m;
						req.f6c = ((OBJECT_INSTANCE*) q)->entity_id.u32;
						m = cm_SendCopyEntityData(&req);
						while (!cm_GetCommandStatus(m)) {
							main_RunFrameLoop(0, 0x20007);
						}
						found = cm_GetCommandResult(m);
					located:
						p = (int*) PROD_WORKER_IDS;
						do {
							if (*p == 0xffff) {
								break;
							}
							if (p[4]) {
								j = ((int) sv_SelectedBuilding);
								if (!j) {
									j = gm_QueryEntities(*(unsigned int*) (building + 0x5d), 1, 0, 0xfd);
								}
								((void (*)(char*, int, int, int)) he_AssignActionSlot)(building, j, *p, found);
								*(char*) (*p * 0x21c + PROD_ENTITY_SELECTED_BASE) = 0;
							}
							p += 10;
						} while ((int) p < PROD_WORKER_END);
						if (!*(int*) (found + 0x70)) {
							*(int*) (found + 0x70) = 1;
						}
					}
				}
				for (j = 0; j < 4; j++) {
					if (d2_CurrentElementId == d2_ProductionPanels[k].ingredient_image_ids[j]) {
						if (d2_ProductionPanels[k].element_ids[0] == j) {
							d2_ProduktionCategoryFilter = 0;
						}
						else {
							d2_ProduktionCategoryFilter = d2_ProductionPanels[k].ingredient_item_ids[j];
						}
					}
				}
			}
		}
		if (io_RightButtonReleased) {
			has_selected_worker = 0;
			p = (int*) PROD_WORKER_SELECTED;
			while (1) {
				if ((int) p >= PROD_WORKER_SELECTED_END) {
					break;
				}
				if (p[-4] == 0xffff) {
					break;
				}
				if (*p) {
					has_selected_worker = 1;
				}
				p += 10;
				if (has_selected_worker) {
					break;
				}
			}
			if (has_selected_worker) {
				p = (int*) PROD_WORKER_IDS;
				do {
					if (*p == 0xffff) {
						break;
					}
					*(char*) (*p * 0x21c + PROD_ENTITY_SELECTED_BASE) = 0;
					p += 10;
				} while ((int) p < PROD_WORKER_END);
			}
			else {
				d2_DialogCloseRequested = 1;
				d3_EndCameraAndUiMode();
			}
		}
		gm_CollectTradeItemsByKind(building);
		for (i = 0; panel_count < 0x10 && i < (int) gm_CollectedTradeItemCount; i++) {
			row = (((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[gm_CollectedTradeItemIds[i]]));
			if (*row != 0x17) {
				found = 1;
				for (j = 0; found && j < 4; j++) {
					if (((OBJECT_PROTOTYPE*) row)->ingredient_ids[j]) {
						m = gm_QueryEntities(
							*(unsigned int*) (t + 0x14),
							1,
							0,
							((OBJECT_PROTOTYPE*) row)->ingredient_ids[j]
						);
						if (!m || (*(int*) (m + 0xe) != 2 && *building != 0x1e)) {
							found = 0;
						}
					}
				}
				if (found) {
					found = 1;
					for (m = 0; found && m < panel_count; m++) {
						if (d2_ProductionPanels[m].product_id == gm_CollectedTradeItemIds[i]) {
							found = 0;
						}
					}
					if (found && panel_count < 0x10) {
						d2_ProductionPanels[panel_count++].product_id = gm_CollectedTradeItemIds[i];
					}
				}
			}
		}
		for (k = 0; k < panel_count; k++) {
			d2_ProductionPanels[k].x50 = 0x7fffffff;
			for (j = 0; j < 4; j++) {
				d2_ProductionPanels[k].ingredient_item_ids[j] =
					((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[k].product_id].ingredient_ids[j];
				d2_ProductionPanels[k].ingredient_quantities[j] =
					((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[k].product_id].ingredient_amounts[j];
				if (d2_ProductionPanels[k].ingredient_item_ids[j]) {
					m = gm_QueryEntities(
						*(unsigned int*) (q + 0x14),
						1,
						0,
						d2_ProductionPanels[k].ingredient_item_ids[j]
					);
					if (m == 0) {
						d2_ProductionPanels[k].x50 = 0;
					}
					else {
						d2_ProductionPanels[k].x50 =
							(d2_ProductionPanels[k].x50 <
							 gm_GetMsgField(q, m) / d2_ProductionPanels[k].ingredient_quantities[j])
								? d2_ProductionPanels[k].x50
								: gm_GetMsgField(q, m) / d2_ProductionPanels[k].ingredient_quantities[j];
					}
				}
			}
			d2_ProductionPanels[k].x50 =
				((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[k].product_id].value_036 *
				d2_ProductionPanels[k].x50;
			m = gm_QueryEntities(*(unsigned int*) (q + 0x14), 1, 0, d2_ProductionPanels[k].product_id);
			if (m) {
				d2_ProductionPanels[k].x54 = gm_GetMsgField(q, m);
			}
			else {
				d2_ProductionPanels[k].x54 = 0;
			}
		}
		itoa(panel_count, count_text, 10);
		d2_SetLabelText(count_label_id, count_text);
		d2_RenderProduktionStockRows(form_id, 2, panel_count, q, 2);
		d2_SyncWareProduktionSlotGrid(building, (char*) q);
		d2_RefreshWorkshopInventoryGrids(form_id, 1, 0, building);
	} while (main_RunFrameLoop(FRAME_TOKEN, 0x677c7));
	d2_DestroyForm(form_id);
	d2_RestoreHudAfterDialog();
	return 0;
}

/* ADDRESS: GOLDDETL 0x00581a00 */
/* ADDRESS: GOLDDE 0x005938c0 */
void d2_RunMineInteriorHud(int a)
{
	int x;
	int y;

	x = 0;
	y = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunMineInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("contact_SUCHEN_ERZ", (int) txt_TextEntries[8132], 0x16);
			y = RegisterStatusText("contact_ABBAUEN", (int) txt_TextEntries[8122], 0xa);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowProductionDialog((char*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunProductionTradeDialog(a);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00581aa0 */
/* ADDRESS: GOLDDE 0x00593960 */
void d2_RunSchmiedeInteriorHud(char* e)
{
	int d;
	int g;
	int f;
	int a;
	int b;
	int c;

	a = 0;
	c = 0;
	b = 0;
	d = 0;
	f = 0;
	g = 0;
	d2_DispatchTutorialInput(0x1b, (int) e, 0, 0);
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSchmiedeInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			a = RegisterStatusText("contact_PRODUKTION_METALL", (int) txt_TextEntries[8054], 0x13);
			b = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			c = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			d = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0x16);
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x35) != 0) {
				f = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0x17);
			}
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x34) != 0) {
				g = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0x17);
			}
		}
		d3_UpdateBuildingInteriorState();
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == b) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == c) {
				d2_ShowLagerOptions(e, 0);
			}
			else if (sv_ClickedObjekt == a) {
				d2_RunMetalProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == d) {
				d2_RunGelageDialog(e);
			}
			else if (sv_ClickedObjekt == g || sv_ClickedObjekt == f) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
	}
	d2_DispatchTutorialInput(0x1c, (int) e, 0, 0);
}

/* ADDRESS: GOLDDETL 0x00581c40 */
/* ADDRESS: GOLDDE 0x00593b00 */
void d2_RunHolzfaellerInteriorHud(char* e)
{
	int zs;
	int sp;
	int x;
	int lager;
	int holz;
	int gelage;
	int transport;

	lager = 0;
	transport = 0;
	holz = 0;
	gelage = 0;
	sp = 0;
	zs = 0;
	d2_ClearStatusTextSlots();
	x = *(int*) (e + 0x71);
	while (main_RunFrameLoop((void*) d2_RunHolzfaellerInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			holz = RegisterStatusText("contact_PRODUKTION_HOLZ", (int) txt_TextEntries[8154], 0x13);
			gelage = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0x16);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			zs = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0xc);
			sp = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0xc);
		}
		d3_UpdateBuildingInteriorState();
		d2_HandleErnten(e, x);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == holz) {
				d2_RunMetalProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == gelage) {
				d2_RunGelageDialog(e);
			}
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			else if (sv_ClickedObjekt == zs) {
				d2_RunWorkerTrainingDialog(e);
			}
			else if (sv_ClickedObjekt == sp) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_InfoPanelPlantingBtnId) {
			ob_HandleBepflanzung(e);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00581de0 */
/* ADDRESS: GOLDDE 0x00593ca0 */
void d2_RunSteinbruchInteriorHud(char* e)
{
	int gelage;
	int transport;
	int prod;
	int zs;
	int sp;
	int lager;
	int abbau;
	int suchen;

	lager = 0;
	prod = 0;
	suchen = 0;
	transport = 0;
	abbau = 0;
	gelage = 0;
	sp = 0;
	zs = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSteinbruchInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			abbau = RegisterStatusText("contact_ABBAU", (int) txt_TextEntries[8122], 0xa);
			suchen = RegisterStatusText("contact_SUCHEN_STEIN", (int) txt_TextEntries[8134], 0x16);
			prod = RegisterStatusText("contact_PRODUKTION", (int) txt_TextEntries[8054], 0x13);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			gelage = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0x16);
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x35) != 0) {
				sp = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0x17);
			}
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x34) != 0) {
				zs = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0x17);
			}
		}
		d3_UpdateBuildingInteriorState();
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == gelage) {
				d2_RunGelageDialog(e);
			}
			else if (sv_ClickedObjekt == abbau) {
				d2_RunProductionTradeDialog(e);
			}
			else if (sv_ClickedObjekt == suchen) {
				d2_ShowProductionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunMetalProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == zs || sv_ClickedObjekt == sp) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00581fc0 */
/* ADDRESS: GOLDDE 0x00593e80 */
void d2_RunGildeInfoHud(int a)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunGildeInfoHud, 0x67fff) != 0) {
		z = RegisterStatusText("contact_INFORMATION", (int) txt_TextEntries[TXT_DIEBESGILDE_INFO], 0xc);
		x = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
		y = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenMeisterbriefDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_ShowPersonalbuch(a, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == z) {
				d2_RunDiebesgildeInfoDialog((char*) a);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00582080 */
/* ADDRESS: GOLDDE 0x00593f40 */
int d2_ConfirmUeberfall(char* name)
{
	int btn2;
	int dlg;
	int btn1;
	Packet pkt;
	int r;
	int s;
	char* p;
	int* q;
	int i;

	r = 0;
	if (name == 0) {
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\diebesgilde_einbruch");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a95));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (p = ((char* (*)(int, int, int, int, int, int, int) ) he_StartHandlungSearch)(
						 3,
						 0,
						 0x48,
						 2,
						 *(unsigned short*) (((char*) d2_InteriorBuilding) + 0x27),
						 3,
						 *(int*) (((char*) d2_InteriorBuilding) + 1)
					 );
					 p != 0;
					 p = he_fn_Handlung()) {
					if (strcmp(p + 0xac, name) == 0) {
						break;
					}
				}
				if (p == 0) {
					pkt.type = 0x48;
					pkt.x8 = (*&(
									(ENTITY_RECORD_VIEW*) gm_EntitySlotTable
					)[*(unsigned short*) (((char*) d2_InteriorBuilding) + 0x27)]
									.entity_id);
					pkt.xc = *(int*) (((char*) d2_InteriorBuilding) + 1);
					pkt.name = (*&gm_GameTime);
					pkt.x36 = 2;
					strcpy(pkt.str, name);
					for (i = 0; i < 8; i++) {
						pkt.ids[i] = -1;
					}
					d3snd_PlayWorkerOrderVoice();
					q = pkt.ids;
					for (i = 0; i < 32; i++) {
						if (((Player**) ch_ContextCharacters)[i] != 0 &&
							((Player**) ch_ContextCharacters)[i]->x188 != 0) {
							*q = ((Player**) ch_ContextCharacters)[i]->x4;
							q++;
						}
					}
					cm_SendCopyEntityData(&pkt);
				}
				sv_ClearObjectSelection();
				r = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmUeberfall, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* ADDRESS: GOLD 0x00594260 */
/* ADDRESS: GOLDDETL 0x005822c0 */
/* ADDRESS: GOLDDE 0x00594180 */
void d2_OpenUeberfallDialog(char* a)
{
	if (d2_CheckOwnerBlocked(a) == 0) {
#if defined(REBREW_GOLD)
		d2_InitPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6804], (void*) d2_ConfirmUeberfall, 0);
#else
		d2_InitPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6804], (void*) d2_ConfirmUeberfall, 0);
#endif
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}

/* ADDRESS: GOLD 0x005942a0 */
/* ADDRESS: GOLDTL 0x0059d060 */
/* ADDRESS: GOLDDETL 0x00582300 */
/* ADDRESS: GOLDDE 0x005941c0 */
int d2_RunTaschendiebstahlDialog(int unused, char* param)
{
	Packet_d2_RunTaschendiebstahlDialog pkt;
	char buf[0x400];
	int flag;
	int btn2;
	int btn1;
	int dlg;
	int dlg2;
	int count;
	int n;
	char* p;
	Player_d2_RunTaschendiebstahlDialog* player;
	Player_d2_RunTaschendiebstahlDialog* slot;

	flag = 0;
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\taschendiebstahl");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	n = io_AppendText((char*) (0x19ee), *(unsigned short*) (param + 0x27), param);
	btn1 = d2_GetWindowListItem(dlg, 1, n);
	btn2 = d2_GetWindowListItem(dlg, 1, n + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				dlg2 = ((int (*)(int, int, int, int, int, int, int)) he_StartHandlungSearch)(
					3,
					0,
					0x49,
					2,
					*(unsigned short*) (((char*) d2_InteriorBuilding) + 0x27),
					3,
					*(int*) (((char*) d2_InteriorBuilding) + 1)
				);
				while (dlg2 != 0) {
					if (((HE_ACTION_RECORD*) dlg2)->f_ac.s32 == *(int*) (param + 1)) {
						break;
					}
					dlg2 = he_fn_Handlung();
				}
				if (dlg2 == 0) {
					pkt.type = 0x49;
					slot = &(
						(Player_d2_RunTaschendiebstahlDialog*) gm_EntitySlotTable
					)[*(unsigned short*) (((char*) d2_InteriorBuilding) + 0x27)];
					pkt.x8 = slot->x4;
					pkt.xc = *(int*) (((char*) d2_InteriorBuilding) + 1);
					pkt.name = gm_GameTime;
					pkt.x36 = 1;
					pkt.x58 = *(int*) (param + 1);
					pkt.x5c = *(int*) (((char*) d2_InteriorBuilding) + 1);
					for (n = 0; n < 8; n++) {
						pkt.ids[n] = -1;
					}
					n = 0;
					for (p = (char*) &ch_ContextCharacters; (int) p < ((int) &ch_ContextCharacters + 0x80); p += 4) {
						if (n >= 6) {
							break;
						}
						player = *(Player_d2_RunTaschendiebstahlDialog**) p;
						if (player != 0 && player->x188 != 0) {
							pkt.ids[n] = player->x4;
							n++;
						}
					}
					if (n == 0) {
						d2_ShowModalMessageBox((int) txt_TextEntries[6729], 0);
					}
					else {
						flag = 1;
						cm_SendCopyEntityData(&pkt);
						d3snd_PlayWorkerOrderVoice();
						count = 0;
						for (p = (char*) &ch_ContextCharacters; (int) p < ((int) &ch_ContextCharacters + 0x80);
							 p += 4) {
							player = *(Player_d2_RunTaschendiebstahlDialog**) p;
							if (player != 0 && player->x188 != 0) {
								count++;
							}
						}
						if (count > 6) {
							io_FormatTextBuffer(buf, 0x19ef, 6);
							d2_ShowModalMessageBox((int) buf, 0);
						}
						d2_DialogCloseRequested = 2;
					}
				}
				else {
					flag = 1;
					d2_DialogCloseRequested = 2;
					for (p = (char*) &ch_ContextCharacters; (int) p < ((int) &ch_ContextCharacters + 0x80); p += 4) {
						player = *(Player_d2_RunTaschendiebstahlDialog**) p;
						if (player != 0 && player->x188 != 0) {
							((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, *(unsigned short*) player, dlg2);
						}
					}
				}
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (main_RunFrameLoop((void*) d2_RunTaschendiebstahlDialog, 0x677c7) == 0) {
			d2_DestroyForm(dlg);
			return flag;
		}
	} while (1);
}

/* ADDRESS: GOLDDETL 0x005825b0 */
/* ADDRESS: GOLDDE 0x00594470 */
void d2_SelectPickpocketTarget(int building)
{
	Req req;

	memset(&req, 0, sizeof(req));
	req.d = 0;
	req.size = 0x400;
	req.kind = 7;
	req.c = 0x93810;
	d2_InitPlayerBar(building, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6637], (void*) d2_RunTaschendiebstahlDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}

/* Oeffnet den Jahrmarkt-Dialog eines Objekts, bietet seine zwei Eintraege an
 * und schickt beim Anklicken das Nachrichtenpaket 0x62. */
/* ADDRESS: GOLDTL 0x0059d380 */
/* ADDRESS: GOLDDETL 0x00582620 */
/* ADDRESS: GOLDDE 0x005944e0 */
/* ADDRESS: GOLD 0x005945c0 */
int d2_RunRaeuberlagerTargetDialog(int unusedFlags, char* object)
{
	Msg_59d380 message;
	char buf[512];
	char* event;
	int i;
	int dlg;
	int text;
	int item1;
	int item2;
	int slot;

	if (object == 0) {
		return 0;
	}
	event = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x62);
	while (event != 0) {
		if (((HE_ACTION_RECORD*) event)->f_b0 == *(int*) (object + 1)) {
			io_FormatTextBuffer(buf, (char*) 0x1a91, *(unsigned short*) (object + 0x27), object);
			d2_ShowModalMessageBox(buf, 0);
			return 0;
		}
		event = he_fn_Handlung();
	}
	for (i = 0; i < 0x300; i++) {
		if ((char) ((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[12] != 0) {
			break;
		}
	}
	if (i >= 0x300) {
		d2_ShowModalMessageBox(txt_TextEntries[6777], 0);
		return 0;
	}
	if (he_HasNoActiveAction0x62(object) == 0) {
		io_FormatTextBuffer(buf, (char*) 0x1a89, *(unsigned short*) (object + 0x27), object);
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "LOCATIONS\\RAEUBERLAGER\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	text = io_AppendText((char*) (0x1a8b), object);
	item1 = d2_GetWindowListItem(dlg, 1, text);
	item2 = d2_GetWindowListItem(dlg, 1, text + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == -1) {
			continue;
		}
		if (d2_CurrentElementId == item1) {
			d3snd_PlayWorkerOrderVoice();
			message.b4 = 0x62;
			slot = gm_LocalPlayerSlot;
			message.f8 = ((ENTITY_RECORD*) gm_EntitySlotTable)[slot].entity_id;
			if (d2_VisitedBuilding != 0) {
				message.fc = *(int*) (d2_VisitedBuilding + 1);
			}
			else {
				message.fc = *(int*) (d2_InteriorBuilding + 1);
			}
			message.pos28 = gm_GameTime;
			message.b36 = 2;
			message.f5c = *(int*) (object + 1);
			if (d2_VisitedBuilding != 0) {
				message.f68 = *(int*) (d2_VisitedBuilding + 1);
			}
			else {
				message.f68 = *(int*) (d2_InteriorBuilding + 1);
			}
			if (sv_SelectedBuilding != 0) {
				message.f6c = *(int*) (sv_SelectedBuilding + 2);
			}
			else {
				message.f6c = -1;
			}
			for (i = 0; i < 0x20; i++) {
				if (ch_ContextCharacters[i] != 0 && ch_ContextCharacters[i][0x188] != 0) {
					message.f58 = *(int*) (ch_ContextCharacters[i] + 4);
					break;
				}
			}
			cm_SendCopyEntityData(&message);
			d2_DialogCloseRequested = 1;
			sv_ClearObjectSelection();
		}
		else if (d2_CurrentElementId == item2) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunRaeuberlagerTargetDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}

/* ADDRESS: GOLDDETL 0x005828d0 */
/* ADDRESS: GOLDDE 0x00594790 */
void d2_SelectSchutzgeldTarget(char* building)
{
	Req req;

	if (d2_CheckOwnerBlocked(building) != 0 || building == 0) {
		return;
	}
	memset(&req, 0, sizeof(req));
	req.a = 1;
	req.size = -1;
	req.kind = 6;
	req.c = 0xa07c43a0;
	req.d = 1;
	d2_InitPlayerBar(building, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6794], (void*) d2_RunRaeuberlagerTargetDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}

/* ADDRESS: GOLDTL 0x0059d6b0 */
/* ADDRESS: GOLDDETL 0x00582950 */
/* ADDRESS: GOLDDE 0x00594810 */
/* ADDRESS: GOLD 0x005948f0 */
void d2_ShowBriberyDialog(unsigned int id, char* obj)
{
	char msg[0x400];
	char msg2[0x100];
	char* list[16];
	char packet[0xf8];
	unsigned char* profile;
	int count;
	int extra;
	int entity;
	int other;
	int index;
	ENTITY_SLOT* choice;
	int option;
	int i;
	extra = 0;
	if (obj == 0) {
		return;
	}
	if (*(unsigned short*) (obj + 0x27) == 0xffff) {
		return;
	}
	if (he_HasNoActiveAction0x62(obj) == 0) {
		io_FormatTextBuffer(msg, 0x1a92, *(unsigned short*) (obj + 0x27), obj);
		d2_ShowModalMessageBox(msg, 0);
		return;
	}
	count = 0;
	profile = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) obj];
	entity = (int) d2_VisitedBuilding;
	if (d2_VisitedBuilding != 0 || (entity = (int) d2_InteriorBuilding) != 0) {
		other = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xca);
		while (other != 0) {
			if (*(int*) (other + 0x2a) != *(int*) (obj + 1)) {
				list[count] = (char*) other;
				count++;
			}
			other = (int) gm_NextEntityQueryMatch();
		}
	}
	other = (int) he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x40);
	while (other != 0) {
		for (index = 0; index < count; index++) {
			if (*(int*) (other + 0xac) == *(int*) (list[index] + 0x2a)) {
				break;
			}
		}
		if (index >= count) {
			extra++;
		}
		other = (int) he_fn_Handlung();
	}
	count += extra;
	if (count >= profile[0x247] * 2) {
		io_FormatTextBuffer(msg2, 0x19fa, count, d2_InteriorBuilding);
		d2_ShowModalMessageBox(msg2, 0);
		return;
	}
	choice = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)];
	option = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "misc\\Bestechung");
	d2_CenterDialogWindows(option);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(option, 1);
	index = io_AppendText((char*) (0x19f7), choice->entity_index.u16, obj);
	other = d2_GetWindowListItem(option, 1, index);
	index = d2_GetWindowListItem(option, 1, index + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == other) {
				for (i = 0; i < 8; i++) {
					((unsigned int*) (packet + 0x38))[i] = 0xffffffff;
				}
				packet[4] = 0x40;
				packet[0x36] = 1;
				((HE_MESSAGE_HEADER*) packet)->f_8.s32 = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				*(int*) (packet + 0x58) = *(int*) (obj + 1);
				*(int*) (packet + 0x5c) = *(int*) (d2_InteriorBuilding + 1);
				i = 0;
				for (entity = BRIBERY_ENTITY_BEGIN; entity < BRIBERY_ENTITY_END && i < 8; entity += 0x21c) {
					if (*(char*) (entity + 0x184) != 0) {
						((unsigned int*) (packet + 0x38))[i] = *(unsigned int*) entity;
						i++;
					}
				}
				if (i != 0) {
					cm_SendCopyEntityData((int) packet);
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
				}
				else {
#if defined(REBREW_GOLD)
					d2_ShowModalMessageBox(txt_TextEntries[6627], 0);
#else
					d2_ShowModalMessageBox(txt_TextEntries[6627], 0);
#endif
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == index) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(((int) d2_ShowBriberyDialog), 0x677c7));
	d2_DestroyForm(option);
}

/* ADDRESS: GOLDDETL 0x00582c50 */
/* ADDRESS: GOLDDE 0x00594b10 */
void d2_SelectBriberyTarget(int e)
{
	Req req;
	char text[0x400];

	if (d2_CheckOwnerBlocked(e) == 0) {
		memset(&req, 0, sizeof(req));
		req.size = 0x400;
		if (e != 0) {
			d2_InitPlayerBar(e, 0);
			req.id = 0x727;
			req.kind = 6;
			req.c = 0;
			io_FormatTextBuffer(text, 0x19f6);
			d2_RunCityScrollMapDialog(1, &req, text, d2_ShowBriberyDialog, 0);
			d2_RestoreHudAfterDialog();
			sv_ClearObjectSelection();
		}
	}
}

/* ADDRESS: GOLDDETL 0x00582cf0 */
/* ADDRESS: GOLDDE 0x00594bb0 */
void d2_OpenRaubzugDialog(int unused, char* e)
{
	int btn1;
	Packet_d2_OpenRaubzugDialog pkt;
	char buf[0x400];
	int dlg;
	int s;
	int btn2;
	int n;
	int i;

	if (e == 0 || *(unsigned short*) (e + 0x27) == 0xffff) {
		return;
	}
	if (he_HasNoActiveAction0x62(e) == 0) {
		((void (*)(char*, int, unsigned short, char*))
			 io_FormatTextBuffer)(buf, 0x1a92, *(unsigned short*) (e + 0x27), e);
		d2_ShowModalMessageBox(buf, 0);
		return;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\raeuberlager\\raubzug");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a84), e);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				pkt.type = 0x75;
				pkt.x36 = 1;
				n = 0;
				pkt.x8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
				pkt.x58 = *(int*) (e + 1);
				pkt.x5c = *(int*) (((char*) d2_InteriorBuilding) + 1);
				for (i = 0; i < 8; i++) {
					pkt.ids[i] = -1;
				}
				for (i = 0; i < 768; i++) {
					if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
						pkt.ids[n] = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
						n++;
					}
				}
				if (n != 0) {
					cm_SendCopyEntityData(&pkt);
					gm_ModifyHealth(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id, -1);
					d3snd_PlayWorkerOrderVoice();
				}
				else {
					d2_ShowModalMessageBox(txt_TextEntries[6777], 0);
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenRaubzugDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	sv_ClearObjectSelection();
}

/* ADDRESS: GOLDDETL 0x00582ef0 */
/* ADDRESS: GOLDDE 0x00594db0 */
void d2_StartRaubzugTargetSelect(char* building)
{
	Query_d2_StartRaubzugTargetSelect q;
	char buf[0x400];

	if (d2_CheckOwnerBlocked(building) != 0) {
		return;
	}
	memset(&q, 0, sizeof(q));
	q.x4 = 0x400;
	if (building == 0) {
		return;
	}
	d2_InitPlayerBar(building, 0);
	q.x4c = 0x727;
	q.x10 = 6;
	q.x8 = 0xa07443a0;
	q.xc = 1;
	io_FormatTextBuffer(buf, 0x1a83);
	d2_RunCityScrollMapDialog(1, &q, buf, (void*) d2_OpenRaubzugDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0059dcf0 */
void d2_ConfirmHeilenAction(void* entity)
{
	D2_HEILEN_MSG message;
	void* entry;
	void* selection;
	int i;
	int idx;

	entry = 0;
	if (d2_CheckOwnerBlocked(entity) != 0) {
		return;
	}
	d2_InitPlayerBar(entity, 0);
	if (((int (*)(void*, int)) d2_ShowModalMessageBox)((void*) (int) txt_TextEntries[6679], 1) != 0) {
		for (i = 0; i < 0x20; i++) {
			if (ch_ContextCharacters[i] != 0 && *(unsigned char*) ((char*) ch_ContextCharacters[i] + 0x188) != 0) {
				entry = ch_ContextCharacters[i];
				break;
			}
		}
		message.v04 = 0x6c;
		idx = *(unsigned short*) ((char*) entity + 0x27);
		message.v36 = 1;
		message.v08 = ((int*) gm_EntityIdField)[idx * 0x87];
		message.v0c = *(int*) ((char*) entity + 1);
		message.v28 = gm_GameTime;
		selection = *(void**) ((char*) &sv_SelectedBuilding);
		message.v58 = *(int*) ((char*) entry + 4);
		message.v70 = (selection != 0 && *(unsigned short*) selection != 0xfd) ? *(int*) ((char*) selection + 2) : -1;
		cm_SendCopyEntityData(&message);
		d3snd_PlayWorkerOrderVoice();
		sv_ClearObjectSelection();
	}
	d2_RestoreHudAfterDialog();
}

#endif
/* ADDRESS: GOLDDETL 0x00582f90 */
/* ADDRESS: GOLDDE 0x00594e50 */
void d2_RunRaeuberInteriorHud(char* e)
{
	int a;
	int b;
	int c;
	int d;
	int f;
	int g;
	int h;
	int i;
	int j;
	int k;
	int l;
	int m;

	k = 0;
	j = 0;
	h = 0;
	i = 0;
	a = 0;
	f = 0;
	d = 0;
	b = 0;
	c = 0;
	g = 0;
	l = 0;
	m = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunRaeuberInteriorHud, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_AUSRUESTEN", (int) txt_TextEntries[8062], 0xd);
				b = RegisterStatusText("contact_AUF_LAUER_LEGEN", (int) txt_TextEntries[8060], 0x15);
				c = RegisterStatusText("contact_ANGRIFF", (int) txt_TextEntries[8058], 0x17);
				if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x35) != 0) {
					d = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0x17);
				}
				if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x34) != 0) {
					f = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0x17);
				}
				k = RegisterStatusText("contact_SCHUTZGELD_ERPRESSEN", (int) txt_TextEntries[8084], 0x17);
				l = RegisterStatusText("contact_GEBAEUDE_AUSSPIONIEREN", (int) txt_TextEntries[8072], 0x17);
				m = RegisterStatusText("contact_RAUBUEBERFALL", (int) txt_TextEntries[6786], 0x17);
				g = RegisterStatusText("contact_REGENERATION", (int) txt_TextEntries[8082], 0x17);
			}
			if (d2_SelectedEntityUiFlags & 0x400) {
				h = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
				i = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0xe);
				j = RegisterStatusText("TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			}
			d3_UpdateBuildingInteriorState();
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == h) {
					d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
				}
				else if (sv_ClickedObjekt == i) {
					d2_RunGelageDialog(e);
				}
				else if (sv_ClickedObjekt == j) {
					d2_OpenTransportPanel(e);
				}
				else if (sv_ClickedObjekt == a) {
					d2_RunEquipmentDialog(e);
				}
				else if (sv_ClickedObjekt == f || sv_ClickedObjekt == d || sv_ClickedObjekt == g) {
					d2_RunWorkerTrainingDialog(e);
				}
				else if (sv_ClickedObjekt == b) {
					d2_OpenUeberfallDialog(e);
				}
				else if (sv_ClickedObjekt == c) {
					d2_SelectPickpocketTarget(e);
				}
				else if (sv_ClickedObjekt == k) {
					d2_SelectSchutzgeldTarget(e);
				}
				else if (sv_ClickedObjekt == l) {
					d2_SelectBriberyTarget((int) e);
				}
				else if (sv_ClickedObjekt == m) {
					d2_StartRaubzugTargetSelect(e);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRaeuberInteriorHud, 0x67fff) != 0);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Transport dialog: shows the export/import pick for building b and
 * redraws whenever the direction changes. */
void d2_RunTransportDialog(char* b)
{
	int grp;
	int a;
	int c;
	int shown;
	int t0;
	int h;
	int sel;
	double d;
	D2_WIN* slot;
	Pick pick;
	char buf[0x104];

	slot = 0;
	a = 0;
	c = 0;
	t0 = 0;
	grp = 0;
	if (b[0] != 'G') {
		return;
	}
	h = -1;
	sel = 1;
	shown = -1;
	while (main_RunFrameLoop(d2_RunTransportDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (sel != shown) {
			if (h != -1) {
				d2_DestroyForm(h);
			}
			h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "Handel\\Handel_Transport");
			d2_CenterDialogWindows(h);
			d2_SetForm(h, 0);
			d2_DrawPanelFrame(d2_CurrentWindowId, 0x70b, 0x73f);
			slot = (D2_WIN*) &d2_Windows[((Dlg*) d2_Forms)[h].slot];
			sprintf(buf, "ief_Wappen%li", *(int*) (b + 0x65));
			d2_SetBackgroundTexture(buf, slot->pad0);
			slot->alpha = 0.0f;
			t0 = *(unsigned int*) &gm_GameTicks;
			d2_SetForm(h, 4);
			d2_CreateButtonRow(d2_CurrentWindowId, 0, &pick, 3, (int) txt_TextEntries[211], "Import", "Export");
			d2_SetSlotVisibility(pick.x0, 0);
			a = pick.a;
			c = pick.b;
			if (sel != 0) {
				grp = gm_QueryEntities(*(int*) (b + 0x5d), 2, 0, 0x1db, 6);
				if (grp == 0) {
					return;
				}
				d2_SetForm(h, 3);
				io_AppendText((char*) (0x1c47), gm_TownTable + *(int*) (b + 0x65) * 0x2f4);
			}
			else {
				grp = gm_QueryEntities(*(int*) (b + 0x5d), 2, 0, 0x1dc, 6);
				if (grp == 0) {
					return;
				}
				d2_SetForm(h, 3);
				io_AppendText((char*) (0x1c48), gm_TownTable + *(int*) (b + 0x65) * 0x2f4);
			}
			((D2_CONTROL_TL*) d2_Controls)[a].disabled = sel;
			((D2_CONTROL_TL*) d2_Controls)[a].value_060 = sel;
			((D2_CONTROL_TL*) d2_Controls)[c].disabled = sel == 0;
			((D2_CONTROL_TL*) d2_Controls)[c].value_060 = sel == 0;
			d2_ResetBuildingUiSlots();
			shown = sel;
		}
		d = (*(unsigned int*) &gm_GameTicks - t0) * 0.0013333333333333333;
		if (!(d < 0.25)) {
			d = 0.25;
		}
		slot->alpha = d;
		d2_SyncProduktionSlotGrid(b, grp);
		d2_DrawProduktionSlotGrid(h, 1, 0, (int) b, (short*) grp);
		if (d2_DialogButtonAction == 2) {
			if (d2_CurrentElementId == a) {
				sel = 1;
			}
			else if (d2_CurrentElementId == c) {
				sel = 0;
			}
		}
	}
	if (h != -1) {
		d2_DestroyForm(h);
	}
}

#endif
/* ADDRESS: GOLDDETL 0x00583220 */
/* ADDRESS: GOLDDE 0x005950e0 */
void d2_RunKontorTradeHud(int a)
{
	int x;
	int y;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKontorTradeHud, 0x67fff) != 0) {
		x = RegisterStatusText("FERNEINKAUF", (int) txt_TextEntries[8090], 0x10);
		y = RegisterStatusText("VERKAUF", (int) txt_TextEntries[8098], 0x10);
		d3_UpdateBuildingInteriorState();
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenShopTradePanel((void*) a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenLagerTradeMode2((void*) a);
			}
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0059e420 */
int d2_OpenProduktionDialog(void)
{
	return ((unsigned int (*)()) d2_RunProduktionDialog)();
}

#endif
/* ADDRESS: GOLDDETL 0x005832b0 */
/* ADDRESS: GOLDDE 0x00595170 */
void d2_RunTutorialSchmiedeHud(char* e)
{
	int lager;
	int prod;
	int transport;
	int meister;
	int personal;

	lager = 0;
	prod = 0;
	transport = 0;
	meister = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunTutorialSchmiedeHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			if (d2_IsTutorialActionAllowed(0x20) == 1) {
				prod = RegisterStatusText("contact_PRODUKTION_SCHMIEDEN", (int) txt_TextEntries[8146], 0x13);
			}
			else {
				prod = 0;
			}
			if (d2_IsTutorialActionAllowed(0x80) == 1) {
				meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			}
			else {
				meister = 0;
			}
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			if (d2_IsTutorialActionAllowed(0x10) == 1) {
				lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			}
			else {
				lager = 0;
			}
			if (d2_IsTutorialActionAllowed(0x100) == 1) {
				transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			}
			else {
				transport = 0;
			}
			if (d2_IsTutorialActionAllowed(0x40) == 1) {
				personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			}
			else {
				personal = 0;
			}
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
		d2_OpenContactEinkaufPanel(e);
	}
	d2_ClearStatusTextSlots();
}

/* ADDRESS: GOLDDETL 0x00583470 */
/* ADDRESS: GOLDDE 0x00595330 */
void d2_RunTischlereiInteriorHud(char* e)
{
	int prod;
	int lager;
	int transport;
	int meister;
	int personal;

	meister = 0;
	lager = 0;
	prod = 0;
	transport = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunTischlereiInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_TISCHLER", (int) txt_TextEntries[8150], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		}
		d2_OpenContactEinkaufPanel(e);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}

#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
/* ADDRESS: GOLDTL 0x0059e740 */
/* ADDRESS: GOLD 0x00595560 */
/* ADDRESS: GOLDDE 0x00595480 */
/* ADDRESS: GOLDDETL 0x005835c0 */
void d2_ShowHandelSearch(unsigned char* targetBuilding, unsigned char* a1)
{
	int _t848;
	int _t770;
	char _pad_20[4];
	int i;
	register int count;
	int ids[7];
	int y;
	int dlg;
	HANDEL_SEARCH_REQ pkt;
	int handles[3];
	char buf[0x100];
	int j;
	int k;
	int h;
	int savedDlg;
	unsigned char type;
	signed char kind;
	char* rec;
	int p;
	HE_ACTION_RECORD* entity;

	i = 2;
	ids[0] = 0x1c4;
	ids[1] = 0x1c5;
	ids[2] = 0x1c6;
	ids[6] = gm_QueryEntities(*(int*) (targetBuilding + 0x5d), i, 6, 0, 0x2a);
	type = *targetBuilding;
	rec = (char*) &((BUILDING_PROTOTYPE*) g_entity_type_table)[type];
	kind = *(unsigned char*) rec;
	if (kind == 0x20) {
		ids[0] = 0x2af;
		count = 1;
		if (*(unsigned char*) (rec + 0x247) >= 2) {
			ids[1] = 0x2b0;
			count = 2;
		}
	}
	else if (kind == 0x1f) {
		ids[0] = 0x293;
		ids[1] = 0x294;
		ids[2] = 0x295;
		count = 3;
	}
	else if (kind == 8) {
		count = i;
	}
	else {
		count = 3;
		if (*(unsigned char*) (rec + 0x247) < 2) {
			count = i;
		}
	}
	if (d2_CheckOwnerBlocked(targetBuilding) != 0) {
		if (0) {
		}
		return;
	}
	memset(ids + 3, 0, sizeof(int) * 3);
	entity = he_StartHandlungSearch(i, 0, 0x14, 3, *(int*) (targetBuilding + 1));
	if (entity != 0) {
		do {
			j = 0;
			while (j < 3) {
				if (*(unsigned short*) ((char*) entity + 0xae) == ids[j]) {
					ids[j + 3] += (*entity).f_ac.u8[0];
					break;
				}
				j++;
			}
			entity = he_fn_Handlung();
		} while (entity != 0);
	}
	dlg = ((int (*)(D2_COORD, D2_COORD, char*)) d2_LoadForm)(0, 0, "HANDEL\\HANDEL_SUCHEN");
	savedDlg = dlg;
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(dlg, 3);
	io_AppendText((char*) (0x17fe));
	d2_InitPlayerBar(targetBuilding, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, i);
	i = 0;
	y = ((D2_GUI_WINDOW*) (D2_WINDOW_SIZE * d2_CurrentWindowId + (int) d2_Windows))->width / 2 - 0xa8;
	if (count > 0) {
#ifndef REBREW_GOLD
		dlg = 0x19;
#endif
		do {
			h = ((int (*)(D2_COORD, D2_COORD, int, int))
					 d2_AddElementToWindow)(y + 0x28, SEARCH_ROW_Y, ids[i] + 0xdf, d2_CurrentWindowId);
			((D2_GUI_CONTROL*) d2_Controls)[h].value_05c = 1;
			((D2_GUI_CONTROL*) d2_Controls)[h].flags_1d0 = 3;
			((D2_GUI_CONTROL*) d2_Controls)[h].value_1dc = 100;
			((D2_GUI_CONTROL*) d2_Controls)[h].value_1e0 = 0x10;
			((D2_GUI_CONTROL*) d2_Controls)[h].font = 0x54;
			d2_SetControlText(h, (char*) *(int*) (ids[i] * 8 + ADDR_14A79C0));
			handles[i] = h;
			if (0) {
			}
			d2_SetElementEnabled(h, 1);
			(i)++;
#ifndef REBREW_GOLD
			dlg += 0x50;
#endif
		} while (i < count);
#ifndef REBREW_GOLD
		dlg = savedDlg;
#endif
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid(targetBuilding, ids[6]);
	d2_RefreshWorkshopInventoryGrids(dlg, 1, 0, targetBuilding);
	if (main_RunFrameLoop((void*) d2_ShowHandelSearch, 0x677c7) != 0) {
		do {
			d2_SyncWareProduktionSlotGrid(targetBuilding, ids[6]);
			d2_RefreshWorkshopInventoryGrids(dlg, 1, 0, targetBuilding);
			memset(ids + 3, 0, 3 * sizeof(int));
			entity = he_StartHandlungSearch(2, 0, 0x14, 3, *(int*) (targetBuilding + 1));
			while (entity) {
				for (j = 0; j < 3; j++) {
					if (*(unsigned short*) ((char*) entity + 0xae) == ids[j]) {
						ids[j + 3] += entity->f_ac.u8[0];
						break;
					}
				}
				entity = he_fn_Handlung();
			}
			d2_SetForm(dlg, 2);
			for (i = 0; i < count; (i)++) {
				d2_SetElementEnabled(handles[i], 1);
				if (ids[i + 3] == 1) {
					io_FormatTextBuffer(buf, 0x17ff, ids[i + 3], ids[i] * 2 + 0x9a8);
				}
				else if (ids[i + 3] > 1) {
					io_FormatTextBuffer(buf, 0x1800, ids[i + 3], ids[i] * 2 + 0x9a8);
				}
				else {
					io_FormatTextBuffer(buf, (int) ADDR_679060, ids[i] * 2 + 0x9a8);
				}
				d2_SetControlText(handles[i], buf);
			}
			if (d2_DialogButtonAction != -1) {
				for (j = 0; !(j >= count); ++j) {
					if (handles[j] == d2_CurrentElementId) {
						if (j != -1) {
							memset(&pkt, 0, sizeof(pkt));
							pkt.kind = 0x14;
							pkt.flag = 1;
							pkt.owner =
								((ENTITY_RECORD*) ADDR_7F4CA0)[*(unsigned short*) (targetBuilding + 0x27)].entity_id;
							pkt.self = *(int*) (targetBuilding + 1);
							pkt.date0 = (*(int*) &gm_GameTime);
							pkt.date1 = (*(int*) &gm_GameTimeHour);
							pkt.date2 = gm_GameTimeSliceDword;
							pkt.date3 = gm_GameTimeTailWord;
							pkt.good = ids[j];
							pkt.extra = *(int*) (a1 + 2);
							j = 0;
							p = (int) gm_EntityIdField;
							do {
								if (j >= 6) {
									break;
								}
								else {
									if (*(char*) (p + 0x184) != 0) {
										pkt.list[j] = *(int*) p;
										j++;
									}
									p = p + 0x21c;
								}
							} while (p < ADDR_85A0A4);
							if (j < 6) {
								k = j;
								while (k < 6) {
									pkt.list[k] = -1;
									k++;
								}
							}
							pkt.count = j;
							if (j != 0) {
								d3snd_PlayWorkerOrderVoice();
								sv_ClearObjectSelection();
								h = cm_SendCopyEntityData((char*) &pkt);
								while (cm_GetCommandStatus(h) == 0) {
									main_RunFrameLoop(0, 0x20007);
								}
								cm_GetCommandResult(h);
							}
							else {
								d2_ShowModalMessageBox((char*) *(int*) ADDR_14AB324, 4);
							}
						}
						break;
					}
				}
			}
			else if (io_RightButtonReleased != 0) {
				*(int*) ADDR_774654 = 1;
			}
		} while (main_RunFrameLoop((void*) d2_ShowHandelSearch, 0x677c7) != 0);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_Controls (*(D2_CONTROL**) &d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define d2_CheckOwnerBlocked ((int (*)(void*)) d2_CheckOwnerBlocked)
#endif
#if defined(REBREW_GOLD)
#define he_StartHandlungSearch ((HE_ACTION_d2_RunHandelSuchenDialog * (*)(int, ...)) he_StartHandlungSearch)
#endif
#if defined(REBREW_GOLD)
#define he_fn_Handlung ((HE_ACTION_d2_RunHandelSuchenDialog * (*)(void) ) he_fn_Handlung)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_InitPlayerBar ((void (*)(int, char)) d2_InitPlayerBar)
#endif
#if defined(REBREW_GOLD)
#define d2_SetControlText ((void (*)(int, char*)) d2_SetControlText)
#endif
#if defined(REBREW_GOLD)
#define d2_SyncWareProduktionSlotGrid ((void (*)(int, int)) d2_SyncWareProduktionSlotGrid)
#endif
#if defined(REBREW_GOLD)
#define d2_RefreshWorkshopInventoryGrids ((void (*)(int, int, int, int)) d2_RefreshWorkshopInventoryGrids)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_CheckOwnerBlocked ((int (*)(void*)) d2_CheckOwnerBlocked)
#endif
#if !defined(REBREW_GOLD)
#define he_StartHandlungSearch ((int (*)(int, ...)) he_StartHandlungSearch)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_InitPlayerBar ((void (*)(int, int)) d2_InitPlayerBar)
#endif
#if !defined(REBREW_GOLD)
#define d2_RefreshWorkshopInventoryGrids ((void (*)(int, int, int, int)) d2_RefreshWorkshopInventoryGrids)
#endif
#if !defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((void (*)(void*, int, ...)) io_FormatTextBuffer)
#endif
/* ADDRESS: GOLD 0x00595ae0 */
/* ADDRESS: GOLDDE 0x00595a00 */
void d2_RunHandelSuchenDialog(int gebaeude, int a1)
{
	int i;
	int h;
	int x;
	int sel;
	int cnt;
	char* p;
	unsigned int ids[7];
	int total;
	int handles[3];
	D2_HANDEL_SUCHEN_REQ req;
	char text[256];

	ids[0] = 0x1c1;
	ids[1] = 0x1c2;
	ids[2] = 0x1c3;
	ids[6] = (unsigned int) gm_QueryEntities(*(int*) (gebaeude + 0x5d), 2, 6, 0, 0x2a);
	if (d2_CheckOwnerBlocked((void*) gebaeude)) {
		return;
	}
	for (i = 3; i < 6; i++) {
		ids[i] = 0;
	}
	h = (int) he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
	while (h) {
		i = 0;
		do {
			if (*(unsigned short*) (h + 0xae) == ids[i]) {
				ids[i + 3] += *(unsigned char*) (h + 0xac);
				break;
			}
			i++;
		} while (i < 3);
		h = (int) he_fn_Handlung();
	}
	total = d2_LoadForm(0, 0, "HANDEL\\HANDEL_SUCHEN");
	d2_CenterDialogWindows(total);
	d2_SetForm(total, 0);
	d2_DrawPanelFrame(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(total, 3);
	io_AppendText((char*) 0x1806);
	d2_InitPlayerBar(gebaeude, 0);
	d2_ResetBuildingUiSlots();
	d2_CenterDialogWindows(total);
	d2_SetForm(total, 2);
	x = *(short*) (g_f8f128 + d2_CurrentWindowId * 0x3c4) / 2 - 0xa8;
	for (i = 0; i < 3; i++) {
		h = d2_AddElementToWindow((short) (x + 0x28), (short) (i * 0x50 + 0x19), ids[i] + 0xdf, d2_CurrentWindowId);
		d2_Controls[h].f4c = 1;
		d2_Controls[h].f1c0 = 3;
		d2_Controls[h].f1cc = 100;
		d2_Controls[h].f1d0 = 0x10;
		d2_Controls[h].f74 = 0x54;
		d2_SetControlText(h, txt_TextEntries[TXT_OBJEKT_NAMES + (int) ids[i] * 2]);
		handles[i] = h;
		d2_SetElementEnabled(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid(gebaeude, ids[6]);
	d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
	sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	while (sel) {
		d2_SyncWareProduktionSlotGrid(gebaeude, ids[6]);
		d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
		for (i = 3; i < 6; i++) {
			ids[i] = 0;
		}
		h = (int) he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
		while (h) {
			i = 0;
			do {
				if (*(unsigned short*) (h + 0xae) == ids[i]) {
					ids[i + 3] += *(unsigned char*) (h + 0xac);
					break;
				}
				i++;
			} while (i < 3);
			h = (int) he_fn_Handlung();
		}
		d2_SetForm(total, 2);
		for (i = 0; i < 3; i++) {
			d2_SetElementEnabled(handles[i], 1);
			if (ids[i + 3] == 1) {
				io_FormatTextBuffer(text, 0x1807, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else if ((int) ids[i + 3] > 1) {
				io_FormatTextBuffer(text, 0x1808, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else {
				io_FormatTextBuffer(text, (int) ((int) "%s"), (int) ids[i] * 2 + 0x9a8);
			}
			d2_SetControlText(handles[i], text);
		}
		if (d2_DialogButtonAction != -1) {
			for (sel = 0; sel < 3; sel++) {
				if (handles[sel] == d2_CurrentElementId) {
					goto found;
				}
			}
			goto skip_req;
		found:
			if (sel != -1) {
				memset(&req, 0, 0xf8);
				req.kind = 0x15;
				req.f36 = 1;
				req.f08 = *(int*) (g_770b84 + *(unsigned short*) (gebaeude + 0x27) * 0x21c);
				req.f0c = *(int*) (gebaeude + 1);
				req.f28 = g_770ae0.a;
				req.f2c = g_770ae0.b;
				req.f30 = g_770ae0.c;
				req.f34 = g_770ae0.d;
				req.f5a = ids[sel];
				req.f60 = *(int*) (a1 + 2);
				cnt = 0;
				p = (char*) g_770b84;
				do {
					if (cnt >= 6) {
						break;
					}
					if (p[0x184] != 0) {
						req.list[cnt] = *(unsigned int*) p;
						cnt++;
					}
					p += 0x21c;
				} while ((int) p < (int) g_770b84 + 0x300 * 0x21c);
				for (i = cnt; i < 6; i++) {
					req.list[i] = -1;
				}
				req.f58 = cnt;
				if (cnt != 0) {
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					sel = cm_SendCopyEntityData(&req);
					while (!cm_GetCommandStatus(sel)) {
						main_RunFrameLoop(0, 0x20007);
					}
					cm_GetCommandResult(sel);
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[6145], 4);
				}
			}
		skip_req:;
		}
		else if (g_14673a0 != 0) {
			d2_DialogCloseRequested = 1;
		}
		sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	d2_DestroyForm(total);
	return d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if !defined(REBREW_GOLD)
#undef d2_RefreshWorkshopInventoryGrids
#endif
#if !defined(REBREW_GOLD)
#undef d2_InitPlayerBar
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if !defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if !defined(REBREW_GOLD)
#undef d2_CheckOwnerBlocked
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_RefreshWorkshopInventoryGrids
#endif
#if defined(REBREW_GOLD)
#undef d2_SyncWareProduktionSlotGrid
#endif
#if defined(REBREW_GOLD)
#undef d2_SetControlText
#endif
#if defined(REBREW_GOLD)
#undef d2_InitPlayerBar
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef he_fn_Handlung
#endif
#if defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if defined(REBREW_GOLD)
#undef d2_CheckOwnerBlocked
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define D2_WIN_WIDTH(id) (*(int*) ((char*) d2_WindowMetricsView + (id) * 0x3cc))
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V05C(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].value_05c)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_FLAGS1D0(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].flags_1d0)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1DC(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].value_1dc)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_V1E0(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].value_1e0)
#endif
#if !defined(REBREW_GOLD)
#define D2_CTL_FONT(h) (*(unsigned int*) &((D2_CONTROL_TL*) d2_Controls)[(h)].font)
#endif
#if defined(REBREW_GOLD)
#define d2_Controls (*(D2_CONTROL**) &d2_Controls)
#endif
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((unsigned short* (*)(int, int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define d2_CheckOwnerBlocked ((int (*)(void*)) d2_CheckOwnerBlocked)
#endif
#if defined(REBREW_GOLD)
#define he_StartHandlungSearch ((HE_ACTION_d2_RunHandelSuchenDialog * (*)(int, ...)) he_StartHandlungSearch)
#endif
#if defined(REBREW_GOLD)
#define he_fn_Handlung ((HE_ACTION_d2_RunHandelSuchenDialog * (*)(void) ) he_fn_Handlung)
#endif
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_InitPlayerBar ((void (*)(int, char)) d2_InitPlayerBar)
#endif
#if defined(REBREW_GOLD)
#define d2_SetControlText ((void (*)(int, char*)) d2_SetControlText)
#endif
#if defined(REBREW_GOLD)
#define d2_SyncWareProduktionSlotGrid ((void (*)(int, int)) d2_SyncWareProduktionSlotGrid)
#endif
#if defined(REBREW_GOLD)
#define d2_RefreshWorkshopInventoryGrids ((void (*)(int, int, int, int)) d2_RefreshWorkshopInventoryGrids)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_CheckOwnerBlocked ((int (*)(void*)) d2_CheckOwnerBlocked)
#endif
#if !defined(REBREW_GOLD)
#define he_StartHandlungSearch ((int (*)(int, ...)) he_StartHandlungSearch)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_InitPlayerBar ((void (*)(int, int)) d2_InitPlayerBar)
#endif
#if !defined(REBREW_GOLD)
#define d2_RefreshWorkshopInventoryGrids ((void (*)(int, int, int, int)) d2_RefreshWorkshopInventoryGrids)
#endif
#if !defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(int, int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((void (*)(void*, int, ...)) io_FormatTextBuffer)
#endif
/* ADDRESS: GOLDTL 0x0059ecc0 */
/* ADDRESS: GOLDDETL 0x00583b40 */
void d2_RunHandelSuchenDialog(int gebaeude, int a1)
{
	int i;
	int h;
	int x;
	int sel;
	int cnt;
	char* p;
	unsigned int ids[6];
	int waren;
	int total;
	int handles[3];
	D2_HANDEL_SUCHEN_REQ req;
	char text[256];

	ids[0] = 0x1c1;
	ids[1] = 0x1c2;
	ids[2] = 0x1c3;
	waren = gm_QueryEntities(*(int*) (gebaeude + 0x5d), 2, 6, 0, 0x2a);
	if (d2_CheckOwnerBlocked((void*) gebaeude)) {
		return;
	}
	for (i = 3; i < 6; i++) {
		ids[i] = 0;
	}
	h = he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
	while (h) {
		i = 0;
		do {
			if (*(unsigned short*) (h + 0xae) == ids[i]) {
				ids[i + 3] += *(unsigned char*) (h + 0xac);
				break;
			}
			i++;
		} while (i < 3);
		h = he_fn_Handlung();
	}
	total = d2_LoadForm(0, 0, (char*) ADDR_6A9750);
	D2_CENTER_DLG(total);
	d2_SetForm(total, 0);
	D2_DRAW_FRAME(d2_CurrentWindowId, 0x70f, 0x741);
	d2_SetForm(total, 3);
	io_AppendText((char*) (0x1806));
	D2_INIT_PBAR(gebaeude, 0);
	d2_ResetBuildingUiSlots();
	D2_CENTER_DLG(total);
	d2_SetForm(total, 2);
	x = D2_WIN_WIDTH(d2_CurrentWindowId) / 2 - 0xa8;
	for (i = 0; i < 3; i++) {
		h = d2_AddElementToWindow(x + 0x28, i * 0x50 + 0x19, ids[i] + 0xdf, d2_CurrentWindowId);
		D2_CTL_V05C(h) = 1;
		D2_CTL_FLAGS1D0(h) = 3;
		D2_CTL_V1DC(h) = 100;
		D2_CTL_V1E0(h) = 0x10;
		D2_CTL_FONT(h) = 0x54;
		d2_SetControlText(h, (int) txt_TextEntries[TXT_OBJEKT_NAMES + (int) ids[i] * 2]);
		handles[i] = h;
		D2_SET_ENABLED(h, 1);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_SyncWareProduktionSlotGrid((char*) gebaeude, (char*) waren);
	d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
	sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	while (sel) {
		d2_SyncWareProduktionSlotGrid((char*) gebaeude, (char*) waren);
		d2_RefreshWorkshopInventoryGrids(total, 1, 0, gebaeude);
		for (i = 3; i < 6; i++) {
			ids[i] = 0;
		}
		h = he_StartHandlungSearch(2, 0, 0x15, 3, *(int*) (gebaeude + 1));
		while (h) {
			i = 0;
			do {
				if (*(unsigned short*) (h + 0xae) == ids[i]) {
					ids[i + 3] += *(unsigned char*) (h + 0xac);
					break;
				}
				i++;
			} while (i < 3);
			h = he_fn_Handlung();
		}
		d2_SetForm(total, 2);
		for (i = 0; i < 3; i++) {
			D2_SET_ENABLED(handles[i], 1);
			if (ids[i + 3] == 1) {
				io_FormatTextBuffer(text, 0x1807, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else if ((int) ids[i + 3] > 1) {
				io_FormatTextBuffer(text, 0x1808, ids[i + 3], (int) ids[i] * 2 + 0x9a8);
			}
			else {
				io_FormatTextBuffer(text, (int) str_fmt_s, (int) ids[i] * 2 + 0x9a8);
			}
			d2_SetControlText(handles[i], (int) text);
		}
		if (d2_DialogButtonAction != -1) {
			for (sel = 0; sel < 3; sel++) {
				if (handles[sel] == d2_CurrentElementId) {
					goto found;
				}
			}
			goto skip_req;
		found:
			if (sel != -1) {
				memset(&req, 0, 0xf8);
				req.kind = 0x15;
				req.f36 = 1;
				req.f08 = *(int*) (*(unsigned short*) (gebaeude + 0x27) * 0x21c + gm_EntityIdField);
				req.f0c = *(int*) (gebaeude + 1);
				*(pos14_7f4c00*) &req.f28 = gm_GameTime;

				req.f5a = ids[sel];
				req.f60 = *(int*) (a1 + 2);
				cnt = 0;
				p = gm_EntityIdField;
				do {
					if (cnt >= 6) {
						break;
					}
					if (p[0x184] != 0) {
						req.list[cnt] = *(unsigned int*) p;
						cnt++;
					}
					p += 0x21c;
				} while ((int) p < ((int) g_entity_base + 0x4));
				for (i = cnt; i < 6; i++) {
					req.list[i] = -1;
				}
				req.f58 = cnt;
				if (cnt != 0) {
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					sel = cm_SendCopyEntityData(&req);
					while (!cm_GetCommandStatus(sel)) {
						main_RunFrameLoop(0, 0x20007);
					}
					cm_GetCommandResult(sel);
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[6145], 4);
				}
			}
		skip_req:;
		}
		else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		sel = main_RunFrameLoop((int) d2_RunHandelSuchenDialog, 0x677c7);
	}
	sv_ClearObjectSelection();
	d2_RestoreHudAfterDialog();
	D2_DESTROY_FORM(total);
	return d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if !defined(REBREW_GOLD)
#undef d2_RefreshWorkshopInventoryGrids
#endif
#if !defined(REBREW_GOLD)
#undef d2_InitPlayerBar
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if !defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if !defined(REBREW_GOLD)
#undef d2_CheckOwnerBlocked
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_RefreshWorkshopInventoryGrids
#endif
#if defined(REBREW_GOLD)
#undef d2_SyncWareProduktionSlotGrid
#endif
#if defined(REBREW_GOLD)
#undef d2_SetControlText
#endif
#if defined(REBREW_GOLD)
#undef d2_InitPlayerBar
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef he_fn_Handlung
#endif
#if defined(REBREW_GOLD)
#undef he_StartHandlungSearch
#endif
#if defined(REBREW_GOLD)
#undef d2_CheckOwnerBlocked
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef d2_Controls
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_FONT
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1E0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V1DC
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_FLAGS1D0
#endif
#if !defined(REBREW_GOLD)
#undef D2_CTL_V05C
#endif
#if !defined(REBREW_GOLD)
#undef D2_WIN_WIDTH
#endif

#endif
/* ADDRESS: GOLD 0x00595fb0 */
/* ADDRESS: GOLDTL 0x0059f190 */
/* ADDRESS: GOLDDETL 0x00584010 */
/* ADDRESS: GOLDDE 0x00595ed0 */
void d2_RunParfumerieProductionMenu(char* building, int searchArg)
{
	int prod;
	int sammeln;
	int lager;
	int transport;
	int meister;
	int personal;

	lager = 0;
	transport = 0;
	prod = 0;
	meister = 0;
	sammeln = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunParfumerieProductionMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			sammeln = RegisterStatusText("contact_SAMMELN", (int) txt_TextEntries[6141], 0x16);
			prod = RegisterStatusText("contact_PRODUKTION_PARFUMERIE", (int) txt_TextEntries[8118], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		}
		d2_OpenContactEinkaufPanel(building);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(building);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(building);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(building, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(building, *(int*) (building + 0x5d));
			}
			else if (sv_ClickedObjekt == sammeln) {
				d2_ShowHandelSearch(building, searchArg);
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(building);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x005841a0 */
/* ADDRESS: GOLD 0x00596140 */
/* ADDRESS: GOLDDE 0x00596060 */
void d2_RunIdleBuildingInterior0xd6(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunIdleBuildingInterior0xd6, 0x67fff) != 0) {
	}
}

/* ADDRESS: GOLDDETL 0x005841c0 */
/* ADDRESS: GOLDDE 0x00596080 */
void d2_RunAlchemistCreatureHud(int entity, int mode)
{
	int option;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunAlchemistCreatureHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			RegisterStatusText("ob_FLIEGENGLAS", (int) txt_TextEntries[2918], 0x16);
			RegisterStatusText("ob_TERRARIUM", (int) txt_TextEntries[2926], 0x16);
			option = RegisterStatusText("ob_TEICH", (int) txt_TextEntries[2916], 0x16);
			if (sv_ClickedObjekt == option) {
				d2_RunHandelSuchenDialog(entity, mode);
			}
		}
	}
}

/* ADDRESS: GOLD 0x00596200 */
/* ADDRESS: GOLDTL 0x0059f3e0 */
/* ADDRESS: GOLDDETL 0x00584260 */
/* ADDRESS: GOLDDE 0x00596120 */
void d2_RunMixingProductionMenu(char* e, int a2)
{
	int prod;
	int sammeln;
	int lager;
	int transport;
	int meister;
	int personal;

	meister = 0;
	lager = 0;
	transport = 0;
	prod = 0;
	sammeln = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunMixingProductionMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			sammeln = RegisterStatusText("contact_SAMMELN", (int) txt_TextEntries[6141], 0x16);
			prod = RegisterStatusText("contact_PRODUKTION_MISCHEN", (int) txt_TextEntries[8116], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
		}
		d2_OpenContactEinkaufPanel(e);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == sammeln) {
				d2_ShowHandelSearch(e, a2);
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x005843f0 */
/* ADDRESS: GOLDDE 0x005962b0 */
void d2_RunSteinmetzMenu(char* e)
{
	int prod;
	int lager;
	int transport;
	int meister;
	int personal;

	lager = 0;
	transport = 0;
	prod = 0;
	meister = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSteinmetzMenu, 0x67fff) != 0) {
		d2_OpenContactEinkaufPanel(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_STEINMETZ", (int) txt_TextEntries[8148], 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}

/* The first request's zero-fill is the original's hand-written block-fill
 * prelude; recorded C memset probes did not emit it (archived docs/codegen-walls.md
 * section 6b). */
/* ADDRESS: GOLDDETL 0x00584540 */
/* ADDRESS: GOLDDE 0x00596400 */
void d2_RunSabotageActionsHud(int entity, int mode)
{
	int a;
	int b;
	int c;
	int d;

	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunSabotageActionsHud, 0x67fff) != 0) {
		do {
			a = RegisterStatusText("contact_SABOTAGE", (int) txt_TextEntries[5886], 0x17);
			b = RegisterStatusText("contact_VERPRUEGELN", (int) txt_TextEntries[5894], 0xd);
			c = RegisterStatusText("contact_BEI_NACHT_UND_NEBEL", (int) txt_TextEntries[8168], 0xc);
			d = RegisterStatusText("contact_BESTECHUNG", (int) txt_TextEntries[5963], 0x10);
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == a) {
					Req req;
					char text[0x80];
					int n;
					Req* p;

					n = 0x50;
					p = &req;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (p);
						int fill_len_ = (int) (n);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, p           ; edi = destination
						mov ebx, n           ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L1         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L1:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
					req.a = 1;
					req.size = -1;
					req.kind = 6;
					req.c = 0xe07c43b4;
					req.d = 3;
					req.id = 0x727;
					io_FormatTextBuffer(text, 0x16ff);
					d2_RunCityScrollMapDialog(1, &req, text, (void*) d2_RunSabotageDialog, 0);
				}
				else if (sv_ClickedObjekt == b) {
					Req req;
					char text[0x40];

					memset(&req, 0, sizeof(req));
					req.size = 0x400;
					req.kind = 6;
					req.c = (*(int*) &gm_TargetPersonTypeMask);
					req.d = ((int*) &gm_TargetPersonTypeMask)[1];
					req.id = 0x727;
					io_FormatTextBuffer(text, 0x1707);
					d2_OpenTargetPicker(&req, text, 0, (void*) d2_RunBeatupDialog);
					d3_EndCameraAndUiMode();
				}
				else if (sv_ClickedObjekt == c) {
					d2_RunTalenteDialog(entity, mode, 2);
				}
				else if (sv_ClickedObjekt == d) {
					d2_OpenPaymentTargetPicker(entity);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunSabotageActionsHud, 0x67fff) != 0);
	}
}

/* ADDRESS: GOLDDETL 0x00584730 */
/* ADDRESS: GOLDDE 0x005965f0 */
void d2_RunRhetoricActionsHud(int entity, int mode)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunRhetoricActionsHud, 0x67fff) != 0) {
		x = RegisterStatusText("contact_DROHBRIEF", (int) txt_TextEntries[5975], 0xc);
		y = RegisterStatusText("contact_PAMPHLET", (int) txt_TextEntries[6412], 0xc);
		z = RegisterStatusText("contact_RHETORIK", (int) txt_TextEntries[5806], 0xc);
		if (gm_AllEntitiesControllable != 0) {
			if (io_LastKeyScancode == 0x19) {
				d2_OpenDuelTargetPicker(entity);
			}
			if (io_LastKeyScancode == 0x20) {
				((void (*)(int)) d2_OpenStraftatAccusePicker)(entity);
			}
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				((void (*)(int)) d2_OpenStraftatAccusePicker)(entity);
				d3_EndCameraAndUiMode();
			}
			else if (sv_ClickedObjekt == y) {
				d2_OpenDuelTargetPicker(entity);
			}
			else if (sv_ClickedObjekt == z) {
				d2_RunTalenteDialog(entity, mode, 4);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00584830 */
/* ADDRESS: GOLDDE 0x005966f0 */
void d2_RunSocialActionsHud(int entity, int mode)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunSocialActionsHud, 0x67fff) != 0) {
		x = RegisterStatusText("contact_FESTGEBEN", (int) txt_TextEntries[5990], 0x16);
		y = RegisterStatusText("contact_KAMPF", (int) txt_TextEntries[5806], 0xc);
		z = RegisterStatusText("contact_ANSCHWAERZEN", (int) txt_TextEntries[5982], 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowFestInvitation(entity, mode);
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunTalenteDialog(entity, mode, 3);
			}
			else if (sv_ClickedObjekt == z) {
				d2_ShowAnschwaerzenDialog(entity);
				d3_EndCameraAndUiMode();
			}
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d2_CreateButtonRow ((void (*)(int, int, int*, int, int, int)) d2_CreateButtonRow)
#endif
/* ADDRESS: GOLDTL 0x0059fa80 */
/* ADDRESS: GOLDDETL 0x00584900 */
/* ADDRESS: GOLDDE 0x005967c0 */
void d2_RunGeliebteDetailDialog(int local_player_entity, unsigned short* partner_entity, int relationship_action)
{
	unsigned int partner_entity_id;
	unsigned int relationship_action_id;
	unsigned int local_player_slot;
	int pair[2];
	int id_a;
	int id_b;
	int relationship_is_active;
	int dialog;
	int command_handle;
	int active_action;
	unsigned short* displayed_partner;
	unsigned short* picked_target;
	unsigned int flags[20];
	char text[512];
	char buf[64];
	char title[512];
	char cmd[0x40];

	active_action = relationship_action;
	displayed_partner = partner_entity;
	relationship_action_id = *(unsigned int*) (relationship_action + 4);
	partner_entity_id = *(unsigned int*) &partner_entity[2];
	dialog = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\wohnsitz\\geliebte2");
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dialog);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog, 1);
	io_AppendText("$C$Z$[%1N3$]", *displayed_partner);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, pair, 2, (int) txt_TextEntries[6748], (int) txt_TextEntries[6749]);
	id_a = pair[0];
	id_b = pair[1];
	d2_SetForm(dialog, 2);
	*(int*) (cmd + 0x10) = (RESIDENCE_WINDOW_WIDTH - (int) *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
	*(int*) (cmd + 0x14) = 0x19;
	*(unsigned int*) cmd = (unsigned int) displayed_partner;
	*(unsigned int*) (cmd + 0x30) = 0;
	d2_BuildPersonStatusDesc(cmd);
	d2_DrawPersonCard(*(int*) (cmd + 0x10), *(int*) (cmd + 0x14), d2_CurrentWindowId, 0x54, cmd, 1);
	d2_DialogButtonAction = -1;
	for (;;) {
		relationship_is_active = gm_LookupEntityRecordById(partner_entity_id) &&
								 ((int (*)(int, int, int)) he_StartHandlungSearch)(1, 1, relationship_action_id);
		if (relationship_is_active && ((HE_ACTION_RECORD*) active_action)->f_bc < gm_GameTime.a) {
			d2_SetElementEnabled(id_b, 1);
		}
		else {
			d2_SetElementEnabled(id_b, 0);
		}
		if (!io_RightButtonReleased && relationship_is_active) {
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == id_a) {
					if (!*(char*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) &gm_GameTime + 0xa9))) {
						io_FormatTextBuffer(text, 0x1a57, *displayed_partner);
					}
					else {
						io_FormatTextBuffer(text, 0x1a58, *displayed_partner);
					}
					if (((int (*)(char*, int)) d2_ShowModalMessageBox)(text, 1)) {
						*(pos14_7f4c00*) (active_action + 0x52) = gm_GameTime;

						((HE_ACTION_RECORD*) active_action)->f_bc = gm_GameTime.a;
						command_handle = ((int (*)(int, int)) cm_SendSetHE)(1, active_action);
						while (command_handle != -1 && !cm_GetCommandStatus(command_handle)) {
							main_RunFrameLoop(0, 0x20007);
						}
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_CurrentElementId == id_b) {
					memset(flags, 0, sizeof(flags));
					flags[1] = 0x20400;
					flags[4] = 6;
					flags[2] = *(int*) &gm_TargetPersonTypeMask;
					flags[3] = ((int*) &gm_TargetPersonTypeMask)[1];
					io_FormatTextBuffer(cmd, 0x1a53);
					io_FormatTextBuffer(buf, 0x1a54);
					picked_target = d2_OpenTargetPicker(flags, (int) txt_TextEntries[6746], 0, 0);
					if (picked_target != 0) {
						io_FormatTextBuffer(title, 0x1a5b, 2, *displayed_partner, *picked_target);
						if (((int (*)(char*, int)) d2_ShowModalMessageBox)(title, 1) &&
							(local_player_slot = gm_LocalPlayerSlot,
							 d2_CheckActionBlocker(
								 (char*) (local_player_slot * 0x21c + ((int) &gm_GameTime + 0xa0)),
								 2
							 ))) {
							((HE_ACTION_RECORD*) active_action)->f_bc = gm_GameTime.a;
							((int (*)(int, int)) cm_SendSetHE)(3, active_action);
							gm_ModifyHealth(*(unsigned int*) (local_player_entity + 4), 0xfffffffe);
							cm_RequestCopyEntityData(
								((ENTITY_SLOT*) picked_target)->entity_id.u32,
								*(unsigned int*) &displayed_partner[2],
								0xffffffdf,
								1
							);
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
		}
		else {
			d2_DialogCloseRequested = 1;
		}
		if (!main_RunFrameLoop((int) d2_RunGeliebteDetailDialog, 0x677c7)) {
			d2_DestroyForm(dialog);
			return;
		}
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d2_CreateButtonRow
#endif

#define gm_EntitySlotTable (*(D2_RESIDENCE_ENTITY(*)[1]) gm_EntitySlotTable)
/* Residence ("Wohnsitz") dialog: lists the player's lovers' residences as
 * buttons and runs the dialog loop until it closes. */
/* ADDRESS: GOLDTL 0x0059fe60 */
/* ADDRESS: GOLDDETL 0x00584ce0 */
/* ADDRESS: GOLD 0x00596c80 */
/* ADDRESS: GOLDDE 0x00596ba0 */
void d2_ShowGeliebteDialog(char* building)
{
	int item;
	int ids[4];
	int buttons[4];
	int acts[4];
	int avail[4];
	int box[0x14];
	char text_b[0x40];
	char text_a[0x40];
	char text_c[0x200];
	int dlg;
	int n;
	int i;
	char* ent;
	char* act;
	unsigned short* sel;

	buttons[0] = -1;
	buttons[1] = -1;
	buttons[2] = -1;
	buttons[3] = -1;
	d2_ClearStatusTextSlots();
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\wohnsitz\\geliebte");
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	if (gm_EntitySlotTable[gm_LocalPlayerSlot].b9 == 0) {
		item = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1a50)));
	}
	else {
		item = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1a51)));
	}
	d2_DialogButtonAction = -1;
	do {
		n = 0;
		memset(ids, 0xff, sizeof(ids));
		memset(acts, 0xff, sizeof(acts));
		for (ent = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x6f); ent != 0 && n < 4;
			 ent = he_fn_Handlung()) {
			if (*(int*) (ent + 0xac) == gm_EntitySlotTable[gm_LocalPlayerSlot].f4) {
				acts[n] = *(int*) (ent + 4);
				if (*(int*) (ent + 0x70) == 0) {
					avail[n] = 1;
				}
				else {
					avail[n] = 0;
				}
				ids[n] = *(int*) (ent + 0xb0);
				n++;
			}
		}
		d2_SetForm(dlg, 1);
		io_AppendText("$C");
		io_AppendText("$Z$[%s$]$N", 0x1a4e);
		io_AppendText((char*) (0x1a4f));
		for (i = 0; i < 4; i++) {
			ent = gm_LookupEntityRecordById(ids[i]);
			if (ent == 0) {
				break;
			}
			buttons[i] = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1a52), *(unsigned short*) ent));
			d2_SetElementEnabled(buttons[i], avail[i]);
		}
		if (n >= 4) {
			d2_SetElementEnabled(item, 0);
		}
		else {
			d2_SetElementEnabled(item, 1);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == item) {
				memset(box, 0, sizeof(box));
				box[4] = 6;
				box[1] = (gm_EntitySlotTable[gm_LocalPlayerSlot].b9 != 0) ? 0x20409 : 0x2040a;
				box[2] = *(int*) &gm_TargetPersonTypeMask;
				box[3] = ((int*) &gm_TargetPersonTypeMask)[1];
				io_FormatTextBuffer(text_a, 0x1a53);
				io_FormatTextBuffer(text_b, 0x1a54);
				sel = d2_OpenTargetPicker(box, text_a, text_b, 0);
				if (sel != 0) {
					if (gm_EntitySlotTable[gm_LocalPlayerSlot].b9 == 0) {
						io_FormatTextBuffer(text_c, 0x1a55, *sel);
					}
					else {
						io_FormatTextBuffer(text_c, 0x1a56, *sel);
					}
					if (((int (*)(char*, int)) d2_ShowModalMessageBox)(text_c, 1) != 0) {
						char msg[0xf8];
						memset(msg, 0, sizeof(msg));
						msg[4] = 0x6f;
						msg[0x36] = 2;
						((HE_MESSAGE_HEADER*) msg)->f_8.s32 = gm_EntitySlotTable[gm_LocalPlayerSlot].f4;
						((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (building + 1);
						*(int*) (msg + 0x5c) = ((ENTITY_SLOT*) sel)->entity_id.s32;
						*(int*) (msg + 0x58) = gm_EntitySlotTable[gm_LocalPlayerSlot].f4;
						cm_SendCopyEntityData(msg);
					}
				}
			}
			else {
				for (i = 0; i < 4; i++) {
					if (d2_CurrentElementId == buttons[i]) {
						ent = gm_LookupEntityRecordById(ids[i]);
						act = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 1, acts[i]);
						d2_SetFormVisibility(dlg, 0);
						d2_RunGeliebteDetailDialog(&gm_EntitySlotTable[gm_LocalPlayerSlot], ent, act);
						d2_SetFormVisibility(dlg, 1);
						break;
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowGeliebteDialog, 0x67fff) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#undef gm_EntitySlotTable

/* ADDRESS: GOLDTL 0x005a0250 */
/* ADDRESS: GOLDDETL 0x005850d0 */
/* ADDRESS: GOLDDE 0x00596f90 */
/* ADDRESS: GOLD 0x00597070 */
void d2_RunGeliebteHud(int building)
{
	int status;
	int value;

	status = main_RunFrameLoop((void*) d2_RunGeliebteHud, (const char*) 0x67fff);
	if (status == 0) {
		return;
	}
	while (status != 0) {
		value = RegisterStatusText("contact_GELIEBTE", (int) txt_TextEntries[6734], 0x16);
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == value) {
			d2_ShowGeliebteDialog((char*) building);
		}
		status = main_RunFrameLoop((void*) d2_RunGeliebteHud, (const char*) 0x67fff);
	}
}

/* ADDRESS: GOLD 0x005970d0 */
/* ADDRESS: GOLDTL 0x005a02b0 */
/* ADDRESS: GOLDDETL 0x00585130 */
/* ADDRESS: GOLDDE 0x00596ff0 */
void d2_RunMeisterpruefungDialog(void)
{
	float grade;
	int info[4];
	char msg[0xf8];
	char text[0x100];
	ENTITY_SLOT* slot;
	int h;
	int n;
	int mode;
	int d;
	int base;
	int r;

	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]);
	n = gm_GetOppositeStatIndex(slot->occupation_code.u8) + 1;
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\wohnsitz\\meisterpruefung");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_ResetUiInputAndBounds();
	grade = gm_CalcActionCompletionTime(gm_LocalPlayerSlot, info);
	r = (int) he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x26);
	if (r == 0 && grade >= 1.0 && n <= 6) {
		base = slot->gender.c != 0 ? 0x18f : 0x130;
		gm_MapEntityStatRange(slot->occupation_code.u8);
		d2_SetForm(h, 1);
		io_AppendText((char*) (0x15bb));
		d2_SetForm(h, 2);
		io_AppendText((char*) (0x15bf), slot->entity_index.u16, 4, base + slot->occupation_code.u8 - 1);
		if (n % 2 != 0) {
			io_AppendText((char*) (0x15c0));
		}
		d2_SetForm(h, 3);
		io_AppendText((char*) (0x15c1));
	}
	else if (r != 0) {
		d2_SetForm(h, 1);
		io_AppendText((char*) (0x15bb));
		d2_SetForm(h, 2);
		if (slot->gender.c != 0) {
			base = 0x18f;
		}
		else {
			base = 0x130;
		}
		io_AppendText((char*) (0x15bd), slot->entity_index.u16, base + slot->occupation_code.u8 - 1);
	}
	else {
		if (n >= 7) {
			d2_SetForm(h, 1);
			io_AppendText((char*) (0x15bb));
			d2_SetForm(h, 2);
			io_AppendText((char*) (0x15be), slot->entity_index.u16);
		}
		else {
			d2_SetForm(h, 1);
			io_AppendText((char*) (0x15bb));
			d2_SetForm(h, 2);
			io_AppendText((char*) (0x15bc), slot->entity_index.u16, info);
			d = MEISTER_ADD_GAUGE(
				0x1c,
				MEISTER_WINDOW_HEIGHT - 0x3c,
				MEISTER_WINDOW_WIDTH - 0x40,
				0,
				0x64,
				0x83,
				0x42,
				d2_CurrentWindowId
			);
			d2_SetElementValue(d, 0, 0x64, (int) (grade * 100.0f));
		}
	}
	while (main_RunFrameLoop((void*) d2_RunMeisterpruefungDialog, 0x677c7) != 0) {
		if ((mode = d2_DialogButtonAction) != -1 && grade >= 1.0) {
			if (mode == MEISTER_CONFIRM_ACTION) {
				if (slot->f_194.s32 < 4) {
					io_FormatTextBuffer(text, 0x74, 4);
					d2_ShowModalMessageBox(text, 4);
				}
				else {
					gm_ModifyHealth(slot->entity_id.s32, -4);
					memset(msg, 0, sizeof(msg));
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 = slot->entity_id.s32;
					msg[4] = 0x26;
					((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
					msg[0x36] = 9;
					*(int*) (msg + 0x58) = slot->entity_id.s32;
					*(pos14_7f4c00*) (msg + 0x28) = gm_GameTime;
					gm_AddTime(msg + 0x28, 2, 0, 0);
					cm_SendCopyEntityData(msg);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (mode == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDDETL 0x005854b0 */
/* ADDRESS: GOLD 0x00597460 */
/* ADDRESS: GOLDDE 0x00597380 */
void d2_OpenSpionageTargetPicker(void)
{
	Query_d2_OpenSpionageTargetPicker q;
	char buf[0x80];

	memset(&q, 0, sizeof(q));
	q.x4 = 0x400;
	q.x10 = 6;
	q.mask = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(buf, 0x16f9);
	d2_OpenTargetPicker(&q, buf, 0, (void*) d2_RunSpionageDialog);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x005a06a0 */
/* ADDRESS: GOLDDETL 0x00585520 */
/* ADDRESS: GOLDDE 0x005973f0 */
void d2_ShowWeinkellerDialog(void)
{
	char* slot;
	int h;
	int n;
	int mode;

	slot = (char*) &gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c;
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\wohnsitz\\weinkeller");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x42cf));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x42d1));
	while (main_RunFrameLoop((void*) d2_ShowWeinkellerDialog, 0x677c7) != 0) {
		if (*&io_RightButtonReleased != 0) {
			*&d2_DialogCloseRequested = 1;
		}
		else if (*(char*) ((int) &io_RightButtonReleased + 0xe21) != 0) {
			*&d2_DialogCloseRequested = 1;
		}
		else if ((mode = *&d2_DialogButtonAction) == WEINKELLER_OK_ACTION) {
			n = 0;
			if (gm_CountChildren(slot, &n) != 0) {
				gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) slot)->entity_index.u16, -2000);
			}
			else {
				d2_ShowModalMessageBox((char*) *(int*) ((int) &txt_TextEntries + (n != 0 ? 0x42d3 : 0x42d2) * 4), 0);
				*&d2_DialogCloseRequested = 1;
			}
		}
		else if (mode == 1) {
			*&d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}

/* ADDRESS: GOLDDETL 0x00585640 */
/* ADDRESS: GOLDDE 0x00597500 */
void d2_RunCharacterActionsHud(char* e, int mode)
{
	int handwerk;
	int suicide;
	int verhandeln;
	int beweis;
	int meister;
	int spionage;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunCharacterActionsHud, 0x67fff) != 0) {
		if (d2_IsTutorialActionAllowed(8) == 1) {
			verhandeln = RegisterStatusText("contact_VERHANDELN", (int) txt_TextEntries[8190], 0xc);
			handwerk = RegisterStatusText("contact_HANDWERKSKUNST", (int) txt_TextEntries[8176], 0xc);
		}
		else {
			verhandeln = 0;
			handwerk = 0;
		}
		if (d2_IsTutorialInactive() == 1) {
			beweis = RegisterStatusText("contact_BEWEISBUCH", (int) txt_TextEntries[5950], 0xc);
			spionage = RegisterStatusText("contact_SPIONAGE", (int) txt_TextEntries[5880], 0x17);
			meister = RegisterStatusText("contact_MEISTERPRUEFUNG", (int) txt_TextEntries[8180], 0xc);
			suicide = RegisterStatusText("contact_SELBSTMORD", (int) txt_TextEntries[17108], 0x24);
		}
		else {
			beweis = 0;
			spionage = 0;
			meister = 0;
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == verhandeln) {
				d2_RunTalenteDialog(e, mode, 0);
			}
			else if (sv_ClickedObjekt == handwerk) {
				d2_RunTalenteDialog(e, mode, 1);
			}
			else if (sv_ClickedObjekt == beweis) {
				d2_RunOwnBeweiseSichtenDialog(e);
			}
			else if (sv_ClickedObjekt == meister) {
				((void (*)(char*)) d2_RunMeisterpruefungDialog)(e);
			}
			else if (sv_ClickedObjekt == spionage) {
				((void (*)(char*)) d2_OpenSpionageTargetPicker)(e);
			}
			else if (sv_ClickedObjekt == suicide) {
				((void (*)(char*)) d2_ShowWeinkellerDialog)(e);
			}
		}
		else if (main_DebugHotkeysEnabled != 0 && io_LastKeyScancode == 0x2d) {
			d2_ShowGeliebteDialog(e);
		}
	}
}

/* ADDRESS: GOLDDETL 0x005857e0 */
/* ADDRESS: GOLDDE 0x005976a0 */
void d2_ShowWirtshausRules(void)
{
	int h;
	int a;

	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\Wirtshaus\\WS_regeln");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 2);
	a = d2_CurrentWindowId;
	d2_SetForm(h, 3);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, a, 0x767);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1889));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x188a));
	while (main_RunFrameLoop(d2_ShowWirtshausRules, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}

/* ADDRESS: GOLDDETL 0x005858c0 */
/* ADDRESS: GOLDDE 0x00597780 */
void d2_RenderDialogIconsAndText(int a)
{
	int i;
	int x;
	int y;

	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	io_AppendText("$C$Z%s", a);
	i = 0;
	x = 0x1c;
	y = 0x1d;
	while (i < 3) {
		((void (*)(int, int, int, int))
			 d2_AddElementToWindow)(x, y, ((unsigned short (*)(int)) gm_RandomMod)(6) + 0x75b, d2_CurrentWindowId);
		i++;
		if (i % 8 == 0) {
			x = 0;
		}
		else {
			x += 0x3a;
		}
		y = i > 7 ? 0x46 : 0x1d;
	}
}

/* ADDRESS: GOLDTL 0x005a0ad0 */
/* ADDRESS: GOLDDETL 0x00585950 */
/* ADDRESS: GOLDDE 0x00597810 */
void d2_RenderDiceRollIcons(int a, unsigned char* p)
{
	int y, x, i;

	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	io_AppendText("$C$Z%s", a);

	if (*(char*) (*(int*) p + 2) == 6) {
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < p[4]) {
			((void (*)(int, int, int, int)) d2_AddElementToWindow)(x, y, p[0xc + i] + 0x75a, d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = i > 7 ? 0x46 : 0x1d;
		}
		((void (*)(int, int, int, int)) d2_AddElementToWindow)(
			x,
			y,
			((unsigned short (*)(unsigned short)) gm_RandomMod)(6) + 0x75b,
			d2_CurrentWindowId
		);
	}
	else {
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < p[4]) {
			((void (*)(int, int, int, int)) d2_AddElementToWindow)(x, y, 0x761, d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = i > 7 ? 0x46 : 0x1d;
		}
		((void (*)(int, int, int, int)) d2_AddElementToWindow)(
			x,
			y,
			((unsigned short (*)(unsigned short)) gm_RandomMod)(6) + 0x75b,
			d2_CurrentWindowId
		);
	}
}

/* ADDRESS: GOLDDETL 0x00585a60 */
/* ADDRESS: GOLDDE 0x00597920 */
void d2_RenderPlayerDiceIcons(int text, unsigned char* player)
{
	int i;
	int x;
	int y;

	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	io_AppendText("$C$Z%s", text);
	i = 0;
	x = 0x1c;
	if (*(char*) (*(int*) player + 2) == 6) {
		y = 0x1d;
		while (i < player[4]) {
			((void (*)(int, int, int, int)) d2_AddElementToWindow)(x, y, player[0xc + i] + 0x75a, d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = i > 7 ? 0x46 : 0x1d;
		}
	}
	else {
		y = 0x1d;
		while (i < player[4]) {
			((void (*)(int, int, int, int)) d2_AddElementToWindow)(x, y, 0x761, d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = i > 7 ? 0x46 : 0x1d;
		}
	}
}

/* ADDRESS: GOLDTL 0x005a0cd0 */
/* ADDRESS: GOLD 0x00597af0 */
/* ADDRESS: GOLDDETL 0x00585b50 */
/* ADDRESS: GOLDDE 0x00597a10 */
void d2_ShowWirtshausDiceStep(
	unsigned char* a0,
	unsigned char* a1,
	int mode,
	int windowId,
	int formId,
	int duration,
	int a6
)
{
	unsigned int start;
	char buf[256];
	int step;
	unsigned int last;

	step = 2;
	if (a6 == 0) {
		switch (mode) {
		case 1:
			io_FormatTextBuffer(buf, 0x1883, *(int*) a1 + 0x30);
			start = gm_GameTicks;
			last = gm_GameTicks;
			while (start + duration > gm_GameTicks) {
				main_RunFrameLoop(0, 0x777c7);
				if (!*((char*) &gm_EntityIdField + (*&gm_LocalPlayerSlot) * 0x21c + 4)) {
					break;
				}
				if (last + step < gm_GameTicks) {
					d2_SetForm(windowId, formId);
					d2_RenderDialogIconsAndText((int) buf);
					step += step / 2;
					last = gm_GameTicks;
				}
			}
			break;
		case 2:
			io_FormatTextBuffer(buf, 0x1884, *(int*) a1 + 0x30, *(int*) (a0 + 4));
			start = gm_GameTicks;
			last = gm_GameTicks;
			while (start + duration > gm_GameTicks) {
				main_RunFrameLoop(0, 0x777c7);
				if (!*((char*) &gm_EntityIdField + (*&gm_LocalPlayerSlot) * 0x21c + 4)) {
					break;
				}
				if (last + step < gm_GameTicks) {
					d2_SetForm(windowId, formId);
					d2_RenderDiceRollIcons((int) buf, a1);
					step += step / 2;
					last = gm_GameTicks;
				}
			}
			break;
		case 3:
			io_FormatTextBuffer(buf, 0x1885, *(int*) a1 + 0x30, *(int*) (a0 + 4));
			start = gm_GameTicks;
			last = gm_GameTicks;
			d2_SetForm(windowId, formId);
			d2_RenderPlayerDiceIcons((int) buf, a1);
			while (start + duration > gm_GameTicks) {
				if (!*((char*) &gm_EntityIdField + (*&gm_LocalPlayerSlot) * 0x21c + 4)) {
					break;
				}
				main_RunFrameLoop(0, 0x777c7);
			}
			break;
		case 4:
			io_FormatTextBuffer(buf, 0x1886, *(int*) a1 + 0x30, *(int*) (a0 + 4));
			start = gm_GameTicks;
			last = gm_GameTicks;
			d2_SetForm(windowId, formId);
			d2_RenderPlayerDiceIcons((int) buf, a1);
			while (start + duration > gm_GameTicks) {
				if (!*((char*) &gm_EntityIdField + (*&gm_LocalPlayerSlot) * 0x21c + 4)) {
					break;
				}
				main_RunFrameLoop(0, 0x777c7);
			}
			break;
		}
	}
	else {
		switch (mode) {
		case 1:
			io_FormatTextBuffer(buf, 0x1883, *(int*) a1 + 0x30);
			break;
		case 2:
			io_FormatTextBuffer(buf, 0x1884, *(int*) a1 + 0x30, *(int*) (a0 + 4));
			break;
		case 3:
			io_FormatTextBuffer(buf, 0x1885, *(int*) a1 + 0x30, *(int*) (a0 + 4));
			break;
		case 4:
			io_FormatTextBuffer(buf, 0x1886, *(int*) a1 + 0x30, *(int*) (a0 + 4));
			break;
		}
		start = gm_GameTicks;
		last = gm_GameTicks;
		d2_SetForm(windowId, formId);
		d2_RenderPlayerDiceIcons((int) buf, a1);
		while (start + duration > gm_GameTicks) {
			if (!(*((char*) &gm_EntityIdField + (*&gm_LocalPlayerSlot) * 0x21c + 4))) {
				break;
			}
			main_RunFrameLoop(0, 0x777c7);
		}
	}
}

#if defined(REBREW_GOLD)
#define d2_AddElementToWindow ((int (*)()) d2_AddElementToWindow)
#endif
/* ADDRESS: GOLD 0x00597f50 */
/* ADDRESS: GOLDTL 0x005a1130 */
/* ADDRESS: GOLDDETL 0x00585fb0 */
/* ADDRESS: GOLDDE 0x00597e70 */
int d2_ShowWirtshausRoundResult(char* a0, int window)
{
	char* self;
	int i;
	int x;
	int y;

	d2_SetForm(window, 2);
	d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
	d2_SetForm(window, 3);
	d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
	self = a0;

	if (*(unsigned char*) (*(char**) (self + 0xc) + 2) == 6) {
		d2_SetForm(window, 3);
		io_AppendText("$C$Z%s", *(char**) (self + 0xc) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x10)) {
			d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x18 + i) + 0x75a, *&d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}
	else {
		d2_SetForm(window, 2);
		io_AppendText("$C$Z%s", *(char**) (self + 0xc) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x10)) {
			if (*(int*) (self + 0x28) == 4) {
				d2_AddElementToWindow(x, y, 0x761, *&d2_CurrentWindowId);
			}
			else {
				d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x18 + i) + 0x75a, *&d2_CurrentWindowId);
			}
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}

	if (*(unsigned char*) (*(char**) (self + 0x30) + 2) == 6) {
		d2_SetForm(window, 3);
		io_AppendText("$C$Z%s", *(char**) (self + 0x30) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x34)) {
			d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x3c + i) + 0x75a, *&d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}
	else {
		d2_SetForm(window, 2);
		io_AppendText("$C$Z%s", *(char**) (self + 0x30) + 0x30);
		i = 0;
		x = 0x1c;
		y = 0x1d;
		while (i < *(unsigned char*) (self + 0x34)) {
			if (*(int*) (self + 0x28) == 4) {
				d2_AddElementToWindow(x, y, 0x761, *&d2_CurrentWindowId);
			}
			else {
				d2_AddElementToWindow(x, y, *(unsigned char*) (self + 0x3c + i) + 0x75a, *&d2_CurrentWindowId);
			}
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = 0x1d + (i > 7 ? 0x29 : 0);
		}
	}

	d2_SetForm(window, 4);
	d2_ClearWindowChildren(*&d2_CurrentWindowId, 1);
	if ((*(int*) (self + 8) == 5 && *(unsigned char*) (*(char**) (self + 0xc) + 2) == 6) ||
		(*(int*) (self + 8) == 6 && *(unsigned char*) (*(char**) (self + 0x30) + 2) == 6)) {
		return io_AppendText((char*) (0x1887), *(int*) (self + 0x54));
	}
	return io_AppendText((char*) (0x1888), *(int*) (self + 0x54) / 2);
}
#if defined(REBREW_GOLD)
#undef d2_AddElementToWindow
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)()) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetFormVisibility ((int (*)()) d2_SetFormVisibility)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)()) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetOverlayAnimation ((int (*)()) d2_SetOverlayAnimation)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((int (*)()) cm_RequestTransferCurrencyNoKill)
#endif
#if defined(REBREW_GOLD)
#define gm_GetEntityTableEntry ((int (*)()) gm_GetEntityTableEntry)
#endif
#if defined(REBREW_GOLD)
#define gm_AmountToUnits ((int (*)(int, unsigned char)) gm_AmountToUnits)
#endif
#if defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)()) io_FormatTextBuffer)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowWirtshausRules ((int (*)()) d2_ShowWirtshausRules)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)()) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetFormVisibility ((int (*)()) d2_SetFormVisibility)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)()) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetOverlayAnimation ((int (*)()) d2_SetOverlayAnimation)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((int (*)()) cm_RequestTransferCurrencyNoKill)
#endif
#if !defined(REBREW_GOLD)
#define gm_GetEntityTableEntry ((int (*)()) gm_GetEntityTableEntry)
#endif
#if !defined(REBREW_GOLD)
#define gm_AmountToUnits ((int (*)(int, unsigned char)) gm_AmountToUnits)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)()) io_FormatTextBuffer)
#endif
#if !defined(REBREW_GOLD)
#define d2_ShowWirtshausRules ((int (*)()) d2_ShowWirtshausRules)
#endif
/* ADDRESS: GOLD 0x00598250 */
/* ADDRESS: GOLDDE 0x00598170 */
void d2_ShowWirtshausDialog(void)
{
	int* dice_option_cursor;
	int wealth_offer_item_or_dice_option;
	int selected_item_id;
	int* guest_dice_player;
	unsigned int windowId;
	int player_profile_or_second_offer_item;
	int third_offer_item_id;
	unsigned int offer_kind_dice_action_or_text_handle;
	int offer_declined_or_refresh_needed;
	int decline_offer_item_id;
	int local_goes_first_or_action_complete;
	int accept_offer_item_id;
	int rules_item_id;
	int local_player_entity;
	int remaining_dice_options;
	unsigned char dice_frame[0x324];
	unsigned char frame[0x58];
	offer_price = 0;
	offer_declined_or_refresh_needed = 1;
	local_player_entity = (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_BASE;
	memset(offer_fields_after_price, 0, 0x54);
	accept_offer_item_id = -1;
	decline_offer_item_id = -1;
	rules_item_id = -1;
	wealth_offer_item_or_dice_option =
		gm_AmountToUnits(gm_CalcPersonWealth((unsigned short) (*&gm_LocalPlayerSlot)), (*&gm_ActiveTownIndex));
	player_profile_or_second_offer_item = gm_GetEntityTableEntry(local_player_entity);
	windowId = d2_LoadForm(0, 0, (char*) WIRT_INTRO_FORM);
	d2_SetForm(windowId, 0);
	d2_InitWindowBounds((*&d2_CurrentWindowId));
	d2_CenterDialogWindows(windowId);
	d2_SetForm(windowId, 1);
	d2_SetOverlayAnimation(0, 0);
	io_AppendText((char*) (0x1874));
	if ((gm_RandomFloat01() < *(float*) (player_profile_or_second_offer_item + 0x5c)) && ((*&gm_GameTimeHour) > 0xb) &&
		(wealth_offer_item_or_dice_option >= 10000)) {
		d2_SetForm(windowId, 2);
		io_AppendText((char*) (0x1876));
		d2_SetForm(windowId, 3);
		rules_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x1877)));
		accept_offer_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x1878)));
		decline_offer_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x1879)));
		*(float*) (player_profile_or_second_offer_item + 0x5c) =
			*(float*) (player_profile_or_second_offer_item + 0x5c) * 0.66f - 0.1f;
	}
	else {
		d2_SetForm(windowId, 2);
		io_AppendText((char*) (0x1875));
		offer_declined_or_refresh_needed = 1;
		if ((*&gm_GameTimeHour) > 0xb) {
			*(float*) (player_profile_or_second_offer_item + 0x5c) =
				*(float*) (player_profile_or_second_offer_item + 0x5c) * 0.66f - 0.02f;
		}
	}
	(*&d2_DialogButtonAction) = -1;
	do {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
			offer_declined_or_refresh_needed = 1;
		}
		else if ((*&d2_DialogButtonAction) != -1) {
			selected_item_id = (*(int*) WIRT_CHOICE_ID);
			if (selected_item_id == decline_offer_item_id) {
				d2_DialogCloseRequested = 1;
				offer_declined_or_refresh_needed = 1;
			}
			else if (selected_item_id == accept_offer_item_id) {
				d2_DialogCloseRequested = 1;
				offer_declined_or_refresh_needed = 0;
			}
			else if (selected_item_id == rules_item_id) {
				d2_SetFormVisibility(windowId, 0);
				d2_ShowWirtshausRules();
				d2_SetFormVisibility(windowId, 1);
			}
		}
	} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x677c7));
	if ((!offer_declined_or_refresh_needed) &&
		(*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE))) {
		d2_SetForm(windowId, 3);
		io_AppendText((char*) (WIRT_EMPTY_TEXT));
		wealth_offer_item_or_dice_option = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x187a)));
		player_profile_or_second_offer_item = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x187b)));
		third_offer_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x187c)));
		(*&d2_DialogButtonAction) = -1;
		do {
			if ((*&d2_DialogButtonAction) != -1) {
				offer_kind_dice_action_or_text_handle = 1;
				if (d2_CurrentElementId == wealth_offer_item_or_dice_option) {
					offer_kind_dice_action_or_text_handle = 1;
				}
				else if (d2_CurrentElementId == player_profile_or_second_offer_item) {
					offer_kind_dice_action_or_text_handle = 2;
				}
				else if (d2_CurrentElementId == third_offer_item_id) {
					offer_kind_dice_action_or_text_handle = 4;
				}
				gm_ResolveWirtshausOffer(local_player_entity, &offer_price, offer_kind_dice_action_or_text_handle);
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
		if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
			d2_SetForm(windowId, 2);
			io_AppendText((char*) (WIRT_EMPTY_TEXT));
			if (offer_fields_after_price[2] == local_player_entity) {
				io_AppendText((char*) (0x187e), offer_price);
			}
			else {
				io_AppendText((char*) (0x187d), offer_price);
			}
			d2_SetForm(windowId, 3);
			io_AppendText((char*) (WIRT_EMPTY_TEXT));
			io_AppendText((char*) (0x187f));
			(*&d2_DialogButtonAction) = -1;
			do {
				if ((*&d2_DialogButtonAction) == 0) {
					d2_DialogCloseRequested = 1;
				}
			} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
			if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
				d2_DestroyForm(windowId);
				dice_options[0] = -1;
				dice_options[1] = 2;
				dice_options[2] = 0;
				first_dice_option_text = 0;
				memset((char*) dice_options + 0xd, 0, 0xff);
				second_dice_option_item_id = 0xffffffff;
				second_dice_option_action = 3;
				second_dice_option_aux = 0;
				second_dice_option_text = 0;
				rules_item_id = 1;
				memset((char*) &second_dice_option_item_id + 0xd, 0, 0xff);
				third_dice_option_item_id = 0xffffffff;
				third_dice_option_action = 4;
				third_dice_option_aux = 0;
				third_dice_option_text = 0;
				memset((char*) &third_dice_option_item_id + 0xd, 0, 0xff);
				io_FormatTextBuffer(&first_dice_option_text, 0x1880, offer_fields_after_price[0]);
				io_FormatTextBuffer(&second_dice_option_text, 0x1881, offer_fields_after_price[0]);
				io_FormatTextBuffer(&third_dice_option_text, 0x1882);
				if (local_player_entity == offer_fields_after_price[2]) {
					decline_offer_item_id = (int) &offer_fields_after_price[2];
					guest_dice_player = buyer_dice_player;
					local_goes_first_or_action_complete = 1;
				}
				else {
					guest_dice_player = &offer_fields_after_price[2];
					decline_offer_item_id = (int) buyer_dice_player;
					local_goes_first_or_action_complete = 0;
				}
				windowId = d2_LoadForm(0, 0, (char*) WIRT_GAME_FORM);
				d2_SetForm(windowId, 0);
				d2_InitWindowBounds((*&d2_CurrentWindowId));
				d2_CenterDialogWindows(windowId);
				d2_SetForm(windowId, 1);
				d2_SetOverlayAnimation(0, 0);
				io_AppendText((char*) (0x1874));
				seller_dice_action = 0;
				buyer_dice_action = 0;
				if (local_goes_first_or_action_complete) {
					d2_ShowWirtshausDiceStep(
						(unsigned char*) &offer_price,
						(unsigned char*) local_dice_player,
						1,
						windowId,
						3,
						0x96,
						0
					);
				}
				else {
					d2_ShowWirtshausDiceStep(
						(unsigned char*) &offer_price,
						(unsigned char*) guest_dice_player,
						1,
						windowId,
						2,
						0x96,
						0
					);
				}
				if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
					gm_ExecuteDiceStage(&offer_price, offer_fields_after_price[2], 1);
					gm_UpdateDiceGameState(&offer_price);
					if (local_goes_first_or_action_complete) {
						d2_ShowWirtshausDiceStep(
							(unsigned char*) &offer_price,
							(unsigned char*) local_dice_player,
							1,
							windowId,
							3,
							0x14,
							1
						);
					}
					else {
						d2_ShowWirtshausDiceStep(
							(unsigned char*) &offer_price,
							(unsigned char*) guest_dice_player,
							1,
							windowId,
							2,
							0x14,
							1
						);
					}
					if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
						if (local_goes_first_or_action_complete) {
							d2_ShowWirtshausDiceStep(
								(unsigned char*) &offer_price,
								(unsigned char*) guest_dice_player,
								1,
								windowId,
								2,
								0x96,
								0
							);
						}
						else {
							d2_ShowWirtshausDiceStep(
								(unsigned char*) &offer_price,
								(unsigned char*) local_dice_player,
								1,
								windowId,
								3,
								0x96,
								0
							);
						}
						if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
							gm_ExecuteDiceStage(&offer_price, buyer_dice_player[0], 1);
							gm_UpdateDiceGameState(&offer_price);
							if (local_goes_first_or_action_complete) {
								d2_ShowWirtshausDiceStep(
									(unsigned char*) &offer_price,
									(unsigned char*) guest_dice_player,
									1,
									windowId,
									2,
									0x14,
									1
								);
							}
							else {
								d2_ShowWirtshausDiceStep(
									(unsigned char*) &offer_price,
									(unsigned char*) local_dice_player,
									1,
									windowId,
									3,
									0x14,
									1
								);
							}
							if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
								if ((offer_fields_after_price[1] != 5) && (offer_fields_after_price[1] != 6)) {
									if (!local_goes_first_or_action_complete) {
										offer_kind_dice_action_or_text_handle =
											ai_EvalBlackjackAction(&offer_price, *guest_dice_player);
										d2_ShowWirtshausDiceStep(
											(unsigned char*) &offer_price,
											(unsigned char*) guest_dice_player,
											offer_kind_dice_action_or_text_handle,
											windowId,
											2,
											0x96,
											0
										);
										if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c +
													  WIRT_ENTITY_ACTIVE)) {
											gm_ExecuteDiceStage(
												&offer_price,
												*guest_dice_player,
												offer_kind_dice_action_or_text_handle
											);
											gm_UpdateDiceGameState(&offer_price);
											d2_ShowWirtshausDiceStep(
												(unsigned char*) &offer_price,
												(unsigned char*) guest_dice_player,
												offer_kind_dice_action_or_text_handle,
												windowId,
												2,
												0x14,
												1
											);
											if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c +
														  WIRT_ENTITY_ACTIVE)) {
												goto reset_turn_input;
											}
										}
										goto destroy_tavern_dialog;
									}
								reset_turn_input:
									local_goes_first_or_action_complete = 0;
									(*&d2_DialogButtonAction) = -1;
									do {
										if (local_goes_first_or_action_complete) {
											d2_DialogCloseRequested = 1;
										}
										else if (rules_item_id) {
											rules_item_id = 0;
											d2_SetForm(windowId, 4);
											d2_ClearWindowChildren((*&d2_CurrentWindowId), 1);
											io_AppendText((char*) (WIRT_EMPTY_TEXT));
											dice_option_cursor = dice_options;
											remaining_dice_options = 3;
											do {
												if (gm_IsDiceStageValid(
														&offer_price,
														local_player_entity,
														dice_option_cursor[1]
													)) {
													offer_kind_dice_action_or_text_handle =
														io_AppendText((char*) &dice_option_cursor[3]);
													*dice_option_cursor = d2_GetWindowListItem(
														windowId,
														4,
														offer_kind_dice_action_or_text_handle
													);
												}
												else {
													*dice_option_cursor = -1;
												}
												dice_option_cursor = &dice_option_cursor[0x43];
												remaining_dice_options -= 1;
											} while (remaining_dice_options);
										}
										else if ((*&d2_DialogButtonAction) != -1) {
											selected_item_id = (*(int*) WIRT_CHOICE_ID);
											wealth_offer_item_or_dice_option = 0;
											dice_option_cursor = dice_options;
											do {
												if (selected_item_id == *dice_option_cursor) {
													rules_item_id = 1;
													d2_SetForm(windowId, 4);
													io_AppendText((char*) (WIRT_EMPTY_TEXT));
													d2_ClearWindowChildren((*&d2_CurrentWindowId), 1);
													d2_ShowWirtshausDiceStep(
														(unsigned char*) &offer_price,
														(unsigned char*) local_dice_player,
														dice_options[wealth_offer_item_or_dice_option * 0x43 + 1],
														windowId,
														3,
														0x96,
														0
													);
													gm_ExecuteDiceStage(
														&offer_price,
														local_player_entity,
														dice_options[wealth_offer_item_or_dice_option * 0x43 + 1]
													);
													gm_UpdateDiceGameState(&offer_price);
													d2_ShowWirtshausDiceStep(
														(unsigned char*) &offer_price,
														(unsigned char*) local_dice_player,
														dice_options[wealth_offer_item_or_dice_option * 0x43 + 1],
														windowId,
														3,
														0x14,
														1
													);
													if ((offer_fields_after_price[1] != 5) &&
														(offer_fields_after_price[1] != 6)) {
														offer_kind_dice_action_or_text_handle =
															ai_EvalBlackjackAction(&offer_price, *guest_dice_player);
														d2_ShowWirtshausDiceStep(
															(unsigned char*) &offer_price,
															(unsigned char*) guest_dice_player,
															offer_kind_dice_action_or_text_handle,
															windowId,
															2,
															0x96,
															0
														);
														gm_ExecuteDiceStage(
															&offer_price,
															*guest_dice_player,
															offer_kind_dice_action_or_text_handle
														);
														gm_UpdateDiceGameState(&offer_price);
														d2_ShowWirtshausDiceStep(
															(unsigned char*) &offer_price,
															(unsigned char*) guest_dice_player,
															offer_kind_dice_action_or_text_handle,
															windowId,
															2,
															0x14,
															1
														);
														if ((offer_fields_after_price[1] != 5) &&
															(offer_fields_after_price[1] != 6)) {
															break;
														}
													}
													local_goes_first_or_action_complete = 1;
													break;
												}
												wealth_offer_item_or_dice_option += 1;
												dice_option_cursor = &dice_option_cursor[0x43];
											} while (wealth_offer_item_or_dice_option < 3);
										}
									} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
								}
								if (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE)) {
									d2_ShowWirtshausRoundResult(&offer_price, windowId);
									if (((offer_fields_after_price[1] == 5 &&
										  local_player_entity == offer_fields_after_price[2]) ||
										 (offer_fields_after_price[1] == 6 &&
										  local_player_entity == buyer_dice_player[0]))) {
										cm_RequestTransferCurrencyNoKill(
											((ENTITY_SLOT*) local_player_entity)->entity_id.u32,
											0xffffffff,
											0,
											round_payout
										);
									}
									do {
										if (io_RightButtonReleased) {
											d2_DialogCloseRequested = 1;
										}
									} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
								}
							}
						}
					}
				}
			}
		}
	}
destroy_tavern_dialog:
	d2_DestroyForm(windowId);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef d2_ShowWirtshausRules
#endif
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef gm_AmountToUnits
#endif
#if !defined(REBREW_GOLD)
#undef gm_GetEntityTableEntry
#endif
#if !defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetOverlayAnimation
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetFormVisibility
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowWirtshausRules
#endif
#if defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if defined(REBREW_GOLD)
#undef gm_AmountToUnits
#endif
#if defined(REBREW_GOLD)
#undef gm_GetEntityTableEntry
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if defined(REBREW_GOLD)
#undef d2_SetOverlayAnimation
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_SetFormVisibility
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)()) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetFormVisibility ((int (*)()) d2_SetFormVisibility)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)()) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetOverlayAnimation ((int (*)()) d2_SetOverlayAnimation)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((int (*)()) cm_RequestTransferCurrencyNoKill)
#endif
#if defined(REBREW_GOLD)
#define gm_GetEntityTableEntry ((int (*)()) gm_GetEntityTableEntry)
#endif
#if defined(REBREW_GOLD)
#define gm_AmountToUnits ((int (*)(int, unsigned char)) gm_AmountToUnits)
#endif
#if defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)()) io_FormatTextBuffer)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowWirtshausRules ((int (*)()) d2_ShowWirtshausRules)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)()) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetFormVisibility ((int (*)()) d2_SetFormVisibility)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((int (*)()) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetOverlayAnimation ((int (*)()) d2_SetOverlayAnimation)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((int (*)()) cm_RequestTransferCurrencyNoKill)
#endif
#if !defined(REBREW_GOLD)
#define gm_GetEntityTableEntry ((int (*)()) gm_GetEntityTableEntry)
#endif
#if !defined(REBREW_GOLD)
#define gm_AmountToUnits ((int (*)(int, unsigned char)) gm_AmountToUnits)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)()) io_FormatTextBuffer)
#endif
#if !defined(REBREW_GOLD)
#define d2_ShowWirtshausRules ((int (*)()) d2_ShowWirtshausRules)
#endif
/* ADDRESS: GOLDTL 0x005a1430 */
/* ADDRESS: GOLDDETL 0x005862b0 */
void d2_ShowWirtshausDialog(void)
{
	WirtDiceOption* dice_option_cursor;
	int wealth_offer_item_or_dice_option;
	WirtDicePlayer* local_dice_player;
	int selected_item_id;
	WirtDicePlayer* guest_dice_player;
	unsigned int windowId;
	int player_profile_or_second_offer_item;
	int third_offer_item_id;
	unsigned int offer_kind_dice_action_or_text_handle;
	int offer_declined;
	int decline_offer_item_id;
	int local_goes_first_or_action_complete;
	int accept_offer_item_id;
	int rules_item_id;
	int local_player_entity;
	int remaining_dice_options;
	WirtDeal deal;
	deal.price = 0;
	offer_declined = 1;
	local_player_entity = (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_BASE;
	memset(&deal.stake, 0, 0x54);
	accept_offer_item_id = -1;
	decline_offer_item_id = -1;
	rules_item_id = -1;
	wealth_offer_item_or_dice_option =
		gm_AmountToUnits(gm_CalcPersonWealth((unsigned short) (*&gm_LocalPlayerSlot)), (*&gm_ActiveTownIndex));
	player_profile_or_second_offer_item = gm_GetEntityTableEntry(local_player_entity);
	windowId = d2_LoadForm(0, 0, (char*) WIRT_INTRO_FORM);
	d2_SetForm(windowId, 0);
	d2_InitWindowBounds((*&d2_CurrentWindowId));
	d2_CenterDialogWindows(windowId);
	d2_SetForm(windowId, 1);
	d2_SetOverlayAnimation(0, 0);
	io_AppendText((char*) (0x1874));
	if ((gm_RandomFloat01() < *(float*) (player_profile_or_second_offer_item + 0x5c)) && ((*&gm_GameTimeHour) > 0xb) &&
		(wealth_offer_item_or_dice_option >= 10000)) {
		d2_SetForm(windowId, 2);
		io_AppendText((char*) (0x1876));
		d2_SetForm(windowId, 3);
		rules_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x1877)));
		accept_offer_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x1878)));
		decline_offer_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x1879)));
		*(float*) (player_profile_or_second_offer_item + 0x5c) =
			*(float*) (player_profile_or_second_offer_item + 0x5c) * 0.66f - 0.1f;
	}
	else {
		d2_SetForm(windowId, 2);
		io_AppendText((char*) (0x1875));
		offer_declined = 1;
		if ((*&gm_GameTimeHour) > 0xb) {
			*(float*) (player_profile_or_second_offer_item + 0x5c) =
				*(float*) (player_profile_or_second_offer_item + 0x5c) * 0.66f - 0.02f;
		}
	}
	(*&d2_DialogButtonAction) = -1;
	do {
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
			offer_declined = 1;
		}
		else if ((*&d2_DialogButtonAction) != -1) {
			selected_item_id = (*(int*) WIRT_CHOICE_ID);
			if (selected_item_id == decline_offer_item_id) {
				d2_DialogCloseRequested = 1;
				offer_declined = 1;
			}
			else if (selected_item_id == accept_offer_item_id) {
				d2_DialogCloseRequested = 1;
				offer_declined = 0;
			}
			else if (selected_item_id == rules_item_id) {
				d2_SetFormVisibility(windowId, 0);
				d2_ShowWirtshausRules();
				d2_SetFormVisibility(windowId, 1);
			}
		}
	} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x677c7));
	if (offer_declined) {
		goto destroy_tavern_dialog;
	}
	if (!WIRT_LOCAL_ACTIVE) {
		goto destroy_tavern_dialog;
	}
	d2_SetForm(windowId, 3);
	io_AppendText((char*) (WIRT_EMPTY_TEXT));
	wealth_offer_item_or_dice_option = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x187a)));
	player_profile_or_second_offer_item = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x187b)));
	third_offer_item_id = d2_GetWindowListItem(windowId, 3, io_AppendText((char*) (0x187c)));
	(*&d2_DialogButtonAction) = -1;
	do {
		if ((*&d2_DialogButtonAction) != -1) {
			offer_kind_dice_action_or_text_handle = 1;
			if (d2_CurrentElementId == wealth_offer_item_or_dice_option) {
				offer_kind_dice_action_or_text_handle = 1;
			}
			else if (d2_CurrentElementId == player_profile_or_second_offer_item) {
				offer_kind_dice_action_or_text_handle = 2;
			}
			else if (d2_CurrentElementId == third_offer_item_id) {
				offer_kind_dice_action_or_text_handle = 4;
			}
			gm_ResolveWirtshausOffer(local_player_entity, &deal, offer_kind_dice_action_or_text_handle);
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
	if (!WIRT_LOCAL_ACTIVE) {
		goto destroy_tavern_dialog;
	}
	d2_SetForm(windowId, 2);
	io_AppendText((char*) (WIRT_EMPTY_TEXT));
	if (deal.seller.entity == local_player_entity) {
		io_AppendText((char*) (0x187e), deal.price);
	}
	else {
		io_AppendText((char*) (0x187d), deal.price);
	}
	d2_SetForm(windowId, 3);
	io_AppendText((char*) (WIRT_EMPTY_TEXT));
	io_AppendText((char*) (0x187f));
	(*&d2_DialogButtonAction) = -1;
	do {
		if ((*&d2_DialogButtonAction) == 2) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
	if (!WIRT_LOCAL_ACTIVE) {
		goto destroy_tavern_dialog;
	}
	d2_DestroyForm(windowId);
	{
		WirtDiceOption dice_options[3] = {{-1, 2, 0, {0}}, {-1, 3, 0, {0}}, {-1, 4, 0, {0}}};
		int refresh_needed = 1;
		io_FormatTextBuffer(dice_options[0].text, 0x1880, deal.stake);
		io_FormatTextBuffer(dice_options[1].text, 0x1881, deal.stake);
		io_FormatTextBuffer(dice_options[2].text, 0x1882);
		if (local_player_entity == deal.seller.entity) {
			local_dice_player = &deal.seller;
			guest_dice_player = &deal.buyer;
			local_goes_first_or_action_complete = 1;
		}
		else {
			guest_dice_player = &deal.seller;
			local_dice_player = &deal.buyer;
			local_goes_first_or_action_complete = 0;
		}
		windowId = d2_LoadForm(0, 0, (char*) WIRT_GAME_FORM);
		d2_SetForm(windowId, 0);
		d2_InitWindowBounds((*&d2_CurrentWindowId));
		d2_CenterDialogWindows(windowId);
		d2_SetForm(windowId, 1);
		d2_SetOverlayAnimation(0, 0);
		io_AppendText((char*) (0x1874));
		deal.seller.action = 0;
		deal.buyer.action = 0;
		if (local_goes_first_or_action_complete) {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) local_dice_player,
				1,
				windowId,
				3,
				0x96,
				0
			);
		}
		else {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) guest_dice_player,
				1,
				windowId,
				2,
				0x96,
				0
			);
		}
		if (!WIRT_LOCAL_ACTIVE) {
			goto destroy_tavern_dialog;
		}
		gm_ExecuteDiceStage(&deal, deal.seller.entity, 1);
		gm_UpdateDiceGameState(&deal);
		if (local_goes_first_or_action_complete) {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) local_dice_player,
				1,
				windowId,
				3,
				0x14,
				1
			);
		}
		else {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) guest_dice_player,
				1,
				windowId,
				2,
				0x14,
				1
			);
		}
		if (!WIRT_LOCAL_ACTIVE) {
			goto destroy_tavern_dialog;
		}
		if (local_goes_first_or_action_complete) {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) guest_dice_player,
				1,
				windowId,
				2,
				0x96,
				0
			);
		}
		else {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) local_dice_player,
				1,
				windowId,
				3,
				0x96,
				0
			);
		}
		if (!WIRT_LOCAL_ACTIVE) {
			goto destroy_tavern_dialog;
		}
		gm_ExecuteDiceStage(&deal, deal.buyer.entity, 1);
		gm_UpdateDiceGameState(&deal);
		if (local_goes_first_or_action_complete) {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) guest_dice_player,
				1,
				windowId,
				2,
				0x14,
				1
			);
		}
		else {
			d2_ShowWirtshausDiceStep(
				(unsigned char*) &deal,
				(unsigned char*) local_dice_player,
				1,
				windowId,
				3,
				0x14,
				1
			);
		}
		if (!WIRT_LOCAL_ACTIVE) {
			goto destroy_tavern_dialog;
		}
		if ((deal.state != 5) && (deal.state != 6)) {
			if (!local_goes_first_or_action_complete) {
				offer_kind_dice_action_or_text_handle = ai_EvalBlackjackAction(&deal, guest_dice_player->entity);
				d2_ShowWirtshausDiceStep(
					(unsigned char*) &deal,
					(unsigned char*) guest_dice_player,
					offer_kind_dice_action_or_text_handle,
					windowId,
					2,
					0x96,
					0
				);
				if (!WIRT_LOCAL_ACTIVE) {
					goto destroy_tavern_dialog;
				}
				gm_ExecuteDiceStage(&deal, guest_dice_player->entity, offer_kind_dice_action_or_text_handle);
				gm_UpdateDiceGameState(&deal);
				d2_ShowWirtshausDiceStep(
					(unsigned char*) &deal,
					(unsigned char*) guest_dice_player,
					offer_kind_dice_action_or_text_handle,
					windowId,
					2,
					0x14,
					1
				);
				if (!WIRT_LOCAL_ACTIVE) {
					goto destroy_tavern_dialog;
				}
			}
			local_goes_first_or_action_complete = 0;
			(*&d2_DialogButtonAction) = -1;
			do {
				if (local_goes_first_or_action_complete) {
					d2_DialogCloseRequested = 1;
				}
				else if (refresh_needed) {
					refresh_needed = 0;
					d2_SetForm(windowId, 4);
					d2_ClearWindowChildren((*&d2_CurrentWindowId), 1);
					io_AppendText((char*) (WIRT_EMPTY_TEXT));
					dice_option_cursor = dice_options;
					remaining_dice_options = 3;
					do {
						if (gm_IsDiceStageValid(&deal, local_player_entity, dice_option_cursor->action)) {
							offer_kind_dice_action_or_text_handle = io_AppendText(dice_option_cursor->text);
							dice_option_cursor->item_id =
								d2_GetWindowListItem(windowId, 4, offer_kind_dice_action_or_text_handle);
						}
						else {
							dice_option_cursor->item_id = -1;
						}
						dice_option_cursor++;
						remaining_dice_options -= 1;
					} while (remaining_dice_options);
				}
				else if ((*&d2_DialogButtonAction) != -1) {
					selected_item_id = (*(int*) WIRT_CHOICE_ID);
					wealth_offer_item_or_dice_option = 0;
					dice_option_cursor = dice_options;
					do {
						if (selected_item_id == dice_option_cursor->item_id) {
							refresh_needed = 1;
							d2_SetForm(windowId, 4);
							io_AppendText((char*) (WIRT_EMPTY_TEXT));
							d2_ClearWindowChildren((*&d2_CurrentWindowId), 1);
							d2_ShowWirtshausDiceStep(
								(unsigned char*) &deal,
								(unsigned char*) local_dice_player,
								dice_options[wealth_offer_item_or_dice_option].action,
								windowId,
								3,
								0x96,
								0
							);
							gm_ExecuteDiceStage(
								&deal,
								local_player_entity,
								dice_options[wealth_offer_item_or_dice_option].action
							);
							gm_UpdateDiceGameState(&deal);
							d2_ShowWirtshausDiceStep(
								(unsigned char*) &deal,
								(unsigned char*) local_dice_player,
								dice_options[wealth_offer_item_or_dice_option].action,
								windowId,
								3,
								0x14,
								1
							);
							if ((deal.state != 5) && (deal.state != 6)) {
								offer_kind_dice_action_or_text_handle =
									ai_EvalBlackjackAction(&deal, guest_dice_player->entity);
								d2_ShowWirtshausDiceStep(
									(unsigned char*) &deal,
									(unsigned char*) guest_dice_player,
									offer_kind_dice_action_or_text_handle,
									windowId,
									2,
									0x96,
									0
								);
								gm_ExecuteDiceStage(
									&deal,
									guest_dice_player->entity,
									offer_kind_dice_action_or_text_handle
								);
								gm_UpdateDiceGameState(&deal);
								d2_ShowWirtshausDiceStep(
									(unsigned char*) &deal,
									(unsigned char*) guest_dice_player,
									offer_kind_dice_action_or_text_handle,
									windowId,
									2,
									0x14,
									1
								);
								if ((deal.state != 5) && (deal.state != 6)) {
									break;
								}
							}
							local_goes_first_or_action_complete = 1;
							break;
						}
						wealth_offer_item_or_dice_option += 1;
						dice_option_cursor++;
					} while (wealth_offer_item_or_dice_option < 3);
				}
			} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
		}
		if (WIRT_LOCAL_ACTIVE) {
			d2_ShowWirtshausRoundResult(&deal, windowId);
			if (((deal.state == 5 && local_player_entity == deal.seller.entity) ||
				 (deal.state == 6 && local_player_entity == deal.buyer.entity))) {
				cm_RequestTransferCurrencyNoKill(
					((ENTITY_SLOT*) local_player_entity)->entity_id.u32,
					0xffffffff,
					0,
					deal.payout
				);
			}
			do {
				if (io_RightButtonReleased) {
					d2_DialogCloseRequested = 1;
				}
			} while (main_RunFrameLoop(WIRT_FRAME_CALLBACK, 0x777c7));
		}
	}
destroy_tavern_dialog:
	d2_DestroyForm(windowId);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef d2_ShowWirtshausRules
#endif
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef gm_AmountToUnits
#endif
#if !defined(REBREW_GOLD)
#undef gm_GetEntityTableEntry
#endif
#if !defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetOverlayAnimation
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetFormVisibility
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowWirtshausRules
#endif
#if defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if defined(REBREW_GOLD)
#undef gm_AmountToUnits
#endif
#if defined(REBREW_GOLD)
#undef gm_GetEntityTableEntry
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if defined(REBREW_GOLD)
#undef d2_SetOverlayAnimation
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_SetFormVisibility
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(void*, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((int (*)(int)) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define io_AppendText ((int (*)(int, ...)) io_AppendText)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((int (*)(void*)) d2_BuildPersonStatusDesc)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((void* (*)(int, int, char*) ) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((void (*)(void*, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((int (*)(int)) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define d2_ClearWindowChildren ((void (*)(int, int)) d2_ClearWindowChildren)
#endif
#if !defined(REBREW_GOLD)
#define io_AppendText ((int (*)(int, ...)) io_AppendText)
#endif
#if !defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, unsigned int)) main_RunFrameLoop)
#endif
/* ADDRESS: GOLD 0x00598c60 */
/* ADDRESS: GOLDDE 0x00598b80 */
void d2_RunStammtischDialog(int gebaeude, int* objekt)
{
	int changed;
	void* dlg;
	int* src;
	PersonCard sel[4];
	PersonCard* p;
	register int n;
	register int* q;
	int ent;
	int i;

	memset(sel, 0, sizeof(sel));
	dlg = d2_LoadForm(0, 0, "locations\\Wirtshaus\\Stammtisch");
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	src = objekt + 7;
	do {
		q = src;
		n = 0;
		changed = 0;
		p = sel;
		i = 4;
		do {
			ent = gm_LookupEntityRecordById(*q);
			if (ent != p->entity) {
				changed = 1;
			}
			if (ent != 0) {
				p->entity = ent;
				n++;
				p++;
			}
			q++;
		} while (--i);
		if (n < 4) {
			p = &sel[n];
			i = 4 - n;
			do {
				p->entity = 0;
				p++;
			} while (--i);
		}
		if (changed) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText(0x188c, gebaeude);
			if (n == 0) {
				io_AppendText(0x188e);
			}
			else {
				int width = *(short*) (d2_CurrentWindow + 8) - *(short*) (d2_FileObjTable + 0x1ebd8) * 2;
				int remainder_half;
				changed = width / 3;
				remainder_half = (width % 3) / 2;
				for (i = 0; i < n; i++) {
					int col = i % 2;
					int x = (col + 1) * changed +
							(remainder_half + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * col) - 10;
					sel[i].active = 1;
					sel[i].x = x;
					sel[i].y = (i / 2) * 130 + 100;
					d2_BuildPersonStatusDesc(&sel[i]);
					d2_DrawPersonCard(sel[i].x, sel[i].y, d2_CurrentWindowId, 0x54, &sel[i], 1);
				}
			}
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (n == 4) {
				io_AppendText(0x1892);
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunStammtischDialog, 0x677c7));
	d2_DestroyForm((int) dlg);
}
#if !defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if !defined(REBREW_GOLD)
#undef io_AppendText
#endif
#if !defined(REBREW_GOLD)
#undef d2_ClearWindowChildren
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if defined(REBREW_GOLD)
#undef io_AppendText
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(void*, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((int (*)(int)) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define io_AppendText ((int (*)(int, ...)) io_AppendText)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((int (*)(void*)) d2_BuildPersonStatusDesc)
#endif
#if defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, unsigned int)) main_RunFrameLoop)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((void* (*)(int, int, char*) ) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_SetForm ((void (*)(void*, int)) d2_SetForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((int (*)(int)) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define d2_ClearWindowChildren ((void (*)(int, int)) d2_ClearWindowChildren)
#endif
#if !defined(REBREW_GOLD)
#define io_AppendText ((int (*)(int, ...)) io_AppendText)
#endif
#if !defined(REBREW_GOLD)
#define main_RunFrameLoop ((int (*)(void*, unsigned int)) main_RunFrameLoop)
#endif
/* ADDRESS: GOLDDETL 0x00586cc0 */
/* ADDRESS: GOLDTL 0x005a1e40 */
void d2_RunStammtischDialog(int gebaeude, int* objekt)
{
	int changed;
	void* dlg;
	int* src;
	PersonCard sel[4];
	PersonCard* p;
	register int n;
	register int* q;
	int ent;
	int i;

	memset(sel, 0, sizeof(sel));
	dlg = d2_LoadForm(0, 0, "locations\\Wirtshaus\\Stammtisch");
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	src = objekt + 7;
	do {
		q = src;
		n = 0;
		changed = 0;
		p = sel;
		i = 4;
		do {
			ent = gm_LookupEntityRecordById(*q);
			if (ent != p->entity) {
				changed = 1;
			}
			if (ent != 0) {
				p->entity = ent;
				n++;
				p++;
			}
			q++;
		} while (--i);
		if (n < 4) {
			p = &sel[n];
			i = 4 - n;
			do {
				p->entity = 0;
				p++;
			} while (--i);
		}
		if (changed) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText(0x188c, gebaeude);
			if (n == 0) {
				io_AppendText(0x188e);
			}
			else {
				int width = *(int*) (d2_CurrentWindow + 0xc) - *(short*) (d2_FileObjTable + 0x1ebd8) * 2;
				int remainder_half;
				changed = width / 3;
				remainder_half = (width % 3) / 2;
				for (i = 0; i < n; i++) {
					int col = i % 2;
					int x = (col + 1) * changed +
							(remainder_half + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * col) - 10;
					sel[i].active = 1;
					sel[i].x = x;
					sel[i].y = (i / 2) * 130 + 100;
					d2_BuildPersonStatusDesc(&sel[i]);
					d2_DrawPersonCard(sel[i].x, sel[i].y, d2_CurrentWindowId, 0x54, &sel[i], 1);
				}
			}
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (n == 4) {
				io_AppendText(0x1892);
			}
		}
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunStammtischDialog, 0x677c7));
	d2_DestroyForm((int) dlg);
}
#if !defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if !defined(REBREW_GOLD)
#undef io_AppendText
#endif
#if !defined(REBREW_GOLD)
#undef d2_ClearWindowChildren
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef main_RunFrameLoop
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if defined(REBREW_GOLD)
#undef io_AppendText
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((ENTITY_SLOT * (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define gm_StartFilteredEntitySearch ((BUILDING_RECORD * (*)(int, int, int) ) gm_StartFilteredEntitySearch)
#endif
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((int (*)(void*)) d2_BuildPersonStatusDesc)
#endif
#if defined(REBREW_GOLD)
#define cm_SendLogAction ((void (*)(char*)) cm_SendLogAction)
#endif
#if defined(REBREW_GOLD)
#define cm_SendTraceEnd ((void (*)(char*)) cm_SendTraceEnd)
#endif
#if defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)(char*, int, int)) io_FormatTextBuffer)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowModalMessageBox ((int (*)(char*, int)) d2_ShowModalMessageBox)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((ENTITY_SLOT * (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define gm_StartFilteredEntitySearch ((BUILDING_RECORD * (*)(int, int, int) ) gm_StartFilteredEntitySearch)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((int (*)(void*)) d2_BuildPersonStatusDesc)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendLogAction ((void (*)(char*)) cm_SendLogAction)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendTraceEnd ((void (*)(char*)) cm_SendTraceEnd)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)(char*, int, int)) io_FormatTextBuffer)
#endif
#if !defined(REBREW_GOLD)
#define d2_ShowModalMessageBox ((int (*)(char*, int)) d2_ShowModalMessageBox)
#endif
/* ADDRESS: GOLD 0x00598ea0 */
/* ADDRESS: GOLDDE 0x00598dc0 */
void d2_RunPlayerStammtischDialog(int building, int table)
{
	int sel[4][0xe];
	int join[3];
	int win;
	int btn;
	int next;
	int i;
	int changed;
	int n;
	int found;
	int state;
	int x0;
	int y0;
	int m;
	int* p;
	int* q;
	unsigned int* ip;
	ENTITY_SLOT* ent;

	for (i = 0; i < 4; i++) {
		for (n = 0; n < 0xe; n++) {
			sel[i][n] = 0;
		}
	}
	btn = -1;
	win = d2_LoadForm(0, 0, "locations\\Wirtshaus\\Stammtisch");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	ip = (unsigned int*) (table + 0x1c);
	for (;;) {
		i = 0;
		state = 0;
		n = 0;
		changed = 0;
		p = sel[0];
		q = (int*) ip;
		for (i = 0; i < 4; i++) {
			ent = gm_LookupEntityRecordById(*q);
			if ((int) ent != p[0]) {
				changed = 1;
			}
			if (ent != 0) {
				p[0] = (int) ent;
				n++;
				p += 0xe;
				if (ent->entity_id.s32 == *(int*) ((char*) &gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
					state = 1;
				}
			}
			q++;
		}
		if (n == 4) {
			if (state == 0) {
				state = 2;
			}
		}
		else if (n < 4) {
			if (state == 0) {
				state = 3;
				next = (int) gm_StartFilteredEntitySearch(1, 0, 0x37);
				while (next != 0) {
					next = (int) gm_QueryEntities(*(int*) (next + 0x5d), 2, 6, 0, 0x12d);
					if (next != 0) {
						i = 0;
						found = *(int*) ((char*) &gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
						p = (int*) (next + 0x1c);
						do {
							if (*p == found) {
								state = 4;
								break;
							}
							i++;
							p++;
						} while (i < 4);
					}
					next = (int) gm_FindNextFilteredEntity();
				}
			}
			for (i = n; i < 4; i++) {
				sel[i][0] = 0;
			}
		}
		if (changed) {
			d2_SetForm(win, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) 0x188c, building);
			if (n == 0) {
				io_AppendText((char*) 0x188e);
			}
			else {
				x0 = *(short*) (d2_CurrentWindow + 8) - *(short*) (d2_FileObjTable + 0x1ebd8) * 2;
				y0 = x0 % 3;
				x0 = x0 / 3;
				y0 = y0 / 2;
				for (i = 0; i < n; i++) {
					m = i % 2;
					sel[i][4] = (m + 1) * x0 + -10 + y0 + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * m;
					sel[i][0xc] = 1;
					sel[i][5] = (i / 2) * 0x82 + 100;
					d2_BuildPersonStatusDesc(sel[i]);
					d2_DrawPersonCard(sel[i][4], sel[i][5], d2_CurrentWindowId, 0x54, sel[i], 1);
				}
			}
			d2_SetForm(win, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText(str_dollar_C);
			btn = -1;
			if (state == 2) {
				io_AppendText((char*) 0x1892);
			}
			else if (state == 4) {
				io_AppendText((char*) 0x1891);
			}
			else if (state == 3) {
				btn = d2_GetWindowListItem(win, 2, io_AppendText((char*) 0x188f));
			}
			else if (state == 1) {
				btn = d2_GetWindowListItem(win, 2, io_AppendText((char*) 0x1890));
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1 && d2_CurrentElementId == btn && state == 3) {
			char buf[0x200] = "";

			if (d2_DialogButtonAction == 0) {
				join[0] = 0x6a6f696e;
				join[1] = *(int*) ((char*) &gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				join[2] = *(int*) (building + 1);
				cm_SendLogAction("stammtisch join H-Plr");
				next = cm_RequestJoinLeaveElection(join);
				cm_SendTraceEnd("stammtisch join H-Plr");
				n = cm_GetCommandStatus(next);
				while (n == 0) {
					main_RunFrameLoop(0, 0x20007);
					n = cm_GetCommandStatus(next);
				}
				if (n == 1) {
					io_FormatTextBuffer(buf, 0x189e, building);
				}
				else {
					io_FormatTextBuffer(buf, 0x189f, building);
				}
			}
			if (buf[0] != 0) {
				d2_ShowModalMessageBox(buf, 0);
			}
		}
		if (!main_RunFrameLoop((void*) d2_RunStammtischDialog, 0x677c7)) {
			d2_DestroyForm(win);
			return;
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d2_ShowModalMessageBox
#endif
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef cm_SendTraceEnd
#endif
#if !defined(REBREW_GOLD)
#undef cm_SendLogAction
#endif
#if !defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if !defined(REBREW_GOLD)
#undef gm_StartFilteredEntitySearch
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowModalMessageBox
#endif
#if defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if defined(REBREW_GOLD)
#undef cm_SendTraceEnd
#endif
#if defined(REBREW_GOLD)
#undef cm_SendLogAction
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef gm_StartFilteredEntitySearch
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((ENTITY_SLOT * (*)(int) ) gm_LookupEntityRecordById)
#endif
#if defined(REBREW_GOLD)
#define gm_StartFilteredEntitySearch ((BUILDING_RECORD * (*)(int, int, int) ) gm_StartFilteredEntitySearch)
#endif
#if defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((int (*)(void*)) d2_BuildPersonStatusDesc)
#endif
#if defined(REBREW_GOLD)
#define cm_SendLogAction ((void (*)(char*)) cm_SendLogAction)
#endif
#if defined(REBREW_GOLD)
#define cm_SendTraceEnd ((void (*)(char*)) cm_SendTraceEnd)
#endif
#if defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)(char*, int, int)) io_FormatTextBuffer)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowModalMessageBox ((int (*)(char*, int)) d2_ShowModalMessageBox)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define gm_LookupEntityRecordById ((ENTITY_SLOT * (*)(int) ) gm_LookupEntityRecordById)
#endif
#if !defined(REBREW_GOLD)
#define gm_StartFilteredEntitySearch ((BUILDING_RECORD * (*)(int, int, int) ) gm_StartFilteredEntitySearch)
#endif
#if !defined(REBREW_GOLD)
#define gm_QueryEntities ((OBJECT_INSTANCE * (*)(int, ...)) gm_QueryEntities)
#endif
#if !defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((int (*)(void*)) d2_BuildPersonStatusDesc)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendLogAction ((void (*)(char*)) cm_SendLogAction)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendTraceEnd ((void (*)(char*)) cm_SendTraceEnd)
#endif
#if !defined(REBREW_GOLD)
#define io_FormatTextBuffer ((int (*)(char*, int, int)) io_FormatTextBuffer)
#endif
#if !defined(REBREW_GOLD)
#define d2_ShowModalMessageBox ((int (*)(char*, int)) d2_ShowModalMessageBox)
#endif
/* ADDRESS: GOLDTL 0x005a2080 */
/* ADDRESS: GOLDDETL 0x00586f00 */
void d2_RunPlayerStammtischDialog(int building, int table)
{
	int sel[4][0xe];
	int join[3];
	int win;
	int btn;
	int next;
	int i;
	int changed;
	int n;
	int found;
	int state;
	int x0;
	int y0;
	int* p;
	int* q;
	unsigned int* ip;
	ENTITY_SLOT* ent;

	for (i = 0; i < 4; i++) {
		for (n = 0; n < 0xe; n++) {
			sel[i][n] = 0;
		}
	}
	btn = -1;
	win = d2_LoadForm(0, 0, "locations\\Wirtshaus\\Stammtisch");
	d2_CenterDialogWindows(win);
	d2_SetForm(win, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	ip = (unsigned int*) (table + 0x1c);
	for (;;) {
		i = 0;
		state = 0;
		n = 0;
		changed = 0;
		p = sel[0];
		q = (int*) ip;
		for (i = 0; i < 4; i++) {
			ent = gm_LookupEntityRecordById(*q);
			if ((int) ent != p[0]) {
				changed = 1;
			}
			if (ent != 0) {
				p[0] = (int) ent;
				n++;
				p += 0xe;
				if (ent->entity_id.s32 == *(int*) ((char*) &gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
					state = 1;
				}
			}
			q++;
		}
		if (n == 4) {
			if (state == 0) {
				state = 2;
			}
		}
		else if (n < 4) {
			if (state == 0) {
				state = 3;
				next = (int) gm_StartFilteredEntitySearch(1, 0, 0x37);
				while (next != 0) {
					next = (int) gm_QueryEntities(*(int*) (next + 0x5d), 2, 6, 0, 0x12d);
					if (next != 0) {
						i = 0;
						found = *(int*) ((char*) &gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
						p = (int*) (next + 0x1c);
						do {
							if (*p == found) {
								state = 4;
								break;
							}
							i++;
							p++;
						} while (i < 4);
					}
					next = (int) gm_FindNextFilteredEntity();
				}
			}
			for (i = n; i < 4; i++) {
				sel[i][0] = 0;
			}
		}
		if (changed) {
			d2_SetForm(win, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) 0x188c, building);
			if (n == 0) {
				io_AppendText((char*) 0x188e);
			}
			else {
				x0 = *(int*) (d2_CurrentWindow + 0xc) + *(short*) (d2_FileObjTable + 0x1ebd8) * -2;
				y0 = x0 % 3;
				x0 = x0 / 3;
				y0 = y0 / 2;
				for (i = 0; i < n; i++) {
					sel[i][4] = (i % 2 + 1) * x0 + -10 + y0 + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * (i % 2);
					sel[i][0xc] = 1;
					sel[i][5] = (i / 2) * 0x82 + 100;
					d2_BuildPersonStatusDesc(sel[i]);
					d2_DrawPersonCard(sel[i][4], sel[i][5], d2_CurrentWindowId, 0x54, sel[i], 1);
				}
			}
			d2_SetForm(win, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText(str_dollar_C);
			btn = -1;
			if (state == 2) {
				io_AppendText((char*) 0x1892);
			}
			else if (state == 4) {
				io_AppendText((char*) 0x1891);
			}
			else if (state == 3) {
				btn = d2_GetWindowListItem(win, 2, io_AppendText((char*) 0x188f));
			}
			else if (state == 1) {
				btn = d2_GetWindowListItem(win, 2, io_AppendText((char*) 0x1890));
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1 && d2_CurrentElementId == btn && state == 3) {
			char buf[0x200] = "";

			if (d2_DialogButtonAction == 2) {
				join[0] = 0x6a6f696e;
				join[1] = *(int*) ((char*) &gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				join[2] = *(int*) (building + 1);
				cm_SendLogAction("stammtisch join H-Plr");
				next = cm_RequestJoinLeaveElection(join);
				cm_SendTraceEnd("stammtisch join H-Plr");
				n = cm_GetCommandStatus(next);
				while (n == 0) {
					main_RunFrameLoop(0, 0x20007);
					n = cm_GetCommandStatus(next);
				}
				if (n == 1) {
					io_FormatTextBuffer(buf, 0x189e, building);
				}
				else {
					io_FormatTextBuffer(buf, 0x189f, building);
				}
			}
			if (buf[0] != 0) {
				d2_ShowModalMessageBox(buf, 0);
			}
		}
		if (!main_RunFrameLoop((void*) d2_RunStammtischDialog, 0x677c7)) {
			d2_DestroyForm(win);
			return;
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d2_ShowModalMessageBox
#endif
#if !defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if !defined(REBREW_GOLD)
#undef cm_SendTraceEnd
#endif
#if !defined(REBREW_GOLD)
#undef cm_SendLogAction
#endif
#if !defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if !defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if !defined(REBREW_GOLD)
#undef gm_StartFilteredEntitySearch
#endif
#if !defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowModalMessageBox
#endif
#if defined(REBREW_GOLD)
#undef io_FormatTextBuffer
#endif
#if defined(REBREW_GOLD)
#undef cm_SendTraceEnd
#endif
#if defined(REBREW_GOLD)
#undef cm_SendLogAction
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if defined(REBREW_GOLD)
#undef gm_QueryEntities
#endif
#if defined(REBREW_GOLD)
#undef gm_StartFilteredEntitySearch
#endif
#if defined(REBREW_GOLD)
#undef gm_LookupEntityRecordById
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif
/* ADDRESS: GOLDDETL 0x00587380 */
/* ADDRESS: GOLDDE 0x00599240 */
void d2_OpenStammtischDialog(char* building, char* room)
{
	char* table;

	table = gm_QueryEntities(*(int*) (room + 0x14), 1, 0, 0x12d);
	if (table != 0 && he_StartHandlungSearch(2, 0, 0x2a, 3, *(int*) (building + 1)) != 0) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_index ==
			*(unsigned short*) (building + 0x27)) {
			d2_RunStammtischDialog(building, table);
		}
		else {
			d2_RunPlayerStammtischDialog((int) building, (int) table);
		}
	}
	d3_EndCameraAndUiMode();
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x005a2580 */
/* ADDRESS: GOLD 0x005993a0 */
/* ADDRESS: GOLDDE 0x005992c0 */
/* ADDRESS: GOLDDETL 0x00587400 */
void d2_RunDunkleEckeOwnerDialog(char* building, char* context, char* entry)
{
	struct sel sel[3];
	Rec rec;
	char buf[512];
	int seen[3];
	char* fillDst;
	int vals[3];
	int idx[3];
	int h;
	int changed;
	int y;
	int x;
	int rc;
	int line;
	int found;
	int j;
	char* p;
	HE_ACTION_RECORD* e;

	vals[0] = 0;
	vals[1] = 0;
	vals[2] = 0;
	y = -1;
	seen[0] = -1;
	seen[1] = -1;
	seen[2] = -1;
	h = 0;
	memset(sel, 0, sizeof(sel));
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\Wirtshaus\\DUNKLEECKE");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	memset(sel, 0, sizeof(sel));
	changed = 1;
	do {
		p = entry + 0x1c;
		for (j = 0; j < 3; j++, p += 4) {
			int out1;
			int out2;
			if (gm_GetStraftatEvidenceOffer(
					*(int*) p,
					(short*) ((*(unsigned short*) (building + 0x27)) * 540 + (char*) gm_EntitySlotTable),
					&out1,
					(short*) &out2,
					&idx[j]
				)) {
				if (seen[j] != *(int*) p) {
					changed = 1;
				}
				sel[j].who = ((out2 & 0xffff) * 540 + gm_EntitySlotTable);
				seen[j] = *(int*) p;
				vals[j] = out1;
			}
			else if (seen[j] != -1) {
				changed = 1;
				sel[j].who = 0;
				seen[j] = -1;
				vals[j] = 0;
			}
		}
		if (changed) {
			d2_SetForm(h, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x18a3));
			x = ((D2_GUI_WINDOW*) d2_CurrentWindow)->width / 2;
			y = (x - *(short*) (d2_FileObjTable + 0x1ebd8)) - 0x28;
			for (j = 0, line = 0x46; line < 0x181; j++, line += 0x69) {
				sel[j].x10 = y;
				sel[j].x14 = line - 0x1e;
				sel[j].used = (sel[j].who != 0);
				d2_BuildPersonStatusDesc(&sel[j]);
				d2_DrawPersonCard(sel[j].x10, sel[j].x14, d2_CurrentWindowId, 0x54, &sel[j], 1);
				if (seen[j] == -1) {
					io_FormatTextBuffer(buf, 0x18a6);
				}
				else {
					io_FormatTextBuffer(buf, 0x18a5, *(idx + j) * 5 + 0x13fd, vals[j]);
				}
				d2_ShowWrappedText(buf, x, line, 0xf0, 0x54);
			}
			changed = 0;
			found = 0;
			y = -1;
			for (e = ((HE_ACTION_RECORD * (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x74); e != 0;
				 e = he_fn_Handlung()) {
				if (e->f_b0 == *(int*) (building + 1)) {
					found = 1;
					break;
				}
			}
			d2_SetForm(h, 2);
			io_AppendText(str_dollar_C);
			if (found) {
				io_AppendText((char*) (0x18a8));
			}
			else if (*(int*) (entry + 0x28) < (*(int*) &gm_GameTime)) {
				rc = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18a7)));
				y = rc;
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == y) {
			int fillCount;
			fillDst = (char*) &rec;
			fillCount = sizeof(rec);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fillDst);
				int fill_len_ = (int) (fillCount);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fillDst       ; edi = destination
				mov ebx, fillCount     ; ebx = byte count
				xor eax, eax           ; fill value 0
				lea ecx, [edi+edi*2]   ; ecx = 3 * destination
				and ecx, 3             ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx           ; bytes left after the head
				jle short ItemFillTail ; too short for the aligned path: do it all bytewise
				rep stosb              ; fill one byte at a time
				mov ecx, ebx           ; ecx = bytes after the head
				and ebx, 3             ; ebx = tail bytes
				shr ecx, 2             ; ecx = whole dwords
				rep stosd              ; fill four bytes at a time
			ItemFillTail:
				add ecx, ebx           ; ecx = remaining bytes
				rep stosb              ; fill one byte at a time
			}
			/* clang-format on */
#endif
			rec.kind = 0x74;
			rec.x36 = 2;
			rec.x8 = *(int*) (gm_EntityIdField + (*&gm_LocalPlayerSlot) * 540);
			rec.xc = *(int*) (building + 1);
			rec.x28 = (*(int*) &gm_GameTime);
			rec.x2c = (*(int*) &gm_GameTimeHour);
			rec.x30 = gm_GameTimeSliceDword;
			rec.x34 = gm_GameTimeTailWord;
			rec.x5c = *(int*) (building + 1);
			rec.x60 = *(int*) (context + 2);
			cm_SendCopyEntityData(&rec);
			d2_DialogCloseRequested = 1;
		}
		else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunDunkleEckeOwnerDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
}
#pragma optimize("", on)

/* ADDRESS: GOLD 0x00599790 */
/* ADDRESS: GOLDTL 0x005a2970 */
/* ADDRESS: GOLDDETL 0x005877f0 */
/* ADDRESS: GOLDDE 0x005996b0 */
void d2_ShowDunkleEcke(char* building, char* a1)
{
	struct sel sel[3];
	unsigned int out2[6];
	char buf[512];
	int seen[3];
	int vals[3];
	int idx[3];
	int out1;
	int handle;
	int changed;
	int line;
	int height;
	int x;
	int j;
	int i;
	int found;

	vals[0] = 0;
	vals[1] = 0;
	vals[2] = 0;
	seen[0] = -1;
	seen[1] = -1;
	seen[2] = -1;
	memset(sel, 0, sizeof(sel));
	handle = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, EVIDENCE_FORM);
	d2_CenterDialogWindows(handle);
	d2_SetForm(handle, 0);
	EVIDENCE_BOUNDS(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	memset(sel, 0, sizeof(sel));
	changed = 1;
	do {
		for (j = 0; j < 3; j++) {
			if (gm_GetStraftatEvidenceOffer(
					*(int*) (a1 + 0x1c + j * 4),
					(char*) &g_slot_table[(*(unsigned short*) (building + 0x27)) * 0x21c],
					&out1,
					out2,
					&idx[j]
				)) {
				found = *(int*) (a1 + 0x1c + j * 4);
				if (seen[j] != found) {
					changed = 1;
				}
				sel[j].who = (char*) &g_slot_table[(out2[0] & 0xffff) * 0x21c];
				seen[j] = found;
				vals[j] = out1;
			}
			else if (seen[j] != -1) {
				changed = 1;
				sel[j].who = 0;
				seen[j] = -1;
				vals[j] = 0;
			}
		}
		if (changed) {
			d2_SetForm(handle, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x18a3));
			x = EVIDENCE_WINDOW_WIDTH;
			height = x / 2 - *(short*) (d2_FileObjTable + 0x1ebd8) - 0x28;
			for (line = 0x46, j = 0; line < 0x181; line += 0x69, j++) {
				sel[j].x14 = line - 0x1e;
				sel[j].x10 = height;
				sel[j].used = (sel[j].who != 0);
				d2_BuildPersonStatusDesc(&sel[j]);
				d2_DrawPersonCard(sel[j].x10, sel[j].x14, d2_CurrentWindowId, 0x54, &sel[j], 1);
				if (seen[j] == -1) {
					io_FormatTextBuffer(buf, 0x18a6);
				}
				else {
					io_FormatTextBuffer(buf, 0x18a5, idx[j] * 5 + 0x13fd, vals[j]);
				}
				d2_ShowWrappedText(buf, x / 2, line, 0xf0, 0x54);
			}
			changed = 0;
		}
		if (d2_DialogButtonAction != -1) {
			j = -1;
			for (i = 0; i < 3; i++) {
				if (d2_CurrentElementId == *(int*) sel[i].pad4) {
					j = i;
					break;
				}
			}
			if (j != -1) {
				for (i = 0; i < 3; i++) {
					if (*(int*) (a1 + 0x1c + i * 4) == seen[j]) {
						if (((int (*)(char*, unsigned int, char)) gm_CheckEntityStock)(
								(char*) &g_slot_table[gm_LocalPlayerSlot * 0x21c],
								vals[j],
								gm_ActiveTownIndex
							)) {
							out2[1] = 0x62757920;
							out2[3] = *(unsigned int*) (building + 1);
							out2[4] = seen[j];
							out2[5] = vals[j];
							out2[2] = *(unsigned int*) &gm_EntityIdField[gm_LocalPlayerSlot * 0x21c];
							cm_SendLogAction(EVIDENCE_LOG);
							cm_RequestElectionOrTrade(&out2[1]);
							cm_RequestLinkEvidence(
								seen[j],
								*(unsigned int*) &gm_EntityIdField[gm_LocalPlayerSlot * 0x21c]
							);
							((void (*)(unsigned int, unsigned int, int, unsigned int))
								 cm_RequestTransferCurrencyNoKill)(
								*(unsigned int*) &gm_EntityIdField[(*(unsigned short*) (building + 0x27)) * 0x21c],
								*(unsigned int*) &gm_EntityIdField[gm_LocalPlayerSlot * 0x21c],
								0,
								vals[j]
							);
							cm_SendTraceEnd(EVIDENCE_LOG);
						}
						break;
					}
				}
				if (j == 3) {
					d2_ShowModalMessageBox(EVIDENCE_GONE_MESSAGE, 0);
				}
			}
		}
		else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(EVIDENCE_CALLBACK, 0x677c7) != 0);
	d2_DestroyForm(handle);
}

/* ADDRESS: GOLDDETL 0x00587be0 */
/* ADDRESS: GOLDDE 0x00599aa0 */
void d2_OpenDunkleEcke(char* building, char* context)
{
	char* entry;

	entry = gm_QueryEntities(*(int*) (context + 0x14), 1, 0, 0x12c);
	if (entry != 0) {
		if (*(unsigned short*) (building + 0x27) == gm_LocalPlayerSlot) {
			d2_RunDunkleEckeOwnerDialog(building, context, entry);
		}
		else {
			d2_ShowDunkleEcke(building, entry);
		}
	}
	d3_EndCameraAndUiMode();
}

#pragma optimize("y", off)
/* Runs one contact/office tick per pumped message, resolving the three
 * office markers and dispatching on the active contact. */
/* ADDRESS: GOLDTL 0x005a2db0 */
/* ADDRESS: GOLDDETL 0x00587c30 */
/* ADDRESS: GOLDDE 0x00599af0 */
/* ADDRESS: GOLD 0x00599bd0 */
void d2_RunWirtshausContactMenu(char* target, char* actor)
{
	Msg5a2db0 m;
	char* p1;
	char* p2;
	char* p3;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWirtshausContactMenu, 0x67fff)) {
		d2_OpenContactEinkaufPanel(target);
		p1 = RegisterStatusText("contact_WUERFELSPIEL", txt_TextEntries[6259], 0x16);
		p2 = RegisterStatusText("contact_STAMMTISCH", txt_TextEntries[6283], 0x16);
		p3 = RegisterStatusText("ob_DUNKLE_ECKE", txt_TextEntries[6315], 0x16);
		if (((char*) sv_ClickedObjekt)) {
			if (((char*) sv_ClickedObjekt) == p1) {
				((void (*)(char*)) d2_ShowWirtshausDialog)(target);
			}
			else if (((char*) sv_ClickedObjekt) == p2) {
				d2_OpenStammtischDialog(target, actor);
			}
			else if (((char*) sv_ClickedObjekt) == p3) {
				d2_OpenDunkleEcke(target, actor);
			}
		}
		if (main_DebugHotkeysEnabled) {
			if (io_LastKeyScancode == 0x12) {
				{
					void* fill_dst;
					int fill_len;
					fill_dst = &m;
					fill_len = sizeof(m);
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fill_dst);
						int fill_len_ = (int) (fill_len);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, fill_dst    ; edi = destination
						mov ebx, fill_len    ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short fill_done  ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					fill_done:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				m.type = 0x74;
				m.seed = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				m.id = -1;
				m.pos = *&gm_GameTime;
				m.flag = 2;
				m.target = *(int*) (target + 1);
				m.from = *(int*) (actor + 2);
				cm_SendCopyEntityData(&m);
			}
			else if (io_LastKeyScancode == 0x17) {
				d2_OpenDunkleEcke(target, actor);
			}
		}
	}
}
#pragma optimize("", on)

/* ADDRESS: GOLDDETL 0x00587df0 */
/* ADDRESS: GOLDDE 0x00599cb0 */
void d2_RunBrauenMenu(char* e)
{
	int prod;
	int lager;
	int transport;
	int meister;
	int personal;

	lager = 0;
	prod = 0;
	transport = 0;
	meister = 0;
	personal = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunBrauenMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_BRAUEN", (int) txt_TextEntries[8156], 0x2d);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
		}
		d2_OpenContactEinkaufPanel(e);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
		}
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00599e00 */
int d2_AddTradeGoodPriceTile(int x, int y, int layer, int itemId, int priceMode)
{
	char text[0x40];
	int r;
	int w;
	float f;

	((int (*)(int, int, int, int)) d2_AddElementToWindow)(x, y, 0x525, layer);
	r = ((int (*)(int, int, int, int)) d2_AddElementToWindow)(x + 2, y + 2, itemId + 0xdf, layer);
	((int (*)(int, int, int, int)) d2_AddElementToWindow)(x + 3, y + 0x35, 0x746, layer);
	*(int*) ((char*) d2_Controls + r * 748 + 0x4c) = 1;
	f = ((float (*)(int, int)) gm_GetSeasonPrice)(itemId, priceMode);
	d2_FormatCurrencyString(f, priceMode, text);
	w = d2_ShowTxt(x + 7, y + 0x3a, text, d2_CurrentWindowId);
	*(short*) ((char*) d2_Controls + w * 748 + 0x14) = 0x24;
	*(short*) ((char*) d2_Controls + w * 748 + 0x74) = 0x54;
	*(int*) ((char*) d2_Controls + w * 748 + 0x60) = 1;
	return r;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00587f40 */
int d2_DrawPricedItemSlot(int x, int y, int layer, int itemId, int priceMode)
{
	char text[0x40];
	int r;
	int w;
	float f;

	d2_AddElementToWindow(x, y, 0x525, layer);
	r = d2_AddElementToWindow(x + 2, y + 2, itemId + 0xdf, layer);
	d2_AddElementToWindow(x + 3, y + 0x35, 0x746, layer);
	((D2_CONTROL_TL*) (d2_Controls))[r].value_05c = 1;
	f = gm_GetSeasonPrice(itemId, priceMode);
	d2_FormatCurrencyString(f, priceMode, text);
	w = d2_ShowTxt(x + 7, y + 0x3a, text, d2_CurrentWindowId);
	((D2_CONTROL_TL*) (d2_Controls))[w].width = 0x24;
	((D2_CONTROL_TL*) (d2_Controls))[w].font = 0x54;
	((D2_CONTROL_TL*) (d2_Controls))[w].value_070 = 1;
	return r;
}

#endif
#if defined(REBREW_GOLD)
#define d2_DrawPricedItemSlot d2_AddTradeGoodPriceTile
#endif
/* ADDRESS: GOLDTL 0x005a31b0 */
/* ADDRESS: GOLD 0x00599fd0 */
/* ADDRESS: GOLDDE 0x00599ef0 */
/* ADDRESS: GOLDDETL 0x00588030 */
void d2_ShowCityTradeInfoDialog(char* building)
{
	char name[260];
	int win;
	OBJECT_INSTANCE* win2;
	unsigned short* it;
	char* slot;
	int p;
	int k;
	int idx;
	int n;
	unsigned int flag;
	int object;
	double dt;
	char* windowData;

	flag = 0;
	windowData = 0;
	if (building[0] != 'G') {
		return;
	}
	p = (int) d3_FindSceneObject(0, 0x100, 0, "dummy_Kartentisch_RECHTS_UNTEN");
	if (p != 0) {
		d3_AnimateCameraToNode(p, d3_CameraAnimDuration);
	}
	object = (int) d3_FindSceneObject(0, 0x40, 0, "ob_KARTENTISCH");
	idx = -1;
	k = -1;
	if (main_RunFrameLoop((void*) d2_ShowCityTradeInfoDialog, 0x677c7)) {
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (k != 1) {
				if (idx != -1) {
					d2_DestroyForm(idx);
				}
				idx = ((int (*)(D2_COORD, D2_COORD, char*)) d2_LoadForm)(0, 0, "Handel\\Handel_Stadtinfo");
				d2_CenterDialogWindows(idx);
				d2_SetForm(idx, 0);
				win = d2_CurrentWindowId * D2_WINDOW_SIZE;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS)) = 0x18;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS + 4)) = 0x18;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS + 8)) = 0x1c;
				*(int*) (win + ((int) &d2_Windows + TRADE_WINDOW_MARGINS + 12)) = 0xb;
				d2_SetForm(idx, 1);
				io_AppendText((char*) 0x1a11);
				d2_SetForm(idx, 5);
				io_AppendText(
					(char*) 0x1a14,
					*(int*) (building + 0x65) * 0x2f4 + gm_TownTable,
					gm_SeasonTable[*(int*) (building + 0x65)].unk_00
				);
				windowData =
					((char*) d2_Windows) + *(int*) (idx * D2_FORM_SIZE + (int) &TRADE_FORM_WINDOW) * D2_WINDOW_SIZE;
				sprintf(
					name,
					"Wappen128_ns_Stadt_%s",
					(char*) (*(int*) (building + 0x65) * 0x2f4 + (int) gm_TownTable)
				);
				d2_SetBackgroundTexture(name, *(int*) windowData);
				*(int*) (windowData + TRADE_WINDOW_ALPHA) = 0;
				flag = gm_GameTicks;
				slot = gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x1db, 6);
				if (slot == 0) {
					return;
				}
				win2 = (OBJECT_INSTANCE*) gm_QueryEntities(*(int*) (building + 0x5d), 2, 0, 0x1dc, 6);
				if (win2 == 0) {
					return;
				}
				n = 0;
				d2_SetForm(idx, 3);
				io_AppendText((char*) 0x1a12);
				it = (unsigned short*) gm_QueryEntities(((OBJECT_INSTANCE*) slot)->children, 1, 5);
				while (it != 0) {
					p = (int) gm_FindSlotById(*(int*) (building + 0x65), *it);
					if (p != 0 && *(int*) (p + 4) != 0) {
						d2_DrawPricedItemSlot(
							(n % 4) * 0x3c + 0xe,
							(n / 4) * 0x50 + 0x1e,
							d2_CurrentWindowId,
							*it,
							*(int*) (building + 0x65)
						);
						n++;
					}
					it = gm_NextEntityQueryMatch();
				}
				n = 0;
				d2_SetForm(idx, 4);
				io_AppendText((char*) 0x1a13);
				it = (unsigned short*) gm_QueryEntities(win2->children, 1, 5);
				while (it != 0) {
					p = (int) gm_FindSlotById(*(int*) (building + 0x65), *it);
					if (p != 0 && *(int*) (p + 4) != 0) {
						d2_DrawPricedItemSlot(
							(n % 4) * 0x3c + 0xe,
							(n / 4) * 0x50 + 0x1e,
							d2_CurrentWindowId,
							*it,
							*(int*) (building + 0x65)
						);
						n++;
					}
					it = gm_NextEntityQueryMatch();
				}
				k = 1;
			}
			dt = (double) ((unsigned int) gm_GameTicks - flag) * (1.0 / 650.0);
			if (!(dt < 0.35)) {
				dt = 0.35;
			}
			*(float*) (windowData + TRADE_WINDOW_ALPHA) = dt;
		} while (main_RunFrameLoop((void*) d2_ShowCityTradeInfoDialog, 0x677c7));
		if (idx != -1) {
			d2_DestroyForm(idx);
		}
	}
	if (object != 0) {
		d3_AnimateCameraToNode(object, d3_CameraAnimDuration);
	}
}
#if defined(REBREW_GOLD)
#undef d2_DrawPricedItemSlot
#endif

#if !defined(REBREW_GOLDDETL)
#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d3_FindSceneObject ((char* (*)(int, int, int, char*) ) d3_FindSceneObject)
#endif
/* ADDRESS: GOLD 0x0059a3a0 */
/* ADDRESS: GOLDDE 0x0059a2c0 */
char* d3_SpawnCityMarkerObject(char* name)
{
	float pos[4];
	char low[0x100];
	char buf[0x100];
	char* e;
	char* d;
	char* s;
	Obj* o;

	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	pos[3] = 0.0f;
	s = name;
	d = low;
	while ((*d++ = *s++) != 0) {
	}
	strupr(low);
	sprintf(buf, MARKER_FORMAT, low);
	e = d3_FindSceneObject(0, 0x140, 0, buf);
	if (e == 0) {
		return 0;
	}
	d3_TransformPoint(e, e + 0x4c, pos);
	o = d3_CreateSceneModelObject(0, pos, d3_ZeroVec4, MARKER_MODEL);
#if defined(REBREW_GOLD)
	o->flags_211 |= 4;
	o->x220 = 4;
	o->x224 = 1;
	o->flags_212 = (o->flags_212 & 0xf7) | 4;
	d3_UpdateObjectLighting((char*) o);
#else
	o->a0 = 1;
	o->x220 = 4;
	o->b1 = 0;
	o->x224 = 1;
	o->b0 = 1;
#endif
	d3_ApplyObjectAnimation(o, MARKER_ANIMATION, 1);
	return (char*) o;
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

#endif
#if defined(REBREW_GOLDDETL)
#define d3_SpawnCityMarkerObject d3_SpawnCityMapMarker
#endif
/* ADDRESS: GOLDDETL 0x00588400 */
/* ADDRESS: GOLDDE 0x0059a3c0 */
void d3_SelectTavernCardTableCity(void)
{
	char* items[4];
	int i;
	char* city;

	items[0] = 0;
	items[1] = 0;
	items[2] = 0;
	items[3] = 0;
	for (i = 0; i < 3; i++) {
		items[i] = d3_SpawnCityMarkerObject(g_868354[i]);
		sprintf(items[i], "stadt_%s", g_868354[i]);
		RegisterStatusText(items[i], g_868354[i], 0);
	}
	d2_SetOverlayAnimation(0, 0);
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d3_SelectTavernCardTableCity, 0x677d7) != 0) {
		do {
			(*(char**) &sv_ClickedObjekt) = 0;
			for (i = 0; i < 3; i++) {
				RegisterStatusText(items[i], g_868354[i], 0);
			}
			d2_HoveredSceneObject = d3_FindSceneObjectAtScreenPoint(io_ActiveCursorX, io_ActiveCursorY, 0x60, 1);
			if (io_LeftButtonClicked != 0 && d2_HoveredSceneObject != 0) {
				(*(char**) &sv_ClickedObjekt) = d2_HoveredSceneObject;
				for (i = 0; i < 3; i++) {
					if ((*(char**) &sv_ClickedObjekt) == items[i]) {
						for (city = ((char* (*)(int, int, int) ) gm_StartFilteredEntitySearch)(1, 0, 0x47); city != 0;
							 city = gm_FindNextFilteredEntity()) {
							if (((BUILDING_RECORD*) city)->f_65.s32 == i + 1) {
								((void (*)(char*, int)) d2_ShowCityTradeInfoDialog)(city, 1);
								break;
							}
						}
					}
				}
			}
			else if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d3_SelectTavernCardTableCity, 0x677d7) != 0);
	}
	d2_ClearStatusTextSlots();
	for (i = 0; i < 3; i++) {
		if (items[i] != 0) {
			d3_DestroyObject((D3_OBJECT*) (items[i]));
		}
	}
	d3_ClearSceneObjectCache();
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLDDETL)
#undef d3_SpawnCityMarkerObject
#endif

/* Object server loop: probes the two card-table object names, picks the
 * localized name, then pumps the frame delay and dispatches the active dialog. */
/* ADDRESS: GOLDTL 0x005a3820 */
/* ADDRESS: GOLD 0x0059a640 */
/* ADDRESS: GOLDDETL 0x005885a0 */
/* ADDRESS: GOLDDE 0x0059a560 */
void d2_RunWirtshausTableMenu(char* app)
{
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
	/* Only English keeps the selected object name in a stack buffer. */
	char name[0x100];
#endif
	char* obj;
	char* active;
	char* first;
	char* second;
	char* third;
	char* fourth;

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
	/* DE initializes ESI first, then EBX, EDI and EBP. */
	second = 0;
	first = 0;
	third = 0;
	fourth = 0;
#else
	fourth = 0;
	second = 0;
	first = 0;
	third = 0;
#endif
	obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH_germ");
	if (obj != 0) {
		((void (*)(void*, int)) d3_SetSubtreeVisible)(obj, 0);
	}
	obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH");
	if (obj != 0) {
		((void (*)(void*, int)) d3_SetSubtreeVisible)(obj, 0);
	}

	if (main_GetLanguage() == 0) {
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
		strcpy(name, "ob_KARTENTISCH_germ");
#endif
		obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH_germ");
		if (obj == 0) {
			obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH");
			if (obj == 0) {
				goto ready;
			}
		}
		((void (*)(void*, int)) d3_SetSubtreeVisible)(obj, 1);
	}
	else {
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
		strcpy(name, "ob_KARTENTISCH");
#endif

		obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH");
		if (obj != 0) {
			((void (*)(void*, int)) d3_SetSubtreeVisible)(obj, 1);
		}
	}

ready:
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((int) d2_RunWirtshausTableMenu, 0x67fff) == 0) {
		return;
	}

	for (;;) {
		d2_OpenContactEinkaufPanel(app);
		if ((d2_SelectedEntityUiFlags & 0x200) != 0) {
			first = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			second = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			third = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
			/* DE pushes ob_KARTENTISCH directly. */
			fourth = RegisterStatusText("ob_KARTENTISCH", (int) txt_TextEntries[6672], 0x16);
#else
			fourth = RegisterStatusText(name, (int) txt_TextEntries[6672], 0x16);
#endif
		}
		active = ((char*) sv_ClickedObjekt);
		if (active != 0) {
			if (active == first) {
				d2_OpenTransportPanel(app);
				active = ((char*) sv_ClickedObjekt);
			}
			if (active == second) {
				d2_ShowLagerOptions(app, *(int*) (app + 0x5d));
			}
			else if (active == third) {
				d2_OpenMeisterbriefDialog(app);
			}
			else if (active == fourth) {
				((D3_OBJECT*) fourth)->pick_mask = 0;
				d3_SelectTavernCardTableCity();
				((D3_OBJECT*) fourth)->pick_mask = 1;
			}
		}
		if (main_RunFrameLoop((int) d2_RunWirtshausTableMenu, 0x67fff) == 0) {
			break;
		}
	}
}

/* ADDRESS: GOLDDETL 0x00588750 */
/* ADDRESS: GOLDDE 0x0059a710 */
void d2_OpenMarktstandPanel(int buildingArg, int queryTypeId)
{
	(*(int*) &d2_SelectedBuilding) = 0;
	d3_FocusedEntityObject = 0;
	d2_DestroySelectionPanel();
	sv_ClearObjectSelection();
	d2_BuildingUiRefreshNeeded = 1;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 0);
	}
	(*(int*) &sv_SelectedBuilding) = gm_QueryEntities(*(int*) (gm_MarketEntity + 0x5d), 1, 0, queryTypeId);
	if ((*(int*) &sv_SelectedBuilding) != 0) {
		d2_DispatchTutorialInput(0x17, (*(int*) &sv_SelectedBuilding), 0, queryTypeId);
		while ((*(int*) &sv_SelectedBuilding) != 0) {
			d2_BuildingUiRefreshNeeded = 1;
			d2_RunTradeInventoryPanel(buildingArg, 9);
		}
	}
	d2_DispatchTutorialInput(0x18, (*(int*) &sv_SelectedBuilding), 0, queryTypeId);
	d2_DispatchTutorialInput(0x17, (*(int*) &sv_SelectedBuilding), 1, queryTypeId);
	(*(int*) &sv_SelectedBuilding) = 0;
	if (d2_InfoPanelFormId != -1) {
		d2_SetFormVisibility(d2_InfoPanelFormId, 1);
	}
}

/* ADDRESS: GOLDDETL 0x00588840 */
/* ADDRESS: GOLDDE 0x0059a800 */
void d2_HandleMarketSquareObjects(int buildingId)
{
	char* c;
	char* a;
	char* b;
	int q;

	a = 0;
	c = 0;
	b = 0;
	RegisterStatusText("ob_MARKTSTAND_TISCHLER_SCHMIEDE", (int) txt_TextEntries[2764], 0x10);
	RegisterStatusText("ob_MARKTSTAND_STEINMETZ_WIRT", (int) txt_TextEntries[2766], 0x10);
	RegisterStatusText("ob_MARKTSTAND_PARFUM_KRAEUTER", (int) txt_TextEntries[2768], 0x10);
	RegisterStatusText("ob_MARKTSTAND_ROHSTOFFE", (int) txt_TextEntries[2770], 0x10);
	RegisterStatusText("ob_MARKTSTAND_IMPORTEUR", (int) txt_TextEntries[2772], 0x10);
	RegisterStatusText("ob_MARKTSTAND_KIRCHE", (int) txt_TextEntries[2774], 0x10);
	RegisterStatusText("ob_MARKTSTAND_OKKULT", (int) txt_TextEntries[3934], 0x10);
	RegisterStatusText("ob_SCHWARZES_BRETT", (int) txt_TextEntries[2776], 0x10);
	RegisterStatusText("ob_TRIBUENE", (int) txt_TextEntries[139], 0x10);
	if (strcmp(((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex], "Nuernberg") == 0) {
		a = RegisterStatusText("contact_MARKTFLECKEN_01", (int) txt_TextEntries[2384], 0x10);
		b = RegisterStatusText("contact_MARKTFLECKEN_02", (int) txt_TextEntries[2384], 0x10);
		c = RegisterStatusText("contact_MARKTFLECKEN_03", (int) txt_TextEntries[2384], 0x10);
	}
	if (((char*) sv_ClickedObjekt) == 0) {
		return;
	}
	if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_TISCHLER_SCHMIEDE") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x92);
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_STEINMETZ_WIRT") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x93);
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_PARFUM_KRAEUTER") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x94);
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_ROHSTOFFE") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x95);
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_IMPORTEUR") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x96);
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_KIRCHE") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x97);
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_MARKTSTAND_OKKULT") == 0) {
		d2_OpenMarktstandPanel(buildingId, 0x2db);
	}
	else if (
		strcmp(((char*) sv_ClickedObjekt), "contact_ob_SCHWARZES_BRETT") == 0 ||
		strcmp(((char*) sv_ClickedObjekt), "ob_SCHWARZES_BRETT") == 0
	) {
		d2_RunSchwarzesBrettDialog();
	}
	else if (strcmp(((char*) sv_ClickedObjekt), "ob_TRIBUENE") == 0) {
		d2_ShowBardPoemDialog();
	}
	else if (((char*) sv_ClickedObjekt) == a || ((char*) sv_ClickedObjekt) == b || ((char*) sv_ClickedObjekt) == c) {
		q = *(int*) (*(char**) (((char*) sv_ClickedObjekt) + OBJECT_PARENT_OFF) + OBJECT_ENTITY_OFF);
		if (q != 0) {
			d2_OpenMarktstandPanel(q, 0x95);
		}
	}
}

/* ADDRESS: GOLDTL 0x005a3e10 */
/* ADDRESS: GOLDDETL 0x00588b20 */
/* ADDRESS: GOLD 0x0059ac30 */
/* ADDRESS: GOLDDE 0x0059aae0 */
void d2_RunWeinkellerDialog(void)
{
	int sl;
	int dlg;
	int have;
	int stock;
	int max;
	int v;

	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\wohnsitz\\weinkeller");
	have = gm_AccumulateTyped2(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]));
	stock = gm_SumContainerCredits(*(int*) (sv_SelectedBuilding + 0x14));
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1a4c));
	d2_SetForm(dlg, 2);
	sl = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1a4d), gm_ActiveTownIndex));
	max = ((int (*)(int, char)) gm_AmountToUnits)(stock, gm_ActiveTownIndex) +
					  ((int (*)(int, char)) gm_AmountToUnits)(have, gm_ActiveTownIndex) >
				  ((int (*)(int, char)) gm_AmountToUnits)(stock, gm_ActiveTownIndex)
			  ? ((int (*)(int, char)) gm_AmountToUnits)(stock, gm_ActiveTownIndex) +
					((int (*)(int, char)) gm_AmountToUnits)(have, gm_ActiveTownIndex)
			  : ((int (*)(int, char)) gm_AmountToUnits)(stock, gm_ActiveTownIndex);
	d2_SetElementValue(sl, 0, max, ((int (*)(int, char)) gm_AmountToUnits)(stock, gm_ActiveTownIndex));
	d2_SetOverlayAnimation(0, 0);
	if (main_RunFrameLoop((void*) d2_RunWeinkellerDialog, 0x677c7) != 0) {
		do {
			if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction == DIALOG_BUTTON_OK) {
				v = gm_ConvertUnitsToAmount(((int (*)(int)) d2_GetControlValue)(sl), gm_ActiveTownIndex);
				if (stock < v) {
					cm_RequestMoveCredits(
						*(int*) (sv_SelectedBuilding + 2),
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						gm_ActiveTownIndex,
						v - stock
					);
				}
				else {
					cm_RequestMoveCredits(
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						*(int*) (sv_SelectedBuilding + 2),
						gm_ActiveTownIndex,
						stock - v
					);
				}
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop((void*) d2_RunWeinkellerDialog, 0x677c7) != 0);
	}
	if (dlg != 0) {
		d2_DestroyForm(dlg);
	}
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x0059ae50 */
/* ADDRESS: GOLDTL 0x005a4030 */
/* ADDRESS: GOLDDETL 0x00588d40 */
/* ADDRESS: GOLDDE 0x0059ad00 */
void d2_RunWeinschrankMenu(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunWeinschrankMenu, 0x67fff) != 0) {
		int v;
		int cur;

		v = RegisterStatusText("contact_WEINSCHRANK", (int) txt_TextEntries[6731], 0x16);
		cur = *(int*) &sv_ClickedObjekt;
		if (cur != 0 && cur == v) {
			d2_RunWeinkellerDialog();
		}
	}
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, char, int)) cm_RequestTransferCurrencyNoKill)
#endif
#if defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(char*)) cm_SendCopyEntityData)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowModalMessageBox ((int (*)(int, int)) d2_ShowModalMessageBox)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, char, int)) cm_RequestTransferCurrencyNoKill)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(char*)) cm_SendCopyEntityData)
#endif
/* ADDRESS: GOLD 0x0059aeb0 */
/* ADDRESS: GOLDDE 0x0059ad60 */
void d2_ChooseNewLoan(char* p)
{
	struct line list[3];
	char ev[0xf8];
	struct want src[3];
	int i;
	int h;
	int r;
	int j;

	memset(list, 0, sizeof(list));
	gm_GenerateLoanOffers(p, &((ENTITY_RECORD*) g_slot_table)[gm_LocalPlayerSlot], 3, src);
	j = 0;
	for (i = 0; i < 3; i++) {
		if (src[i].n > 0) {
			list[j].n = src[i].n;
			list[j].x = src[i].x;
			list[j].y = src[i].y;
			list[j].slot = i;
			j++;
		}
	}
	h = d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_neuerkredit");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x18d0));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x18d1), *(unsigned short*) (p + 0x25), p);
	for (i = 0; i < 3; i++) {
		if (list[i].n > 0) {
			list[i].handle =
				d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18d2), list[i].n, list[i].y, list[i].x, 0x5d));
		}
	}
	io_AppendText((char*) (0x18d3));
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ChooseNewLoan, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0) {
			for (i = 0; i < 3; i++) {
				if (list[i].n != 0 && d2_CurrentElementId == list[i].handle) {
					goto found;
				}
			}
			continue;
		found:
			memset(ev, 0, sizeof(ev));
			ev[4] = 0x23;
			((HE_MESSAGE_HEADER*) ev)->f_8.s32 = *(int*) (gm_EntityIdField + *(unsigned short*) (p + 0x27) * 0x21c);
			((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (p + 1);
			((HE_MESSAGE_HEADER*) ev)->game_time = (*(int*) &gm_CurrentYear);
			((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
			((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) ev)->game_time_tail.s16 = gm_GameTimeTailWord;
			ev[0x36] = 0x12;
			((HE_MESSAGE_23*) ev)->f_58 = *(int*) (p + 1);
			((HE_MESSAGE_23*) ev)->f_5c = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			((HE_MESSAGE_23*) ev)->f_60 = list[i].n;
			((HE_MESSAGE_23*) ev)->f_64 = list[i].x;
			((HE_MESSAGE_23*) ev)->f_6c = list[i].y;
			cm_RequestTransferCurrencyNoKill(
				*(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c),
				*(int*) (p + 1),
				gm_ActiveTownIndex,
				list[i].n
			);
			r = cm_SendCopyEntityData(ev);
			while (cm_GetCommandStatus(r) == 0) {
				main_RunFrameLoop(0, 0x677c7);
			}
			d2_SetGroupVisibility(h, 0);
			d2_ShowModalMessageBox((int) txt_TextEntries[6356], 4);
			d2_SetGroupVisibility(h, 1);
			*(int*) (p + list[i].slot * 0xc + 0x71) = -1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
#if !defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if !defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowModalMessageBox
#endif
#if defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, char, int)) cm_RequestTransferCurrencyNoKill)
#endif
#if defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(char*)) cm_SendCopyEntityData)
#endif
#if defined(REBREW_GOLD)
#define d2_ShowModalMessageBox ((int (*)(int, int)) d2_ShowModalMessageBox)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define cm_RequestTransferCurrencyNoKill ((void (*)(int, int, char, int)) cm_RequestTransferCurrencyNoKill)
#endif
#if !defined(REBREW_GOLD)
#define cm_SendCopyEntityData ((int (*)(char*)) cm_SendCopyEntityData)
#endif
/* ADDRESS: GOLDDETL 0x00588da0 */
void d2_ChooseNewLoan(char* p)
{
	struct line list[3];
	char ev[0xf8];
	struct want src[3];
	int i;
	int h;
	int r;
	int j;

	memset(list, 0, sizeof(list));
	gm_GenerateLoanOffers(p, &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 3, src);
	j = 0;
	for (i = 0; i < 3; i++) {
		if (src[i].n > 0) {
			list[j].n = src[i].n;
			list[j].x = src[i].x;
			list[j].y = src[i].y;
			list[j].slot = i;
			j++;
		}
	}
	h = d2_LoadForm(0, 0, "locations\\geldleihe\\geldleihe_neuerkredit");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x18d0));
	d2_SetForm(h, 2);
	io_AppendText((char*) (0x18d1), *(unsigned short*) (p + 0x25), p);
	for (i = 0; i < 3; i++) {
		if (list[i].n > 0) {
			list[i].handle =
				d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18d2), list[i].n, list[i].y, list[i].x, 0x5d));
		}
	}
	io_AppendText((char*) (0x18d3));
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ChooseNewLoan, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 2) {
			for (i = 0; i < 3; i++) {
				if (list[i].n != 0 && d2_CurrentElementId == list[i].handle) {
					goto found;
				}
			}
			continue;
		found:
			memset(ev, 0, sizeof(ev));
			ev[4] = 0x23;
			((HE_MESSAGE_HEADER*) ev)->f_8.s32 =
				((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (p + 0x27)].entity_id;
			((HE_MESSAGE_HEADER*) ev)->f_c.s32 = *(int*) (p + 1);
			((HE_MESSAGE_HEADER*) ev)->game_time = (*(int*) &gm_GameTime);
			((HE_MESSAGE_HEADER*) ev)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
			((HE_MESSAGE_HEADER*) ev)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_HEADER*) ev)->game_time_tail.s16 = gm_GameTimeTailWord;
			ev[0x36] = 0x12;
			((HE_MESSAGE_23*) ev)->f_58 = *(int*) (p + 1);
			((HE_MESSAGE_23*) ev)->f_5c = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
			((HE_MESSAGE_23*) ev)->f_60 = list[i].n;
			((HE_MESSAGE_23*) ev)->f_64 = list[i].x;
			((HE_MESSAGE_23*) ev)->f_6c = list[i].y;
			cm_RequestTransferCurrencyNoKill(
				((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
				*(int*) (p + 1),
				gm_ActiveTownIndex,
				list[i].n
			);
			r = cm_SendCopyEntityData(ev);
			while (cm_GetCommandStatus(r) == 0) {
				main_RunFrameLoop(0, 0x677c7);
			}
			d2_SetGroupVisibility(h, 0);
			d2_ShowModalMessageBox((int) txt_TextEntries[6356], 4);
			d2_SetGroupVisibility(h, 1);
			*(int*) (p + list[i].slot * 0xc + 0x71) = -1;
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
}
#if !defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if !defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowModalMessageBox
#endif
#if defined(REBREW_GOLD)
#undef cm_SendCopyEntityData
#endif
#if defined(REBREW_GOLD)
#undef cm_RequestTransferCurrencyNoKill
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif
/* ADDRESS: GOLDDETL 0x00589070 */
/* ADDRESS: GOLDDE 0x0059b030 */
void d2_AcceptLoanOffer(char* building, char* offer)
{
	char txt[0x200];
	char msg[0x400];
	unsigned short* g;
	ENTITY_SLOT* slot;
	ENTITY_TABLE_ENTRY* p;

	g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) offer)->f_b0);
	io_FormatTextBuffer(msg, 0x18d5, ((HE_ACTION_RECORD*) offer)->f_b4.s32);
	if (building == 0) {
		return;
	}
	if (((int (*)(void*, int, char))
			 gm_CheckEntityStock)(g, ((HE_ACTION_RECORD*) offer)->f_b4.s32, (*(char*) &gm_ActiveTownIndex)) == 0) {
		return;
	}
	if (((int (*)(char*, int)) d2_ShowModalMessageBox)(msg, 1) == 0) {
		return;
	}
	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)]);
	cm_RequestMoveCredits(
		*(int*) (building + 1),
		((HE_ACTION_RECORD*) offer)->f_b0,
		(*(char*) &gm_ActiveTownIndex),
		((HE_ACTION_RECORD*) offer)->f_b4.s32
	);
	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (g));
	if (p != 0) {
		p->f_48 += ((HE_ACTION_RECORD*) offer)->f_b4.s32;
	}
	if (slot->entity_state.c != 5) {
		io_FormatTextBuffer(txt, 0x18d8, *g, building, ((HE_ACTION_RECORD*) offer)->f_b4.s32);
		((void (*)(int, int, char*, int, int, int, int, int, int))
			 he_MessageBoxQuickjump)(slot->entity_id.s32, -1, txt, 0, 0x5ec, *(int*) (building + 1), -1, 0, 0);
	}
	he_FreeAction(offer);
}

/* Inferred name and source home; the native registry selects this callback. */
/* ADDRESS: GOLDTL 0x005a4490 */
/* ADDRESS: GOLD 0x0059b2b0 */
/* ADDRESS: GOLDDE 0x0059b160 */
/* ADDRESS: GOLDDETL 0x005891a0 */
void d2_ShowLoanDialog(char* p)
{
	struct loan_offer rows[9];
	char* lines[9];
	int sel[4];
	int w;
	int h;
	int i;
	int k;
	int n;
	int count;
	int prev;
	int first;
	int refresh;
	int second;
	int dialog;
	int blocked;

	first = -1;
	second = -1;
	count = 0;
	refresh = 1;
	prev = -1;
	for (k = 0; k < 9; k++) {
		rows[k].image = -1;
		rows[k].text = -1;
		rows[k].line = 0;
	}
	dialog =
		((int (*)(D2_COORD, D2_COORD, char*)) d2_LoadForm)(0, 0, "locations\\geldleihe\\geldleihe_kreditaufnehmen");
	d2_CenterDialogWindows(dialog);
	d2_SetForm(dialog, 0);
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[0] = 0x18;
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[1] = 0x18;
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[2] = 0x18;
	((LOAN_WIN*) d2_Windows)[d2_CurrentWindowId].margin[3] = 0x18;
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (0x18c9), *(unsigned short*) (gm_TownRegionTable + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop(d2_ShowLoanDialog, 0x677c7) != 0) {
		if (refresh) {
			for (k = 0; k < 9; k++) {
				if (rows[k].image != -1) {
					d2_CloseWindow(rows[k].image);
					d2_DestroyElement(rows[k].text);
					rows[k].image = -1;
					rows[k].text = -1;
					rows[k].line = 0;
				}
			}
			n = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, 0, lines);
			count = he_GetActiveKrediteByBorrower(gm_LocalPlayerSlot, p, lines);
			d2_SetForm(dialog, 4);
			io_AppendText(str_dollar_C);
			if (count >= 9) {
				io_AppendText((char*) (0x18cb));
				blocked = 1;
			}
			else if (count >= 3) {
				io_AppendText((char*) (0x18cc));
				blocked = 1;
			}
			else if (count == 0) {
				io_AppendText((char*) (0x18cd), *(unsigned short*) (p + 0x27), p);
				blocked = 0;
			}
			else {
				io_AppendText((char*) (0x18ca), *(unsigned short*) (p + 0x27), p, count, n);
				blocked = 0;
			}
			d2_SetForm(dialog, 3);
			io_AppendText(str_dollar_C);
			if (blocked == 0) {
				((void (*)(int, int, int*, int, ...)) d2_CreateButtonRow)(
					d2_CurrentWindowId,
					0,
					sel,
					2,
					(int) txt_TextEntries[6350],
					(int) txt_TextEntries[6351]
				);
				first = sel[0];
				second = sel[1];
			}
			else {
				((void (*)(int, int, int*, int, ...))
					 d2_CreateButtonRow)(d2_CurrentWindowId, 0, sel, 1, (int) txt_TextEntries[6351]);
				first = -1;
				second = sel[0];
			}
			h = *(short*) (d2_FileObjTable + 0x269da);
			w = *(short*) (d2_FileObjTable + 0x269d8);
			for (i = 0; i < count; i++) {
				d2_SetForm(dialog, 2);
				rows[i].text = ((
					int (*)(D2_COORD, D2_COORD, int, int)
				) d2_AddElementToWindow)((CURRENT_WINDOW_WIDTH - w) >> 1, i * (h + 8), 0x75a, d2_CurrentWindowId);
				rows[i].image = ((
					int (*)(D2_COORD, D2_COORD, D2_COORD, D2_COORD, int, int)
				) d2_CreateChildWindow)((CURRENT_WINDOW_WIDTH - w) >> 1, i * (h + 8), w, h, 0x10, d2_CurrentWindowId);
				rows[i].line = lines[i];
				((LOAN_WIN*) d2_Windows)[rows[i].image].font = 0x56;
				((LOAN_WIN*) d2_Windows)[rows[i].image].style = 0x10;
				io_AppendText(
					(char*) (0x18d6),
					*(int*) (rows[i].line + 0xb4),
					*(int*) (rows[i].line + 0xc0),
					rows[i].line + 0xc4
				);
			}
			if (prev != -1) {
				d2_ClearRadioGroup(prev);
				prev = -1;
			}
			switch (count) {
			case 1:
				prev = d2_CreateRadioGroup(1, rows[0].text);
				break;
			case 2:
				prev = d2_CreateRadioGroup(2, rows[0].text, rows[1].text);
				break;
			case 3:
				prev = d2_CreateRadioGroup(3, rows[0].text, rows[1].text, rows[2].text);
				break;
			}
			refresh = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (second != -1) {
			if (count > 0) {
				if (d2_RadioGroupItems[prev].n != -1) {
					d2_SetElementEnabled(second, 1);
				}
				else {
					d2_SetElementEnabled(second, 0);
				}
			}
			else {
				d2_SetElementEnabled(second, 0);
			}
		}
		/* NOLINTNEXTLINE(misc-redundant-expression): the redundant test reproduces the native code */
		if (d2_DialogButtonAction != -1 && d2_DialogButtonAction == D2_ACTION_CONFIRM) {
			if (d2_CurrentElementId == first && first != -1) {
				d2_SetFormVisibility(dialog, 0);
				d2_ChooseNewLoan(p);
				d2_SetFormVisibility(dialog, 1);
				refresh = 1;
			}
			else if (d2_CurrentElementId == second && second != -1) {
				d2_SetFormVisibility(dialog, 0);
				d2_AcceptLoanOffer(p, rows[d2_RadioGroupItems[prev].n].line);
				refresh = 1;
				d2_SetFormVisibility(dialog, refresh);
			}
		}
	}
	d2_DestroyForm(dialog);
	if (prev != -1) {
		d2_ClearRadioGroup(prev);
	}
	return d3_EndCameraAndUiMode();
}

#if !defined(REBREW_GOLD)
#define d2_Windows (*(BORROWER_WINDOW(*)[1]) d2_Windows)
#endif
/* ADDRESS: GOLDTL 0x005a4960 */
/* ADDRESS: GOLD 0x0059b780 */
/* ADDRESS: GOLDDE 0x0059b630 */
/* ADDRESS: GOLDDETL 0x00589670 */
void d2_RunBorrowerKrediteDialog(char* owner, int id)
{
	BORROWER_ROW rows[9];
	char* entries[9];
	int count;
	int width;
	int height;
	int form;
	int refresh;
	int i;

	refresh = 1;
	for (i = 0; i < 9; i++) {
		rows[i].window = -1;
		rows[i].element = -1;
		rows[i].kredit = 0;
	}
	form = (int) ((void* (*)(int, int, char*) ) d2_LoadForm)(0, 0, "locations\\geldleihe\\geldleihe_kreditaufnehmen");
	d2_CenterDialogWindows(form);
	d2_SetForm(form, 0);
	d2_Windows[d2_CurrentWindowId].margin[0] = 0xe;
	d2_Windows[d2_CurrentWindowId].margin[1] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[2] = 0x18;
	d2_Windows[d2_CurrentWindowId].margin[3] = 0xe;
	d2_SetForm(form, 1);
	io_AppendText((char*) 0x18d9);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunBorrowerKrediteDialog, 0x677c7)) {
		if (refresh) {
			for (i = 0; i < 9; i++) {
				if (rows[i].window != -1) {
					d2_CloseWindow(rows[i].window);
					d2_DestroyElement(rows[i].element);
					rows[i].window = -1;
					rows[i].element = -1;
					rows[i].kredit = 0;
				}
			}
			count = he_GetActiveKrediteByBorrower(id, owner, entries);
			width = *(short*) (d2_FileObjTable + 0x269d8);
			height = *(short*) (d2_FileObjTable + 0x269da);
			for (i = 0; i < count; i++) {
				d2_SetForm(form, 2);
				rows[i].element = d2_AddElementToWindow(0, i * (height + 4), 0x75a, d2_CurrentWindowId);
				rows[i].window = d2_CreateChildWindow(0, i * (height + 4), width, height, 0x110, d2_CurrentWindowId);
				rows[i].kredit = entries[i];
				d2_Windows[rows[i].window].font = 0x56;
				WINDOW_STYLE(rows[i].window) = 0x10;
				io_AppendText((char*) 0x18e0, *(int*) (rows[i].kredit + 0xb4));
				io_AppendText((char*) 0x18e1, rows[i].kredit + 0xc4);
				io_AppendText((char*) 0x18e2, *(int*) (rows[i].kredit + 0xc0));
			}
			refresh = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(form);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef d2_Windows
#endif

#if defined(REBREW_GOLD)
#define FREIGABE_CONTROL d2_SetElementValue
#endif
#if !defined(REBREW_GOLD)
#define FREIGABE_CONTROL d2_SetElementValue
#endif
#define d2_CreateWindow ((void (*)(int, ...)) d2_CreateWindow)
/* ADDRESS: GOLD 0x0059b9d0 */
/* ADDRESS: GOLDTL 0x005a4bb0 */
/* ADDRESS: GOLDDETL 0x005898c0 */
/* ADDRESS: GOLDDE 0x0059b880 */
void d2_RunKreditFreigabeDialog(char* o)
{
	char* dlg;
	int have;
	int r;
	int txt;
	int it1;
	int it2;
	int sval;
	int v;
	int d;

	dlg = d2_LoadForm(0, 0, FREIGABE_FORM);
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm((int) dlg, 1);
	io_AppendText((void*) 0x18e5);
	have = gm_QueryEntitySum(*(int*) (o + 0x5d), gm_ActiveTownIndex);
	d2_SetForm((int) dlg, 2);
	txt = io_AppendText((void*) 0x18e6, (void*) (2 * *(u16*) (gm_ActiveTownIndex * 0x2f4 + FREIGABE_REGIONS) + 0x9a8));
	it1 = d2_GetWindowListItem((int) dlg, 2, txt);
	it2 = d2_GetWindowListItem((int) dlg, 2, txt + 1);
	FREIGABE_CONTROL(it1, 5, 0x28, *(int*) (o + 0x65));
	sval = gm_AccumulateTyped2(*(u16*) (o + 0x27) * 0x21c + FREIGABE_ENTITIES);
	FREIGABE_CONTROL(
		it2,
		0,
		((int (*)(int, unsigned char)) gm_AmountToUnits)(sval, gm_ActiveTownIndex),
		((int (*)(int, unsigned char)) gm_AmountToUnits)(have, gm_ActiveTownIndex)
	);
	d2_SetOverlayAnimation(0, 0);
	while (main_RunFrameLoop((void*) d2_RunKreditFreigabeDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		v = gm_ConvertUnitsToAmount(((int (*)(int)) d2_GetControlValue)(it2), gm_ActiveTownIndex);
		FREIGABE_PENDING = have - v;
		if (d2_DialogButtonAction == FREIGABE_ACCEPT) {
			r = gm_ConvertUnitsToAmount(((int (*)(int)) d2_GetControlValue)(it2), gm_ActiveTownIndex);
			if (have < r) {
				d = r - have;
				cm_RequestMoveCredits(
					*(int*) (o + 1),
					*(int*) ((FREIGABE_ENTITIES + 0x4) + *(u16*) (o + 0x27) * 0x21c),
					gm_ActiveTownIndex,
					d
				);
			}
			else {
				d = have - r;
				cm_RequestMoveCredits(
					*(int*) ((FREIGABE_ENTITIES + 0x4) + *(u16*) (o + 0x27) * 0x21c),
					*(int*) (o + 1),
					gm_ActiveTownIndex,
					d
				);
			}
			r = ((int (*)(int)) d2_GetControlValue)(it1);
			cm_BeginPacketFieldDelta(o, *(int*) (o + 1));
			cm_AppendPacketFieldDelta(4, 1, 0x65, &r);
			cm_RequestChangeAttribute();
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm((int) dlg);
	FREIGABE_PENDING = 0;
}
#undef d2_CreateWindow
#if !defined(REBREW_GOLD)
#undef FREIGABE_CONTROL
#endif
#if defined(REBREW_GOLD)
#undef FREIGABE_CONTROL
#endif

#if !defined(REBREW_GOLD)
#define d2_CreateWindowScrollbar ((void (*)(int, int, int, int, int, int*, int*, int*)) d2_CreateWindowScrollbar)
#endif
/* ADDRESS: GOLD 0x0059bc20 */
/* ADDRESS: GOLDTL 0x005a4e00 */
/* ADDRESS: GOLDDETL 0x00589b10 */
/* ADDRESS: GOLDDE 0x0059bad0 */
void d2_RunKreditGeberDialog(char* building)
{
	int items[16][3];
	int ids[16];
	char* out[16];
	int tmp[8];
	int v1;
	int v2;
	int v3;
	int close_btn;
	int n;
	int h;
	int i;
	int j;
	int count;
	int sum;
	int v;
	int first;
	ENTITY_SLOT* p;

	count = 0;
	first = 1;
	for (i = 0; i < 16; i++) {
		items[i][0] = -1;
		items[i][1] = -1;
		items[i][2] = 0;
	}
	d2_SetOverlayAnimation(0, 0);
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, KREDIT_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	KREDIT_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	KREDIT_SCROLL(0x206, 0x167, d2_CurrentWindowId, KREDIT_WINDOW(h, 2), 0x78, &v3, &v2, &v1);
#if defined(REBREW_GOLD)
	v = d2_CurrentWindowId * 964;
#endif
	KREDIT_MARGIN(0x0) = 0xe;
	KREDIT_MARGIN(0x4) = 0x18;
	KREDIT_MARGIN(0x8) = 0xe;
	KREDIT_MARGIN(0xc) = 0xe;
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x18d9));
	d2_SetForm(h, 3);
	((int (*)(int, int, int*, int, int)) d2_CreateButtonRow)(d2_CurrentWindowId, 0, tmp, 1, KREDIT_BUTTON);
	close_btn = tmp[0];
	while (main_RunFrameLoop((void*) d2_RunKreditGeberDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (first) {
			d2_SetForm(h, 2);
			for (i = 0; i < 16; i++) {
				if (items[i][0] != -1) {
					d2_CloseWindow(items[i][0]);
					d2_DestroyElement(items[i][1]);
					items[i][0] = -1;
					items[i][1] = -1;
					items[i][2] = 0;
				}
			}
			io_AppendText((char*) ((int) str_dollar_C));
			n = he_GetActiveKrediteByLender(*(unsigned short*) (building + 0x27), building, 0xffff, out);
			for (i = 0; i < 16; i++) {
				ids[i] = -1;
			}
			count = 0;
			for (j = 0; j < n; j++) {
				for (i = 0; i < count + 1; i++) {
					if (((ENTITY_RECORD*) KREDIT_ENTITIES)[ids[i]].entity_id == *(int*) (out[j] + 0xb0)) {
						break;
					}
					if (ids[i] == -1) {
						p = gm_LookupEntityRecordById(*(int*) (out[j] + 0xb0));
						if (p != 0) {
							ids[i] = p->entity_index.u16;
							count++;
						}
						break;
					}
				}
			}
			d2_SetForm(h, 2);
			io_AppendText(
				(char*) (0x18de),
				*(unsigned short*) (KREDIT_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8
			);
			if (count == 0) {
				io_AppendText((char*) (0x48d));
			}
			gm_SortEntitiesByName(count, ids, 0);
			for (i = 0; i < count; i++) {
				v = he_GetActiveKrediteByLender(*(unsigned short*) (building + 0x27), building, ids[i], out);
				sum = 0;
				for (j = 0; j < v; j++) {
					sum += *(int*) (out[j] + 0xb4);
				}
				items[i][1] = d2_GetWindowListItem(h, 2, io_AppendText((char*) (0x18df), ids[i], v, sum));
			}
			first = 0;
		}
		if (d2_DialogButtonAction == KREDIT_ACCEPT) {
			if (d2_CurrentElementId == close_btn) {
				d2_RunKreditFreigabeDialog(building);
			}
			else {
				for (i = 0; i < count; i++) {
					if (d2_CurrentElementId == items[i][1]) {
						d2_RunBorrowerKrediteDialog(building, ids[i]);
						first = 1;
					}
				}
			}
		}
	}
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}
#if !defined(REBREW_GOLD)
#undef d2_CreateWindowScrollbar
#endif

/* Sorts the used rows by object name (the active town's own key first, empty
 * keys last) and stacks their icon and label controls down the window. */
/* ADDRESS: GOLDTL 0x005a51c0 */
/* ADDRESS: GOLD 0x0059bfe0 */
/* ADDRESS: GOLDDE 0x0059be90 */
/* ADDRESS: GOLDDETL 0x00589ed0 */
void d2_LayoutEntityList(D2_ENTITY_ROW* rows)
{
	int count;
	int i;
	int j;
	int y;
	D2_ENTITY_ROW tmp;
	char name_b[0x80];
	char name_a[0x80];

	count = 0;
	for (i = 15; i >= 0; i--) {
		if (rows[i].key != 0 && rows[i].icon != -1) {
			count = i + 1;
			break;
		}
	}
	for (i = 0; i < count; i++) {
		for (j = i + 1; j < count; j++) {
			if (rows[i].key == *(unsigned short*) (((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex] + 0x54)) {
				strcpy(name_a, "AAAAAAAAA");
			}
			else if (rows[i].key == 0) {
				strcpy(name_a, "ZZZZZZZZZ");
			}
			else {
				strcpy(name_a, *(char**) &txt_TextEntries[TXT_OBJEKT_NAMES + rows[i].key * 2]);
			}
			if (rows[j].key == *(unsigned short*) (((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex] + 0x54)) {
				strcpy(name_b, "AAAAAAAAA");
			}
			else if (rows[j].key == 0) {
				strcpy(name_b, "ZZZZZZZZZ");
			}
			else {
				strcpy(name_b, *(char**) &txt_TextEntries[TXT_OBJEKT_NAMES + rows[j].key * 2]);
			}
			/* NOLINTNEXTLINE(bugprone-suspicious-string-compare): native compares with 1 */
			if (strcmp(name_a, name_b) == 1) {
				tmp = rows[i];
				rows[i] = rows[j];
				rows[j] = tmp;
			}
		}
	}
	y = 0;
	for (i = 0; i < count; i++) {
		if (rows[i].icon != -1) {
			d2_PositionControl(CONTROL_X(rows[i].icon), WINDOW_Y + y * 76, rows[i].icon);
			d2_PositionControl(CONTROL_X(rows[i].label), WINDOW_Y + y * 76 + 0x30, rows[i].label);
			y++;
		}
	}
}

/* ADDRESS: GOLD 0x0059c270 */
/* ADDRESS: GOLDDE 0x0059c120 */
/* ADDRESS: GOLDDETL 0x0058a150 */
int d2_PopulateInventoryGrid(int list, D2_ENTITY_ROW* rows, int a3, int a4, char sel)
{
	int changed;
	int result;
	unsigned short* p;
	OBJECT_INSTANCE* q;
	D2_ENTITY_ROW* r;
	int key;
	int i;
	int j;
	int ent;
	int amount;
	char buf[0x20];

	result = -1;
	changed = 0;
	p = gm_QueryEntities(list, 1, 4, 9);
	while (p != 0) {
		for (i = 0, key = *p; i < 16; i++) {
			if (rows[i].key == key) {
				break;
			}
		}
		if (i >= 16) {
			for (j = 0; j < 16; j++) {
				if (rows[j].key == 0) {
					r = &rows[j];
					r->key = key;
					d2_SetForm(a3, a4);
					r->icon = d2_AddWindowField(
						(((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0x30) >> 1,
						j * 76,
						r->key + 0xdf,
						0x82,
						d2_CurrentWindowId
					);
					(*&((D2_GUI_CONTROL*) d2_Controls)[r->icon].value_054) = 1;
					r->label = d2_ShowTxt(
						(((D2_GUI_WINDOW*) d2_CurrentWindow)->width - 0xbe) >> 1,
						j * 76 + 0x2e,
						((char*) &str_empty),
						d2_CurrentWindowId
					);
					d2_SetElementFont(r->icon, 0x54);
					d2_SetElementFont(r->label, 0x54);
					(*&((D2_GUI_CONTROL*) d2_Controls)[r->label].value_06c) = 1;
					(*&((D2_GUI_CONTROL*) d2_Controls)[r->label].width) = 0xbe;
					if (sel) {
						(*&((D2_GUI_CONTROL*) d2_Controls)[r->icon].disabled) = 1;
					}
					break;
				}
			}
			changed = 1;
		}
		p = gm_NextEntityQueryMatch();
	}
	if (sel) {
		for (i = 0; i < 16; i++) {
			if (rows[i].icon != -1) {
				d2_SetElementEnabled(rows[i].icon, 1);
			}
		}
	}
	for (i = 0; i < 16; i++) {
		r = &rows[i];
		if (r->icon == -1) {
			continue;
		}
		ent = ((int (*)(int)) d2_GetControlValue)(r->icon);
		r->ent = ent;
		q = (OBJECT_INSTANCE*) gm_QueryEntities(list, 1, 0, r->key);
		if (q != 0 && gm_AmountToTradeUnits(q->quantity, r->key) != 0) {
			amount = gm_AmountToTradeUnits(q->quantity, r->key);
			d2_SetElementValue(r->icon, 0, amount, ent);
			io_FormatTextBuffer(buf, (int) "%I %s", amount, (int) txt_TextEntries[TXT_OBJEKT_NAMES + (r->key * 2)]);
			d2_SetLabelText(r->label, buf);
			(*&((D2_GUI_CONTROL*) d2_Controls)[r->label].width) = 0xbe;
			r->count = amount;
		}
		else {
			d2_DestroyElement(r->label);
			r->label = -1;
			d2_DestroyElement(r->icon);
			r->icon = -1;
			r->count = 0;
			r->key = 0;
			changed = 1;
		}
		if (sel && ent) {
			d2_AddDisplayCounter(r->key + 0xdf, ent);
			for (j = 0; j < 16; j++) {
				if (rows[j].icon != -1 && i != j) {
					d2_SetElementEnabled(rows[j].icon, 0);
				}
			}
			result = i;
		}
	}
	if (changed) {
		d2_SetForm(a3, a4);
		d2_LayoutEntityList(rows);
	}
	return result;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0059c450 */
void d2_BuildItemList(Row* rows, int form_id, int sub_form, int mode)
{
	char buf[0x80];
	int i;

	for (i = 0; i < 16; i++) {
		if (rows[i].id == 0) {
			return;
		}
		d2_SetForm(form_id, sub_form);
		if (mode != 0) {
			rows[i].icon = d2_AddWindowField(
				(((Screen*) d2_CurrentWindow)->width - 0x30) >> 1,
				i * 0x4c,
				rows[i].id + 0xdf,
				0x82,
				d2_CurrentWindowId
			);
		}
		else {
			rows[i].icon = d2_AddElementToWindow(
				(((Screen*) d2_CurrentWindow)->width - 0x30) >> 1,
				i * 0x4c,
				rows[i].id + 0xdf,
				d2_CurrentWindowId
			);
			((Ctl*) d2_Controls)[rows[i].icon].x4c = 1;
		}
		((Ctl*) d2_Controls)[rows[i].icon].x44 = 1;
		rows[i].name =
			d2_ShowTxt((((Screen*) d2_CurrentWindow)->width - 0xbe) >> 1, i * 0x4c + 0x30, "", d2_CurrentWindowId);
		io_FormatTextBuffer(buf, "%S", (int) txt_TextEntries[TXT_OBJEKT_NAMES + rows[i].id * 2]);
		d2_SetLabelText(rows[i].name, buf);
		d2_SetElementFont(rows[i].icon, 0x54);
		d2_SetElementFont(rows[i].name, 0x54);
		((Ctl*) d2_Controls)[rows[i].name].x5c = 1;
		((Ctl*) d2_Controls)[rows[i].name].x14 = 0xbe;
		rows[i].info =
			d2_ShowTxt((((Screen*) d2_CurrentWindow)->width - 0xbe) >> 1, i * 0x4c + 0x3f, "", d2_CurrentWindowId);
		io_FormatTextBuffer(buf, "%s", gm_TownTable + rows[i].owner * 0x2f4);
		d2_SetLabelText(rows[i].info, buf);
		d2_SetElementFont(rows[i].info, 0x54);
		((Ctl*) d2_Controls)[rows[i].info].x5c = 1;
		((Ctl*) d2_Controls)[rows[i].info].x14 = 0xbe;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0058a470 */
void d2_PopulateGeldleiheRows(Row* rows, int window, int form, int a4)
{
	char buf[0x80];
	int i;

	for (i = 0; i < 16; i++) {
		if (rows[i].id == 0) {
			return;
		}
		d2_SetForm(window, form);
		if (a4 != 0) {
			rows[i].icon = d2_AddWindowField(
				(((Screen*) d2_CurrentWindow)->width - 0x30) >> 1,
				i * 0x4c,
				rows[i].id + 0xdf,
				0x82,
				d2_CurrentWindowId
			);
		}
		else {
			rows[i].icon = d2_AddElementToWindow(
				(((Screen*) d2_CurrentWindow)->width - 0x30) >> 1,
				i * 0x4c,
				rows[i].id + 0xdf,
				d2_CurrentWindowId
			);
			((D2_CONTROL_TL*) d2_Controls)[rows[i].icon].value_05c = 1;
		}
		((D2_CONTROL_TL*) d2_Controls)[rows[i].icon].value_054 = 1;
		rows[i].name =
			d2_ShowTxt((((Screen*) d2_CurrentWindow)->width - 0xbe) >> 1, i * 0x4c + 0x30, "", d2_CurrentWindowId);
		io_FormatTextBuffer(buf, "%S", (int) txt_TextEntries[TXT_OBJEKT_NAMES + rows[i].id * 2]);
		d2_SetLabelText(rows[i].name, buf);
		d2_SetElementFont(rows[i].icon, 0x54);
		d2_SetElementFont(rows[i].name, 0x54);
		((D2_CONTROL_TL*) d2_Controls)[rows[i].name].value_06c = 1;
		((D2_CONTROL_TL*) d2_Controls)[rows[i].name].width = 0xbe;
		rows[i].info =
			d2_ShowTxt((((Screen*) d2_CurrentWindow)->width - 0xbe) >> 1, i * 0x4c + 0x3f, "", d2_CurrentWindowId);
		io_FormatTextBuffer(buf, "%s", gm_TownTable + rows[i].owner * 0x2f4);
		d2_SetLabelText(rows[i].info, buf);
		d2_SetElementFont(rows[i].info, 0x54);
		((D2_CONTROL_TL*) d2_Controls)[rows[i].info].value_06c = 1;
		((D2_CONTROL_TL*) d2_Controls)[rows[i].info].width = 0xbe;
	}
}

#endif
/* ADDRESS: GOLDDETL 0x0058a690 */
/* ADDRESS: GOLDDE 0x0059c6b0 */
int d2_FindSelectedListRow(Slot_d2_FindSelectedListRow* tbl)
{
	int i;

	if (io_LeftButtonPressed != 0) {
		for (i = 0; i < 16; i++) {
			if (tbl[i].id != -1 && d2_CurrentElementId == tbl[i].id) {
				return i;
			}
		}
	}
	return -1;
}

/* d2_CountActiveListRows -- count non-(-1) of 16 entries (stride 0x1c). */
/* ADDRESS: GOLDTL 0x005a59b0 */
/* ADDRESS: GOLDDETL 0x0058a6c0 */
/* ADDRESS: GOLDDE 0x0059c6e0 */
int d2_CountActiveListRows(char* a)
{
	int i;
	int c;
	c = 0;
	for (i = 0; i < 0x10; i++) {
		if (*(int*) (a + i * 0x1c) != -1) {
			c++;
		}
	}
	return c;
}

#define str_empty (*(char (*)[1]) & str_empty)
/* ADDRESS: GOLD 0x0059c850 */
/* ADDRESS: GOLDTL 0x005a59d0 */
/* ADDRESS: GOLDDETL 0x0058a6e0 */
/* ADDRESS: GOLDDE 0x0059c700 */
void d2_ShowMoneyExchangeDialog(void* exchange_buildingArg)
{
	BUILDING_RECORD* exchange_building = (BUILDING_RECORD*) exchange_buildingArg;
	int offset_or_control_id;
	int player_count;
	int exchange_units, counterpart_currency, source_currency, selected_units, trace_command_id, exchange_image_id,
		dialogId;
	int converted_amount;
	int bank_scroll_down, bank_scroll_up, player_scroll_up, player_scroll_down, exchange_image_control;
	int bank_row_count_label, player_row_count_label;
	int bank_row_count_or_reset_offset, row_count_or_counterpart_index, exchange_amount, source_row_index,
		source_inventory, active_row_index;
	EXCHANGE_INVENTORY_ROW bank_rows[16];
	EXCHANGE_INVENTORY_ROW player_rows[16];
	char buf[256];
	float value, fee;

	offset_or_control_id = 0;
	source_inventory = offset_or_control_id;
	do {
		*(int*) ((char*) bank_rows + offset_or_control_id) = -1;
		*(int*) ((char*) bank_rows + offset_or_control_id + 0xc) = 0;
		*(int*) ((char*) player_rows + offset_or_control_id) = -1;
		*(int*) ((char*) player_rows + offset_or_control_id + 0xc) = 0;
		offset_or_control_id += 0x1c;
	} while (offset_or_control_id < 0x1c0);
	dialogId = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, EXCH_FORM);
	d2_CenterDialogWindows(dialogId);
	player_scroll_up = d2_GetWindowListItem(dialogId, 0, 2);
	player_scroll_down = d2_GetWindowListItem(dialogId, 0, 3);
	bank_scroll_up = d2_GetWindowListItem(dialogId, 0, 1);
	bank_scroll_down = d2_GetWindowListItem(dialogId, 0, 0);
	exchange_image_control = d2_GetWindowListItem(dialogId, 0, 4);
	d2_SetForm(dialogId, 0);
	EXCH_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	d2_SetForm(dialogId, 0);
	bank_row_count_label = d2_ShowTxt(
		(EXCH_X(bank_scroll_up) - EXCH_WINDOW_X) + 2,
		(EXCH_HEIGHT(bank_scroll_up) - EXCH_WINDOW_Y) + 2 + EXCH_Y(bank_scroll_up),
		EXCH_EMPTY,
		d2_CurrentWindowId
	);
	player_row_count_label = d2_ShowTxt(
		(EXCH_X(player_scroll_up) - EXCH_WINDOW_X) + 2,
		(EXCH_HEIGHT(player_scroll_up) - EXCH_WINDOW_Y) + 2 + EXCH_Y(player_scroll_up),
		EXCH_EMPTY,
		d2_CurrentWindowId
	);
	EXCH_FONT(bank_row_count_label) = 0x54;
	EXCH_FONT(player_row_count_label) = 0x54;
	EXCH_VALUE54(exchange_image_control) = 1;
	d2_SetForm(dialogId, 0);

#if defined(REBREW_GOLD)
	offset_or_control_id = d2_CurrentWindowId * 964;
#endif
	EXCH_MARGIN(0) = 0xe;
	EXCH_MARGIN(4) = 0x18;
	EXCH_MARGIN(8) = 0xe;
	EXCH_MARGIN(12) = 0xe;
	d2_SetForm(dialogId, 1);
	io_AppendText((char*) (0x18f5));
	d2_SetForm(dialogId, 2);
	io_AppendText(
		(char*) (0x18f6),
		exchange_building->f_69.s32,
		*(unsigned short*) (gm_ActiveTownIndex * 0x2f4 + EXCH_REGIONS) * 2 + 0x9a8,
		exchange_building->f_6d
	);
	d2_SetMouseTooltip(EXCH_TOOLTIP);
	d2_SetOverlayAnimation(0, 0);
	do {
		if (io_RightButtonReleased) {
			if (CountDisplayCounters()) {
				EXCH_CLEAR();
				for (bank_row_count_or_reset_offset = 0; bank_row_count_or_reset_offset < 0x1c0;
					 bank_row_count_or_reset_offset += 0x1c) {
					if (*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset) != -1) {
						d2_SetElementValue(*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset), 0, 0, 0);
					}
					if (*(int*) ((char*) player_rows + bank_row_count_or_reset_offset) != -1) {
						d2_SetElementValue(*(int*) ((char*) player_rows + bank_row_count_or_reset_offset), 0, 0, 0);
					}
				}
			}
			else {
				d2_DialogCloseRequested = 1;
			}
		}
		ResetDisplayCounters();
		if (source_inventory != 2 &&
			(active_row_index = ((
				 int (*)(int, void*, int, int, int)
			 ) d2_PopulateInventoryGrid)(exchange_building->object_list_head.s32, bank_rows, dialogId, 5, 1)) != -1) {
			if (!EXCH_HOVER || !source_inventory) {
				io_FormatTextBuffer(
					buf,
					0x18fa,
					bank_rows[active_row_index].selected_units,
					bank_rows[active_row_index].currency_id * 2 + 0x9a8
				);
				d2_SetMouseTooltip(buf);
			}
			source_inventory = 1;
			source_row_index = active_row_index;
		}
		else if (
			(active_row_index = ((int (*)(int, void*, int, int, int))
									 d2_PopulateInventoryGrid)(EXCH_PLAYER_LIST, player_rows, dialogId, 4, 1)) != -1
		) {
			if (!EXCH_HOVER || !source_inventory) {
				io_FormatTextBuffer(
					buf,
					0x18f8,
					player_rows[active_row_index].selected_units,
					player_rows[active_row_index].currency_id * 2 + 0x9a8
				);
				d2_SetMouseTooltip(buf);
			}
			source_inventory = 2;
			source_row_index = active_row_index;
		}
		else {
			source_inventory = 0;
			d2_SetMouseTooltip(EXCH_TOOLTIP);
			source_row_index = -1;
		}
		if (source_inventory == 0) {
			d2_SetElementImage(exchange_image_control, 0x4f7);
		}
		else if (source_inventory == 1) {
			d2_SetElementImage(exchange_image_control, 0x4f8);
		}
		else {
			d2_SetElementImage(exchange_image_control, 0x4f9);
		}
		bank_row_count_or_reset_offset = d2_CountActiveListRows(bank_rows);
		player_count = d2_CountActiveListRows(player_rows);
		if (bank_row_count_or_reset_offset <= 4) {
			EXCH_VISIBLE(bank_scroll_up, 0);
			EXCH_VISIBLE(bank_scroll_down, 0);
			EXCH_VISIBLE(bank_row_count_label, 0);
		}
		else {
			EXCH_VISIBLE(bank_scroll_up, 1);
			EXCH_VISIBLE(bank_scroll_down, 1);
			EXCH_VISIBLE(bank_row_count_label, 1);
			itoa(bank_row_count_or_reset_offset, buf, 10);
			d2_SetLabelText(bank_row_count_label, buf);
		}
		if (player_count <= 4) {
			EXCH_VISIBLE(player_scroll_up, 0);
			EXCH_VISIBLE(player_scroll_down, 0);
			EXCH_VISIBLE(player_row_count_label, 0);
		}
		else {
			EXCH_VISIBLE(player_scroll_up, 1);
			EXCH_VISIBLE(player_scroll_down, 1);
			EXCH_VISIBLE(player_row_count_label, 1);
			itoa(player_count, buf, 10);
			d2_SetLabelText(player_row_count_label, buf);
		}
		if (d2_DialogButtonAction == 3 || d2_DialogButtonAction == 4) {
			if (d2_CurrentElementId == player_scroll_up) {
				d2_SetForm(dialogId, 4);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			}
			else if (d2_CurrentElementId == player_scroll_down) {
				d2_SetForm(dialogId, 4);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
			else if (d2_CurrentElementId == bank_scroll_up) {
				d2_SetForm(dialogId, 5);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			}
			else if (d2_CurrentElementId == bank_scroll_down) {
				d2_SetForm(dialogId, 5);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
		}
		if (source_inventory == 1) {
			row_count_or_counterpart_index = d2_FindSelectedListRow(player_rows);
			if (row_count_or_counterpart_index != -1) {
				int counterpart_currency, source_currency, selected_units, converted_amount, exchange_amount;
				float value, fee;
				if (player_rows[row_count_or_counterpart_index].currency_id ==
					bank_rows[source_row_index].currency_id) {
					d2_SetMouseTooltip(EXCH_SAME_CURRENCY);
				}
				else {
					counterpart_currency = player_rows[row_count_or_counterpart_index].currency_id;
					source_currency = bank_rows[source_row_index].currency_id;
					selected_units = bank_rows[source_row_index].selected_units;
					fee = (exchange_building->f_6d * 0.01);
					value = gm_TradeUnitsToAmount(selected_units, source_currency);
					if (gm_LocalPlayerSlot != exchange_building->slot_index.u16) {
						fee = value * fee;
						converted_amount = gm_TradeUnitsToAmount(1, source_currency);
						if (!((float) converted_amount < fee)) {
							fee = gm_TradeUnitsToAmount(1, source_currency);
						}
					}
					else {
						fee = 0.0f;
					}
					converted_amount = gm_TradeUnitsToAmount(
						player_rows[row_count_or_counterpart_index].available_units,
						counterpart_currency
					);
					if ((float) converted_amount < value) {
						io_FormatTextBuffer(buf, 0x18fd, counterpart_currency * 2 + 0x9a8);
						d2_SetMouseTooltip(buf);
					}
					else {
						exchange_amount = value;
						converted_amount = gm_TradeUnitsToAmount(selected_units, source_currency);
						cm_SendLogAction(EXCH_LOG);
						cm_SendSellObjekt(
							-1,
							EXCH_PLAYER_ID,
							counterpart_currency,
							exchange_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							EXCH_PLAYER_ID,
							-1,
							source_currency,
							(converted_amount - fee),
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							-1,
							exchange_building->entity_id.s32,
							source_currency,
							converted_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							exchange_building->entity_id.s32,
							-1,
							counterpart_currency,
							(exchange_amount + fee),
							gm_ActiveTownIndex,
							0
						);
						trace_command_id = ((int (*)(char*)) cm_SendTraceEnd)(EXCH_LOG);
						while (!cm_GetCommandStatus(trace_command_id)) {
							main_RunFrameLoop(0, 0x677c7);
						}
						((int (*)(int, void*, int, int, int))
							 d2_PopulateInventoryGrid)(EXCH_PLAYER_LIST, player_rows, dialogId, 4, 1);
						((
							int (*)(int, void*, int, int, int)
						) d2_PopulateInventoryGrid)(exchange_building->object_list_head.s32, bank_rows, dialogId, 5, 1);
						d2_ShowStatusBanner(EXCH_SUCCESS);
						EXCH_CLEAR();
						for (bank_row_count_or_reset_offset = 0; bank_row_count_or_reset_offset < 0x1c0;
							 bank_row_count_or_reset_offset += 0x1c) {
							if (*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
							if (*(int*) ((char*) player_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) player_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
						}
					}
				}
			}
		}
		else if (source_inventory == 2) {
			row_count_or_counterpart_index = d2_FindSelectedListRow(bank_rows);
			if (row_count_or_counterpart_index != -1) {
				if (player_rows[source_row_index].currency_id ==
					bank_rows[row_count_or_counterpart_index].currency_id) {
					d2_ShowStatusBanner(EXCH_SAME_CURRENCY);
				}
				else {
					counterpart_currency = bank_rows[row_count_or_counterpart_index].currency_id;
					source_currency = player_rows[source_row_index].currency_id;
					selected_units = player_rows[source_row_index].selected_units;
					exchange_units = bank_rows[row_count_or_counterpart_index].available_units <
											 player_rows[source_row_index].selected_units
										 ? bank_rows[row_count_or_counterpart_index].available_units
										 : player_rows[source_row_index].selected_units;
					value = gm_TradeUnitsToAmount(exchange_units, counterpart_currency);
					if (gm_LocalPlayerSlot != exchange_building->slot_index.u16) {
						fee = ((exchange_building->f_6d * 0.01) * value);
						converted_amount = gm_TradeUnitsToAmount(1, source_currency);
						if (!((float) converted_amount < fee)) {
							fee = gm_TradeUnitsToAmount(1, source_currency);
						}
					}
					else {
						fee = 0.0f;
					}
					converted_amount =
						gm_TradeUnitsToAmount(player_rows[source_row_index].available_units, source_currency);
					if ((float) converted_amount < value) {
						io_FormatTextBuffer(
							buf,
							0x18fd,
							player_rows[row_count_or_counterpart_index].currency_id * 2 + 0x9a8
						);
						d2_ShowStatusBanner(buf);
					}
					else {
						gm_TradeUnitsToAmount(exchange_units, source_currency);
						cm_SendLogAction(EXCH_LOG);
						exchange_amount = value;
						cm_SendSellObjekt(-1, EXCH_PLAYER_ID, source_currency, exchange_amount, gm_ActiveTownIndex, 0);
						converted_amount = (value - fee);
						cm_SendSellObjekt(
							EXCH_PLAYER_ID,
							-1,
							counterpart_currency,
							converted_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							-1,
							exchange_building->entity_id.s32,
							counterpart_currency,
							converted_amount,
							gm_ActiveTownIndex,
							0
						);
						cm_SendSellObjekt(
							exchange_building->entity_id.s32,
							-1,
							source_currency,
							exchange_amount,
							gm_ActiveTownIndex,
							0
						);
						trace_command_id = ((int (*)(char*)) cm_SendTraceEnd)(EXCH_LOG);
						while (!cm_GetCommandStatus(trace_command_id)) {
							main_RunFrameLoop(0, 0x677c7);
						}
						((int (*)(int, void*, int, int, int))
							 d2_PopulateInventoryGrid)(EXCH_PLAYER_LIST, player_rows, dialogId, 4, 1);
						((
							int (*)(int, void*, int, int, int)
						) d2_PopulateInventoryGrid)(exchange_building->object_list_head.s32, bank_rows, dialogId, 5, 1);
						d2_ShowStatusBanner(EXCH_SUCCESS);
						EXCH_CLEAR();
						for (bank_row_count_or_reset_offset = 0; bank_row_count_or_reset_offset < 0x1c0;
							 bank_row_count_or_reset_offset += 0x1c) {
							if (*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) bank_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
							if (*(int*) ((char*) player_rows + bank_row_count_or_reset_offset) != -1) {
								d2_SetElementValue(
									*(int*) ((char*) player_rows + bank_row_count_or_reset_offset),
									0,
									0,
									0
								);
							}
						}
					}
				}
			}
		}
	} while (main_RunFrameLoop(d2_ShowMoneyExchangeDialog, 0x677c7));
	ResetDisplayCounters();
	d2_DestroyForm(dialogId);
	d3_EndCameraAndUiMode();
}
#undef str_empty

#if defined(REBREW_GOLD)
#define WECHSEL_FORM "locations\\geldleihe\\geldleihe_WechselGebuehren"
#endif
#if !defined(REBREW_GOLD)
#define WECHSEL_FORM "locations\\geldleihe\\geldleihe_WechselGebuehren"
#endif
#if !defined(REBREW_GOLD)
#define d2_DestroyForm ((int (*)(int)) d2_DestroyForm)
#endif
/* ADDRESS: GOLD 0x0059d420 */
/* ADDRESS: GOLDTL 0x005a6570 */
/* ADDRESS: GOLDDETL 0x0058b280 */
/* ADDRESS: GOLDDE 0x0059d2d0 */
void d2_RunWechselGebuehrenDialog(char* o)
{
	char* dlg;
	int id;
	int w1;
	int w2;

	dlg = ((void* (*)(int, int, char*) ) d2_LoadForm)(0, 0, WECHSEL_FORM);
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm((int) dlg, 2);
	io_AppendText((char*) (0x1908));
	d2_SetForm((int) dlg, 1);
	id = io_AppendText((char*) (0x1907));
	w1 = d2_GetWindowListItem((int) dlg, 1, id);
	w2 = d2_GetWindowListItem((int) dlg, 1, id + 1);
	WECHSEL_VALUE(w2, 3, 0xf, ((BUILDING_RECORD*) o)->f_69.s32);
	WECHSEL_VALUE(w1, 3, 0xf, ((BUILDING_RECORD*) o)->f_6d);

	while (main_RunFrameLoop((void*) d2_RunWechselGebuehrenDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == WECHSEL_ACCEPT) {
			int a;
			int b;

			a = ((int (*)(int)) d2_GetControlValue)(w2);
			b = ((int (*)(int)) d2_GetControlValue)(w1);
			cm_BeginPacketFieldDelta(o, ((BUILDING_RECORD*) o)->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, 0x69, &a);
			cm_AppendPacketFieldDelta(4, 1, 0x6d, &b);
			cm_RequestChangeAttribute();
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm((int) dlg);
}
#if !defined(REBREW_GOLD)
#undef d2_DestroyForm
#endif
#if !defined(REBREW_GOLD)
#undef WECHSEL_FORM
#endif
#if defined(REBREW_GOLD)
#undef WECHSEL_FORM
#endif

/* ADDRESS: GOLD 0x0059d560 */
/* ADDRESS: GOLDDETL 0x0058b3c0 */
/* ADDRESS: GOLDDE 0x0059d410 */
int d2_ConfirmExchangeGoods(char* who, int n, int w, unsigned char k)
{
	int res;
	int h;
	int a;
	int b;
	float fa;
	char msg[0xf8];

	res = 0;
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, CONFIRM_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1909), w, n * 2 + 0x9a8, &((D2_GOODS_PROTO_ROW*) gm_TownTable)[k], k);
	if (main_RunFrameLoop(d2_ConfirmExchangeGoods, 0x677c7) != 0) {
		do {
			if (io_RightButtonReleased != 0 || d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction == CONFIRM_ACCEPT) {
				a = gm_TradeUnitsToAmount(w, n);
				fa = (a * CONFIRM_FEE);
				b = gm_TradeUnitsToAmount(1, n);
				if (!((float) b < fa)) {
					b = gm_TradeUnitsToAmount(1, n);
					fa = b;
				}
				cm_SendSellObjekt(-1, ((BUILDING_RECORD*) who)->entity_id.s32, n, a, gm_ActiveTownIndex, 0);
				memset(msg, 0, sizeof(msg));
				msg[4] = 0x27;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				msg[0x36] = 1;
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = CONFIRM_OWNER_ID;
				*(int*) (msg + 0x58) = ((BUILDING_RECORD*) who)->entity_id.s32;
				msg[0x5c] = k;
				*(int*) (msg + 0x60) = (a - fa);
				cm_SendCopyEntityData(msg);
				res = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		} while (main_RunFrameLoop(d2_ConfirmExchangeGoods, 0x677c7) != 0);
	}
	d2_DestroyForm(h);
	return res;
}

#if defined(REBREW_GOLD)
#define d2_PopulateGeldleiheRows d2_BuildItemList
#endif
#if defined(REBREW_GOLD)
#define WECHSEL_FORM "locations\\geldleihe\\geldleihe_Wechsel"
#endif
#if !defined(REBREW_GOLD)
#define WECHSEL_FORM "locations\\geldleihe\\geldleihe_Wechsel"
#endif
#if defined(REBREW_GOLD)
#define d2_BuildItemList ((void (*)(void*, int, int, int)) d2_BuildItemList)
#endif
#if !defined(REBREW_GOLD)
#define d2_PopulateGeldleiheRows ((void (*)(void*, int, int, int)) d2_PopulateGeldleiheRows)
#endif
#if !defined(REBREW_GOLD)
#define d2_Windows (*(GOLD_GUI_WINDOW(*)[1]) d2_Windows)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildItemList ((void (*)(void*, int, int, int)) d2_BuildItemList)
#endif
#define str_empty (*(char (*)[1]) & str_empty)
/* ADDRESS: GOLD 0x0059d730 */
/* ADDRESS: GOLDTL 0x005a6880 */
/* ADDRESS: GOLDDETL 0x0058b590 */
/* ADDRESS: GOLDDE 0x0059d5e0 */
void d2_RunGeldleiheWechselDialog(char* obj)
{
	int i;
	int h;
	int w1;
	int w2;
	int w3;
	int w4;
	int w0;
	int sel1;
	int sel2;
	int cur;
	int selected;
	int cb;
	int label2;
	int buttons[8];
	int btn0;
	int btn1;
	char text[8];
	int saved_sel;
	ListRow list1[16];
	ListRow list2[16];
	selected = -1;
	for (i = 0; i < 16; i++) {
		list2[i].sel = -1;
		list2[i].id = 0;
		list1[i].sel = -1;
		list1[i].id = 0;
	}
	for (i = 0; i < 4; i++) {
		if (gm_TownTable[i * 0x2f4] != 0) {
			list1[i].id = *(unsigned short*) (gm_TownTable + i * 0x2f4 + 0x54);
			*(unsigned char*) &list1[i].idx = i;
		}
	}
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, WECHSEL_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 0);
	WECHSEL_FRAME(d2_CurrentWindowId, 0x73b, 0x73f);
	w2 = d2_GetWindowListItem(h, 0, 2);
	w3 = d2_GetWindowListItem(h, 0, 3);
	w1 = d2_GetWindowListItem(h, 0, 1);
	w0 = d2_GetWindowListItem(h, 0, 0);
	w4 = d2_GetWindowListItem(h, 0, 4);
	d2_SetForm(h, 0);
	cb = WECHSEL_TEXT(
		WECHSEL_X(w1) - WECHSEL_WINDOW_X + 2,
		WECHSEL_HEIGHT(w1) - WECHSEL_WINDOW_Y + WECHSEL_Y(w1) + 2,
		WECHSEL_EMPTY,
		d2_CurrentWindowId
	);
	label2 = WECHSEL_TEXT(
		WECHSEL_X(w2) - WECHSEL_WINDOW_X + 2,
		WECHSEL_HEIGHT(w2) - WECHSEL_WINDOW_Y + WECHSEL_Y(w2) + 2,
		WECHSEL_EMPTY,
		d2_CurrentWindowId
	);
	WECHSEL_FONT(cb) = 0x54;
	WECHSEL_FONT(label2) = 0x54;
	d2_SetForm(h, 0);
	i = d2_CurrentWindowId;
	WECHSEL_MARGIN(0) = 0xe;
	WECHSEL_MARGIN(1) = 0x18;
	WECHSEL_MARGIN(2) = 0xe;
	WECHSEL_MARGIN(3) = 0xe;
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1900));
	d2_SetForm(h, 3);
	((void (*)(int, int, int*, int, ...))
		 d2_CreateButtonRow)(d2_CurrentWindowId, 0, buttons, 2, WECHSEL_BUTTON1, WECHSEL_BUTTON2);
	btn0 = buttons[0];
	btn1 = buttons[1];
	saved_sel = gm_SumContainerCredits(((BUILDING_RECORD*) obj)->object_list_head.s32);
	if (saved_sel <= 0) {
		d2_SetForm(h, 5);
		io_AppendText((char*) (0x190a), obj);
	}
	d2_PopulateGeldleiheRows(list1, h, 4, 0);
	for (i = 0; i < 16; i++) {
		if (list1[i].sel != -1) {
			d2_SetElementEnabled(list1[i].sel, 0);
		}
	}
	while (main_RunFrameLoop(WECHSEL_SELF, 0x677c7) != 0) {
		cur = ((int (*)(int, int, int)) he_StartHandlungSearch)(1, 0, 0x27);
		if (cur != 0) {
			do {
				if (*(int*) (cur + 0xac) == ((BUILDING_RECORD*) obj)->entity_id.s32) {
					break;
				}
				cur = he_fn_Handlung();
			} while (cur != 0);
		}
		d2_SetForm(h, 2);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x1902), ((BUILDING_RECORD*) obj)->f_69.s32);
		if (cur == 0) {
			io_AppendText((char*) (0x1903));
		}
		else {
			io_AppendText((char*) (0x1901), gm_TownTable + (unsigned char) ((char*) cur)[0xb0] * 0x2f4);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		ResetDisplayCounters();
		if (cur == 0) {
			selected = d2_PopulateInventoryGrid(((BUILDING_RECORD*) obj)->object_list_head.s32, list2, h, 5, 1);
		}
		sel2 = d2_FindSelectedListRow(list1);
		if (cur == 0 && sel2 != -1 && selected != -1) {
			ResetDisplayCounters();
			if (d2_ConfirmExchangeGoods(
					obj,
					list2[selected].id,
					list2[selected].ent,
					*(unsigned char*) &list1[sel2].idx
				)) {
				WECHSEL_CLEAR();
				for (i = 0; i < 16; i++) {
					if (list2[i].sel != -1) {
						WECHSEL_VALUE(list2[i].sel, 0, 0, 0);
					}
				}
			}
		}
		for (i = 0; i < 16; i++) {
			if (list1[i].sel != -1) {
				if (selected != -1) {
					d2_SetElementEnabled(list1[i].sel, 1);
				}
				else {
					d2_SetElementEnabled(list1[i].sel, 0);
				}
			}
		}
		sel1 = d2_CountActiveListRows(list2);
		sel2 = d2_CountActiveListRows(list1);
		if (sel1 <= 4) {
			WECHSEL_VISIBLE(w1, 0);
			WECHSEL_VISIBLE(w0, 0);
			WECHSEL_VISIBLE(cb, 0);
		}
		else {
			WECHSEL_VISIBLE(w1, 1);
			WECHSEL_VISIBLE(w0, 1);
			WECHSEL_VISIBLE(cb, 1);
			itoa(sel1, text, 0xa);
			d2_SetLabelText(cb, text);
		}
		if (sel2 <= 4) {
			WECHSEL_VISIBLE(w2, 0);
			WECHSEL_VISIBLE(w3, 0);
			WECHSEL_VISIBLE(label2, 0);
		}
		else {
			WECHSEL_VISIBLE(w2, 1);
			WECHSEL_VISIBLE(w3, 1);
			WECHSEL_VISIBLE(label2, 1);
			itoa(sel2, text, 0xa);
			d2_SetLabelText(label2, text);
		}
		if (d2_DialogButtonAction == 3 || d2_DialogButtonAction == 4) {
			cur = d2_CurrentElementId;
			if (cur == w2) {
				d2_SetForm(h, 4);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			}
			else if (cur == w3) {
				d2_SetForm(h, 4);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
			else if (cur == w1) {
				d2_SetForm(h, 5);
				d2_ScrollWindow(0, -0x4c, d2_CurrentWindowId);
			}
			else if (cur == w0) {
				d2_SetForm(h, 5);
				d2_ScrollWindow(0, 0x4c, d2_CurrentWindowId);
			}
		}
		if (d2_DialogButtonAction == WECHSEL_ACCEPT) {
			cur = d2_CurrentElementId;
			if (cur == btn0) {
				d2_RunWechselGebuehrenDialog(obj);
			}
			else if (cur == btn1) {
				d2_ShowMoneyExchangeDialog(obj);
			}
		}
	}
	ResetDisplayCounters();
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}
#undef str_empty
#if defined(REBREW_GOLD)
#undef d2_BuildItemList
#endif
#if !defined(REBREW_GOLD)
#undef d2_Windows
#endif
#if !defined(REBREW_GOLD)
#undef d2_PopulateGeldleiheRows
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildItemList
#endif
#if !defined(REBREW_GOLD)
#undef WECHSEL_FORM
#endif
#if defined(REBREW_GOLD)
#undef WECHSEL_FORM
#endif
#if defined(REBREW_GOLD)
#undef d2_PopulateGeldleiheRows
#endif

#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
/* ADDRESS: GOLDTL 0x005a6e90 */
/* ADDRESS: GOLDDETL 0x0058bba0 */
/* ADDRESS: GOLD 0x0059dd50 */
/* ADDRESS: GOLDDE 0x0059dc00 */
int d2_ShowWealthOverviewDialog(unsigned short* subjectRecord)
{
	int activeTab, refreshNeeded;
	int s1c, s20, s24;
	int arr[9][3];
	int i;
	int edi, dialogWindow, r;
	int q1, q2;
	int g;
	int* p;

	refreshNeeded = 1;
	activeTab = 1;

	if (subjectRecord == 0) {
		return 1;
	}

	for (i = 0; i < 9; i++) {
		arr[i][0] = -1;
		arr[i][1] = -1;
		arr[i][2] = 0;
	}

	edi = gm_CalcPersonWealth(*subjectRecord);
	r = gm_AccumulateTyped2((int) subjectRecord);
	dialogWindow = ((int (*)(int, int, int)) d2_LoadForm)(0, 0, ((int) "locations\\geldleihe\\geldleihe_info"));
	d2_SetForm(dialogWindow, 0);

#ifdef REBREW_GOLD
	g = d2_CurrentWindowId * 0x3c4;
	*(int*) ((char*) d2_Windows + WINDOW_INSETS + g) = 0xc;
	*(int*) ((char*) d2_Windows + WINDOW_INSETS + 4 + g) = 0x14;
	*(int*) ((char*) d2_Windows + WINDOW_INSETS + 8 + g) = 0xc;
	*(int*) ((char*) d2_Windows + WINDOW_INSETS + 12 + g) = 0xc;
#else
	g = d2_CurrentWindowId;
	*(int*) (((int) d2_Windows + WINDOW_INSETS) + g * 0x3cc) = 0xc;
	*(int*) (((int) d2_Windows + WINDOW_INSETS + 4) + g * 0x3cc) = 0x14;
	*(int*) (((int) d2_Windows + WINDOW_INSETS + 8) + g * 0x3cc) = 0xc;
	*(int*) (((int) d2_Windows + WINDOW_INSETS + 12) + g * 0x3cc) = 0xc;
#endif

	d2_SetForm(dialogWindow, 1);
	io_AppendText((char*) (0x18ed));
	d2_SetForm(dialogWindow, 4);
	io_AppendText((char*) (0x18ee), *subjectRecord);
	io_AppendText((char*) (0x18ef), edi, r);

	d2_SetForm(dialogWindow, 3);
	q1 = d2_GetWindowListItem(dialogWindow, 3, io_AppendText((char*) (0x18f0)));
	d2_SetForm(dialogWindow, 5);
	q2 = d2_GetWindowListItem(dialogWindow, 5, io_AppendText((char*) (0x18f1)));
	d2_SetForm(dialogWindow, 0);

#ifdef REBREW_GOLD
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		(unsigned int) d2_CurrentWindowId,
		d2_GetFormWindow(dialogWindow, 2),
		0x100,
		&s20,
		&s24,
		&s1c
	);
#else
	d2_CreateWindowScrollbar(
		0x206,
		0x167,
		d2_CurrentWindowId,
		d2_GetFormWindow(dialogWindow, 2),
		0x100,
		&s20,
		&s24,
		&s1c
	);
#endif
	d2_CenterDialogWindows(dialogWindow);

	d2_DialogButtonAction = -1;
	d2_CurrentElementId = -1;

	while (1) {
		int k;
		if (refreshNeeded != 0) {
			refreshNeeded = 0;

			for (k = 0; k < 9; k++) {
				if (activeTab != 1) {
					break;
				}
				p = &arr[k][0];
				if (*p != -1) {
					d2_CloseWindow(*p);
					d2_DestroyElement(p[1]);
					p[0] = -1;
					p[1] = -1;
					p[2] = 0;
				}
			}

			d2_SetForm(dialogWindow, 2);
			d2_ClearPaintbox();
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);

			edi = activeTab;
			if (edi == 1) {
				if (d2_PopulateOwnerBuildingList((int) subjectRecord, 0, 0) <= 0) {
					io_AppendText((char*) (0x18f2), *subjectRecord);
				}
			}
			else if (edi == 2) {
				r = d2_PopulateKreditCards((int) subjectRecord, 9, (int) arr, dialogWindow, edi);
				if (r == 0) {
					io_AppendText((char*) (0x18f3), *subjectRecord);
				}
			}
		}
		edi = activeTab;
		if (d2_DialogButtonAction != -1) {
			int eax = d2_CurrentElementId;
			if (eax == q1) {
				if (edi != 1) {
					activeTab = 1;
					refreshNeeded = 1;
				}
			}
			else if (eax == q2) {
				if (edi != 2) {
					activeTab = 2;
					refreshNeeded = 1;
				}
			}
		}

		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}

		if (main_RunFrameLoop(((int) d2_ShowWealthOverviewDialog), 0x677c7) != 0) {
			continue;
		}

		for (i = 0; i < 9; i++) {
			p = &arr[i][0];
			if (*p != -1) {
				d2_CloseWindow(*p);
				d2_DestroyElement(p[1]);
				p[0] = -1;
				p[1] = -1;
				p[2] = 0;
			}
		}

		return ((int (*)(int)) d2_DestroyForm)(dialogWindow);
	}

done:
	return 0;
}
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

/* ADDRESS: GOLDDETL 0x0058bea0 */
/* ADDRESS: GOLDDE 0x0059df10 */
void d2_SelectWealthOverviewTarget(void)
{
	Query_d2_SelectWealthOverviewTarget q;
	char buf[0x40];

	memset(&q, 0, sizeof(q));
	q.x4 = 0x400;
	q.x10 = 6;
	q.mask = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(buf, 0x18ec);
	d2_OpenTargetPicker(&q, buf, 0, (void*) d2_ShowWealthOverviewDialog);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x005a7200 */
/* ADDRESS: GOLDDETL 0x0058bf10 */
/* ADDRESS: GOLDDE 0x0059df80 */
/* ADDRESS: GOLD 0x0059e0d0 */
void d2_RunBankContactMenu(char* subject)
{
	char* s1;
	char* s2;
	char* s3;
	char* s4;
	char* obj;

	s3 = 0;
	s4 = 0;
	d2_ClearStatusTextSlots();
	if (!main_RunFrameLoop((void*) d2_RunBankContactMenu, 0x67fff)) {
		return;
	}
	do {
		s1 = RegisterStatusText("contact_GELDWECHSEL", (int) txt_TextEntries[6388], 0x10);
		s2 = RegisterStatusText("contact_KREDITE", (int) txt_TextEntries[6344], 0x10);
		if (*(int*) &d2_SelectedEntityUiFlags & 0x200) {
			s3 = RegisterStatusText("contact_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			s4 = RegisterStatusText("contact_VERMOEGENSUEBERSICHT", (int) txt_TextEntries[8100], 0x16);
		}
		obj = *(char**) &sv_ClickedObjekt;
		if (obj) {
			if (obj == s3) {
				d2_OpenMeisterbriefDialog(subject);
				obj = *(char**) &sv_ClickedObjekt;
			}
			else if (obj == s4) {
				((void (*)(char*)) d2_SelectWealthOverviewTarget)(subject);
				obj = *(char**) &sv_ClickedObjekt;
			}
			if (obj) {
				if (*(unsigned short*) (subject + 0x27) == gm_LocalPlayerSlot) {
					if (obj == s1) {
						d2_RunGeldleiheWechselDialog(subject);
					}
					else if (obj == s2) {
						d2_RunKreditGeberDialog(subject);
					}
				}
				else {
					if (obj == s1) {
						d2_ShowMoneyExchangeDialog(subject);
					}
					else if (obj == s2) {
						d2_ShowLoanDialog(subject);
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunBankContactMenu, 0x67fff));
}

/* ADDRESS: GOLDDETL 0x0058c030 */
/* ADDRESS: GOLDDE 0x0059e0a0 */
void gm_ChangeBuildingRoom(int n, short v)
{
	short* r;
	int i;

	if (n != -1) {
		r = gm_QueryEntities(*(int*) (d2_VisitedBuilding + 0x5d), 1, 4, 2);
		if (r == 0) {
			return;
		}
		for (i = 1; i < n; i++) {
			r = gm_NextEntityQueryMatch();
			if (r == 0) {
				return;
			}
		}
		*(short*) (d2_VisitedBuilding + 0x29) = *r;
	}
	else {
		*(short*) (d2_VisitedBuilding + 0x29) = v;
	}
	d2_DialogCloseRequested = main_FrameLoopDepth - main_BaseFrameLoopDepth + 1;
	d3_SetNodePosition(d3_ActiveCamera, ((char*) d3_SavedCameraPos));
	d3_SetObjectRotation(d3_ActiveCamera, ((char*) d3_CameraTargetRotation));
	d3_CameraHorizontalIndex = 0;
	d3_CameraVerticalStep = 0;
	sb_PlayVoice(d3snd_DoorRoomSampleBank, "RaumWechseln_s", 1, 0x3f, 0x7f, 0, 0);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005a73f0 */
void gm_InitGebaeudeVisitsNoop(void)
{
}

#endif
/* ADDRESS: GOLDDETL 0x0058c100 */
/* ADDRESS: GOLDDE 0x0059e170 */
int gm_IsGebaeudeOpen(unsigned char* p, int* lo, int* hi)
{
	BUILDING_PROTOTYPE* t;
	int i;

	t = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*p];
	for (i = 0; gm_BuildingHoursTable[i].key != 0; i++) {
		if (t->category == gm_BuildingHoursTable[i].key) {
			if (lo != 0) {
				*lo = gm_BuildingHoursTable[i].lo;
			}
			if (hi != 0) {
				*hi = gm_BuildingHoursTable[i].hi;
			}
			if (gm_GameTimeHour >= (unsigned short) gm_BuildingHoursTable[i].lo &&
				gm_GameTimeHour < (unsigned short) gm_BuildingHoursTable[i].hi) {
				return 1;
			}
			return 0;
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x005a74a0 */
/* ADDRESS: GOLD 0x0059e360 */
/* ADDRESS: GOLDDETL 0x0058c1a0 */
/* ADDRESS: GOLDDE 0x0059e210 */
int gm_CanEnterGebaeude(unsigned char* p)
{
	int a;
	int b;
	char line[0x80];
	char title[0x80];
	char text[0x400];
	unsigned char* tbl;
	int kind;
	int r;
	int x;
	unsigned short own;

	tbl = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p[0]];
	kind = gm_GetBuildingTypeCategory(p[0]);
	r = ((int (*)(int id, unsigned char* store, int a, int b)) gm_GetEntityUiFlags)(gm_LocalPlayerSlot, p, 0, 0);
	if ((*(unsigned short*) (p + 0x5a) & 0x400) != 0) {
		return 0;
	}
	if (((*(signed char*) &gm_ClientModeFlags) & 0x80) == 0) {
		x = ((House5a74*) gm_EntitySlotTable)[gm_LocalPlayerSlot].f1b1;
		if (!(x > 0 &&
			  ((((BUILDING_PROTOTYPE*) tbl)->category) == 6 || (((BUILDING_PROTOTYPE*) tbl)->category) == 4)) &&
			(r & 0x200) == 0) {
			own = *(unsigned short*) (p + 0x27);
			if (own != gm_LocalPlayerSlot) {
				if ((r & 1) == 0) {
					return 0;
				}
				if (gm_IsGebaeudeOpen(p, &a, &b) == 0) {
					strcpy(title, txt_TextEntries[8277]);
					x = a;
					if (((*(int*) &gm_GameTimeHour) & 0xffff) < x) {
						if (kind == 3 || kind == 5) {
							io_FormatTextBuffer(text, 0x2059, p);
						}
						else {
							io_FormatTextBuffer(text, 0x2056, own, p);
						}
					}
					else {
						if (kind == 3 || kind == 5) {
							io_FormatTextBuffer(text, 0x205a, p);
						}
						else {
							io_FormatTextBuffer(text, 0x2057, own, p);
						}
					}
					io_FormatTextBuffer(line, 0x2058, x, b);
					strcat(text, line);
					d2_InsideBuildingActive = 0;
					d2_ShowGreenMessageBox(title, text, 4);
					return 0;
				}
			}
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x005a76b0 */
/* ADDRESS: GOLDDETL 0x0058c3b0 */
/* ADDRESS: GOLDDE 0x0059e420 */
int gm_RunGebaeudeVisit(char* o, int p2)
{
	int r;
	int x;
	int i;
	int t;
	struct {
		float pos[4];
		float rot[3];
	} saved;
	char* msg;
	u8 c;

	r = -1;
	if (gm_CanEnterGebaeude(o) == 0) {
		*&d2_InsideBuildingActive = 0;
		return 0;
	}
	d2_ResetUiInputAndBounds();
	main_RunFrameLoop((void*) gm_RunGebaeudeVisit, 0x20007);
	d3_LastSceneScriptTick = 0;
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	x = *&d3_CurrentContextIndex;
	*(int*) VISIT_MSG = 0;
	*(u16*) (o + 0x29) = p2;
	*(int*) &saved.pos[0] = *(int*) &d3_SavedCameraPos;
	*(int*) &saved.pos[1] = *(int*) &d3_SavedCameraPosY;
	*(int*) &saved.pos[2] = *(int*) &d3_SavedCameraPosZ;
	*(int*) &saved.rot[0] = *(int*) &d3_CameraTargetRotation;
	*(int*) &saved.rot[1] = *(int*) &d3_CameraTargetRotY;
	*(int*) &saved.rot[2] = *(int*) &d3_CameraTargetRotZ;
	if (p2 == 0) {
		*(int*) &d2_VisitedBuilding = 0;
	}
	if (*(u16*) (o + 0x27) == *(u16*) &gm_LocalPlayerSlot) {
		sb_PlayVoice(d3snd_DoorRoomSampleBank, "EigenesGebaeudeBetreten_s", 1, 0x3f, 0x7f, 0, 0);
	}
	else {
		sb_PlayVoice(d3snd_DoorRoomSampleBank, "FremdesGeschaeftBetreten_s", 1, 0x3f, 0x7f, 0, 0);
	}
	strcpy(ch_StepSampleName, "normal_s");

	gm_QueryEntities(*(int*) (o + 0x5d), 1, 0, *(u16*) (o + 0x29));
	sb_LoadBuildingVoiceBanks(o);

	do {
		main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
		msg = (char*) gm_QueryEntities(*(int*) (o + 0x5d), 1, 0, *(u16*) (o + 0x29));
		if (msg != 0) {
			c = ((u8*) &init_SceneContextIndices)[*(u16*) msg];
			if (c != 0xfe) {
				if (c == 0xff || *(signed char*) (VISIT_FLAGS + VISIT_STRIDE * (int) (signed char) c) != 0) {
					d2_SuppressOverlay = 1;
					main_RunFrameLoop((void*) 0, 0x603c7);
					main_RunFrameLoop((void*) 0, 0x603c7);
					init_LoadObjektScene(*(u16*) msg);
					d2_SuppressOverlay = 0;
				}
				if (*&d3_CurrentContextIndex != 0) {
					d3_DeinitUniverse(3);
				}
				*(int*) &d2_VisitedBuilding = (int) o;
				*(int*) &sv_SelectedBuilding = (int) msg;
				*&evt_ActiveContextId = *(int*) (msg + 2);
				ch_RenderSceneId = *(int*) (o + 1);
				ch_RenderSectorId = *(int*) (msg + 2);
				*(u16*) (o + 0x29) = *(u16*) msg;
				d3_SelectSceneContext((signed char) ((u8*) &init_SceneContextIndices)[*(u16*) msg], 0);
				d3_InitUniverse(3);
				d3_TraverseSceneObjects((void*) *&d3_ActiveScene, 0, 0xe0, (void*) d3_ClearAuxSlotState);
				ch_PreloadBuildingMotions(o);
				t = *(int*) &d2_VisitedBuilding;
				d3_UpdateBuildingView((char*) t, *(u16*) (t + 0x29));
				d3_SetupInteriorScene((char*) *(int*) &d2_VisitedBuilding, (char*) *(int*) &sv_SelectedBuilding);
				t = *(int*) &d3_ActiveCamera;
				d3_SetNodePosition((void*) t, (char*) t + 0x5c);
				t = *(int*) &d3_ActiveCamera;
				d3_SetObjectRotation((void*) t, (char*) t + 0x90);
				t = *&d3_ActiveScene;
				if (t != 0) {
					i = *(int*) (t + 0x3c8);
					if (i != 0) {
						if (*(int*) (i + 0x210) != 0) {
							((void (*)(int, int, int, int)) * (int*) (i + 0x210))(t, 4, i + 0x214, 0);
						}
					}
				}
				r = *&evt_LastGfxScriptId;
				if (*(u16*) (o + 0x27) != *(u16*) &gm_LocalPlayerSlot) {
					i = gm_GetBuildingTypeCategory(*(u8*) o);
					if (i == 1 || i == 8) {
						if (CompareVector3WithinTolerance(
								(float*) ((char*) *(void**) &d3_ActiveCamera + 0x114),
								(void*) &d3_ZeroVec4,
								0.1f
							) == 0) {
							if (CompareVector3WithinTolerance(
									(float*) ((char*) *(void**) &d3_ActiveCamera + 0x120),
									(void*) &d3_ZeroVec4,
									0.1f
								) == 0) {
								t = *(int*) &d3_ActiveCamera;
								d3_SetNodePosition((void*) t, (char*) t + 0x114);
								t = *(int*) &d3_ActiveCamera;
								d3_SetObjectRotation((void*) t, (char*) t + 0x120);
							}
						}
					}
				}
				t = *(int*) &d3_ActiveCamera;
				*(int*) &d3_SavedCameraPos = *(int*) (t + 0x4c);
				*(int*) &d3_SavedCameraPosY = *(int*) (t + 0x50);
				*(int*) &d3_SavedCameraPosZ = *(int*) (t + 0x54);
				*(int*) &d3_CameraTargetRotation = *(int*) (t + 0x84);
				*(int*) &d3_CameraTargetRotY = *(int*) (t + 0x88);
				*(int*) &d3_CameraTargetRotZ = *(int*) (t + 0x8c);
				d3_CameraHorizontalIndex = 0;
				d3_CameraVerticalStep = 0;
			}
			d2_DispatchTutorialInput(0x19, msg, 0, 0);
			switch (*(u16*) msg) {
			case 0x13:
				d2_RunCharacterActionsHud(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x14:
				d2_RunSabotageActionsHud(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x16:
				((void (*)(int, void*)) d2_RunWeinschrankMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x15:
				d2_RunRhetoricActionsHud(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x17:
				d2_RunSocialActionsHud(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x18:
				((void (*)(int, void*)) d2_RunGeliebteHud)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x1f:
				((void (*)(int, void*)) d2_RunWirtshausTableMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x74:
				((void (*)(int, void*)) d2_RunTutorialSchmiedeHud)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x85:
				((void (*)(int, void*)) d2_RunTischlereiInteriorHud)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xcf:
				d2_RunMixingProductionMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xd6:
				((void (*)(int, void*)) d2_RunIdleBuildingInterior0xd6)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xdd:
				d2_RunAlchemistCreatureHud(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x9b:
				((void (*)(int, void*)) d2_RunSteinmetzMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xa5:
				((void (*)(int, void*)) d2_RunBankContactMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xe5:
			case 0xe6:
				d2_RunKircheMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xf0:
				d2_RunKircheAltarMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xb7:
				d2_RunKerkerplanHotspot(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xba:
				((void (*)(int, void*)) d2_RunKerkermeisterMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xbb:
				((void (*)(int, void*)) d2_RunIdleBuildingInterior0xbb)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x54:
				((void (*)(int, void*)) d2_RunRaeuberlagerMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x4d:
				((void (*)(int, void*)) d2_RunIdleBuildingInterior0x4d)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x5c:
				((void (*)(int, void*)) d2_RunWachstubeMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x60:
				((void (*)(int, void*)) d2_RunWachstubeRegenMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x65:
				d2_RunKerkerZelleMenu(*(char**) &d2_VisitedBuilding, msg);
				break;
			case 0xf2:
				((void (*)(int, void*)) d2_RunBeichtstuhlMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x118:
				d2_RunParfumerieProductionMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x120:
				d2_RunWirtshausContactMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x12e:
				((void (*)(int, void*)) d2_RunBrauenMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x10e:
				((void (*)(int, void*)) d2_RunRathausMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x110:
				((void (*)(int, void*)) d2_RunRathausCouncilMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x114:
				((void (*)(int, void*)) d2_RunStadtkasseMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x137:
				((void (*)(int, void*)) d2_RunZunftLevel2Menu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0xf7:
				((void (*)(int, void*)) d2_RunSchreibstubeMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x138:
				((void (*)(int, void*)) d2_RunZunftPreismanipMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x139:
				((void (*)(int, void*)) d2_RunZunftMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x145:
				((void (*)(int, void*)) d2_RunWachhofRegenMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x146:
				((void (*)(int, void*)) d2_RunZollamtMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x14c:
				((void (*)(int, void*)) d2_RunRazziaWacheMenu)(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x24b:
				d2_RunAlchemistMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x29e:
				d2_RunSchneiderMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x266:
				d2_RunDomizilKabinettMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			case 0x256:
				d2_RunDomizilKanoneMenu(*(int*) &d2_VisitedBuilding, msg);
				break;
			default:
				((void (*)(void*)) d2_RunDefaultBuildingInterior)(msg);
				break;
			}
			d2_DispatchTutorialInput(0x1a, msg, 0, 0);
			*(int*) VISIT_MSG = (int) msg;
			if (r != -1) {
				msg = (char*) evt_FindScriptById(r);
				if (msg != 0) {
					evt_RequestScriptExit(msg);
					evt_WaitForScriptExit(*(int*) (msg + 0x100));
				}
			}
			t = *&d3_ActiveScene;
			if (t != 0) {
				i = *(int*) (t + 0x3c8);
				if (i != 0) {
					if (*(int*) (i + 0x294) != 0) {
						((void (*)(int, int, int, int)) * (int*) (i + 0x294))(t, 5, i + 0x298, 0);
					}
				}
			}
			i = *&evt_LastGfxScriptId;
			if (i != -1) {
				evt_WaitForScriptExit(i);
			}
			d3_CleanupBuildingScene(o);
			d2_SceneOverlayModalCount = 1;
			if (*(int*) &d2_VisitedBuilding == 0) {
				d2_DialogCloseRequested = 1;
				d3_DeinitUniverse(3);
			}
		}
	} while (main_RunFrameLoop((void*) gm_RunGebaeudeVisit, 0x67fff) != 0);

	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	*&d2_SelectedPerson = 0;
	d3snd_FreeObjectSoundBanks();
	d3_SelectSceneContext(x, 0);
	*&evt_ActiveContextId = 0;
	ch_RenderSceneId = -1;
	ch_RenderSectorId = -1;
	*(int*) &d2_VisitedBuilding = 0;
	*(int*) &sv_SelectedBuilding = 0;
	d3_ResetWorldSceneState();
	*(int*) &d3_SavedCameraPos = *(int*) &saved.pos[0];
	*(int*) &d3_SavedCameraPosY = *(int*) &saved.pos[1];
	*(int*) &d3_SavedCameraPosZ = *(int*) &saved.pos[2];
	*(int*) &d3_CameraTargetRotation = *(int*) &saved.rot[0];
	*(int*) &d3_CameraTargetRotY = *(int*) &saved.rot[1];
	*(int*) &d3_CameraTargetRotZ = *(int*) &saved.rot[2];
	return ((int (*)(int, void*, int, int, int, int, int))
				sb_PlayVoice)(d3snd_DoorRoomSampleBank, "GebaeudeVerlassen_s", 1, 0x3f, 0x7f, 0, 0);
}

/* ADDRESS: GOLD 0x0059ef90 */
/* ADDRESS: GOLDTL 0x005a80d0 */
/* ADDRESS: GOLDDETL 0x0058cdd0 */
/* ADDRESS: GOLDDE 0x0059ee40 */
void d2_EnterGebaeudeInterior(unsigned char* building)
{
	unsigned char* buildingPtr;
	int can_enter;
	int context_index;
	int context_offset;
	unsigned char* sector_unit;
	unsigned char* graphics_script;
	int graphics_script_id;
	int building_prototype;
	int scene_ui;
	int building_category;
	int rotation_vector;
	int camera;
	int frame_depth;
	struct {
		float position[4];
		float rotation[3];
	} saved;

	buildingPtr = building;
	graphics_script_id = -1;
	can_enter = gm_CanEnterGebaeude(buildingPtr);
	if (can_enter == 0) {
		*&d2_InsideBuildingActive = 0;
		return;
	}
	frame_depth = main_FrameLoopDepth;
	building = (unsigned char*) *&d3_CurrentContextIndex;
	main_BaseFrameLoopDepth = frame_depth + 1;
	*(int*) INTERIOR_RESET_ADDRESS = 0;
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	saved.position[0] = *(float*) &d3_SavedCameraPos;
	saved.position[1] = d3_SavedCameraPosY;
	saved.position[2] = d3_SavedCameraPosZ;
	saved.rotation[0] = *(float*) &d3_CameraTargetRotation;
	saved.rotation[1] = d3_CameraTargetRotY;
	saved.rotation[2] = d3_CameraTargetRotZ;
	strcpy(ch_StepSampleName, "normal_s");
	context_index = init_AllocateGebaeudeSceneSlot(buildingPtr);
	context_offset = context_index * SCENE_CONTEXT_STRIDE;
	*(int*) (context_offset + CONTEXT_SKY_BASE) = *(int*) CONTEXT_SKY_BASE;
	if (context_index != 0) {
		sb_LoadBuildingVoiceBanks(buildingPtr);
		if (context_index == -1 || *(char*) (context_offset + CONTEXT_SLOT_FLAG_BASE) != 0) {
			d2_SuppressOverlay = 1;
			main_RunFrameLoop(0, 0x603c7);
			main_RunFrameLoop(0, 0x603c7);
			init_LoadGebaeudeScene(*buildingPtr);
			d2_SuppressOverlay = 0;
		}
		*(int*) &d2_InteriorBuilding = (int) buildingPtr;
		*&evt_ActiveContextId = *(int*) (buildingPtr + 1);
		ch_RenderSceneId = *(int*) (buildingPtr + 1);
		sector_unit = (unsigned char*) gm_QueryEntities(*(int*) (buildingPtr + 0x5d), 2, 6, 0, 0xfd);
		if (sector_unit == 0) {
			sector_unit = (unsigned char*) gm_QueryEntities(*(int*) (buildingPtr + 0x5d), 2, 6, 4, 2);
		}
		ch_RenderSectorId = *(int*) (sector_unit + 2);
		d3_SelectSceneContext(context_index, 0);
		d3_InitUniverse(3);
		if (*&d3_CurrentFloor != 0) {
			if (*(unsigned char*) FLOOR_MODE_ADDRESS == 2) {
				*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) =
					(*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) & 0xe7) | 4;
#if defined(REBREW_GOLD)
				d3_SetFloorTextureResolution(0x40);
#endif
			}
			else {
				*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) =
					(*(unsigned char*) (*&d3_CurrentFloor + FLOOR_FLAGS_OFFSET) & 0xeb) | 8;
#if defined(REBREW_GOLD)
				d3_SetFloorTextureResolution(0x40);
#endif
			}
		}
		d3_UpdateBuildingView((unsigned char*) *(int*) &d2_InteriorBuilding, *(unsigned short*) sector_unit);
		d3_SetupInteriorScene(*(int*) &d2_InteriorBuilding, sector_unit);
		if (*&d3_ActiveScene != 0) {
			scene_ui = *(int*) (*&d3_ActiveScene + 0x3c8);
			if (scene_ui != 0 && *(int*) (scene_ui + 0x210) != 0) {
				(*(InteriorEnterCallback*) (scene_ui + 0x210))(*&d3_ActiveScene, 4, scene_ui + 0x214, 0);
			}
		}
		graphics_script_id = *&evt_LastGfxScriptId;
		if (*(unsigned short*) (buildingPtr + 0x27) != *&gm_LocalPlayerSlot) {
			building_category = gm_GetBuildingTypeCategory(*buildingPtr);
			building_prototype = *(int*) &lpGebaeudePROT + *buildingPtr + *buildingPtr * 0x24c;
			if (building_category == 2) {
				if (CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x114),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0 &&
					CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x120),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x114));
					rotation_vector = *(int*) &d3_ActiveCamera + 0x120;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, rotation_vector);
				}
			}
			else {
				if (*(char*) building_prototype == 0x1c) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x5c));
					rotation_vector = *(int*) &d3_ActiveCamera + 0x90;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, rotation_vector);
				}
				else if (
					CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x114),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0 &&
					CompareVector3WithinTolerance(
						(float*) (*(int*) &d3_ActiveCamera + 0x120),
						(float*) &d3_ZeroVec4,
						0.1f
					) == 0
				) {
					d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x114));
					rotation_vector = *(int*) &d3_ActiveCamera + 0x120;
					d3_SetObjectRotation(*(int*) &d3_ActiveCamera, rotation_vector);
				}
			}
		}
		else {
			d3_SetNodePosition((char*) *(int*) &d3_ActiveCamera, (int*) (*(int*) &d3_ActiveCamera + 0x5c));
			rotation_vector = *(int*) &d3_ActiveCamera + 0x90;
			camera = *(int*) &d3_ActiveCamera;
			d3_SetObjectRotation(camera, rotation_vector);
		}
		*(int*) &d3_SavedCameraPos = *(int*) (*(int*) &d3_ActiveCamera + 0x4c);
		*(int*) &d3_SavedCameraPosY = *(int*) (*(int*) &d3_ActiveCamera + 0x50);
		*(int*) &d3_SavedCameraPosZ = *(int*) (*(int*) &d3_ActiveCamera + 0x54);
		*(int*) &d3_CameraTargetRotation = *(int*) (*(int*) &d3_ActiveCamera + 0x84);
		*(int*) &d3_CameraTargetRotY = *(int*) (*(int*) &d3_ActiveCamera + 0x88);
		*(int*) &d3_CameraTargetRotZ = *(int*) (*(int*) &d3_ActiveCamera + 0x8c);
		d3_CameraHorizontalIndex = 0;
		d3_CameraVerticalStep = 0;
	}
	switch (*buildingPtr) {
	case 0x20:
		d2_RunSchmiedeInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x1e:
		d2_RunHolzfaellerInteriorHud(*(int*) &d2_InteriorBuilding);
		d3_HideSubtreeEntries(*(int*) (buildingPtr + 0x71));
		break;
	case 0x1f:
		d2_RunSteinbruchInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x27:
		d2_RunRaeuberInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x47:
		d2_RunKontorTradeHud(*(int*) &d2_InteriorBuilding);
		break;
	case 0x48:
	case 0x49:
	case 0x4a:
		d2_RunFriedhofActions(*(int*) &d2_InteriorBuilding);
		break;
	case 0x4e:
	case 0x4f:
	case 0x50:
		d2_RunZigeunerInteriorHud(*(int*) &d2_InteriorBuilding);
		break;
	default:
		((void (*)(int)) d2_RunDefaultBuildingInterior)(0);
		break;
	}
	if (context_index != -1) {
		*(int*) (context_offset + CONTEXT_SKY_BASE) = 0;
		*(int*) ACTIVE_SKY_ADDRESS = 0;
	}
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	d3_CameraHorizontalIndex = 0;
	d3_CameraVerticalStep = 0;
	if (graphics_script_id != -1) {
		graphics_script = evt_FindScriptById(graphics_script_id);
		if (graphics_script != 0) {
			evt_RequestScriptExit(graphics_script);
			evt_WaitForScriptExit(*(int*) (graphics_script + 0x100));
		}
	}
	if (*&d3_ActiveScene != 0) {
		scene_ui = *(int*) (*&d3_ActiveScene + 0x3c8);
		if (scene_ui != 0 && *(int*) (scene_ui + 0x294) != 0) {
			(*(InteriorExitCallback*) (scene_ui + 0x294))(*&d3_ActiveScene, 5, scene_ui + 0x298, 0);
		}
	}
	if (*&evt_LastGfxScriptId != -1) {
		evt_WaitForScriptExit(*&evt_LastGfxScriptId);
	}
	d3snd_FreeObjectSoundBanks();
	d3_CleanupBuildingScene(*(int*) &d2_InteriorBuilding);
	d3_DeinitUniverse(3);
	d3_SelectSceneContext((int) building, 0);
	*&d2_SelectedPerson = 0;
	*(int*) &d2_InteriorBuilding = 0;
	*&evt_ActiveContextId = 0;
	ch_RenderSceneId = -1;
	ch_RenderSectorId = -1;
	d3_ResetWorldSceneState();
	*(float*) &d3_SavedCameraPos = saved.position[0];
	d3_SavedCameraPosY = saved.position[1];
	d3_SavedCameraPosZ = saved.position[2];
	*(float*) &d3_CameraTargetRotation = saved.rotation[0];
	d3_CameraTargetRotY = saved.rotation[1];
	d3_CameraTargetRotZ = saved.rotation[2];
}

/* Saves the current render/scene state, notifies the game of the incoming
 * message id, dispatches it to its handler and then restores the state. */
/* ADDRESS: GOLDTL 0x005a86a0 */
/* ADDRESS: GOLDDETL 0x0058d3a0 */
/* ADDRESS: GOLDDE 0x0059f410 */
void d2_EnterObjektInterior(void* objMessage)
{
	int save10;
	int save[7];
	char v1;
	int saved688;
	int saved68c;
	void* t;
	int sub;

	sub = -1;
	save10 = *&d3_CurrentContextIndex;
	*(void**) &sv_SelectedBuilding = objMessage;
	*&evt_ActiveContextId = *(int*) ((char*) objMessage + 2);
	ch_RenderSectorId = *(int*) ((char*) objMessage + 2);
	main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
	save[0] = *(int*) &d3_SavedCameraPos;
	save[1] = *(int*) &d3_SavedCameraPosY;
	save[2] = *(int*) &d3_SavedCameraPosZ;
	d3_LastSceneScriptTick = 0;
	save[4] = *(int*) &d3_CameraTargetRotation;
	save[5] = *(int*) &d3_CameraTargetRotY;
	save[6] = *(int*) &d3_CameraTargetRotZ;
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	v1 = *(char*) (*(unsigned short*) objMessage + (unsigned long) &init_SceneContextIndices);
	if (v1 != (char) 0xfe) {
		if (v1 == (char) 0xff || *(char*) ((int) v1 * OBJEKT_SCENE_STRIDE + OBJEKT_SCENE_DIRTY_FLAGS) != 0) {
			d2_SuppressOverlay = 1;
			init_LoadObjektScene(*(unsigned short*) objMessage);
			d2_SuppressOverlay = 0;
		}
		*(unsigned short*) (*(int*) &d2_InteriorBuilding + 0x29) = *(unsigned short*) objMessage;
		d3_SelectSceneContext(*(char*) (*(unsigned short*) objMessage + (unsigned long) &init_SceneContextIndices), 0);
		d3_InitUniverse(3);
		d3_UpdateBuildingView(*(void**) &d2_InteriorBuilding, *(unsigned short*) objMessage);
		d3_SetupInteriorScene(*(void**) &d2_InteriorBuilding, objMessage);
		if (*(void**) &d3_ActiveScene != 0) {
			t = *(void**) ((char*) *(void**) &d3_ActiveScene + 0x3c8);
			if (t != 0 && *(void**) ((char*) t + 0x210) != 0) {
				((void (*)(void*, int, void*, void*)) *
				 (void**) ((char*) t + 0x210))(*(void**) &d3_ActiveScene, 4, (char*) t + 0x214, 0);
			}
		}
		sub = *&evt_LastGfxScriptId;
		d3_SetNodePosition(*(void**) &d3_ActiveCamera, (char*) *(void**) &d3_ActiveCamera + 0x5c);
		d3_SetObjectRotation(*(void**) &d3_ActiveCamera, (char*) *(void**) &d3_ActiveCamera + 0x90);
		saved688 = d3_CameraHorizontalIndex;
		*(int*) &d3_SavedCameraPos = *(int*) ((char*) *(void**) &d3_ActiveCamera + 0x4c);
		*(int*) &d3_SavedCameraPosY = *(int*) ((char*) *(void**) &d3_ActiveCamera + 0x50);
		*(int*) &d3_SavedCameraPosZ = *(int*) ((char*) *(void**) &d3_ActiveCamera + 0x54);
		*(int*) &d3_CameraTargetRotation = *(int*) ((char*) *(void**) &d3_ActiveCamera + 0x84);
		*(int*) &d3_CameraTargetRotY = *(int*) ((char*) *(void**) &d3_ActiveCamera + 0x88);
		*(int*) &d3_CameraTargetRotZ = *(int*) ((char*) *(void**) &d3_ActiveCamera + 0x8c);
		saved68c = d3_CameraVerticalStep;
		d3_CameraHorizontalIndex = 0;
		d3_CameraVerticalStep = 0;
	}
	*(char*) &d3snd_AmbientEnabled = 0;
	switch (*(unsigned short*) objMessage) {
	case 0x2d:
		d2_RunWorkshopBookHud(*(void**) &d2_InteriorBuilding);
		break;
	case 0x33:
		d2_RunWacheInteriorHud(*(void**) &d2_InteriorBuilding);
		break;
	case 0x2c:
		d2_RunUpgradeTechTreeHud((int) *(void**) &d2_InteriorBuilding);
		break;
	case 0x37:
		d2_RunMineInteriorHud((int) *(void**) &d2_InteriorBuilding);
		break;
	case 0x107:
		d2_RunGildeInfoHud((int) *(void**) &d2_InteriorBuilding);
		break;
	case 0x109:
		d2_RunUpgradeTechTreeHud((int) *(void**) &d2_InteriorBuilding);
		break;
	case 0x205:
		d2_RunFriedhofKapelleMenu(*(void**) &d2_InteriorBuilding);
		break;
	case 0x211:
		d2_RunFriedhofInteriorHud((int) *(void**) &d2_InteriorBuilding);
		break;
	case 0x21b:
		d2_RunFriedhofSeanceMenu(*(void**) &d2_InteriorBuilding);
		break;
	case 0x276:
		d2_RunContactMenu(*(void**) &d2_InteriorBuilding);
		break;
	case 0x28a:
		d2_RunFortuneTellerHud((int) *(void**) &d2_InteriorBuilding);
		break;
	case 0x27f:
		d2_RunTheaterInteriorHud((int) *(void**) &d2_InteriorBuilding);
		break;
	default:
		((void (*)(void*)) d2_RunDefaultBuildingInterior)(objMessage);
		break;
	}
	*(char*) &d3snd_AmbientEnabled = 1;
	sv_ResetSelectionState();
	sv_ClearObjectSelection();
	d2_ClearStatusTextSlots();
	*(void**) &d2_SelectedPerson = 0;
	if (sub != -1) {
		t = evt_FindScriptById(sub);
		if (t != 0) {
			evt_RequestScriptExit(t);
			evt_WaitForScriptExit(*(int*) ((char*) t + 0x100));
		}
	}
	if (*(void**) &d3_ActiveScene != 0) {
		t = *(void**) ((char*) *(void**) &d3_ActiveScene + 0x3c8);
		if (t != 0 && *(void**) ((char*) t + 0x294) != 0) {
			((void (*)(void*, int, void*, void*)) *
			 (void**) ((char*) t + 0x294))(*(void**) &d3_ActiveScene, 5, (char*) t + 0x298, 0);
		}
	}
	if (*&evt_LastGfxScriptId != -1) {
		evt_WaitForScriptExit(*&evt_LastGfxScriptId);
	}
	d3_DeinitUniverse(3);
	d3_SelectSceneContext(save10, 0);
	*(void**) &sv_SelectedBuilding = 0;
	*(unsigned short*) (*(int*) &d2_InteriorBuilding + 0x29) = 0xfd;
	*&evt_ActiveContextId = 0;
	ch_RenderSceneId = *(int*) (*(int*) &d2_InteriorBuilding + 1);
	ch_RenderSectorId =
		*(int*) ((char*) gm_QueryEntities(*(int*) (*(int*) &d2_InteriorBuilding + 0x5d), 2, 6, 0, 0xfd) + 2);
	main_BaseFrameLoopDepth = main_FrameLoopDepth;
	d3_CameraVerticalStep = saved68c;
	*(int*) &d3_SavedCameraPos = save[0];
	*(int*) &d3_SavedCameraPosY = save[1];
	*(int*) &d3_SavedCameraPosZ = save[2];
	d3_CameraHorizontalIndex = saved688;
	*(int*) &d3_CameraTargetRotation = save[4];
	*(int*) &d3_CameraTargetRotY = save[5];
	*(int*) &d3_CameraTargetRotZ = save[6];
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x005a8c30 */
void d3_FocusObjectAndRunInterior(char* object)
{
	struct CAMERA_SAVE v;
	char* camera;
	int previous;

	(*(int*) &d2_VisitedBuilding) = (int) object;
	evt_ActiveContextId = *(int*) (object + 1);
	main_BaseFrameLoopDepth = main_FrameLoopDepth + 1;
	previous = sv_ClickedObjekt;
	v.saveA[0] = d3_SavedCameraPos[0];
	v.saveA[1] = d3_SavedCameraPosY;
	v.saveA[2] = d3_SavedCameraPosZ;
	v.saveB[0] = d3_CameraTargetRotation[0];
	v.saveB[1] = d3_CameraTargetRotY;
	v.saveB[2] = d3_CameraTargetRotZ;
	d3_SetObjectVisible((char*) previous, 0);
	v.offset[0] = *(float*) (sv_ClickedObjekt + 0x4c) - *(float*) (d3_ActiveCamera + 0x4c);
	v.offset[1] = *(float*) (sv_ClickedObjekt + 0x50) - *(float*) (d3_ActiveCamera + 0x50);
	v.offset[2] = *(float*) (sv_ClickedObjekt + 0x54) - *(float*) (d3_ActiveCamera + 0x54);
	d3_NormalizeVector(v.offset);
	v.offset[0] *= 300.0;
	v.offset[1] *= 300.0;
	v.offset[2] *= 300.0;
	v.target[0] = *(float*) (sv_ClickedObjekt + 0x4c) - v.offset[0];
	v.target[1] = *(float*) (sv_ClickedObjekt + 0x50) - v.offset[1];
	v.target[2] = *(float*) (sv_ClickedObjekt + 0x54) - v.offset[2];
	*(int*) (sv_ClickedObjekt + 0x94) = *(int*) (d3_ActiveCamera + 0x88);
	d3_AnimateObjectTransform(d3_ActiveCamera, v.target, (char*) sv_ClickedObjekt + 0x90, d3_CameraAnimDuration, 8);
	do {
		if (!main_RunFrameLoop(0, 0x67fff)) {
			break;
		}
	} while (d3_CameraAnimating);
	camera = d3_ActiveCamera;
	d3_SavedCameraPos[0] = *(float*) (camera + 0x4c);
	d3_SavedCameraPosY = *(float*) (camera + 0x50);
	d3_SavedCameraPosZ = *(float*) (camera + 0x54);
	d3_CameraTargetRotation[0] = *(float*) (camera + 0x84);
	d3_CameraTargetRotY = *(float*) (camera + 0x88);
	d3_CameraTargetRotZ = *(float*) (camera + 0x8c);
	((void (*)(int)) d2_RunDefaultBuildingInterior)(0);
	d3_SavedCameraPos[0] = v.saveA[0];
	d3_SavedCameraPosY = v.saveA[1];
	d3_SavedCameraPosZ = v.saveA[2];
	evt_ActiveContextId = 0;
	d3_CameraTargetRotation[0] = v.saveB[0];
	d3_CameraTargetRotY = v.saveB[1];
	d3_CameraTargetRotZ = v.saveB[2];
	d3_AnimateCameraToStoredTransform();
	d3_SetObjectVisible((char*) previous, 1);
}

#endif
#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
/* ADDRESS: GOLDDETL 0x0058d930 */
/* ADDRESS: GOLDDE 0x0059f9a0 */
void d2_OpenRathausGebInfo(void)
{
	int flag;
	Row_d2_OpenRathausGebInfo rows[128];
	int dlg;
	int w;
	int n;
	BUILDING_RECORD* e;
	HE_ACTION_RECORD* r;
	int i;

	n = 0;
	flag = 1;
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\Rathaus\\Rathaus_Geb_Info");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 2);
	w = d2_CurrentWindowId;
	d2_SetForm(dlg, 0);
	d2_AddWindowScrollButtons(-1, -1, d2_CurrentWindowId, w, 0x767);
	d2_SetOverlayAnimation(0, 0);
#if defined(REBREW_GOLD)
	*(unsigned int*) (w * 0x3c4 + ((int) d2_Windows + 0x264)) = 0x5a;
#else
	*(int*) &((D2_WIN*) d2_Windows)[w].pad3c[0x238] = 0x5a;
#endif
	do {
		if (flag != 0) {
			d2_SetForm(dlg, 1);
			io_AppendText((char*) (0x17f6));
			d2_SetForm(dlg, 2);
			io_AppendText("$C");
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			n = 0;
			for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = (BUILDING_RECORD*) gm_FindNextFilteredEntity()) {
				if (e->state_flags.c[0] & 2) {
					for (r = ((HE_ACTION_RECORD * (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x1b); r != 0;
						 r = he_fn_Handlung()) {
						if (r->f_ac.s32 == e->entity_id.s32) {
							rows[n].rel = (char*) r;
							rows[n].btn = d2_GetWindowListItem(
								dlg,
								2,
								io_AppendText(
									(char*) (0x17f5),
									(unsigned char) e->type.c + 0x427,
									e->slot_index.u16,
									e,
									r->f_b0
								)
							);
							rows[n].obj = (char*) e;
							rows[n].flags = e->state_flags.u16;
							n++;
							break;
						}
					}
				}
			}
			flag = 0;
		}
		for (i = 0; i < n; i++) {
			if (rows[i].flags != *(unsigned short*) (rows[i].obj + 0x5a)) {
				flag = 1;
				break;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
			d3_EndCameraAndUiMode();
		}
		if (d2_DialogButtonAction != -1) {
			for (i = 0; i < n; i++) {
				if (d2_CurrentElementId == rows[i].btn &&
					*(unsigned short*) (rows[i].obj + 0x27) != gm_LocalPlayerSlot &&
					((int (*)(Player_d2_OpenRathausGebInfo*, int, char)) gm_CheckEntityStock)(
						((Player_d2_OpenRathausGebInfo*) &((ENTITY_RECORD_VIEW*)
															   gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						*(int*) (rows[i].rel + 0xb0),
						(*(char*) &gm_ActiveTownIndex)
					) != 0) {
					d2_EnterBuildingObjekt(rows[i].obj, -1, s_6b5c60);
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenRathausGebInfo, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define gm_SumQueryEntryValues ((int (*)(int, char)) gm_SumQueryEntryValues)
#endif
/* ADDRESS: GOLDDETL 0x0058db80 */
/* ADDRESS: GOLDDE 0x0059fbf0 */
void d2_ShowGildenkasseDialog(char* e)
{
	OBJECT_INSTANCE* r;
	int v;
	int h;

	r = gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x115);
	v = gm_SumQueryEntryValues(r->children, (*(char*) &gm_ActiveTownIndex));
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\zunfthaus\\gildenkasse");
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1a0f), v);
	while (main_RunFrameLoop(d2_ShowGildenkasseDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d3_EndCameraAndUiMode();
	d2_DestroyForm(h);
}
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#undef gm_SumQueryEntryValues
#endif

/* ADDRESS: GOLDDETL 0x0058dc30 */
/* ADDRESS: GOLDDE 0x0059fca0 */
void d2_RunStadtkasseMenu(int building)
{
	int x;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunStadtkasseMenu, 0x67fff) != 0) {
		if (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])[0x166] != 0) {
			x = RegisterStatusText("ob_STADTKASSE", (int) txt_TextEntries[6670], 0x16);
		}
		else {
			x = 0;
		}
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_ShowGildenkasseDialog((char*) building);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0058dcc0 */
/* ADDRESS: GOLDDE 0x0059fd30 */
void d2_RunRathausMenu(void)
{
	int kauf;
	int tages;
	int amt;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunRathausMenu, 0x67fff) != 0) {
		if (d2_IsTutorialActionAllowed(0x200) == 1) {
			kauf = RegisterStatusText("contact_GEB_KAUFEN", (int) txt_TextEntries[8140], 0x10);
		}
		else {
			kauf = 0;
		}
		if (d2_IsTutorialActionAllowed(0x400) == 1) {
			tages = RegisterStatusText("contact_TAGESORDNUNG", (int) txt_TextEntries[8144], 0x16);
		}
		else {
			tages = 0;
		}
		if (d2_IsTutorialActionAllowed(0x800) == 1) {
			amt = RegisterStatusText("contact_AMT_INFO", (int) txt_TextEntries[140], 0x16);
		}
		else {
			amt = 0;
		}
		if (gm_AllEntitiesControllable != 0 && io_LastKeyScancode == 0x14) {
			d2_ShowTaxStatistics();
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == kauf) {
				d2_OpenRathausGebInfo();
			}
			else if (sv_ClickedObjekt == tages) {
				d2_OpenTagesordnungDialog();
			}
			else if (sv_ClickedObjekt == amt) {
				d2_RunAmtCandidatesMenu();
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x0058ddd0 */
/* ADDRESS: GOLD 0x0059ff90 */
/* ADDRESS: GOLDDE 0x0059fe40 */
void d2_RunBuergerrechtDialog(char* p)
{
	ENTITY_RECORD* ent;
	OBJECT_INSTANCE* q;
	int h;
	int ok;
	int n;
	int i;
	pos14_7f4c00 st;

	ent = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	n = gm_AccumulateTyped2(ent);
	q = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x115);
	ok = 0;
	if (n < 0x3e80) {
		char text[0x100];

		io_FormatTextBuffer(text, 0x1a00);
		d2_ShowModalMessageBox(text, ok);
		d3_EndCameraAndUiMode();
		return;
	}
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "Locations\\Rathaus\\Buergerrecht");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x19fe), ent->entity_index, 0x3e80, &((Row5a92*) gm_CityDisplayNames)[gm_ActiveTownIndex]);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == DIALOG_BUTTON_OK &&
				((int (*)(ENTITY_RECORD*, int, unsigned char)) gm_CheckEntityStock)(ent, 0x3e80, gm_ActiveTownIndex) !=
					0) {
				char msg[0xf8];
				char text[0x200];

				n = 0;
				{
					char* fdest;
					int flen;

					flen = sizeof(msg);
					fdest = msg;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fdest);
						int fill_len_ = (int) (flen);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, fdest       ; edi = destination
						mov ebx, flen        ; ebx = byte count
						xor eax, eax         ; fill value 0
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L1         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L1:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ent->entity_id;
				msg[4] = 0x69;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				msg[0x36] = 9;
				*(pos14_7f4c00*) (msg + 0x28) = (*&gm_GameTime);
				if (d2_IsTutorialInactive() == 0) {
					gm_AddTime((pos14_7f4c00*) (msg + 0x28), 0, 5, 0);
				}
				else {
					gm_AddTime((pos14_7f4c00*) (msg + 0x28), ((unsigned short (*)(int)) gm_RandomMod)(3) + 1, 0, 0);
				}
				st = *(pos14_7f4c00*) (msg + 0x28);
				msg[0x58] = 2;
				*(int*) (msg + 0x5c) = ent->entity_id;
				cm_SendCopyEntityData(msg);
				for (i = 0; i < 768 && n < gm_PlayerCount; i++) {
					if ((((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 6 ||
						 ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type == 7) &&
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]) != ent) {
						{
							char* fdest;
							int flen;

							flen = sizeof(msg);
							fdest = msg;
#ifdef NOASM
							{
								char* fill_dst_ = (char*) (fdest);
								int fill_len_ = (int) (flen);

								while (fill_len_-- > 0) {
									*fill_dst_++ = 0;
								}
							}
#else
							/* Block fill: sets the ebx bytes at edi to zero (value variant: to the
							 * low byte of eax), bytewise up to a 4-byte boundary, then dwords, then
							 * the tail. Clobbers eax, ebx, ecx and edi; the compiler saves the ebx
							 * and edi it sees used. Asm because the original likely used an inline
							 * asm fill macro, and no MSVC 6 memset spelling emits this sequence
							 * (docs/handwritten-asm.md). */
							/* clang-format off */
							__asm {
								mov edi, fdest       ; edi = destination
								mov ebx, flen        ; ebx = byte count
								xor eax, eax         ; fill value 0
								lea ecx, [edi+edi*2] ; ecx = 3 * destination
								and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx         ; bytes left after the head
								jle short L2         ; too short for the aligned path: do it all bytewise
								rep stosb            ; fill one byte at a time
								mov ecx, ebx         ; ecx = bytes after the head
								and ebx, 3           ; ebx = tail bytes
								shr ecx, 2           ; ecx = whole dwords
								rep stosd            ; fill four bytes at a time
							L2:
								add ecx, ebx         ; ecx = remaining bytes
								rep stosb            ; fill one byte at a time
							}
							/* clang-format on */
#endif
						}
						((HE_MESSAGE_HEADER*) msg)->f_8.s32 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
						msg[4] = 0x69;
						((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
						msg[0x36] = 9;
						*(pos14_7f4c00*) (msg + 0x28) = st;
						msg[0x58] = 2;
						*(int*) (msg + 0x5c) = ent->entity_id;
						cm_SendCopyEntityData(msg);
						n++;
					}
				}
				((void (*)(int, int, int, int))
					 cm_RequestTransferCurrencyNoKill)(q->entity_id.s32, ent->entity_id, 0, 0x3e80);
				cm_RequestChangeBits(ent->entity_id, 0x1c8, 4, 0, 0x4000);
				io_FormatTextBuffer(text, 0x19ff);
				d2_DispatchTutorialInput(0x2e, 0, 0, 0);
				ok = 1;
				d2_ShowModalMessageBox(text, 0);
			}
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunBuergerrechtDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
	if (ok) {
		d2_DispatchTutorialInput(0x2e, 0, 1, 0);
	}
}

#if defined(REBREW_GOLD)
#define am_RunBuergermeisterUpgrade ((void (*)(void)) am_RunBuergermeisterUpgrade)
#endif
#if !defined(REBREW_GOLD)
#define d2_NoopTargetPickerCallback ((void (*)(void)) d2_NoopTargetPickerCallback)
#endif
/* ADDRESS: GOLD 0x005a0370 */
/* ADDRESS: GOLDDETL 0x0058e1b0 */
/* ADDRESS: GOLDDE 0x005a0220 */
int d2_RunAmtsbewerbungDialog(ENTITY_RECORD* who, int id)
{
	int d;
	int ha;
	int res;
	int hc;
	int hb;
	int prev;
	int w;
	int ids[3];
	ENTITY_RECORD* houses[4];
	char info[0x18];
	Item5a96 items[4];
	int n;
	int j;
	int i;
	int off;
	int r;

	res = 0;
	d = -1;
	ha = -1;
	hb = -1;
	hc = -1;
	prev = -1;
	d2_DialogButtonAction = -1;
	do {
		if (amt_FindOfficeSlotByType(id, info) == 0) {
			d2_DialogCloseRequested = 1;
		}
		else {
			n = 0;
			for (j = 0; j < HOUSES; j++) {
				if (n >= 4) {
					break;
				}
				if (AMT_ENTITIES[j].entity_index != 0xffff && AMT_ENTITIES[j].role_flags[3] == id) {
					houses[n] = &AMT_ENTITIES[j];
					n++;
				}
			}
			if (prev != n) {
				prev = n;
				if (d == -1) {
					d = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, AMT_FORM);
					d2_CenterDialogWindows(d);
					d2_SetOverlayAnimation(0, 0);
					d2_SetForm(d, 1);
					io_AppendText((char*) (0x1a07), id + 0x253);
					d2_SetForm(d, 3);
					((void (*)(int, int, int*, int, ...))
						 d2_CreateButtonRow)(d2_CurrentWindowId, 0, ids, 3, AMT_BUTTON1, AMT_BUTTON2, AMT_BUTTON3);
					ha = ids[0];
					hb = ids[1];
					hc = ids[2];
				}
				d2_SetForm(d, 2);
				d2_ClearWindowChildren(d2_CurrentWindowId, 1);
				io_AppendText((char*) (0x1a0b));
				if (n <= 0) {
					io_AppendText((char*) (0x1a0c));
				}
				else {
					w = (AMT_WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8) * 2) / 3;
					off = (AMT_WINDOW_WIDTH - *(short*) (d2_FileObjTable + 0x1ebd8) * 2) % 3 / 2;
					for (i = 0; i < n; i++) {
						items[i].x =
							off + (*(short*) (d2_FileObjTable + 0x1ebd8) + 10) * (i % 2) + (i % 2 + 1) * w - 10;
						items[i].f30 = 0;
						items[i].y = i / 2 * 0x41 * 2 + 0x28;
						items[i].house = houses[i];
						d2_BuildPersonStatusDesc(&items[i]);
						d2_DrawPersonCard(items[i].x, items[i].y, d2_CurrentWindowId, 0x56, &items[i], 1);
					}
				}
				if (n < 4 && ((ENTITY_SLOT*) who)->f_168 == 0) {
					d2_SetElementEnabled(ha, 1);
				}
				else {
					d2_SetElementEnabled(ha, 0);
				}
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ha) {
				r = amt_ApplyForOffice((char*) who, id);
				if (r != -1) {
					do {
						if (cm_GetCommandStatus(r) != 0) {
							break;
						}
						cm_StepCommandQueue();
					} while (1);
				}
				if (cm_GetCommandStatus(r) == 1) {
					res = 1;
				}
				d2_DispatchTutorialInput(0x2f, 0, 0, id);
			}
			else if (d2_CurrentElementId == hb) {
				r = amt_GetOfficeGroup(id);
				d2_RunOfficeListDialog(r, 0, 0, 0, d2_NoopTargetPickerCallback);
			}
			else if (d2_CurrentElementId == hc) {
				d2_ShowAmtInfo(id, 0);
			}
		}
	} while (main_RunFrameLoop(d2_RunAmtsbewerbungDialog, 0x677c7) != 0);
	if (d != -1) {
		d2_DestroyForm(d);
	}
	if (res != 0) {
		d2_DialogCloseRequested = 1;
		d2_DispatchTutorialInput(0x2f, 0, 1, id);
	}
	return res;
}
#if !defined(REBREW_GOLD)
#undef d2_NoopTargetPickerCallback
#endif
#if defined(REBREW_GOLD)
#undef am_RunBuergermeisterUpgrade
#endif

/* ADDRESS: GOLDDETL 0x0058e520 */
/* ADDRESS: GOLDDE 0x005a0590 */
void d2_ShowOfficeApplicationDialog(void)
{
	int flag;
	int cnt;
	ENTITY_RECORD* p;
	int prev;
	int btns[6];
	Ent_d2_ShowOfficeApplicationDialog list[6];
	int n;
	int dlg;
	int i;
	int sel;

	prev = -1;
	cnt = 0;
	flag = 1;
	p = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (p->mode < 2) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6659], 0);
		return;
	}
	if (p->role_flags[3] != 0) {
		d2_RunAmtsbewerbungDialog(p, p->role_flags[3]);
		d3_EndCameraAndUiMode();
		return;
	}
	if (amt_RankAvailableOffices(p, 6, list, &cnt) == 0) {
		if (cnt == 0) {
			d2_ShowModalMessageBox((int) txt_TextEntries[6658], 0);
		}
		else {
			d2_ShowModalMessageBox((int) txt_TextEntries[6662], 0);
		}
		return;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\rathaus\\amtsbewerbung");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_DialogButtonAction = prev;
	do {
		n = amt_SelectOfficeCandidates(p, 6, list);
		if (n != prev) {
			flag = 1;
		}
		prev = n;
		if (flag != 0) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x1a01));
			for (i = 0; i < n; i++) {
				btns[i] = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1a04), list[i].x0 + 0x253));
			}
			for (i = n; i < 6; i++) {
				btns[i] = -1;
			}
			flag = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			sel = -1;
			for (i = 0; i < n; i++) {
				if (btns[i] == d2_CurrentElementId) {
					sel = i;
					break;
				}
			}
			if (sel > -1 && sel < n) {
				if (d2_RunAmtsbewerbungDialog(p, list[sel].x0) == 1) {
					d2_ShowModalMessageBox((int) txt_TextEntries[6669], 0);
					d2_DialogCloseRequested = 1;
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_ShowOfficeApplicationDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDDETL 0x0058e760 */
/* ADDRESS: GOLDDE 0x005a07d0 */
void d2_RunRathausCouncilMenu(int building)
{
	int a;
	int b;
	int c;
	int d;
	int e;

	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunRathausCouncilMenu, 0x67fff) != 0) {
		do {
			if (d2_IsTutorialActionAllowed(0x1000) == 1) {
				a = RegisterStatusText("ob_GESETZBUCH_STEUERN", (int) txt_TextEntries[5108], 0xc);
				b = RegisterStatusText("ob_GESETZBUCH_STRAFRECHT", (int) txt_TextEntries[5109], 0xc);
				c = RegisterStatusText("ob_GESETZBUCH_VERFASSUNG", (int) txt_TextEntries[5107], 0xc);
			}
			else {
				c = 0;
				b = 0;
				a = 0;
			}
			if (d2_IsTutorialActionAllowed(0x8000) == 1) {
				e = RegisterStatusText("contact_BEWERBEN", (int) txt_TextEntries[8136], 0x16);
			}
			else {
				e = 0;
			}
			if ((((Player_d2_RunRathausCouncilMenu*) gm_EntitySlotTable)[gm_LocalPlayerSlot].x1c8 & 0x4000) &&
				((Player_d2_RunRathausCouncilMenu*) gm_EntitySlotTable)[gm_LocalPlayerSlot].xd == 1 &&
				d2_IsTutorialActionAllowed(0x2000) == 1) {
				d = RegisterStatusText("contact_BUERGERRECHT", (int) txt_TextEntries[8138], 0x16);
			}
			else {
				d = 0;
			}
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == a) {
					d2_RunGesetzbuchDialog(0x112);
				}
				else if (sv_ClickedObjekt == b) {
					d2_RunGesetzbuchDialog(0x111);
				}
				else if (sv_ClickedObjekt == c) {
					d2_RunGesetzbuchDialog(0x113);
				}
				else if (sv_ClickedObjekt == d) {
					d2_RunBuergerrechtDialog((char*) building);
				}
				else if (sv_ClickedObjekt == e) {
					d2_ShowOfficeApplicationDialog();
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRathausCouncilMenu, 0x67fff) != 0);
	}
}

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define gm_SumQueryEntryValues ((int (*)(int, char)) gm_SumQueryEntryValues)
#endif
/* ADDRESS: GOLDDETL 0x0058e8e0 */
/* ADDRESS: GOLDDE 0x005a0950 */
void d2_RunGildenkasseDialog(unsigned char* p)
{
	int h2;
	int n;
	int h1;
	OBJECT_INSTANCE* obj;
	unsigned char* tbl;
	int acc;
	int ok;
	int d;
	int b;
	int v;

	h2 = -1;
	h1 = -1;
	b = 0;
	tbl = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[p[0]];
	obj = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x142);
	n = gm_SumQueryEntryValues(obj->children, gm_ActiveTownIndex);
	acc = gm_AccumulateTyped2(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]));
	if ((((BUILDING_PROTOTYPE*) tbl)->category) == 0x17 &&
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].grade == 0x1e) {
		ok = 1;
	}
	else if (
		(((BUILDING_PROTOTYPE*) tbl)->category) == 0x18 &&
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].grade == 0x1f
	) {
		ok = 1;
	}
	else if (
		(((BUILDING_PROTOTYPE*) tbl)->category) == 0x19 &&
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].grade == 0x20
	) {
		ok = 1;
	}
	else if (
		(((BUILDING_PROTOTYPE*) tbl)->category) == 0x1a &&
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].grade == 0x21
	) {
		ok = 1;
	}
	else {
		ok = 0;
	}
	d = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\zunfthaus\\gildenkasse");
	d2_CenterDialogWindows(d);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x1a1a), n);
	if (ok != 0) {
		int col;

		b = io_AppendText(
			(char*) (0x1a1b),
			*(unsigned short*) (((char (*)[0x2f4]) gm_TownTable)[gm_ActiveTownIndex] + 0x54) * 2 + 0x9a8
		);
		d2_ClampAmountToRange(0x640, acc, 0x20, &col);
		d2_SetElementValue(
			d2_GetWindowListItem(d, 1, b),
			((int (*)(int, unsigned char)) gm_AmountToUnits)(0x640, gm_ActiveTownIndex),
			((int (*)(int, unsigned char)) gm_AmountToUnits)(col, gm_ActiveTownIndex),
			((int (*)(int, unsigned char)) gm_AmountToUnits)(0x640, gm_ActiveTownIndex)
		);
		h1 = d2_GetWindowListItem(d, 1, b + 1);
		h2 = d2_GetWindowListItem(d, 1, b + 2);
	}
	d2_DialogButtonAction = -1;
	while (main_RunFrameLoop(d2_RunGildenkasseDialog, 0x677c7) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (ok != 0 && d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
				v = ((int (*)(int)) d2_GetControlValue)(d2_GetWindowListItem(d, 1, b));
				v = gm_ConvertUnitsToAmount(v, gm_ActiveTownIndex);
				if (((int (*)(ENTITY_RECORD*, int, unsigned char)) gm_CheckEntityStock)(
						((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
						v,
						gm_ActiveTownIndex
					) != 0) {
					cm_RequestMoveCredits(
						obj->entity_id.s32,
						((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
						gm_ActiveTownIndex,
						v
					);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == h2) {
				d2_DialogCloseRequested = 1;
			}
		}
	}
	d3_EndCameraAndUiMode();
	d2_DestroyForm(d);
}
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#undef gm_SumQueryEntryValues
#endif

/* ADDRESS: GOLDDETL 0x0058ec30 */
/* ADDRESS: GOLDDE 0x005a0ca0 */
int d2_RunZunftLevel2Dialog(int unused, char* target)
{
	int w2;
	ZUNFT_LEVEL2_REQUEST req;
	int cost;
	int h;
	int name;
	int t;
	int w1;

	cost = (int) MAX5AA1(
		gm_CalcPersonWealth(
			(*(unsigned short*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_index)
		) * 0.01f,
		160.0f
	);
	if (((int (*)(ZUNFT_ENTITY_VIEW*, int, unsigned char)) gm_CheckEntityStock)(
			((ZUNFT_ENTITY_VIEW*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
			cost,
			gm_ActiveTownIndex
		) == 0) {
		return 0;
	}
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "LOCATIONS\\ZUNFTHAUS\\LEVEL2");
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x165f));
	d2_SetForm(h, 2);
	if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].gender) == 0) {
		name = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].grade) + 0x253;
	}
	else {
		name = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].grade) + 0x27b;
	}
	t = io_AppendText((char*) (0x1660), name, 5, cost, *(unsigned short*) (target + 0x27), target);
	w1 = d2_GetWindowListItem(h, 2, t);
	w2 = d2_GetWindowListItem(h, 2, t + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == w1 &&
				((int (*)(ZUNFT_ENTITY_VIEW*, int, unsigned char)) gm_CheckEntityStock)(
					((ZUNFT_ENTITY_VIEW*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
					cost,
					gm_ActiveTownIndex
				) != 0) {
				req.kind = 2;
				req.who = *(int*) (target + 1);
				req.cost = cost;
				gm_ExecZunftAufruhr(
					((ZUNFT_ENTITY_VIEW*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
					&req
				);
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == w2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunZunftLevel2Dialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	return 1;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDDETL 0x0058eea0 */
/* ADDRESS: GOLDDE 0x005a0f10 */
void d2_StartZunftLevel2Action(void)
{
	char buf[0x50];
	char* fdest;
	int flen;
	int r;

	r = amt_CanUpgradeBuildingTier2(&((ZUNFT_UPGRADE_ENTITY_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (r != 1) {
		if (r == -1) {
			d2_ShowModalMessageBox((int) txt_TextEntries[TXT_ACTION_FAILED_MESSAGE], 0);
			return;
		}
		d2_CheckActionBlocker(&((ZUNFT_UPGRADE_ENTITY_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 5);
		return;
	}
	flen = 0x50;
	fdest = buf;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fdest);
		int fill_len_ = (int) (flen);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fdest       ; edi = destination
		mov ebx, flen        ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	*(int*) (buf + 0) = 1;
	*(int*) (buf + 4) = -1;
	*(int*) (buf + 0x10) = 6;
	*(int*) (buf + 8) = 0x7d4190;
	*(int*) (buf + 0xc) = 1;
	*(int*) (buf + 0x4c) = 0x727;
	d2_RunCityScrollMapDialog(1, buf, (int) txt_TextEntries[5727], (void (*)(void)) d2_RunZunftLevel2Dialog, 0);
}
#pragma optimize("", on)

/* ADDRESS: GOLD 0x005a1150 */
/* ADDRESS: GOLDTL 0x005aa480 */
/* ADDRESS: GOLDDETL 0x0058ef90 */
/* ADDRESS: GOLDDE 0x005a1000 */
void d2_RunZunftPreismanipulationDialog(int menu)
{
	int sel[3];
	int pos[7][2] =
		{{0x40, 0x50}, {0xc0, 0x50}, {0x140, 0x50}, {0x1c0, 0x50}, {0x80, 0xb8}, {0x100, 0xb8}, {0x180, 0xb8}};
	int pa[5];
	int pb[5];
	int ids[7];
	int cur;
	int i;
	int j;
	int n;
	int h;
	n = gm_CheckZunftPreismanipulation((char*) ((unsigned long) &ZUNFT_ENTITIES[(unsigned int) *&gm_LocalPlayerSlot]));
	if (n != 1) {
		if (n == -1) {
			d2_ShowModalMessageBox((void*) ZUNFT_ERROR, 0);
			return;
		}
		d2_CheckActionBlocker((void*) ((unsigned long) &ZUNFT_ENTITIES[(unsigned int) *&gm_LocalPlayerSlot]), 3);
		return;
	}
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, ZUNFT_FORM);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	ZUNFT_BOUNDS(*&d2_CurrentWindowId);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x1643));
	d2_SetForm(h, 2);
	i = 0;
	do {
		n = d2_AddElementToWindow(pos[i][0] - 0x28, pos[i][1] - 0x46, i + 0x5a2, *&d2_CurrentWindowId);
		ids[i] = n;
		i++;
		ZUNFT_FLAG(n) = 1;
	} while (i < 7);
	cur = 0;
	ZUNFT_SELECTED(ids[0]) = 1;
	d2_SetForm(h, 3);
	n = (unsigned int) *&gm_LocalPlayerSlot;
	if (ZUNFT_GENDER(n) == 0) {
		n = ZUNFT_GRADE(n) + 0x253;
	}
	else {
		n = ZUNFT_GRADE(n) + 0x27b;
	}
	io_AppendText((char*) (0x1644), n, 3, 0x1649);
	d2_SetForm(h, 4);
	((int (*)(int, int, int*, int, ...))
		 d2_CreateButtonRow)(*&d2_CurrentWindowId, 0, sel, 3, ZUNFT_BUTTON1, ZUNFT_BUTTON2, ZUNFT_BUTTON3);
	*&d2_DialogButtonAction = -1;
	do {
		if (*&io_RightButtonReleased != 0) {
			*&d2_DialogCloseRequested = 1;
		}
		if (*&d2_DialogButtonAction != -1) {
			n = ZUNFT_CURRENT;
			if (n == sel[2]) {
				*&d2_DialogCloseRequested = 1;
			}
			else if (n == sel[0]) {
				n = *&gm_LocalPlayerSlot;
				pb[0] = 3;
				pb[1] = cur + 1;
				pb[2] = 1;
				gm_ExecZunftPreismanipulation((char*) &ZUNFT_ENTITIES[(unsigned int) n], pb);
				*&d2_DialogCloseRequested = 1;
			}
			else if (n == sel[1]) {
				pa[0] = 3;
				pa[1] = cur + 1;
				pa[2] = -1;
				gm_ExecZunftPreismanipulation((char*) &ZUNFT_ENTITIES[(unsigned int) *&gm_LocalPlayerSlot], pa);
				*&d2_DialogCloseRequested = 1;
			}
			else {
				j = 0;
				do {
					if (n == ids[j] && cur != j) {
						ZUNFT_SELECTED(ids[cur]) = 0;
						cur = j;
						ZUNFT_SELECTED(ids[j]) = 1;
						d2_SetForm(h, 3);
						io_AppendText((char*) ((int) &str_dollar_C));
						n = (unsigned int) *&gm_LocalPlayerSlot;
						if (ZUNFT_GENDER(n) == 0) {
							n = ZUNFT_GRADE(n) + 0x253;
						}
						else {
							n = ZUNFT_GRADE(n) + 0x27b;
						}
						io_AppendText((char*) (0x1644), n, 3, j + 0x1649);
						break;
					}
					j++;
				} while (j < 7);
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunZunftPreismanipulationDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x005a1540 */
/* ADDRESS: GOLDDETL 0x0058f370 */
/* ADDRESS: GOLDDE 0x005a13f0 */
int d2_RunOfficeDismissalDialog(unsigned short* target)
{
	Req_d2_RunOfficeDismissalDialog s;
	int r;
	int dlg;
	int v;

	r = 0;
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, DISMISS_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 0);
	DISMISS_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x167c));
	d2_SetForm(dlg, 2);
	if (DISMISS_ENTITIES[gm_LocalPlayerSlot].gender.u8 == 0) {
		v = DISMISS_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x253;
	}
	else {
		v = DISMISS_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x27b;
	}
	io_AppendText((char*) (0x167f), v, 8, *target);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == DISMISS_ACCEPT) {
			s.x4 = *(int*) (target + 2);
			s.x0 = 1;
			DISMISS_EXECUTE((char*) &DISMISS_ENTITIES[gm_LocalPlayerSlot], &s);
			d2_DialogCloseRequested = 3;
			r = 1;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunOfficeDismissalDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

#if !defined(REBREW_GOLD)
#define amt_HandleOfficeAction ((void (*)(char*, Req_d2_RunOfficeDiscordDialog*)) amt_HandleOfficeAction)
#endif
/* ADDRESS: GOLD 0x005a1680 */
/* ADDRESS: GOLDDETL 0x0058f4b0 */
/* ADDRESS: GOLDDE 0x005a1530 */
void d2_RunOfficeDiscordDialog(int officeKind)
{
	Req_d2_RunOfficeDiscordDialog s;
	int dlg;
	int titleId;

	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, DISCORD_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 0);
	DISCORD_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x166a));
	d2_SetForm(dlg, 2);
	if (DISCORD_ENTITIES[gm_LocalPlayerSlot].gender.u8 == 0) {
		titleId = DISCORD_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x253;
	}
	else {
		titleId = DISCORD_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x27b;
	}
	io_AppendText((char*) (0x166d), titleId, 8, officeKind + 0x1663);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == DISCORD_ACCEPT) {
			s.x0 = 4;
			s.x4 = officeKind;
			DISCORD_EXECUTE((char*) &DISCORD_ENTITIES[gm_LocalPlayerSlot], &s);
			d2_DialogCloseRequested = 2;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunOfficeDiscordDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}
#if !defined(REBREW_GOLD)
#undef amt_HandleOfficeAction
#endif

#if !defined(REBREW_GOLD)
#define amt_HandleOfficeAction ((void (*)(char*, Req_d2_RunOfficeFeudDialog*)) amt_HandleOfficeAction)
#endif
/* ADDRESS: GOLD 0x005a17c0 */
/* ADDRESS: GOLDDETL 0x0058f5f0 */
/* ADDRESS: GOLDDE 0x005a1670 */
void d2_RunOfficeFeudDialog(int a1)
{
	Req_d2_RunOfficeFeudDialog s;
	int dlg;
	int v;

	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, FEUD_FORM);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 0);
	FEUD_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1674));
	d2_SetForm(dlg, 2);
	if (FEUD_ENTITIES[gm_LocalPlayerSlot].gender.u8 == 0) {
		v = FEUD_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x253;
	}
	else {
		v = FEUD_ENTITIES[gm_LocalPlayerSlot].grade.u8 + 0x27b;
	}
	io_AppendText((char*) (0x1677), v, 8, a1 + 0x1663);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == FEUD_ACCEPT) {
			s.x0 = 4;
			s.x4 = a1;
			FEUD_EXECUTE((char*) &FEUD_ENTITIES[gm_LocalPlayerSlot], &s);
			d2_DialogCloseRequested = 2;
		}
		else if (d2_DialogButtonAction == 1) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunOfficeFeudDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
}
#if !defined(REBREW_GOLD)
#undef amt_HandleOfficeAction
#endif

/* ADDRESS: GOLDDETL 0x0058f730 */
/* ADDRESS: GOLDDE 0x005a17b0 */
void d2_RunHighOfficePrivilegeDialog(void)
{
	Query_d2_RunHighOfficePrivilegeDialog q;
	int r;
	char lvl;

	r = amt_CheckHighOfficeEligibility((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
	if (r != 1) {
		if (r == -1) {
			d2_ShowModalMessageBox((int) txt_TextEntries[TXT_ACTION_FAILED_MESSAGE], 0);
			return;
		}
		d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot], 8);
		return;
	}
	lvl = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].role_flags[4];
	if (lvl == 0x1e) {
		memset(&q, 0, sizeof(q));
		q.x4 = 0xc00;
		q.x10 = 6;
		q.x18 = 1;
		d2_OpenTargetPicker(&q, (int) txt_TextEntries[5758], 0, (void*) d2_RunOfficeDismissalDialog);
	}
	else if (lvl == 0x1f || lvl == 0x21) {
		d2_RunAmtChamberMenu((void*) d2_RunOfficeDiscordDialog, (int) txt_TextEntries[5740], 0);
	}
	else if (lvl == 0x20) {
		d2_RunAmtChamberMenu((void*) d2_RunOfficeFeudDialog, (int) txt_TextEntries[5750], 0);
	}
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x5a1a20 */
/* ADDRESS: GOLDDETL 0x0058f850 */
/* ADDRESS: GOLD 0x005a1a20 */
/* ADDRESS: GOLDDE 0x005a18d0 */
void d2_RunZunftLevel2Menu(int a)
{
	int x;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunZunftLevel2Menu, 0x67fff) != 0) {
		if (amt_CanUpgradeBuildingTier2(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) !=
			0) {
			x = RegisterStatusText("contact_ZUNFTLEVEL2", (int) txt_TextEntries[5725], 0x16);
		}
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			((void (*)(int)) d2_StartZunftLevel2Action)(a);
		}
	}
}

/* ADDRESS: GOLDDETL 0x0058f8e0 */
/* ADDRESS: GOLDDE 0x005a1960 */
void d2_RunZunftMenu(char* e)
{
	int a;
	int b;
	int id;
	char lvl;

	b = 0;
	id = 0;
	lvl = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])[0x169];
	if (lvl == 0x1e) {
		id = 0x167c;
	}
	else if (lvl == 0x1f || lvl == 0x21) {
		id = 0x166a;
	}
	else if (lvl == 0x20) {
		id = 0x1674;
	}
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunZunftLevel2Menu, 0x67fff) != 0) {
		a = RegisterStatusText("ob_ZUNFTKASSE", (int) txt_TextEntries[6681], 0x16);
		if (amt_CheckHighOfficeEligibility(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) !=
				0 &&
			id != 0) {
			b = RegisterStatusText("contact_ZUNFTLEVEL3", ((int*) txt_TextEntries)[id], 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == a) {
				d2_RunGildenkasseDialog(e);
			}
			else if (sv_ClickedObjekt == b) {
				d2_RunHighOfficePrivilegeDialog();
			}
		}
	}
}

/* ADDRESS: GOLD 0x5a1bb0 */
/* ADDRESS: GOLDDETL 0x0058f9e0 */
/* ADDRESS: GOLD 0x005a1bb0 */
/* ADDRESS: GOLDDE 0x005a1a60 */
void d2_RunZunftPreismanipMenu(int a)
{
	int x;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunZunftPreismanipMenu, 0x67fff) != 0) {
		if (gm_CheckZunftPreismanipulation(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])) !=
			0) {
			x = RegisterStatusText("contact_ZUNFTLEVEL1", (int) txt_TextEntries[5697], 0x16);
		}
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_RunZunftPreismanipulationDialog(a);
		}
	}
}

/* ADDRESS: GOLD 0x005a1c40 */
/* ADDRESS: GOLDTL 0x005aaf60 */
/* ADDRESS: GOLDDETL 0x0058fa70 */
/* ADDRESS: GOLDDE 0x005a1af0 */
void d2_RunKircheSpendenDialog(char* gebaeude)
{
	char buf[512];
	int ok;
	struct {
		int a;
		int c;
		OBJECT_INSTANCE* h;
		int dlg;
	} controls;
	struct {
		union {
			int balance;
			int product;
			float fraction;
			float scale;
		} work;
		union {
			int sum[1];
			float amount;
		} total;
		int b;
	} donation;
	int m;
	int n;
	int cnt;
	int d;
	int i;
#define dlg controls.dlg
#define h controls.h
#define c controls.c
#define a controls.a
#define b donation.b
#define v donation.work.balance
#define frac donation.work.fraction
#define scale donation.work.scale

	ok = 0;
	c = -1;
	a = -1;
	b = -1;
	if (gebaeude == 0) {
		return;
	}
	if (((BUILDING_RECORD*) gebaeude)->slot_index.u16 == 0xffff) {
		return;
	}
	if (((BUILDING_RECORD*) gebaeude)->slot_index.u16 == gm_LocalPlayerSlot) {
		return;
	}
	h = gm_QueryEntities(((BUILDING_RECORD*) gebaeude)->object_list_head.s32, 2, 6, 0, 0xe8);
	if (h == 0) {
		return;
	}
	m = gm_CalcPersonWealth(gm_LocalPlayerSlot) > 1 ? gm_CalcPersonWealth(gm_LocalPlayerSlot) : 1;
	n = gm_CalcPersonWealth(((BUILDING_RECORD*) gebaeude)->slot_index.u16) > 1
			? gm_CalcPersonWealth(((BUILDING_RECORD*) gebaeude)->slot_index.u16)
			: 1;
	donation.total.sum[0] = m + n;
	cnt = (donation.total.amount = (float) donation.total.sum[c + 1]) * 0.01f;
	v = gm_AccumulateTyped2(SPEND_ENTITY(gm_LocalPlayerSlot));
	if (v >= cnt) {
		ok = 1;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, SPEND_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	SPEND_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1986));
	if (!ok) {
		io_AppendText(
			(char*) (0x1987),
			gm_LocalPlayerSlot,
			*(unsigned short*) (SPEND_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8
		);
	}
	else {
		c = io_AppendText(
			(char*) (0x1988),
			gm_LocalPlayerSlot,
			((BUILDING_RECORD*) gebaeude)->slot_index.u16,
			0x48c,
			*(unsigned short*) (SPEND_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8
		);
		d2_ClampAmountToRange(cnt, v, 0x20, &b);
		c = d2_GetWindowListItem(dlg, 1, c);
		SPEND_VALUE(
			c,
			((int (*)(int, unsigned char)) gm_AmountToUnits)(cnt, gm_ActiveTownIndex),
			((int (*)(int, unsigned char)) gm_AmountToUnits)(b, gm_ActiveTownIndex),
			((int (*)(int, unsigned char)) gm_AmountToUnits)(cnt, gm_ActiveTownIndex)
		);
		d2_SetForm(dlg, 2);
		n = io_AppendText((char*) (0x1989));
		a = d2_GetWindowListItem(dlg, 2, n);
		b = d2_GetWindowListItem(dlg, 2, n + 1);
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == a) {
				d = ((int (*)(int)) d2_GetControlValue)(c);
				d = gm_ConvertUnitsToAmount(d, gm_ActiveTownIndex);
				if (((int (*)(void*, int, unsigned char))
						 gm_CheckEntityStock)(SPEND_ENTITY(gm_LocalPlayerSlot), d, gm_ActiveTownIndex) != 0) {
					cm_RequestMoveCredits(h->entity_id.s32, SPEND_ID(gm_LocalPlayerSlot), gm_ActiveTownIndex, d);
					donation.work.product = d * 255;
					frac = (float) donation.work.product / donation.total.amount;
					cm_RequestCopyEntityData(
						SPEND_ID(gm_LocalPlayerSlot),
						SPEND_ID(((BUILDING_RECORD*) gebaeude)->slot_index.u16),
						frac,
						1
					);
					scale = frac * 0.2f;
					for (i = 0; i < 0x300; i++) {
						Entry5aa* ent;
						if (i == gm_LocalPlayerSlot) {
							continue;
						}
						ent = (Entry5aa*) SPEND_ID_BASE;
						d = ent[i].d;
						if (d == -1) {
							continue;
						}
						if (d == SPEND_ID(((BUILDING_RECORD*) gebaeude)->slot_index.u16)) {
							continue;
						}
						if (SPEND_SIDE(((BUILDING_RECORD*) gebaeude)->slot_index.u16) != ent[i].f8) {
							continue;
						}
						cm_RequestCopyEntityData(SPEND_ID(gm_LocalPlayerSlot), d, scale, 1);
					}
					io_FormatTextBuffer(buf, SPEND_FORMAT, 0x1986, 0x198a);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == b) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunKircheSpendenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#undef scale
#undef frac
#undef v
#undef b
#undef a
#undef c
#undef h
#undef dlg

/* Church indulgence ("Ablass") dialog: offers the indulgence for the current
 * player and, once bought, continues with the results screen. */
/* ADDRESS: GOLD 0x005a20c0 */
/* ADDRESS: GOLDTL 0x005ab3e0 */
/* ADDRESS: GOLDDETL 0x0058fef0 */
/* ADDRESS: GOLDDE 0x005a1f70 */
void d2_RunAblassDialog(int churchBuilding, int message)
{
	char text[0x200];
	ENTITY_SLOT* rec;
	int count;
	int kind;
	int cost;
	int dlg;
	int item;
	int sel;
	int val;
	int changed;
	float scale;
	float factor;

	item = -1;
	cost = 0;
	count = gm_CountStraftatenForEntity(ABLASS_ID(gm_LocalPlayerSlot));
	kind = gm_SumStraftatSeverity(ABLASS_ID(gm_LocalPlayerSlot));
	if (kind != 0) {
		scale = (float) gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.005f;
		factor = 1.5f;
		if (ABLASS_OWNER != gm_LocalPlayerSlot) {
			factor = (200.0f - gm_CalcEntityFavor(gm_LocalPlayerSlot, ABLASS_OWNER, 1)) * 0.01f;
		}
		cost = ((float) kind * factor * scale);
		cost =
			(((cost * 0.1) > 3200.0 ? (cost * 0.1) : 3200.0) < 320000.0
				 ? ((cost * 0.1) > 3200.0 ? (cost * 0.1) : 3200.0)
				 : 320000.0);
		if (gm_HasActiveSpecialObject((char*) ABLASS_ENTITY(gm_LocalPlayerSlot), 0x2c6) != 0) {
			cost = cost / 2;
		}
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, ABLASS_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	ABLASS_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1960));
	if (cost > 0) {
		io_AppendText((char*) (0x1962), count, cost);
		d2_SetForm(dlg, 2);
		item = d2_GetWindowListItem(dlg, 2, io_AppendText((char*) (0x1963)));
	}
	else {
		io_AppendText((char*) (0x1961), gm_LocalPlayerSlot);
	}
	d2_DialogButtonAction = -1;
	changed = 0;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (
			d2_DialogButtonAction != -1 && d2_CurrentElementId == item &&
			((int (*)(char*, int, char))
				 gm_CheckEntityStock)((char*) ABLASS_ENTITY(gm_LocalPlayerSlot), cost, gm_ActiveTownIndex) != 0
		) {
			rec = (ENTITY_SLOT*) ABLASS_ENTITY(gm_LocalPlayerSlot);
			cm_BeginPacketFieldDelta((char*) rec, rec->entity_id.s32);
			cm_AppendPacketFieldValue(4, 1, 0x1ac, &cost);
			cm_RequestChangeAttribute();
			gs_ClearTargetStraftaten(rec->entity_id.s32, count);
			if (ABLASS_OWNER != 0xffff && ABLASS_OWNER != gm_LocalPlayerSlot) {
				val = (cost / log10((float) cost));
				cm_RequestMoveCredits(-1, rec->entity_id.s32, gm_ActiveTownIndex, cost);
				sel = ((int (*)(int, int, char, int))
						   cm_RequestMoveCredits)(ABLASS_ID(ABLASS_OWNER), -1, gm_ActiveTownIndex, val);
				he_NotifyAblassPurchase(
					(char*) rec,
					(char*) ABLASS_ENTITY(ABLASS_OWNER),
					(char*) churchBuilding,
					val,
					cost
				);
			}
			else {
				sel = ((int (*)(int, int, char, int))
						   cm_RequestMoveCredits)(-1, rec->entity_id.s32, gm_ActiveTownIndex, cost);
			}
			if (sel != -1) {
				do {
					if (cm_GetCommandStatus(sel) != 0) {
						break;
					}
					cm_StepCommandQueue();
				} while (1);
			}
			io_FormatTextBuffer(text, 0x1964, rec->f_1ac, gm_GetKircheRank(gm_LocalPlayerSlot, 0));
			d2_ShowModalMessageBox(text, 0x100);
			changed = 1;
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunAblassDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	if (changed) {
		d2_ShowKircheTop5();
	}
	else {
		d3_EndCameraAndUiMode();
	}
}

#if defined(REBREW_GOLD)
#define g_770ae0 (*(int*) &g_770ae0)
#endif
#define gm_GameTime (*(int*) &gm_GameTime)
/* ADDRESS: GOLDTL 0x005ab810 */
/* ADDRESS: GOLDDETL 0x00590320 */
/* ADDRESS: GOLD 0x005a24f0 */
/* ADDRESS: GOLDDE 0x005a23a0 */
void d2_RunTaufeDialog(char* e, int unused)
{
	struct house* p;
	struct house* q;
	char* h;
	char* dlg;
	char buf[0x200];
	int t;
	int d;
	int x;
	int s;
	int firstButton;
	int secondButton;
	int i;

	p = &((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot];
	t = (gm_CalcPersonWealth(gm_LocalPlayerSlot) * 0.01f);
	if (e == 0) {
		return;
	}
	if (TAUFE_OWNER == 0xffff) {
		return;
	}
	if (TAUFE_OWNER == gm_LocalPlayerSlot) {
		d = t * 15;
		dlg = ((void* (*)(int, int, char*) ) d2_LoadForm)(0, 0, TAUFE_FORM);
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows((int) dlg);
		d2_SetForm((int) dlg, 0);
		TAUFE_BOUNDS(d2_CurrentWindowId);
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) (0x1976), p->id, d, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + 1 - p->state);
		d2_SetForm((int) dlg, 2);
		s = io_AppendText((char*) (0x1977));
		firstButton = d2_GetWindowListItem((int) dlg, 2, s);
		secondButton = d2_GetWindowListItem((int) dlg, 2, s + 1);
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == firstButton) {
					if (((int (*)(void*, int, char)) gm_CheckEntityStock)(
							&((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot],
							d,
							gm_ActiveTownIndex
						) != 0) {
						int newState = 1 - p->state;
						int sourceHandle = p->handle;
						x = newState;
						((int (*)(int, int, int, int)) cm_RequestTransferCurrencyNoKill)(-1, sourceHandle, 0, d);
						cm_BeginPacketFieldDelta((char*) p, p->handle);
						cm_AppendPacketFieldDelta(1, 1, 0xc, &x);
						cm_RequestChangeAttribute();
						for (i = 3; i <= 7; i++) {
							h = (char*) ((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot].ref_table[i];
							if (h != (char*) -1) {
								h = (char*) gm_LookupEntityRecordById((int) h);
								if (h != 0) {
									cm_BeginPacketFieldDelta(h, *(int*) (h + 4));
									cm_AppendPacketFieldDelta(1, 1, 0xc, &x);
									cm_RequestChangeAttribute();
								}
							}
						}
						io_FormatTextBuffer(buf, 0x1978, p->id, e, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + x);
						for (i = (int) (TAUFE_TABLE + 4); i < (int) (TAUFE_TABLE + 0x65404); i += 0x21c) {
							if (*(int*) i != p->handle && (*(char*) (i - 2) == 6 || *(char*) (i - 2) == 7)) {
								he_PostEntityMessage(*(int*) i, -1, buf, 0, 0x5fe, 0);
							}
						}
						io_FormatTextBuffer(buf, 0x1979, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + x);
						d2_ShowModalMessageBox(buf, 0);
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_CurrentElementId == secondButton) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunTaufeDialog, 0x677c7) != 0);
		d2_DestroyForm((int) dlg);
	}
	else {
		q = &((struct house*) TAUFE_TABLE)[TAUFE_OWNER];
		if (q == 0) {
			return;
		}
		if (q->state == p->state) {
			io_FormatTextBuffer(buf, 0x1970);
			d2_ShowModalMessageBox(buf, 0);
			return;
		}
		dlg = ((void* (*)(int, int, char*) ) d2_LoadForm)(0, 0, TAUFE_FORM);
		d2_SetOverlayAnimation(0, 0);
		d2_CenterDialogWindows((int) dlg);
		d2_SetForm((int) dlg, 0);
		TAUFE_BOUNDS(d2_CurrentWindowId);
		d2_SetForm((int) dlg, 1);
		io_AppendText((char*) (0x1971), p->id, t, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + q->state);
		d2_SetForm((int) dlg, 2);
		s = io_AppendText((char*) (0x1972));
		firstButton = d2_GetWindowListItem((int) dlg, 2, s);
		secondButton = d2_GetWindowListItem((int) dlg, 2, s + 1);
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == firstButton) {
					if (((int (*)(void*, int, char)) gm_CheckEntityStock)(
							&((struct house*) TAUFE_TABLE)[gm_LocalPlayerSlot],
							t,
							gm_ActiveTownIndex
						) != 0) {
						int newState = q->state;
						int sourceHandle = p->handle;
						int destinationHandle = q->handle;
						x = newState;
						((int (*)(int, int, int, int))
							 cm_RequestTransferCurrencyNoKill)(destinationHandle, sourceHandle, 0, t);
						cm_BeginPacketFieldDelta((char*) p, p->handle);
						cm_AppendPacketFieldDelta(1, 1, 0xc, &x);
						cm_RequestChangeAttribute();
						if (q->type == 6 || q->type == 7) {
							io_FormatTextBuffer(buf, 0x1974, p->id, t);
							he_PostEntityMessage(q->handle, -1, buf, 0, 0x5ff, 0);
						}
						io_FormatTextBuffer(buf, 0x1973, (TAUFE_YEAR >= 0x75 ? 0x197c : 0x197a) + q->state);
						d2_ShowModalMessageBox(buf, 0);
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_CurrentElementId == secondButton) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunTaufeDialog, 0x677c7) != 0);
		d2_DestroyForm((int) dlg);
	}
	d3_EndCameraAndUiMode();
}
#undef gm_GameTime
#if defined(REBREW_GOLD)
#undef g_770ae0
#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((void (*)(Item*)) d2_BuildPersonStatusDesc)
#endif
#if defined(REBREW_GOLD)
#define d2_DrawPersonTile ((int (*)(int, int, int, Item*)) d2_DrawPersonTile)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_ClearWindowChildren ((void (*)(int, int)) d2_ClearWindowChildren)
#endif
#if !defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((void (*)(Item*)) d2_BuildPersonStatusDesc)
#endif
/* ADDRESS: GOLD 0x005a2a40 */
/* ADDRESS: GOLDDE 0x005a28f0 */
void d2_ShowKircheTop5(void)
{
	int dlg;
	int b[5];
	int a[5];
	int pb[5];
	int pa[5];
	char buf[0x200];
	Item items[5];
	int dirty;
	int i;
	int half;
	int x;
	int left;

	dlg = d2_LoadForm(0, 0, "Locations\\Kirche\\Top5");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	dirty = 1;
	d2_DialogButtonAction = -1;
	do {
		gm_GetKircheTop5(a, b);
		for (i = 0; i < 5; i++) {
			if (pa[i] != a[i] || pb[i] != b[i]) {
				dirty = 1;
			}
			pa[i] = a[i];
			pb[i] = b[i];
			items[i].x0 = 0;
			if (a[i] != 0xffff) {
				items[i].x0 = &((Player_d2_ShowKircheTop5*) g_slot_table)[a[i]];
			}
		}
		if (dirty != 0) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) 0x196b);
			half = *(short*) (d2_CurrentWindow + 8) / 2;
			x = half - *(short*) (d2_FileObjTable + 0x1ebd8) - 0x87;
			left = half - 0x64;
			for (i = 0; i < 5; i++) {
				items[i].x14 = i * 0x4c + 0x2c;
				items[i].x10 = x;
				items[i].x30 = items[i].x0 != 0;
				d2_BuildPersonStatusDesc(&items[i]);
				items[i].x30 = items[i].x0 != 0;
				d2_DrawPersonTile(items[i].x10, items[i].x14, d2_CurrentWindowId, &items[i]);
				if (items[i].x0 != 0) {
					io_FormatTextBuffer(buf, 0x196d, a[i]);
				}
				else {
					strcpy(buf, txt_TextEntries[1165]);
				}
				d2_ShowWrappedText(buf, left, i * 0x4c + 0x34, *(short*) (d2_CurrentWindow + 8) - left + 0x14, 0x53);
				io_FormatTextBuffer(buf, 0x196e, b[i]);
				d2_ShowWrappedText(buf, left, i * 0x4c + 0x4d, *(short*) (d2_CurrentWindow + 8) - left + 0x14, 0x53);
			}
			dirty = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowKircheTop5, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dlg);
}
#if !defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if !defined(REBREW_GOLD)
#undef d2_ClearWindowChildren
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_DrawPersonTile
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(short, short, char*)) d2_LoadForm)
#endif
#if defined(REBREW_GOLD)
#define d2_SetForm ((int (*)(int, int)) d2_SetForm)
#endif
#if defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((void (*)(Item*)) d2_BuildPersonStatusDesc)
#endif
#if defined(REBREW_GOLD)
#define d2_DrawPersonTile ((int (*)(int, int, int, Item*)) d2_DrawPersonTile)
#endif
#if !defined(REBREW_GOLD)
#define d2_LoadForm ((int (*)(int, int, char*)) d2_LoadForm)
#endif
#if !defined(REBREW_GOLD)
#define d2_ClearWindowChildren ((void (*)(int, int)) d2_ClearWindowChildren)
#endif
#if !defined(REBREW_GOLD)
#define d2_BuildPersonStatusDesc ((void (*)(Item*)) d2_BuildPersonStatusDesc)
#endif
/* ADDRESS: GOLDDETL 0x00590870 */
void d2_ShowKircheTop5(void)
{
	int dlg;
	int b[5];
	int a[5];
	int pb[5];
	int pa[5];
	char buf[0x200];
	Item items[5];
	int dirty;
	int i;
	int half;
	int x;
	int left;

	dlg = d2_LoadForm(0, 0, "Locations\\Kirche\\Top5");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	dirty = 1;
	d2_DialogButtonAction = -1;
	do {
		gm_GetKircheTop5(a, b);
		for (i = 0; i < 5; i++) {
			if (pa[i] != a[i] || pb[i] != b[i]) {
				dirty = 1;
			}
			pa[i] = a[i];
			pb[i] = b[i];
			items[i].x0 = 0;
			if (a[i] != 0xffff) {
				items[i].x0 = &((Player_d2_ShowKircheTop5*) gm_EntitySlotTable)[a[i]];
			}
		}
		if (dirty != 0) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x196b));
			half = *(int*) (d2_CurrentWindow + 0xc) / 2;
			x = half - *(short*) (d2_FileObjTable + 0x1ebd8) - 0x87;
			left = half - 0x64;
			for (i = 0; i < 5; i++) {
				items[i].x14 = i * 0x4c + 0x2c;
				items[i].x10 = x;
				items[i].x30 = items[i].x0 != 0;
				d2_BuildPersonStatusDesc(&items[i]);
				items[i].x30 = items[i].x0 != 0;
				d2_DrawPersonTile(items[i].x10, items[i].x14, d2_CurrentWindowId, &items[i]);
				if (items[i].x0 != 0) {
					io_FormatTextBuffer(buf, 0x196d, a[i]);
				}
				else {
					strcpy(buf, txt_TextEntries[1165]);
				}
				d2_ShowWrappedText(buf, left, i * 0x4c + 0x34, *(int*) (d2_CurrentWindow + 0xc) - left + 0x14, 0x53);
				io_FormatTextBuffer(buf, 0x196e, b[i]);
				d2_ShowWrappedText(buf, left, i * 0x4c + 0x4d, *(int*) (d2_CurrentWindow + 0xc) - left + 0x14, 0x53);
			}
			dirty = 0;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_ShowKircheTop5, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dlg);
}
#if !defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if !defined(REBREW_GOLD)
#undef d2_ClearWindowChildren
#endif
#if !defined(REBREW_GOLD)
#undef d2_LoadForm
#endif
#if defined(REBREW_GOLD)
#undef d2_DrawPersonTile
#endif
#if defined(REBREW_GOLD)
#undef d2_BuildPersonStatusDesc
#endif
#if defined(REBREW_GOLD)
#undef d2_SetForm
#endif
#if defined(REBREW_GOLD)
#undef d2_LoadForm
#endif

#endif
/* ADDRESS: GOLDDETL 0x00590ae0 */
/* ADDRESS: GOLDDE 0x005a2b60 */
void d2_OpenBeichteDialog(unsigned char* e)
{
	int flag;
	int btnA;
	int btnB;
	int btnC;
	int dlg;
	int amt;
	int v;
	ENTITY_RECORD* me;

	flag = 0;
	btnA = -1;
	btnC = -1;
	btnB = -1;
	if (*(unsigned short*) (e + 0x27) == 0xffff) {
		return;
	}
	amt = gm_CountStraftatenForEntity(((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id);
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "Locations\\Kirche\\Beichte");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x197f));
	if (amt != 0) {
		btnB = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1981), amt));
		d2_SetElementValue(btnB, 2, 6, 2);
		btnA = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1982)));
		btnC = d2_GetWindowListItem(dlg, 1, io_AppendText((char*) (0x1983)));
		flag = 1;
	}
	else {
		io_AppendText((char*) (0x1980));
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && flag != 0) {
			if (d2_CurrentElementId == btnA) {
				me = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]);
				v = ((int (*)(int)) d2_GetControlValue)(btnB);
				if (d2_CheckActionBlocker(me, v) != 0) {
					gm_ModifyHealth(me->entity_id, -v);
					if (*(unsigned short*) (e + 0x27) != 0xffff &&
						*(unsigned short*) (e + 0x27) != gm_LocalPlayerSlot) {
						gm_ModifyHealth(
							((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)].entity_id,
							1
						);
						he_NotifyConfession(
							((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]),
							((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*)
													gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)]),
							(int) e
						);
					}
					gs_ClearTargetStraftaten(me->entity_id, v / 2);
					d2_ShowModalMessageBox((int) txt_TextEntries[6532], 0);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == btnC) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenBeichteDialog, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(dlg);
}

/* ADDRESS: GOLDDETL 0x00590d60 */
/* ADDRESS: GOLDDE 0x005a2de0 */
void d2_RunBeichtstuhlMenu(int building)
{
	int x;

	x = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunBeichtstuhlMenu, 0x67fff) != 0) {
		if (!(d2_SelectedEntityUiFlags & 0x200)) {
			x = RegisterStatusText("contact_BEICHTE", (int) txt_TextEntries[6526], 0x16);
		}
		if (sv_ClickedObjekt != 0 && !(d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt == x) {
			d2_OpenBeichteDialog((unsigned char*) building);
		}
	}
}

/* ADDRESS: GOLD 0x005a2fb0 */
/* ADDRESS: GOLDTL 0x005ac2d0 */
/* ADDRESS: GOLDDETL 0x00590de0 */
/* ADDRESS: GOLDDE 0x005a2e60 */
void d2_RunChurchSermonDialog(char* building)
{
	SERMON_ACTION_PKT pkt;
	char text[0x20];
	char pkt2[0x50];
	SERMON_TARGET_SEL sel;
	int prev;
	int btnState0;
	int btnState2;
	int btnState1;
	char* info;
	int btnCancel;
	char* unit;
	int state;
	int flag;
	char* obj;
	int rc;
	int dlg;
	int i;

	btnState1 = 0;
	btnState2 = 0;
	btnCancel = 0;
	btnState0 = 0;
	if (building == 0) {
		return;
	}
	if (SERMON_OWNER == 0xffff) {
		return;
	}
	if (SERMON_OWNER != gm_LocalPlayerSlot) {
		return;
	}
	obj = (char*) gm_QueryEntities(SERMON_INVENTORY, 1, 0, 0x1b5);
	if (obj == 0) {
		tag7 t;

		t.a = -1;
		t.b = -1;
		t.id = -1;
		obj = cm_GetCommandResult(cm_RequestAllocThemaPredigt(SERMON_BUILDING_ID, t));
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_FlushCommandQueue();
			cm_PollCommandQueue();
			cm_ExecCommand();
		}
	}
	unit = he_StartHandlungSearch(2, 0, 0x2b, 3, SERMON_BUILDING_ID);
	if (unit == 0) {
		pkt.b4 = 0x2b;
		pkt.pos = SERMON_TIME;
		pkt.b36 = 2;
		pkt.f8 = SERMON_CITY_ID;
		pkt.fc = SERMON_BUILDING_ID;
		pkt.b5c = 0;
		rc = cm_SendCopyEntityData(&pkt);
		while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
			main_RunFrameLoop((void*) 0, 0x677c7);
		}
		unit = cm_GetCommandResult(rc);
	}
	info = 0;
	if (obj[0x22] == 0) {
		state = 0;
	}
	else if (obj[0x1c] != -1 && obj[0x1d] != -1 && (info = gm_LookupEntityRecordById(*(int*) (obj + 0x1e))) != 0) {
		state = 2;
	}
	else {
		state = 1;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, SERMON_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	SERMON_BOUNDS(d2_CurrentWindowId);
	flag = 1;
	d2_DialogButtonAction = -1;
	prev = SERMON_TICKS;
	do {
		if ((unsigned int) (SERMON_TICKS - prev) > 0x64 && state != 3) {
			flag = 1;
			prev = SERMON_TICKS;
			obj = (char*) gm_QueryEntities(SERMON_INVENTORY, 1, 0, 0x1b5);
			if (obj == 0 || SERMON_OWNER != gm_LocalPlayerSlot) {
				state = 3;
				flag = 0;
				goto post;
			}
			if (obj[0x22] == 0) {
				state = 0;
			}
			else if (obj[0x1c] != -1 && obj[0x1d] != -1 && *(int*) (obj + 0x1e) != -1) {
				info = gm_LookupEntityRecordById(*(int*) (obj + 0x1e));
				if (info != 0) {
					state = 2;
				}
				else {
					state = 1;
				}
			}
		}
		else if (flag == 0) {
			goto post;
		}
		if (state == 3) {
			goto post;
		}
		btnState0 = -1;
		btnState2 = -1;
		btnState1 = -1;
		btnCancel = -1;
		if (state == 0) {
			d2_SetForm(dlg, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			io_AppendText((char*) (0x19a5), 1, unit + 0x52);
			d2_SetForm(dlg, 2);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			i = io_AppendText((char*) (0x19a6));
			btnState0 = d2_GetWindowListItem(dlg, 2, i);
			btnCancel = d2_GetWindowListItem(dlg, 2, i + 1);
		}
		else if (state == 1) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			io_AppendText((char*) (0x19a0), unit + 0x52);
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			i = io_AppendText((char*) (0x19a1));
			btnState1 = d2_GetWindowListItem(dlg, 2, i);
			btnCancel = d2_GetWindowListItem(dlg, 2, i + 1);
			if (*(int*) (unit + 0x70) > 0) {
				SERMON_ENABLED(btnState1, 0);
			}
			else {
				SERMON_ENABLED(btnState1, 1);
			}
		}
		else if (state == 2) {
			d2_SetForm(dlg, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			io_AppendText(
				(char*) (0x198e),
				unit + 0x52,
				obj[0x1c] + 0x1990,
				obj[0x1d] + 0x1998,
				*(unsigned short*) info
			);
			sel.x = SERMON_WIDTH / 2 - *(short*) (SERMON_FILES + 0x1ebd8) / 2;
			sel.y = 0xc3;
			sel.f30 = 1;
			sel.e = info;
			d2_BuildPersonStatusDesc(&sel);
			d2_DrawPersonCard(sel.x, sel.y, d2_CurrentWindowId, 0x54, &sel, 1);
			d2_SetForm(dlg, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) ((int) SERMON_CLEAR));
			i = io_AppendText((char*) (0x198f));
			btnState2 = d2_GetWindowListItem(dlg, 2, i);
			btnCancel = d2_GetWindowListItem(dlg, 2, i + 1);
			if (*(int*) (unit + 0x70) > 0) {
				SERMON_ENABLED(btnState2, 0);
			}
			else {
				SERMON_ENABLED(btnState2, 1);
			}
		}
		flag = 0;
	post:
		if (io_RightButtonReleased != 0 || state == 3) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btnState0) {
				if (d2_CheckActionBlocker(SERMON_PLAYER, 1) != 0) {
					char v12;

					v12 = 1;
					gm_ModifyHealth(SERMON_PLAYER_ID, -1);
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					((int (*)(unsigned char, unsigned char, unsigned short, char*))
						 cm_AppendPacketFieldDelta)(1, 1, 0x22, &v12);
					rc = ((int (*)(void)) cm_RequestChangeAttribute)();
					flag = 1;
					state = 1;
					while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
						main_RunFrameLoop((void*) 0, 0x677c7);
					}
				}
			}
			else if (d2_CurrentElementId == btnState1) {
				memset(pkt2, 0, 0x50);
				*(int*) (pkt2 + 4) = 0x400;
				*(int*) (pkt2 + 0x10) = 6;
				*(int*) (pkt2 + 8) = SERMON_MASK;
				*(int*) (pkt2 + 0xc) = SERMON_FILTER;
				io_FormatTextBuffer(text, 0x19a2);
				info = d2_OpenTargetPicker(pkt2, text, 0, 0);
				obj = (char*) gm_QueryEntities(SERMON_INVENTORY, 1, 0, 0x1b5);
				if (info != 0 && *(int*) (info + 4) != -1 && obj != 0) {
					char v15;
					char v16;

					v15 = ((int (*)(unsigned short)) gm_RandomMod)(8);
					v16 = ((int (*)(unsigned short)) gm_RandomMod)(8);
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					((int (*)(unsigned char, unsigned char, unsigned short, char*))
						 cm_AppendPacketFieldDelta)(4, 1, 0x1e, info + 4);
					cm_RequestChangeAttribute();
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					((int (*)(unsigned char, unsigned char, unsigned short, char*))
						 cm_AppendPacketFieldDelta)(1, 1, 0x1c, &v15);
					cm_RequestChangeAttribute();
					cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
					((int (*)(unsigned char, unsigned char, unsigned short, char*))
						 cm_AppendPacketFieldDelta)(1, 1, 0x1d, &v16);
					rc = ((int (*)(void)) cm_RequestChangeAttribute)();
					state = 2;
					flag = 1;
					while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
						main_RunFrameLoop((void*) 0, 0x677c7);
					}
				}
			}
			else if (d2_CurrentElementId == btnState2) {
				char c1;
				char c2;
				int id;

				c1 = -1;
				c2 = -1;
				id = -1;
				cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
				((int (*)(unsigned char, unsigned char, unsigned short, char*))
					 cm_AppendPacketFieldDelta)(4, 1, 0x1e, (char*) &id);
				cm_RequestChangeAttribute();
				cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
				((int (*)(unsigned char, unsigned char, unsigned short, char*))
					 cm_AppendPacketFieldDelta)(1, 1, 0x1c, &c1);
				cm_RequestChangeAttribute();
				cm_BeginPacketFieldDelta(obj, SERMON_OBJECT_ID);
				((int (*)(unsigned char, unsigned char, unsigned short, char*))
					 cm_AppendPacketFieldDelta)(1, 1, 0x1d, &c2);
				rc = ((int (*)(void)) cm_RequestChangeAttribute)();
				flag = 1;
				state = 1;
				while (rc != -1 && cm_GetCommandStatus(rc) == 0) {
					main_RunFrameLoop((void*) 0, 0x677c7);
				}
			}
			else if (d2_CurrentElementId == btnCancel) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunChurchSermonDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDDETL 0x00591640 */
/* ADDRESS: GOLDDE 0x005a36c0 */
void d2_RunSchreibstubeMenu(char* e)
{
	int meister;
	int lager;
	int prod;
	int personal;
	int transport;

	meister = 0;
	lager = 0;
	prod = 0;
	personal = 0;
	transport = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSchreibstubeMenu, 0x67fff) != 0) {
		d2_OpenContactEinkaufPanel(e);
		if (d2_SelectedEntityUiFlags & 0x200) {
			prod = RegisterStatusText("contact_PRODUKTION_SCHREIBEN", (int) txt_TextEntries[8110], 0x13);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			personal = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			meister = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
		}
		if (sv_ClickedObjekt != 0 && (d2_SelectedEntityUiFlags & 0x200)) {
			if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(e, "ob_PERSONALBUCH");
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == meister) {
				d2_OpenMeisterbriefDialog(e);
			}
		}
	}
}

/* ADDRESS: GOLDDETL 0x00591790 */
/* ADDRESS: GOLDDE 0x005a3810 */
void d2_RunKircheMenu(char* e, int msg)
{
	int predigt;
	int weih;
	int beicht;
	int spende;

	beicht = 0;
	spende = 0;
	predigt = 0;
	weih = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunKircheMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			predigt = RegisterStatusText("contact_PREDIGT", (int) txt_TextEntries[6541], 0x16);
			weih = RegisterStatusText("ob_WEIHWASSERBECKEN", (int) txt_TextEntries[6517], 0x16);
		}
		if (*(unsigned short*) (e + 0x27) != gm_LocalPlayerSlot && *(unsigned short*) (e + 0x27) != 0xffff) {
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0xf2) != 0) {
				beicht = RegisterStatusText("ob_KIRCHE_BEICHTSTUHLRAUM", (int) txt_TextEntries[6526], 0x16);
			}
			else {
				beicht = 0;
			}
			spende = RegisterStatusText("ob_SPENDENKAESTCHEN", (int) txt_TextEntries[6533], 0x16);
			weih = RegisterStatusText("ob_WEIHWASSERBECKEN", (int) txt_TextEntries[6517], 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (d2_SelectedEntityUiFlags & 0x200) {
				if (sv_ClickedObjekt == predigt) {
					d2_RunChurchSermonDialog(e);
				}
				else if (sv_ClickedObjekt == weih) {
					d2_RunTaufeDialog(e, msg);
				}
			}
			if (*(unsigned short*) (e + 0x27) != gm_LocalPlayerSlot) {
				if (sv_ClickedObjekt == beicht) {
					d2_OpenBeichteDialog(e);
				}
				if (sv_ClickedObjekt == spende) {
					d2_RunKircheSpendenDialog(e);
				}
				if (sv_ClickedObjekt == weih) {
					d2_RunTaufeDialog(e, msg);
				}
			}
		}
		else if (io_LastKeyScancode == 0x30 && gm_AllEntitiesControllable != 0) {
			d2_OpenBeichteDialog(e);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00591930 */
/* ADDRESS: GOLDDE 0x005a39b0 */
void d2_RunKircheAltarMenu(int building, int msg)
{
	int x;
	int y;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKircheAltarMenu, 0x67fff) != 0) {
		x = RegisterStatusText("contact_TOP5", (int) txt_TextEntries[6506], 0x16);
		y = RegisterStatusText("contact_ABLASS", (int) txt_TextEntries[6495], 0x16);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_ShowKircheTop5();
			}
			else if (sv_ClickedObjekt == y) {
				d2_RunAblassDialog(building, msg);
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x005aceb0 */
/* ADDRESS: GOLDDETL 0x005919c0 */
/* ADDRESS: GOLD 0x005a3b90 */
/* ADDRESS: GOLDDE 0x005a3a40 */
void d2_RunKerkerplanDialog(int obj)
{
	char* entry;
	int h;
	int count;

	count = 0;
	if (gm_QueryEntities(((BUILDING_RECORD*) obj)->object_list_head.s32, 1, 0, 0xba) == 0) {
		return;
	}
	h = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, KERKERPLAN_FORM);
	d2_CenterDialogWindows(h);
	d2_SetForm(h, 1);
	io_AppendText((char*) (0x19ad));
	d2_SetForm(h, 1);
	entry = KERKERPLAN_TABLE;
	do {
		if (gm_IsActiveWithoutThievesGuild(entry) != 0) {
			io_AppendText((char*) (0x19ae), count++ + 1, ((ENTITY_SLOT*) entry)->entity_index.u16);
		}
		entry += 0x21c;
	} while ((int) entry < KERKERPLAN_END);
	if (count == 0) {
		io_AppendText((char*) (0x19af));
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunKerkerplanDialog, 0x677c7) != 0);
	d3_EndCameraAndUiMode();
	d2_DestroyForm(h);
}

/* ADDRESS: GOLD 0x005a3c70 */
/* ADDRESS: GOLDTL 0x005acf90 */
/* ADDRESS: GOLDDETL 0x00591aa0 */
/* ADDRESS: GOLDDE 0x005a3b20 */
void d2_RunKerkerplanHotspot(int a, void* msg)
{
	int x;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKerkerplanHotspot, 0x67fff) != 0) {
		x = RegisterStatusText("ob_KERKERPLAN", (int) txt_TextEntries[6572], 0x16);
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_RunKerkerplanDialog(a);
		}
	}
}

/* ADDRESS: GOLDDETL 0x00591b10 */
/* ADDRESS: GOLD 0x005a3ce0 */
/* ADDRESS: GOLDTL 0x005ad000 */
/* ADDRESS: GOLDDE 0x005a3b90 */
void d2_RunKerkermeisterBribeDialog(char* building)
{
	int ctl2;
	Rec18 rec;
	Packet_d2_RunKerkermeisterBribeDialog pkt;
	char buf[0x800];
	char* obj;
	void* dlg;
	int ctl1;
	int id;
	int objid;

	if (amt_FindOfficeSlotByType(0x11, &rec) == 0) {
		return;
	}
	obj = gm_LookupEntityRecordById(rec.x4);
	if (obj == 0) {
		d2_ShowModalMessageBox(txt_TextEntries[6581], 0);
		d3_EndCameraAndUiMode();
		return;
	}
	if (he_StartHandlungSearch(2, 0, 0x39, 2, gm_LocalPlayerSlot) != 0) {
		io_FormatTextBuffer(buf, 0x19b6, *(unsigned short*) obj);
		d2_ShowModalMessageBox(buf, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	dlg = ((void* (*)(int, int, char*) ) d2_LoadForm)(0, 0, "locations\\kerker\\kerker_bestechen");
	d2_CenterDialogWindows((int) dlg);
	d2_SetForm(dlg, 1);
	id = io_AppendText(0x19b1, gm_ActiveTownIndex, gm_ActiveTownIndex, *(unsigned short*) obj);
	ctl1 = d2_GetWindowListItem(dlg, 1, id);
	ctl2 = d2_GetWindowListItem(dlg, 1, id + 1);
	id = gm_SumSlotTreasury(gm_LocalPlayerSlot);
	d2_SetElementValue(ctl1, 0x96, ((int (*)(int, unsigned char)) gm_AmountToUnits)(id, gm_ActiveTownIndex), 0xfa);
	d2_SetOverlayAnimation(0, 0);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == ctl2) {
			objid = *(int*) (obj + 4);
			pkt.type = 0x39;
			pkt.x8 = objid;
			pkt.xc = -1;
			pkt.x36 = 9;
			pkt.x58 = ((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87];
			pkt.x5c = objid;
			pkt.x60 = gm_ConvertUnitsToAmount(((int (*)(int)) d2_GetControlValue)(ctl1), gm_ActiveTownIndex);
			cm_SendLogAction("kerkermeister_bestechen");
			cm_RequestMoveCredits(
				*(int*) (obj + 4),
				((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 0x87],
				gm_ActiveTownIndex,
				pkt.x60
			);
			cm_SendCopyEntityData(&pkt);
			cm_SendTraceEnd("kerkermeister_bestechen");
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunKerkermeisterBribeDialog, 0x677c7) != 0);
	d2_DestroyForm((int) dlg);
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLDTL 0x005ad260 */
/* ADDRESS: GOLDDETL 0x00591d70 */
/* ADDRESS: GOLDDE 0x005a3df0 */
void d2_RunKerkermeisterMenu(char* obj)
{
	int handle;
	int wait;

	handle = 0;
	d2_ClearStatusTextSlots();
	wait = SOUND_FLAG > 0 ? 0x677ff : 0x67fff;
	if (main_RunFrameLoop((int) d2_RunKerkermeisterMenu, wait) == 0) {
		return;
	}
	do {
		if (SOUND_FLAG > 0) {
			handle = RegisterStatusText("contact_BESTECHEN", (int) txt_TextEntries[6576], 0x10);
		}
		if (SOUND_FLAG > 0 && *(int*) &sv_ClickedObjekt != 0 && *(unsigned short*) (obj + 0x27) != 0xffff &&
			*(int*) &sv_ClickedObjekt == handle) {
			d2_RunKerkermeisterBribeDialog(obj);
		}
		wait = SOUND_FLAG > 0 ? 0x677ff : 0x67fff;
	} while (main_RunFrameLoop((int) d2_RunKerkermeisterMenu, wait) != 0);
}

/* ADDRESS: GOLDDETL 0x00591e70 */
/* ADDRESS: GOLD 0x005a4040 */
/* ADDRESS: GOLDDE 0x005a3ef0 */
void d2_RunIdleBuildingInterior0xbb(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunIdleBuildingInterior0xbb, 0x67fff) != 0) {
	}
}

/* ADDRESS: GOLDDETL 0x00591e90 */
/* ADDRESS: GOLDDE 0x005a3f10 */
int d2_ConfirmEinbruch(int unused, char* e)
{
	int r;
	int btn1;
	Packet_d2_ConfirmEinbruch pkt;
	char buf[0x400];
	ENTITY_RECORD* p;
	int dlg;
	int s;
	int btn2;
	int n;
	int i;

	r = 0;
	if (e == 0) {
		return 0;
	}
	p = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)]);
	if (he_HasNoActiveAction0x62(e) == 0) {
		io_FormatTextBuffer(buf, 0x1a92, *(unsigned short*) (e + 0x27), e);
		d2_ShowModalMessageBox(buf, 0);
		return 0;
	}
	if (gm_HasLevelFor(d2_VisitedBuilding, e) == 0) {
		d2_ShowModalMessageBox(txt_TextEntries[6629], 0);
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\diebesgilde_einbruch");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x19e4), p->entity_index, e);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				pkt.type = 0x3f;
				pkt.x36 = 1;
				n = 0;
				pkt.x8 = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])->entity_id;
				pkt.x58 = *(int*) (e + 1);
				pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
				for (i = 0; i < 8; i++) {
					pkt.ids[i] = -1;
				}
				for (i = 0; i < 768; i++) {
					if (((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i])->unk_17c[12] != 0) {
						pkt.ids[n] = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i])->entity_id;
						n++;
					}
				}
				if (n != 0) {
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
				}
				else {
					d2_ShowModalMessageBox(txt_TextEntries[6627], 0);
				}
				sv_ClearObjectSelection();
				d2_DialogCloseRequested = 1;
				r = 1;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmEinbruch, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* ADDRESS: GOLDDETL 0x005920b0 */
/* ADDRESS: GOLDDE 0x005a4130 */
void d2_StartEinbruchTargetSelect(char* building)
{
	Req req;
	char text[0x80];

	if (d2_CheckOwnerBlocked(building) != 0) {
		return;
	}
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	if (building == 0) {
		return;
	}
	d2_InitPlayerBar(building, 0);
	io_FormatTextBuffer(text, 0x19e2);
	req.id = 0x727;
	req.kind = 7;
	req.c = 0xa07443b4;
	req.d = 1;
	d2_RunCityScrollMapDialog(1, &req, text, (void*) d2_ConfirmEinbruch, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}

#define gm_EntitySlotTable (*(Ent_d2_ShowThievesGuildSpyDialog(*)[1]) gm_EntitySlotTable)
/* ADDRESS: GOLDTL 0x005ad640 */
/* ADDRESS: GOLDDETL 0x00592150 */
/* ADDRESS: GOLDDE 0x005a41d0 */
/* ADDRESS: GOLD 0x005a4320 */
int d2_ShowThievesGuildSpyDialog(void* a0, char* obj)
{
	int cnt;
	volatile int ret;
	ObjMsg msg;
	char buf_a[0x100];
	char buf_b[0x400];
	unsigned char* rec;
	TypeRec* typerec;
	int item;
	int n;
	int i;
	int k;
	void* dlg;
	int r1;
	char* t;
	Ent_d2_ShowThievesGuildSpyDialog* ent;

	cnt = 0;
	ret = 0;
	rec = 0;
	if (obj != 0 && *(unsigned short*) (obj + 0x27) != 0xffff) {
		if (he_HasNoActiveAction0x62(obj) == 0) {
			io_FormatTextBuffer(buf_b, 0x1a92, *(unsigned short*) (obj + 0x27), obj);
			d2_ShowModalMessageBox(buf_b, 0);
		}
		else {
			n = 0;
			if (((unsigned char*) d2_VisitedBuilding)) {
				rec = ((unsigned char*) d2_VisitedBuilding);
			}
			else if (d2_InteriorBuilding) {
				rec = d2_InteriorBuilding;
			}
			typerec = &((TypeRec*) lpGebaeudePROT)[((unsigned char*) d2_VisitedBuilding)[0]];
			if (rec) {
				item = gm_QueryEntities(*((int*) (rec + 0x5d)), 1, 0, 0xca);
				while (item) {
					if (*((int*) (item + 0x2a)) != *((int*) (obj + 1))) {
						msg.objs[n] = (unsigned char*) item;
						n = n + 1;
					}
					item = gm_NextEntityQueryMatch();
				}
			}
			for (item = he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x40); item; item = he_fn_Handlung()) {
				for (k = 0; k < n; k++) {
					if (*((int*) (item + 0xac)) == *((int*) (msg.objs[k] + 0x2a))) {
						break;
					}
				}
				if (k >= n) {
					cnt = cnt + 1;
				}
			}
			n = n + cnt;
			if (n >= (typerec->maxcount * 2)) {
				io_FormatTextBuffer(buf_a, 0x19fa, n, ((unsigned char*) d2_VisitedBuilding));
				d2_ShowModalMessageBox(buf_a, 0);
			}
			else {
				ent = &gm_EntitySlotTable[*(unsigned short*) (obj + 0x27)];
				dlg = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_spionage");
				d2_CenterDialogWindows((int) dlg);
				d2_SetOverlayAnimation(0, 0);
				d2_SetForm((int) dlg, 1);
				r1 = io_AppendText((char*) (0x19f7), (int) ent->id, obj);
				cnt = d2_GetWindowListItem((int) dlg, 1, r1);
				r1 = d2_GetWindowListItem((int) dlg, 1, r1 + 1);
				d2_DialogButtonAction = -1;
				do {
					if (io_RightButtonReleased) {
						d2_DialogCloseRequested = 1;
					}
					if (d2_DialogButtonAction != -1) {
						if (d2_CurrentElementId == cnt) {
							for (i = 0; i < 8; i = i + 1) {
								msg.ids[i] = -1;
							}
							msg.type = 0x40;
							msg.value = gm_EntitySlotTable[gm_LocalPlayerSlot].field4;
							msg.flag = 1;
							msg.owner = *((int*) (obj + 1));
							msg.owner2 = *((int*) (((unsigned char*) d2_VisitedBuilding) + 1));
							t = (char*) &gm_EntitySlotTable[0].field4;
							i = 0;
							do {
								if (i >= 8) {
									break;
								}
								if (*((unsigned char*) (t + 0x184))) {
									msg.ids[i] = *((int*) t);
									i = i + 1;
								}
								t = t + 0x21c;
							} while ((int) t < (int) &gm_EntitySlotTable[768].field4);
							if (i) {
								cm_SendCopyEntityData(&msg);
								ret = 1;
								d3snd_PlayWorkerOrderVoice();
							}
							else {
								d2_ShowModalMessageBox(txt_TextEntries[6750], 0);
							}
							d2_DialogCloseRequested = 1;
						}
						else if (d2_CurrentElementId == r1) {
							d2_DialogCloseRequested = 1;
						}
					}
				} while (main_RunFrameLoop(d2_ShowThievesGuildSpyDialog, 0x677c7));
				d2_DestroyForm((int) dlg);
				sv_ClearObjectSelection();
				return ret;
			}
		}
	}
	return 0;
}
#undef gm_EntitySlotTable

/* ADDRESS: GOLDDETL 0x00592460 */
/* ADDRESS: GOLDDE 0x005a44e0 */
void d2_StartThievesGuildSpyPicker(unsigned char* building)
{
	Req req;
	char text[0x400];

	if (d2_CheckOwnerBlocked(building) == 0) {
		memset(&req, 0, sizeof(req));
		req.size = 0x400;
		if (building != 0) {
			d2_InitPlayerBar(building, 0);
			req.id = 0x727;
			req.kind = 7;
			if (*(char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*building].category == 0x13) {
				req.c = 0x90010;
				req.d = 0;
			}
			else {
				req.c = 0xa7fd43b4;
				req.d = 1;
			}
			io_FormatTextBuffer(text, 0x19f6);
			d2_RunCityScrollMapDialog(1, &req, text, d2_ShowThievesGuildSpyDialog, 0);
			d2_RestoreHudAfterDialog();
			sv_ClearObjectSelection();
		}
	}
}

/* ADDRESS: GOLDDETL 0x00592540 */
/* ADDRESS: GOLD 0x005a4710 */
/* ADDRESS: GOLDDE 0x005a45c0 */
void d2_RunDiebesgildeInfoDialog(char* p)
{
	int n;
	int i;
	int back;
	int val[2];
	unsigned char* carts[8];
	int btns[16];
	unsigned char* e;
	unsigned char* q;
	int refresh;
	int grp;
	int d;
	int j;
	int b;
	int r;

	refresh = 1;
	n = 0;
	grp = -1;
	d = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, GUILD_FORM);
	d2_CenterDialogWindows(d);
	d2_SetForm(d, 1);
	io_AppendText((char*) (0x19fb));
	d2_SetOverlayAnimation(0, 0);
	d2_ResetSelectionAndInput();
	d2_SetForm(d, 3);
	back = d2_GetWindowListItem(d, 3, io_AppendText((char*) (0x1ba6)));
	d2_AddWindowScrollButtons(-1, -1, GUILD_WINDOW, GUILD_CHILD(d, 2), 0x767);
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (refresh != 0) {
			memset(carts, 0, sizeof(carts));
			if (grp != -1) {
				d2_ClearRadioGroup(grp);
				grp = -1;
			}
			d2_SetForm(d, 2);
			io_AppendText(GUILD_CLEAR);
			j = 0;
			for (e = gm_QueryEntities(((BUILDING_RECORD*) p)->object_list_head.s32, 1, 0, 0xca); e != 0 && j < 8;
				 e = gm_NextEntityQueryMatch()) {
				q = ((unsigned char* (*)(int, ...)) gm_StartFilteredEntitySearch)(1, 1, *(int*) (e + 0x2a));
				if (q != 0 && ((BUILDING_RECORD*) q)->slot_index.u16 != 0xffff) {
					carts[j] = e;
					j++;
				}
			}
			for (i = 0; i < 8; i++) {
				e = carts[i];
				if (e != 0) {
					q = ((unsigned char* (*)(int, ...)) gm_StartFilteredEntitySearch)(1, 1, *(int*) (e + 0x2a));
					if (q != 0) {
						if (((BUILDING_RECORD*) q)->slot_index.u16 == 0xffff) {
							continue;
						}
						gm_EvalEntityInventoryValue(q, val);
						b = d2_GetWindowListItem(
							d,
							2,
							io_AppendText(
								(char*) (0x19fc),
								*q + 0x427,
								((BUILDING_RECORD*) q)->slot_index.u16,
								q,
								e + 0x1c,
								val[0],
								val[1],
								e[0x37],
								e[0x36]
							)
						);
						btns[n] = b;
						GUILD_OBJECT(b) = q;
						if (grp == -1) {
							grp = d2_CreateRadioGroup(1, b);
							GUILD_SHOWN(b) = 1;
							GUILD_ACTIVE(b) = 1;
							GUILD_OBJECT(b) = q;
							GUILD_SELECTION(grp) = 0;
							n++;
						}
						else {
							d2_AddToRadioGroup(grp, b);
							n++;
						}
					}
					else {
						cm_RequestFreeEntity(*(int*) (e + 2));
					}
				}
			}
			refresh = 0;
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == back && grp != -1) {
			i = d2_GetRadioGroupSelection(grp);
			if (i >= 0) {
				r = ((int (*)(int, int, int))
						 cm_SendRemoveLinkedObject)(((BUILDING_RECORD*) p)->entity_id.s32, -1, *(int*) (carts[i] + 2));
				while (cm_GetCommandStatus(r) == 0) {
					cm_StepCommandQueue();
				}
				refresh = 1;
			}
		}
	} while (main_RunFrameLoop(d2_RunDiebesgildeInfoDialog, 0x677c7) != 0);
	if (grp != -1) {
		d2_ClearRadioGroup(grp);
	}
	d3_EndCameraAndUiMode();
	d2_DestroyForm(d);
}

/* ADDRESS: GOLD 0x005a4a20 */
/* ADDRESS: GOLDDETL 0x00592850 */
/* ADDRESS: GOLDDE 0x005a48d0 */
int d2_OpenTaschendiebstahlDialog(int unused, char* e)
{
	int r;
	int btn1;
	int btn2;
	Packet_d2_OpenTaschendiebstahlDialog pkt;
	int dlg;
	int s;
	char* p;
	int n;
	int i;

	r = 0;
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\taschendiebstahl");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x19ee), *(unsigned short*) (e + 0x27), e);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				for (p = ((char* (*)(int, int, int, int, int, int, int) ) he_StartHandlungSearch)(
						 3,
						 0,
						 0x49,
						 2,
						 *(unsigned short*) (d2_VisitedBuilding + 0x27),
						 3,
						 *(int*) (d2_VisitedBuilding + 1)
					 );
					 p != 0;
					 p = he_fn_Handlung()) {
					if (((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (e + 1)) {
						break;
					}
				}
				if (p == 0) {
					pkt.type = 0x49;
					pkt.x8 =
						(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (d2_VisitedBuilding + 0x27)]
							   .entity_id);
					pkt.xc = *(int*) (d2_VisitedBuilding + 1);
					pkt.name = (*&gm_GameTime);
					pkt.x36 = 1;
					pkt.x58 = *(int*) (e + 1);
					pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
					for (i = 0; i < 8; i++) {
						pkt.ids[i] = -1;
					}
					n = 0;
					for (i = 0; i < 32; i++) {
						if (n >= 8) {
							break;
						}
						if (((Player_d2_OpenTaschendiebstahlDialog**) ch_ContextCharacters)[i] != 0 &&
							((Player_d2_OpenTaschendiebstahlDialog**) ch_ContextCharacters)[i]->x188 != 0) {
							pkt.ids[n] = ((Player_d2_OpenTaschendiebstahlDialog**) ch_ContextCharacters)[i]->x4;
							n++;
						}
					}
					if (n == 0) {
						d2_ShowModalMessageBox((int) txt_TextEntries[6729], 0);
					}
					else {
						r = 1;
						cm_SendCopyEntityData(&pkt);
						d3snd_PlayWorkerOrderVoice();
						d2_DialogCloseRequested = 2;
					}
				}
				else {
					r = 1;
					d2_DialogCloseRequested = 2;
					for (i = 0; i < 32; i++) {
						if (((Player_d2_OpenTaschendiebstahlDialog**) ch_ContextCharacters)[i] != 0 &&
							((Player_d2_OpenTaschendiebstahlDialog**) ch_ContextCharacters)[i]->x188 != 0) {
							((void (*)(int, int, int, char*)) he_AssignActionSlot)(
								0,
								0,
								((Player_d2_OpenTaschendiebstahlDialog**) ch_ContextCharacters)[i]->x0,
								p
							);
						}
					}
				}
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_OpenTaschendiebstahlDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return r;
}

/* ADDRESS: GOLDDETL 0x00592ab0 */
/* ADDRESS: GOLDDE 0x005a4b30 */
void d2_OpenAngriffDialog(int a)
{
	Req req;

	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 7;
	req.c = 0x90010;
	d2_InitPlayerBar(a, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6637], (void*) d2_OpenTaschendiebstahlDialog, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}

/* ADDRESS: GOLDTL 0x005ae000 */
/* ADDRESS: GOLD 0x005a4ce0 */
/* ADDRESS: GOLDDE 0x005a4b90 */
/* ADDRESS: GOLDDETL 0x00592b10 */
void d2_ShowTaschendiebstahlDialog(char* obj)
{
	char packet[0xf8];
	int* ids;
	char* e;
	int dlg;
	int n;
	int i;
	int r;
	int idx;

	r = d2_CheckOwnerBlocked(obj);
	if (r != 0) {
		return;
	}
	d2_InitPlayerBar(obj, 0);
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\taschendiebstahl");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x19f0));
	d2_DialogButtonAction = -1;
	ids = (int*) (packet + 0x38);
	for (i = 0; i < 6; i++) {
		ids[i] = -1;
	}
	n = 0;
	do {
		d2_UpdateBuildingWorkerSlots(obj);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == D2_ACTION_CONFIRM) {
				for (e = (char*) ch_ContextCharacters; (int) e < (int) (ch_ContextCharacters + 32) && n < 6; e += 4) {
					char* p;

					p = *(char**) e;
					if (p != 0 && p[0x188] != 0) {
						ids[n] = *(int*) (p + 4);
						n++;
					}
				}
				if (n != 0) {
					idx = *(unsigned short*) (obj + 0x27);
					packet[4] = 0x61;
					((HE_MESSAGE_HEADER*) packet)->f_8.s32 =
						*(int*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]) + 4);
					((HE_MESSAGE_HEADER*) packet)->f_c.s32 = *(int*) (obj + 1);
					((HE_MESSAGE_HEADER*) packet)->game_time = gm_GameTime.a;
					((HE_MESSAGE_HEADER*) packet)->game_time_hour.s32 = gm_GameTime.b;
					((HE_MESSAGE_HEADER*) packet)->game_time_slice = gm_GameTime.c;
					((HE_MESSAGE_HEADER*) packet)->game_time_tail.u16 = gm_GameTime.d;
					packet[0x36] = 1;
					*(int*) (packet + 0x80) = *(int*) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]) + 4);
					cm_SendCopyEntityData((int) packet);
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					d2_DialogCloseRequested = 1;
				}
				else {
					d2_ShowModalMessageBox((int) txt_TextEntries[6627], 0);
				}
			}
			else if (d2_DialogButtonAction == 1) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((int) d2_ShowTaschendiebstahlDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d2_RestoreHudAfterDialog();
	d3_EndCameraAndUiMode();
}

#if defined(REBREW_GOLD)
/* Gold 0x449690 saves the sibling at +0x1f0. TL uses +0x1f4. */
#define d3_FindSceneObject(root, flags, ptr, name)                                                                     \
	d3_FindSceneObject((char*) (root), (flags), (char*) (ptr), (char*) (name))
#endif
#if !defined(REBREW_GOLD)
#define d3_FindSceneObject ((int (*)(int, int, int, char*)) d3_FindSceneObject)
#endif
/* ADDRESS: GOLDDETL 0x00592cc0 */
/* ADDRESS: GOLDDE 0x005a4d40 */
void d2_RunRaeuberlagerMenu(unsigned char* building)
{
	int a;
	int b;
	int c;
	int d;
	int e;
	int f;
	int g;
	int r;
	Shop* t;

	d = 0;
	a = 0;
	b = 0;
	c = 0;
	g = 0;
	f = 0;
	e = 0;
	d2_ClearStatusTextSlots();
	t = &((Shop*) lpGebaeudePROT)[building[0]];
	if (t->x247 >= 2) {
		r = (int) d3_FindSceneObject(0, 0xc0, 0, "ub_GROSSSCHWERT");
		if (r != 0) {
			((void (*)(int, int)) d3_SetSubtreeVisible)(r, 1);
		}
	}
	else {
		r = (int) d3_FindSceneObject(0, 0xc0, 0, "ub_GROSSSCHWERT");
		if (r != 0) {
			((void (*)(int, int)) d3_SetSubtreeVisible)(r, 0);
		}
	}
	if (main_RunFrameLoop((void*) d2_RunRaeuberlagerMenu, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_EINBRUCH", (int) txt_TextEntries[6625], 0x17);
				b = RegisterStatusText("contact_GEBAEUDE_AUSSPIONIEREN", (int) txt_TextEntries[6645], 0x17);
				if (t->x247 >= 2) {
					c = RegisterStatusText("contact_ANGRIFF", (int) txt_TextEntries[8058], 0x17);
				}
				d = RegisterStatusText("contact_TASCHENDIEBSTAHL", (int) txt_TextEntries[8086], 0x17);
				e = RegisterStatusText("ob_INFORMATIONSPERGAMENT", (int) txt_TextEntries[TXT_DIEBESGILDE_INFO], 0x16);
			}
			if (d2_SelectedEntityUiFlags & 0x400) {
				f = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
				g = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
			}
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == a) {
					d2_StartEinbruchTargetSelect(building);
				}
				else if (sv_ClickedObjekt == b) {
					d2_StartThievesGuildSpyPicker(building);
				}
				else if (sv_ClickedObjekt == c) {
					d2_OpenAngriffDialog(building);
				}
				else if (sv_ClickedObjekt == d) {
					d2_ShowTaschendiebstahlDialog(building);
				}
				else if (sv_ClickedObjekt == f) {
					d2_ShowPersonalbuch(building, "ob_PERSONALBUCH");
				}
				else if (sv_ClickedObjekt == e) {
					d2_RunDiebesgildeInfoDialog(building);
				}
				else if (sv_ClickedObjekt == g) {
					d2_OpenMeisterbriefDialog(building);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRaeuberlagerMenu, 0x67fff) != 0);
	}
}
#if !defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif
#if defined(REBREW_GOLD)
#undef d3_FindSceneObject
#endif

/* ADDRESS: GOLDDETL 0x00592ed0 */
/* ADDRESS: GOLD 0x005a50a0 */
/* ADDRESS: GOLDDE 0x005a4f50 */
void d2_RunIdleBuildingInterior0x4d(void)
{
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((int) d2_RunIdleBuildingInterior0x4d, 0x67fff) != 0) {
	}
}

/* ADDRESS: GOLDDETL 0x00592ef0 */
/* ADDRESS: GOLDDE 0x005a4f70 */
void d2_RunWachstubeMenu(char* e)
{
	int lager;
	int transport;
	int ausruesten;
	int regen;

	lager = 0;
	transport = 0;
	ausruesten = 0;
	regen = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunWachstubeMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			ausruesten = RegisterStatusText("contact_AUSRUESTEN", (int) txt_TextEntries[8062], 0xd);
			regen = RegisterStatusText("contact_REGENERATION", (int) txt_TextEntries[8082], 0x17);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (sv_SelectedBuilding + 0x14));
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == ausruesten) {
				d2_RunEquipmentDialog(e);
			}
			else if (sv_ClickedObjekt == regen) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d2_RunDiebesgildeTraining(char* e)
{
	int dlg;
	int i;

	if (d2_CheckOwnerBlocked(e) == 0) {
		dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\diebesgilde_trainieren");
		d2_ResetTrainingRows(e);
		d2_SetOverlayAnimation(0, 0);
		do {
			d2_UpdateTrainingRows(dlg, 2);
			if (io_RightButtonReleased != 0) {
				if (CountDisplayCounters() == 0) {
					d2_DialogCloseRequested = 1;
				}
				else {
					for (i = 0; i < 32; i++) {
						if (d2_TrainingRows[i].row_element != -1 &&
							((int (*)(int)) d2_GetControlValue)(d2_TrainingRows[i].row_element) != 0) {
							d2_SetElementValue(d2_TrainingRows[i].row_element, 0);
						}
					}
					ResetDisplayCounters();
				}
			}
			if (d2_DialogButtonAction != -1 && d2_DialogButtonAction == 0x113) {
				for (i = 0; i < 32; i++) {
					if (d2_TrainingRows[i].row_element != -1 &&
						((int (*)(int)) d2_GetControlValue)(d2_TrainingRows[i].row_element) != 0) {
						d2_SetElementValue(d2_TrainingRows[i].row_element, 0);
					}
				}
				ResetDisplayCounters();
			}
		} while (main_RunFrameLoop((void*) d2_RunDiebesgildeTraining, 0x677c7) != 0);
		d2_DestroyForm(dlg);
		d3_EndCameraAndUiMode();
	}
}

#endif
/* ADDRESS: GOLDDETL 0x00593000 */
/* ADDRESS: GOLDDE 0x005a5080 */
void d2_RunWachstubeRegenMenu(int building)
{
	int a;
	int b;

	a = 0;
	b = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunWachstubeRegenMenu, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0xc);
				b = RegisterStatusText("contact_NACHT", (int) txt_TextEntries[6724], 0xc);
			}
			if ((d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == a || sv_ClickedObjekt == b) {
					d2_RunWorkerTrainingDialog((unsigned char*) building);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunWachstubeRegenMenu, 0x67fff) != 0);
	}
}

/* ADDRESS: GOLDTL 0x005ae6a0 */
/* ADDRESS: GOLDDETL 0x005930a0 */
/* ADDRESS: GOLDDE 0x005a5120 */
/* ADDRESS: GOLD 0x005a5270 */
int d2_RunEntfuehrungDialog(void* target_entity)
{
	char msg[0xf8];
	char text[2048];
	F8 f;
	BUILDING_RECORD* p;
	int found;
	int dialogId;
	int text_index;
	int cancel_button_id;
	int confirm_button_id;
	int k;
	int i;
	int res;

	res = 0;
	if (target_entity == 0) {
		return 0;
	}
	if (d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot], 3) != 0 &&
		(*(int*) ((char*) target_entity + 0x16c) == 0 ||
		 *(unsigned short*) (*(int*) ((char*) target_entity + 0x16c) + 0x27) != *(unsigned short*) target_entity)) {
		if (*(unsigned char*) ((char*) target_entity + 0x1b1) != 0) {
			io_FormatTextBuffer(text, 0x19ba, *(unsigned short*) target_entity);
			d2_ShowModalMessageBox(text, 0);
			return 0;
		}
		if (*(void**) ((char*) target_entity + 0x170) == 0) {
			f.mask = 0x4080a0;
			f.b = 0;
			if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
					 ai_FindEntityInFavorRange)(target_entity, 0, f, 0, 100.0f, &found) == 0) {
				return 0;
			}
			p = ((BUILDING_RECORD * (*)(int, int, int) ) gm_StartFilteredEntitySearch)(1, 1, found);
		}
		else {
			p = *(void**) ((char*) target_entity + 0x170);
		}
		dialogId = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "locations\\diebesgilde\\diebesgilde_entfuehrung");
		d2_CenterDialogWindows(dialogId);
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(dialogId, 1);
		text_index =
			io_AppendText((char*) (0x19b9), *(unsigned short*) target_entity, 3, *(unsigned short*) target_entity);
		confirm_button_id = d2_GetWindowListItem(dialogId, 1, text_index);
		cancel_button_id = d2_GetWindowListItem(dialogId, 1, text_index + 1);
		*&d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (*&d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == confirm_button_id) {
					k = 0;
					for (i = 0; i < 0x3e; i++) {
						((int*) msg)[i] = 0;
					}
					((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x3c;
					((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
						((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id;
					*(int*) (msg + 0x58) = *(int*) ((char*) target_entity + 4);
					*(int*) (msg + 0x5c) = p->entity_id.s32;
					*(int*) (msg + 0x60) = *(int*) (*(int*) &d2_VisitedBuilding + 1);
					for (i = 0; i < 8; i++) {
						*(int*) (msg + 0x38 + i * 4) = -1;
					}
					for (i = 0; i < 768; i++) {
						if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[0x0c] != 0) {
							*(int*) (msg + 0x38 + k * 4) = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
							k++;
						}
					}
					if (k == 0) {
						d2_ShowModalMessageBox((void*) txt_TextEntries[6627], 0);
						*&d2_DialogButtonAction = -1;
					}
					else {
						cm_SendCopyEntityData(msg);
						cm_RequestModifyHealth(
							((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id,
							-3
						);
						gm_TryRecordCrime(
							0x1a,
							1,
							((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id,
							*(int*) ((char*) target_entity + 4),
							-1
						);
						d3snd_PlayWorkerOrderVoice();
						sv_ClearObjectSelection();
						res = 1;
						d2_DialogCloseRequested = 3;
					}
				}
				else if (d2_CurrentElementId == cancel_button_id) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunEntfuehrungDialog, 0x677c7) != 0);
		d2_DestroyForm(dialogId);
		return res;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00593360 */
/* ADDRESS: GOLDDE 0x005a53e0 */
void d2_StartEntfuehrungDialog(char* building)
{
	Req req;
	char text[0x40];
	char* p;
	char* q;

	if (d2_CheckOwnerBlocked(building) != 0) {
		return;
	}
	for (p = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x3c); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_b4.s32 == *(int*) (building + 1)) {
			d2_ShowModalMessageBox((int) txt_TextEntries[6587], 0);
			return;
		}
	}
	for (p = ((char* (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x3d); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_b0 == *(int*) (building + 1)) {
			q = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_ac.s32);
			if (q != 0 && (unsigned char) q[0x1b1] > 0) {
				d2_ShowModalMessageBox((int) txt_TextEntries[6587], 0);
				return;
			}
			((HE_ACTION_RECORD*) p)->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, p);
		}
	}
	memset(&req, 0, sizeof(req));
	memset(&req.pad[2], -1, 0x20);
	req.a = 0;
	req.size = 0x400;
	req.kind = 6;
	req.c = (*(int*) &gm_TargetPersonTypeMask);
	req.d = ((int*) &gm_TargetPersonTypeMask)[1];
	io_FormatTextBuffer(text, 0x19b8);
	d2_InitPlayerBar(building, 0);
	d2_OpenTargetPicker(&req, text, 0, (void*) d2_RunEntfuehrungDialog);
	d2_RestoreHudAfterDialog();
	d3_EndCameraAndUiMode();
}

#if !defined(REBREW_GOLD)
#define d2_DestroyForm ((int (*)(int)) d2_DestroyForm)
#endif
/* ADDRESS: GOLDTL 0x005aeab0 */
/* ADDRESS: GOLDDETL 0x005934b0 */
/* ADDRESS: GOLD 0x005a5680 */
/* ADDRESS: GOLDDE 0x005a5530 */
void d2_RunLoesegeldDialog(char* rec)
{
	char text[0x400];
	char line[0x200];
	char note[0x200];
	char pkt[0xf8];
	ENTITY_SLOT* ent;
	HE_ACTION_RECORD* act;
	char* ctx;
	unsigned char cls;
	int v;
	int cnt;
	int b1;
	int b2;
	int b3;
	int flags;
	float weight;
	double prob;

	weight = 0.0f;
	if (d2_CheckOwnerBlocked(rec) != 0) {
		return;
	}
	ent = gm_LookupEntityRecordById(((BUILDING_RECORD*) rec)->f_65.s32);
	if (ent == 0) {
		d2_ShowModalMessageBox(RANSOM_MISSING, 0);
		return;
	}
	act = ((HE_ACTION_RECORD * (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x3e);
	while (act != 0) {
		if (act->f_ac.s32 == ent->entity_id.s32) {
			io_FormatTextBuffer(text, 0x19c9, ent->entity_index.u16);
			d2_ShowModalMessageBox(text, 0);
			return;
		}
		act = he_fn_Handlung();
	}
	act = ((HE_ACTION_RECORD * (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x3d);
	while (act != 0) {
		if (act->f_ac.s32 == ent->entity_id.s32) {
			break;
		}
		act = he_fn_Handlung();
	}
	if (act == 0) {
		d2_ShowModalMessageBox(RANSOM_NO_ACTION, 0);
		return;
	}
	cls = ent->f_1b1.u8;
	if (cls >= 4) {
		weight = 0.1f;
	}
	else if (cls == 3) {
		weight = 0.06f;
	}
	else if (cls == 2) {
		weight = 0.04f;
	}
	else if (cls == 1) {
		weight = 0.02f;
	}
	v = gm_CalcPersonWealth(ent->entity_index.u16);
	prob = (int) (float) v;
	if ((((double (*)(void)) gm_RandomFloat01)() * 0.5 + RANSOM_OFFSET) * RANSOM_LIMIT < prob) {
		prob = (((double (*)(void)) gm_RandomFloat01)() * 0.5 + RANSOM_OFFSET) * RANSOM_LIMIT;
	}
	cnt = prob;
	cnt = ((double) cnt * (double) weight);
	ctx = (char*) ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, RANSOM_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows((int) ctx);
	d2_SetForm((int) ctx, 1);

	v = io_AppendText(
		(char*) (0x19c4),
		ent->entity_index.u16,
		(int) (((char*) act) + 0xb4),
		2,
		cnt,
		ent->entity_index.u16,
		ent->entity_index.u16
	);
	b1 = d2_GetWindowListItem((int) ctx, 1, v);
	b2 = d2_GetWindowListItem((int) ctx, 1, v + 1);
	b3 = d2_GetWindowListItem((int) ctx, 1, v + 2);
	d2_DialogButtonAction = -1;
	for (;;) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == b1) {
				int entityId = ent->entity_id.s32;
				((HE_MESSAGE_HEADER*) pkt)->f_8.s32 = entityId;
				((HE_MESSAGE_HEADER*) pkt)->f_c.s32 = ((BUILDING_RECORD*) rec)->entity_id.s32;
				*(int*) (pkt + 0x58) = entityId;
				((HE_MESSAGE_HEADER*) pkt)->f_4.u8 = 0x3e;
				((HE_MESSAGE_HEADER*) pkt)->f_36.u8 = 9;
				*(int*) (pkt + 0x60) = cnt;
				*(int*) (pkt + 0x5c) = RANSOM_ENTITY_ID(gm_LocalPlayerSlot);
				cm_SendCopyEntityData(pkt);
				io_FormatTextBuffer(note, 0x19c5, cnt, ent->entity_index.u16);
				d2_ShowModalMessageBox(note, 0);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b2) {
				flags = -1;
				cm_BeginPacketFieldDelta(rec, ((BUILDING_RECORD*) rec)->entity_id.s32);
				cm_AppendPacketFieldDelta(4, 1, (rec - RANSOM_DELTA_BASE) + 0x65, &flags);
				cm_RequestChangeAttribute();
				cm_SendBlockCharacter(ent->entity_id.s32, -(int) ent->f_1b1.u8, 0);
				io_FormatTextBuffer(line, 0x19c6, ent->entity_index.u16);
				d2_ShowModalMessageBox(line, 0);
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == b3) {
				io_FormatTextBuffer(text, 0x19c7, ent->entity_index.u16);
				d2_ShowModalMessageBox(text, 0);
				d2_DialogCloseRequested = 1;
			}
		}
		if (main_RunFrameLoop((void*) d2_RunLoesegeldDialog, 0x677c7) == 0) {
			d3_EndCameraAndUiMode();
			d2_DestroyForm((int) ctx);
			return;
		}
	}
}
#if !defined(REBREW_GOLD)
#undef d2_DestroyForm
#endif

/* ADDRESS: GOLD 0x005a5a60 */
/* ADDRESS: GOLDTL 0x005aee90 */
/* ADDRESS: GOLDDETL 0x00593890 */
/* ADDRESS: GOLDDE 0x005a5910 */
void d2_AttemptThiefRescue(char* rec)
{
	char text[0x400];
	char line[0x400];
	float f;
	int a;
	int b;
	ENTITY_SLOT* ent;
	ENTITY_SLOT* ent2;
	HE_ACTION_RECORD* act;

	ent = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 540);
	ent2 = (ENTITY_SLOT*) ((int) &gm_EntitySlotTable + (unsigned int) *(unsigned short*) (rec + 0x27) * 540);
	d2_SetOverlayAnimation(0, 0);
	io_FormatTextBuffer(text, 0x3fea, ent->f_1b1.u8 * 2);
	if (((int (*)(char*, int)) d2_ShowModalMessageBox)(text, 0x11) == 0) {
		goto done;
	}
	if (d2_CheckActionBlocker((char*) ent, ent->f_1b1.u8 * 2) == 0) {
		goto done;
	}
	f = gm_GetEntitySkill((char*) ent, 4);
	f = gm_GetEntitySkill((char*) ent, 3) + f;
	f = gm_GetEntitySkill((char*) ent, 2) + f;
	f = f * 0.2f + 0.15f;
	cm_RequestModifyHealth(ent->entity_id.s32, -(int) ent->f_1b1.u8 * 2);
	if (gm_RandomFloat01() < f) {
		int flags = -1;

		cm_BeginPacketFieldDelta(rec, *(int*) (rec + 1));
		cm_AppendPacketFieldDelta(4, 1, (rec - cm_PacketDeltaBase) + 0x65, &flags);
		cm_RequestChangeAttribute();
		cm_SendBlockCharacter(ent->entity_id.s32, -(int) ent->f_1b1.u8, 0);
		if (ent->character_instance.s32 != 0) {
			if (he_GetEntityHomeTarget((char*) ent, &a, &b, 0) != 0) {
				ch_StartMovement(ent->entity_id.s32, a, b, 0, 0, "L\xf6segeld");
			}
		}
		act = ((HE_ACTION_RECORD * (*)(int, int, int) ) he_StartHandlungSearch)(1, 0, 0x3d);
		while (act != 0) {
			if (act->f_b0 == *(int*) (rec + 1) && ent->entity_id.s32 == act->f_ac.s32) {
				break;
			}
			act = he_fn_Handlung();
		}
		if (act != 0) {
			act->pending_command_id = ((int (*)(int, char*)) cm_SendSetHE)(-1, (char*) act);
		}
		io_FormatTextBuffer(line, 0x3feb);
		((void (*)(int, int, char*, unsigned char, int, char*))
			 he_PostEntityMessage)(ent->entity_id.s32, -1, line, 0, 0x5f3, 0);
		io_FormatTextBuffer(line, 0x3fed, ent->entity_index.u16);
		((void (*)(int, int, char*, unsigned char, int, char*))
			 he_PostEntityMessage)(ent2->entity_id.s32, -1, line, 0, 0x5f3, 0);
		d3_EndCameraAndUiMode();
		return;
	}
	io_FormatTextBuffer(text, 0x3fec);
	((void (*)(int, int, char*, unsigned char, int, char*))
		 he_PostEntityMessage)(ent->entity_id.s32, -1, text, 0, 0x5f3, 0);
	io_FormatTextBuffer(text, 0x3fee, ent->entity_index.u16);
	((void (*)(int, int, char*, unsigned char, int, char*))
		 he_PostEntityMessage)(ent2->entity_id.s32, -1, text, 0, 0x5f3, 0);
done:
	d3_EndCameraAndUiMode();
}

/* ADDRESS: GOLD 0x005a5d10 */
/* ADDRESS: GOLDDE 0x005a5bc0 */
/* ADDRESS: GOLDDETL 0x00593b40 */
/* ADDRESS: GOLDTL 0x005af140 */
void d2_RunKerkerZelleMenu(char* record, char* universe)
{
	char* entity;
	int abduct, ransom, rescue, created;
	int id;
	unsigned char kind;
	char* character;
	int destination;
	int clicked;

	abduct = 0;
	ransom = 0;
	rescue = 0;
	entity = 0;
	created = 0;
	id = *(int*) (record + 0x65);
	if (id != -1 && (entity = gm_LookupEntityRecordById(id)) != 0) {
		if (*(char**) (entity + 0x184) == 0 && (kind = entity[2]) != 6 && kind != 7) {
			created = ch_SpawnEntityCharacter(entity, d3_CurrentContextIndex, 0, 0, 0, "dummy_EINGANG_ZELLE");
		}
		character = *(char**) (entity + 0x184);
		if (character != 0) {
			destination = *(int*) (universe + 2);
			if (*(int*) (character + 0x30) != destination) {
				cm_RequestChrMoveToUniverse(
					*(int*) (entity + 4),
					*(int*) (record + 1),
					destination,
					"dummy_EINGANG_ZELLE"
				);
			}
		}
	}

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKerkerZelleMenu, 0x67fff)) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			abduct = RegisterStatusText("contact_ENTFUEHREN", (int) txt_TextEntries[6583], 0x16);
			ransom = RegisterStatusText("contact_LOESEGELD", (int) txt_TextEntries[6595], 0x16);
		}
		if (entity && ((EntityIdRecord*) gm_EntityIdField)[gm_LocalPlayerSlot].id == *(int*) (entity + 4) &&
			(unsigned char) entity[0x1b1] > 0) {
			rescue = RegisterStatusText("contact_AUSBRECHEN", (int) txt_TextEntries[16367], 0x16);
		}
		clicked = sv_ClickedObjekt;
		if (clicked != 0) {
			if (clicked == abduct) {
				d2_StartEntfuehrungDialog(record);
			}
			else if (clicked == ransom) {
				d2_RunLoesegeldDialog(record);
			}
			else if (clicked == rescue) {
				d2_AttemptThiefRescue(record);
			}
		}
	}

	if (created != 0 && entity != 0) {
		ch_DestroyCharacter(created);
		*(char**) (entity + 0x184) = 0;
	}
}

/* Inferred name from the selection dialog and production-command packet. */
/* ADDRESS: GOLDDETL 0x00593cf0 */
/* ADDRESS: GOLDDE 0x005a5d70 */
int ConfirmProductionSelection(int unused, char* a)
{
	int btn1;
	Packet_ConfirmProductionSelection pkt;
	int i;
	int n;
	int dlg;
	int s;
	int btn2;

	if (a == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[12] != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6750], 0);
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a69));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				n = 0;
				memset(pkt.ids, 0xff, sizeof(pkt.ids));
				for (i = 0; i < 768; i++) {
					if (n >= 4) {
						break;
					}
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[12] != 0) {
						pkt.ids[n] = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
						n++;
					}
				}
				if (n != 0) {
					pkt.type = 0x43;
					pkt.x36 = 2;
					pkt.x8 = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					pkt.x58 = *(int*) (a + 1);
					pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
					for (; n < 4; n++) {
						pkt.ids[n] = -1;
					}
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
				}
				sv_ClearObjectSelection();
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) ConfirmProductionSelection, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
	return 1;
}

/* ADDRESS: GOLDDETL 0x00593ee0 */
/* ADDRESS: GOLDDE 0x005a5f60 */
void d2_ShowProductionSelection(char* a)
{
	Req req;

	if (d2_CheckOwnerBlocked(a) != 0) {
		return;
	}
	memset(&req, 0, sizeof(req));
	req.size = 0x400;
	req.kind = 2;
	req.c = 0;
	if (a == 0) {
		return;
	}
	d2_InitPlayerBar(a, 0);
	d2_RunCityScrollMapDialog(1, &req, (int) txt_TextEntries[6760], (void*) ConfirmProductionSelection, 0);
	d2_RestoreHudAfterDialog();
	sv_ClearObjectSelection();
}

/* ADDRESS: GOLDTL 0x005af550 */
/* ADDRESS: GOLDDETL 0x00593f50 */
/* ADDRESS: GOLDDE 0x005a5fd0 */
/* ADDRESS: GOLD 0x005a6120 */
int d2_RunStadtwacheDispatchDialog(int unused, char* param)
{
	Packet_d2_RunStadtwacheDispatchDialog pkt;
	char buf[0x400];
	int flag;
	int count;
	int btn2;
	int btn1;
	int dlg;
	int btn;
	int i;
	int n;

	flag = 0;
	if (param == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6750], 0);
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	btn = io_AppendText((char*) (0x1a6d), param);
	btn1 = d2_GetWindowListItem(dlg, 1, btn);
	btn2 = d2_GetWindowListItem(dlg, 1, btn + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				n = 0;
				memset(pkt.ids, 0xff, sizeof(pkt.ids));
				for (i = 0; i < 768; i++) {
					if (n >= 6) {
						break;
					}
					if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
						pkt.ids[n] = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_id;
						n++;
					}
				}
				if (n != 0) {
					count = 0;
					pkt.type = 0x44;
					pkt.x8 = ((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
					pkt.x36 = 2;
					pkt.x58 = *(int*) (param + 1);
					pkt.x5c = *(int*) (d2_VisitedBuilding + 1);
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
					flag = 1;
					for (i = 0; i < 768; i++) {
						if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
							count++;
						}
					}
					if (count > 6) {
						io_FormatTextBuffer(buf, 0x19ef, 6);
						d2_ShowModalMessageBox((int) buf, 0);
					}
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunStadtwacheDispatchDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return flag;
}

/* ADDRESS: GOLDDETL 0x00594170 */
/* ADDRESS: GOLDDE 0x005a61f0 */
void d2_OpenRazziaDialog(int e)
{
	Req req;

	if (d2_CheckOwnerBlocked(e) == 0) {
		memset(&req, 0, sizeof(req));
		req.size = 0x400;
		req.kind = 7;
		req.c = 0x90010;
		if (e != 0) {
			req.id = 0x727;
			d2_InitPlayerBar(e, 0);
			d2_RunCityScrollMapDialog(1, &req, txt_TextEntries[6764], d2_RunStadtwacheDispatchDialog, 0);
			d2_RestoreHudAfterDialog();
			sv_ClearObjectSelection();
		}
	}
}

/* ADDRESS: GOLDDETL 0x005941f0 */
/* ADDRESS: GOLDDE 0x005a6270 */
int d2_ConfirmPatrol(int unused, char* str)
{
	int btn2;
	int btn1;
	Packet_d2_ConfirmPatrol pkt;
	int i;
	int n;
	int dlg;
	int s;

	if (str == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((Player*) gm_EntitySlotTable)[i].x188 != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6750], 0);
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a70));
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				pkt.type = 0x65;
				pkt.x8 = ((Player*) gm_EntitySlotTable)[gm_LocalPlayerSlot].x4;
				pkt.xc = *(int*) (d2_VisitedBuilding + 1);
				pkt.name = (*&gm_GameTime);
				pkt.x36 = 2;
				strcpy(pkt.str, str);
				for (i = 0; i < 6; i++) {
					pkt.ids[i] = -1;
				}
				n = 0;
				pkt.x78 = *(int*) (d2_VisitedBuilding + 1);
				pkt.x7c = *(int*) (sv_SelectedBuilding + 2);
				for (i = 0; i < 32; i++) {
					if (n >= 6) {
						break;
					}
					if (((Player**) ch_ContextCharacters)[i] != 0 && ((Player**) ch_ContextCharacters)[i]->x188 != 0) {
						pkt.ids[n] = ((Player**) ch_ContextCharacters)[i]->x4;
						n++;
					}
				}
				if (n != 0) {
					cm_SendCopyEntityData(&pkt);
					d3snd_PlayWorkerOrderVoice();
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_ConfirmPatrol, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}

/* ADDRESS: GOLDDETL 0x00594400 */
/* ADDRESS: GOLDDE 0x005a6480 */
void d2_SelectPatrolTarget(int building)
{
	if (d2_CheckOwnerBlocked(building) == 0 && building != 0) {
		d2_InitPlayerBar(building, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6767], d2_ConfirmPatrol, 0);
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}

/* ADDRESS: GOLDDETL 0x00594450 */
/* ADDRESS: GOLDDE 0x005a64d0 */
int d2_SelectBetriebsPruefungTarget(int unused, char* e)
{
	int btn1;
	Packet_d2_SelectBetriebsPruefungTarget pkt;
	int i;
	int n;
	int dlg;
	int s;
	int btn2;

	if (e == 0) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected) != 0) {
			break;
		}
	}
	if (i >= 768) {
		d2_ShowModalMessageBox((int) txt_TextEntries[6750], 0);
		return 0;
	}
	if (e[0x5b] & 8) {
		d2_ShowModalMessageBox((int) txt_TextEntries[16348], 0);
		return 0;
	}
	dlg = ((int (*)(int, int, char*)) d2_LoadForm)(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 1);
	s = io_AppendText((char*) (0x1a73), e);
	btn1 = d2_GetWindowListItem(dlg, 1, s);
	btn2 = d2_GetWindowListItem(dlg, 1, s + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == btn1) {
				memset(&pkt, 0, sizeof(pkt));
				pkt.type = 0x64;
				pkt.x8 = (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id);
				pkt.xc = *(int*) (d2_VisitedBuilding + 1);
				pkt.name = (*&gm_GameTime);
				pkt.x36 = 1;
				pkt.x5c = *(int*) (e + 1);
				pkt.x60 = *(int*) (d2_VisitedBuilding + 1);
				pkt.x64 = *(int*) (sv_SelectedBuilding + 2);
				for (i = 0; i < 32; i++) {
					if (((Player**) ch_ContextCharacters)[i] != 0 && ((Player**) ch_ContextCharacters)[i]->x188 != 0) {
						pkt.x58 = ((Player**) ch_ContextCharacters)[i]->x4;
						cm_SendCopyEntityData(&pkt);
						d3snd_PlayWorkerOrderVoice();
						break;
					}
				}
				n = 0;
				for (i = 0; i < 32; i++) {
					if (((Player**) ch_ContextCharacters)[i] != 0 && ((Player**) ch_ContextCharacters)[i]->x188 != 0) {
						n++;
					}
				}
				if (n > 1) {
					d2_ShowModalMessageBox((int) txt_TextEntries[6772], 4);
				}
				d2_DialogCloseRequested = 2;
			}
			else if (d2_CurrentElementId == btn2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_SelectBetriebsPruefungTarget, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	return 0;
}

/* ADDRESS: GOLDDETL 0x005946a0 */
/* ADDRESS: GOLDDE 0x005a6720 */
void d2_StartZollkasseTargetSelect(int building)
{
	Req req;

	if (d2_CheckOwnerBlocked(building) == 0 && building != 0) {
		req.a = 1;
		req.size = -1;
		req.kind = 6;
		req.c = 0xa0744300;
		req.d = 1;
		req.id = 0x727;
		d2_InitPlayerBar(building, 0);
		d2_RunCityScrollMapDialog(1, &req, txt_TextEntries[6770], d2_SelectBetriebsPruefungTarget, 0);
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}

/* ADDRESS: GOLDDETL 0x00594720 */
/* ADDRESS: GOLDDE 0x005a67a0 */
void d2_RunZollamtMenu(char* building)
{
	int a;
	int b;
	int c;
	int d;
	int e;

	a = 0;
	b = 0;
	e = 0;
	c = 0;
	d = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunZollamtMenu, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_PATROL", (int) txt_TextEntries[6759], 0x16);
				b = RegisterStatusText("ob_WACHPLAN", (int) txt_TextEntries[6766], 0x16);
				c = RegisterStatusText("ob_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
				d = RegisterStatusText("ob_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0x16);
				if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x147) != 0) {
					e = RegisterStatusText("ob_ZOLLKASSE", (int) txt_TextEntries[6769], 0x16);
				}
				else if (gm_QueryEntities(*(int*) (building + 0x5d), 2, 6, 0, 0x148) != 0) {
					e = RegisterStatusText("ob_ZOLLKASSE_MIT_GEHEIMFACH", (int) txt_TextEntries[6769], 0x16);
				}
			}
			if ((d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == c) {
					d2_ShowPersonalbuch(building, "ob_PERSONALBUCH");
				}
				else if (sv_ClickedObjekt == a) {
					d2_ShowProductionSelection(building);
				}
				else if (sv_ClickedObjekt == b) {
					d2_SelectPatrolTarget(building);
				}
				else if (sv_ClickedObjekt == e) {
					d2_StartZollkasseTargetSelect((int) building);
				}
				else if (sv_ClickedObjekt == d) {
					d2_OpenMeisterbriefDialog(building);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunZollamtMenu, 0x67fff) != 0);
	}
}

/* ADDRESS: GOLDDETL 0x005948a0 */
/* ADDRESS: GOLDDE 0x005a6920 */
void d2_RunRazziaWacheMenu(int building)
{
	int a;
	int b;
	int c;
	int d;
	int e;
	int f;

	a = 0;
	b = 0;
	c = 0;
	f = 0;
	d = 0;
	e = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunRazziaWacheMenu, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
				b = RegisterStatusText("contact_AUSRUESTEN", (int) txt_TextEntries[8062], 0xd);
				c = RegisterStatusText("contact_RAZZIA", (int) txt_TextEntries[8080], 0x16);
				d = RegisterStatusText("contact_GEBAEUDE_AUSSPIONIEREN", (int) txt_TextEntries[8072], 0x17);
				e = RegisterStatusText("ub_INFORMATIONSPERGAMENT", (int) txt_TextEntries[141], 0xc);
				f = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			}
			if (sv_ClickedObjekt != 0 && (d2_SelectedEntityUiFlags & 0x200)) {
				if (sv_ClickedObjekt == a) {
					d2_ShowLagerOptions((unsigned char*) building, *(int*) (sv_SelectedBuilding + 0x14));
				}
				else if (sv_ClickedObjekt == b) {
					d2_RunEquipmentDialog(building);
				}
				else if (sv_ClickedObjekt == c) {
					d2_OpenRazziaDialog(building);
				}
				else if (sv_ClickedObjekt == d) {
					d2_StartThievesGuildSpyPicker((unsigned char*) building);
				}
				else if (sv_ClickedObjekt == e) {
					d2_RunDiebesgildeInfoDialog((char*) building);
				}
				else if (sv_ClickedObjekt == f) {
					d2_OpenTransportPanel(building);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRazziaWacheMenu, 0x67fff) != 0);
	}
}

/* ADDRESS: GOLDDETL 0x00594a10 */
/* ADDRESS: GOLDDE 0x005a6a90 */
void d2_RunWachhofRegenMenu(int building)
{
	int x;
	int y;
	int z;

	x = 0;
	y = 0;
	z = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWachhofRegenMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			x = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0xc);
			y = RegisterStatusText("contact_NACHT", (int) txt_TextEntries[6724], 0xc);
			z = RegisterStatusText("contact_REGENERATION", (int) txt_TextEntries[8082], 0x17);
		}
		if ((d2_SelectedEntityUiFlags & 0x200) && sv_ClickedObjekt != 0 &&
			(sv_ClickedObjekt == x || sv_ClickedObjekt == y || sv_ClickedObjekt == z)) {
			d2_RunWorkerTrainingDialog((unsigned char*) building);
		}
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x005a6b50 */
void d2_FormatCityScrollEntryText(int arg, int textBuf)
{
	io_FormatTextBuffer(textBuf, ((int) "%1G"), arg);
}

#endif
