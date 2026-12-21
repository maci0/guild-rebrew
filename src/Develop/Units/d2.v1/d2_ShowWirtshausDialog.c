#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_locations_wirtshaus_WSIntro[28];
extern char str_locations_wirtshaus_WS[23];
#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define WIRT_ENTITY_BASE ((int) g_slot_table)
#else
extern char gm_EntitySlotTable[];
#define WIRT_ENTITY_BASE ((int) gm_EntitySlotTable)
#endif
#define WIRT_ENTITY_ACTIVE (WIRT_ENTITY_BASE + 8)
#define WIRT_INTRO_FORM ((int) str_locations_wirtshaus_WSIntro)
#define WIRT_GAME_FORM ((int) str_locations_wirtshaus_WS)
#define WIRT_FRAME_CALLBACK ((int) d2_ShowWirtshausDialog)
#define WIRT_CHOICE_ID ((int) &d2_CurrentElementId)
#define WIRT_EMPTY_TEXT ((int) str_dollar_C)

/* Wirtshaus dialog routine (WIRT_FRAME_CALLBACK). Opens locations\wirtshaus\WSIntro and
 * builds the dialog from the player record at g_774970, then polls the modal
 * choice loop. Chosen action opens the guest/order subdialog, runs the Wirtshaus
 * action helpers (0x5a0cd0, 0x492d60, 0x493000) and formats the result lines.
 * Stack slots are bound to the native frame offsets (frame 0x390). */
extern int io_RightButtonReleased;
extern unsigned char gm_ActiveTownIndex;
extern unsigned short gm_LocalPlayerSlot;
extern unsigned short gm_GameTimeHour;
#include <math.h>
#include <string.h>

float gm_RandomFloat01(void);
int d3_FreeObjectAnimation();
int d3_SetNodePosition();
int d3_SetObjectRotation();
int CompareVector3WithinTolerance();
int d2_ClearWindowChildren();
int d2_LoadForm();
int d2_SetFormVisibility();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_GetWindowListItem();
int d2_SetForm();
int d2_SetOverlayAnimation();
int gm_ResolveWirtshausOffer();
int gm_IsDiceStageValid();
int gm_ExecuteDiceStage();
int ai_EvalBlackjackAction();
int gm_UpdateDiceGameState();
int cm_RequestTransferCurrencyNoKill();
int gm_NextEntityQueryMatch();
int gm_QueryEntities();
int gm_StartFilteredEntitySearch();
int gm_GetEntityTableEntry();
int gm_AmountToUnits(int a, unsigned char b);
int gm_CalcPersonWealth(unsigned short a);
int io_AppendText(char*, ...);
int io_FormatTextBuffer();
void d3_AnimateCameraToStoredTransform(void);
void sv_ResetSelectionState(void);
int d2_InitWindowBounds();
int main_RunFrameLoop();
int d2_ShowWirtshausRules();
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
void d3_EndCameraAndUiMode(void);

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
#else
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_locations_wirtshaus_WSIntro[28];
extern char str_locations_wirtshaus_WS[23];
#if defined(REBREW_GOLD)
extern unsigned char g_slot_table[];
#define WIRT_ENTITY_BASE ((int) g_slot_table)
#else
extern char gm_EntitySlotTable[];
#define WIRT_ENTITY_BASE ((int) gm_EntitySlotTable)
#endif
#define WIRT_ENTITY_ACTIVE (WIRT_ENTITY_BASE + 8)
#define WIRT_INTRO_FORM ((int) str_locations_wirtshaus_WSIntro)
#define WIRT_GAME_FORM ((int) str_locations_wirtshaus_WS)
#define WIRT_FRAME_CALLBACK ((int) d2_ShowWirtshausDialog)
#define WIRT_CHOICE_ID ((int) &d2_CurrentElementId)
#define WIRT_EMPTY_TEXT ((int) str_dollar_C)

/* Wirtshaus dialog routine (WIRT_FRAME_CALLBACK). Opens locations\wirtshaus\WSIntro and
 * builds the dialog from the player record at g_774970, then polls the modal
 * choice loop. Chosen action opens the guest/order subdialog, runs the Wirtshaus
 * action helpers (0x5a0cd0, 0x492d60, 0x493000) and formats the result lines.
 * Stack slots are bound to the native frame offsets (frame 0x390). */
extern int io_RightButtonReleased;
extern unsigned char gm_ActiveTownIndex;
extern unsigned short gm_LocalPlayerSlot;
extern unsigned short gm_GameTimeHour;
#include <math.h>
#include <string.h>

float gm_RandomFloat01(void);
int d3_FreeObjectAnimation();
int d3_SetNodePosition();
int d3_SetObjectRotation();
int CompareVector3WithinTolerance();
int d2_ClearWindowChildren();
int d2_LoadForm();
int d2_SetFormVisibility();
int d2_CenterDialogWindows();
int d2_DestroyForm();
int d2_GetWindowListItem();
int d2_SetForm();
int d2_SetOverlayAnimation();
int gm_ResolveWirtshausOffer();
int gm_IsDiceStageValid();
int gm_ExecuteDiceStage();
int ai_EvalBlackjackAction();
int gm_UpdateDiceGameState();
int cm_RequestTransferCurrencyNoKill();
int gm_NextEntityQueryMatch();
int gm_QueryEntities();
int gm_StartFilteredEntitySearch();
int gm_GetEntityTableEntry();
int gm_AmountToUnits(int a, unsigned char b);
int gm_CalcPersonWealth(unsigned short a);
int io_AppendText(char*, ...);
int io_FormatTextBuffer();
int d3_AnimateCameraToStoredTransform();
void sv_ResetSelectionState(void);
int d2_InitWindowBounds();
int main_RunFrameLoop();
int d2_ShowWirtshausRules();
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
void d3_EndCameraAndUiMode(void);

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

#define WIRT_LOCAL_ACTIVE (*(char*) ((unsigned int) (*&gm_LocalPlayerSlot) * 0x21c + WIRT_ENTITY_ACTIVE))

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
#endif
