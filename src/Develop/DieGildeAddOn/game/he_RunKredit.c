#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_he_RunKredit_Could_not_find_GebaeudeId_i[];
extern char str_NACHRICHTEN_HS_69[];
extern char str_empty[];
/* Run the credit window state machine: validate the open request, refresh the
 * slot message and record the activity time stamp. */

int cm_GetCommandStatus(int);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
int gm_LookupEntityRecordById(int);
int gm_AccumulateTyped2(int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
int cm_SendSetHE(int, int);
int gm_CollectPaymentOrLiquidate(int receiverId, char* ownerEntity, int requestedAmount, char* outLog);
#include "Develop/DieGildeAddOn/game/game_data.h"
int sprintf(char*, const char*, ...);
void he_FreeAction(int);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);

/* ADDRESS: GOLD 0x0055c950 */
/* ADDRESS: GOLDTL 0x00564b90 */
/* ADDRESS: GOLDDETL 0x0054ad40 */
/* ADDRESS: GOLDDE 0x0055c700 */
void he_RunKredit(int loanEvent)
{
	char info[0x80];
	char buf[0x400];
	char msg[0x800];
	ENTITY_SLOT* slot;
	float f;
	BUILDING_RECORD* obj;
	int n;
	int time;

	if (((HE_ACTION_RECORD*) loanEvent)->pending_command_id != -1 &&
		!cm_GetCommandStatus(((HE_ACTION_RECORD*) loanEvent)->pending_command_id)) {
		return;
	}
	n = ((HE_ACTION_RECORD*) loanEvent)->action_state;
	((HE_ACTION_RECORD*) loanEvent)->pending_command_id = -1;
	if (n < -2) {
		return;
	}
	if (n >= 0) {
		if (n != 0) {
			return;
		}
		if (((HE_ACTION_RECORD*) loanEvent)->flags.u8 & 2) {
			obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) loanEvent)->f_ac.s32);
			if (obj) {
				n = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) loanEvent)->f_b0);
				slot = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable + obj->slot_index.u16 * 0x21c);
				if (!n) {
					io_FormatTextBuffer(buf, 0x18e7, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
					he_PostEntityMessage(slot->entity_id.s32, -1, buf, 0, 0x5ff, 0);
					((HE_ACTION_RECORD*) loanEvent)->pending_command_id = cm_SendSetHE(-1, loanEvent);
					return;
				}
				f = (((HE_ACTION_RECORD*) loanEvent)->f_b4.s32 * (((HE_ACTION_RECORD*) loanEvent)->f_c0 * dbl_0_01));
				time = gm_AccumulateTyped2(n);
				if ((float) time < f) {
					time = f;
					io_FormatTextBuffer(msg, 0x18e8, time);
					n = gm_CollectPaymentOrLiquidate(obj->entity_id.s32, (char*) n, time, msg);
					obj->loan_interest_income += n;
					if (slot->entity_state.u8 == 6 || slot->entity_state.u8 == 7) {
						he_PostEntityMessage(((HE_ACTION_RECORD*) loanEvent)->f_b0, -1, msg, 0, 0x5ff, 0);
					}
				}
				else {
					cm_RequestTransferCurrencyNoKill(
						obj->entity_id.s32,
						((HE_ACTION_RECORD*) loanEvent)->f_b0,
						gm_ActiveTownIndex,
						f
					);
					obj->loan_interest_income = (obj->loan_interest_income + f);
				}
			}
			else {
				sprintf(
					info,
					(char*) &str_he_RunKredit_Could_not_find_GebaeudeId_i,
					((HE_ACTION_RECORD*) loanEvent)->f_ac.s32
				);
				he_FreeAction(loanEvent);
				return;
			}
		}
		n = ((HE_ACTION_RECORD*) loanEvent)->f_bc - 1;
		((HE_ACTION_RECORD*) loanEvent)->f_bc = n;
		if (n >= 0) {
			return;
		}
		obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) loanEvent)->f_ac.s32);
		if (obj) {
			slot = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable + obj->slot_index.u16 * 0x21c);
			n = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) loanEvent)->f_b0);
			if (((HE_ACTION_RECORD*) loanEvent)->flags.u8 & 2) {
				time = gm_AccumulateTyped2(n);
				if (time < ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32) {
					io_FormatTextBuffer(buf, 0x18ea, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
				}
				else {
					io_FormatTextBuffer(buf, 0x18e9, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
				}
				gm_CollectPaymentOrLiquidate(
					obj->entity_id.s32,
					(char*) n,
					((HE_ACTION_RECORD*) loanEvent)->f_b4.s32,
					buf
				);
				if (time < ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32) {
					he_PostEntityMessage(
						((HE_ACTION_RECORD*) loanEvent)->f_b0,
						-1,
						buf,
						0,
						0x5ff,
						(char*) &str_NACHRICHTEN_HS_69
					);
				}
				else {
					he_PostEntityMessage(((HE_ACTION_RECORD*) loanEvent)->f_b0, -1, buf, 0, 0x5ff, (char*) &str_empty);
				}
				if (slot->entity_state.u8 == 6 || slot->entity_state.u8 == 7) {
					io_FormatTextBuffer(
						msg,
						0x18d8,
						*(unsigned short*) n,
						obj,
						((HE_ACTION_RECORD*) loanEvent)->f_b4.s32
					);
					he_PostEntityMessage(slot->entity_id.s32, -1, msg, 0, 0x5ff, 0);
				}
			}
		}
	}
	else {
		obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) loanEvent)->f_ac.s32);
		if (obj) {
			n = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) loanEvent)->f_b0);
			slot = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable + obj->slot_index.u16 * 0x21c);
			if (!n) {
				io_FormatTextBuffer(msg, 0x18e7, ((HE_ACTION_RECORD*) loanEvent)->f_b4.s32);
				he_PostEntityMessage(slot->entity_id.s32, -1, msg, 0, 0x5ff, 0);
			}
		}
	}
	he_FreeAction(loanEvent);
}
