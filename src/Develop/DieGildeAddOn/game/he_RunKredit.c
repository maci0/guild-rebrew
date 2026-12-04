#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern char g_6a6620[];
extern char g_699a88[];
extern char str_empty[];
/* Run the credit window state machine: validate the open request, refresh the
 * slot message and record the activity time stamp. */

int __cdecl cm_GetCommandStatus(int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_AccumulateTyped2(int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);
int __cdecl cm_SendSetHE(int, int);
int __cdecl gm_CollectPaymentOrLiquidate(int, int, int, char*);
#include "Develop/DieGildeAddOn/game/game_data.h"
void __cdecl sprintf(char*, char*, int);
void __cdecl he_FreeAction(int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);

/* ADDRESS: GOLD 0x0055c950 */
/* ADDRESS: GOLDTL 0x00564b90 */
/* ADDRESS: GOLDDE 0x0054ad40 */
void __cdecl he_RunKredit(int loanEvent)
{
	char info[0x80];
	char buf[0x400];
	char msg[0x800];
	ENTITY_SLOT* slot;
	float f;
	BUILDING_RECORD* obj;
	int n;
	int time;

	if (*(int*) (loanEvent + 0x84) != -1 && !cm_GetCommandStatus(*(int*) (loanEvent + 0x84))) {
		return;
	}
	n = *(int*) (loanEvent + 0x70);
	*(int*) (loanEvent + 0x84) = -1;
	if (n < -2) {
		return;
	}
	if (n >= 0) {
		if (n != 0) {
			return;
		}
		if (*(unsigned char*) (loanEvent + 0x78) & 2) {
			obj = gm_StartFilteredEntitySearch(1, 1, *(int*) (loanEvent + 0xac));
			if (obj) {
			n = gm_LookupEntityRecordById(*(int*) (loanEvent + 0xb0));
			slot = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
			       (unsigned short) obj->slot_index.u16 * 0x21c);
			if (!n) {
				io_FormatTextBuffer(buf, 0x18e7, *(int*) (loanEvent + 0xb4));
				he_PostEntityMessage(slot->entity_id.s32, -1, buf, 0, 0x5ff, 0);
				*(int*) (loanEvent + 0x84) = cm_SendSetHE(-1, loanEvent);
				return;
			}
			f = (float) (*(int*) (loanEvent + 0xb4) *
			             (*(int*) (loanEvent + 0xc0) * dbl_0_01));
			time = gm_AccumulateTyped2(n);
			if ((float) time < f) {
				time = (int) f;
				io_FormatTextBuffer(msg, 0x18e8, time);
				n = gm_CollectPaymentOrLiquidate(obj->entity_id.s32, n, time, msg);
				obj->f_55 += n;
				if (slot->entity_state.u8 == 6 ||
				    slot->entity_state.u8 == 7) {
					he_PostEntityMessage(*(int*) (loanEvent + 0xb0), -1, msg, 0, 0x5ff, 0);
				}
			} else {
				cm_RequestTransferCurrencyNoKill(obj->entity_id.s32, *(int*) (loanEvent + 0xb0),
				           gm_ActiveTownIndex, (int) f);
				obj->f_55 = (int) (obj->f_55 + f);
			}
			} else {
				sprintf(info, (char*) &g_6a6620, *(int*) (loanEvent + 0xac));
				he_FreeAction(loanEvent);
				return;
			}
		}
		n = *(int*) (loanEvent + 0xbc) - 1;
		*(int*) (loanEvent + 0xbc) = n;
		if (n >= 0) {
			return;
		}
		obj = gm_StartFilteredEntitySearch(1, 1, *(int*) (loanEvent + 0xac));
		if (obj) {
			slot = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
			       (unsigned short) obj->slot_index.u16 * 0x21c);
			n = gm_LookupEntityRecordById(*(int*) (loanEvent + 0xb0));
			if (*(unsigned char*) (loanEvent + 0x78) & 2) {
				time = gm_AccumulateTyped2(n);
				if (time < *(int*) (loanEvent + 0xb4))
					io_FormatTextBuffer(buf, 0x18ea, *(int*) (loanEvent + 0xb4));
				else
					io_FormatTextBuffer(buf, 0x18e9, *(int*) (loanEvent + 0xb4));
				gm_CollectPaymentOrLiquidate(obj->entity_id.s32, n,
				           *(int*) (loanEvent + 0xb4), buf);
				if (time < *(int*) (loanEvent + 0xb4))
					he_PostEntityMessage(*(int*) (loanEvent + 0xb0), -1, buf, 0, 0x5ff, (char*) &g_699a88);
				else
					he_PostEntityMessage(*(int*) (loanEvent + 0xb0), -1, buf, 0, 0x5ff, (char*) &str_empty);
				if (slot->entity_state.u8 == 6 ||
				    slot->entity_state.u8 == 7) {
					io_FormatTextBuffer(msg, 0x18d8, *(unsigned short*) n, obj,
					           *(int*) (loanEvent + 0xb4));
					he_PostEntityMessage(slot->entity_id.s32, -1, msg, 0, 0x5ff, 0);
				}
			}
		}
	} else {
		obj = gm_StartFilteredEntitySearch(1, 1, *(int*) (loanEvent + 0xac));
		if (obj) {
			n = gm_LookupEntityRecordById(*(int*) (loanEvent + 0xb0));
			slot = (ENTITY_SLOT*) ((char*) &gm_EntitySlotTable +
			       (unsigned short) obj->slot_index.u16 * 0x21c);
			if (!n) {
				io_FormatTextBuffer(msg, 0x18e7, *(int*) (loanEvent + 0xb4));
				he_PostEntityMessage(slot->entity_id.s32, -1, msg, 0, 0x5ff, 0);
			}
		}
	}
	he_FreeAction(loanEvent);
}
