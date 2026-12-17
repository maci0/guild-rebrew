#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/client_types.h"

#include <string.h>
extern short gm_GameTimeTailWord;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char str_NACHRICHTEN_HS_11[19];
extern char str_NACHRICHTEN_HS_12[19];
extern char str_NACHRICHTEN_HS_15[19];
extern char str_NACHRICHTEN_HS_16[19];
extern char gm_EntityIdField[];

int cm_GetCommandStatus(int id);
int cm_SendSetHE(int a, char* unit);
void cm_EnqueueStagedPacket(void* msg);
void gm_AddTime(pos14_7f4c00* when, int h, int m, int s);
void he_FreeAction(char* unit);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
/* ADDRESS: GOLD 0x00542da0 */
/* ADDRESS: GOLDTL 0x0054ac70 */
/* ADDRESS: GOLDDETL 0x00531150 */
void he_RunAction0x2c(char* action)
{
	unsigned int pkt[0x45];
	char text[0x200];
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	ENTITY_SLOT* c;
	ENTITY_SLOT* d;
	ENTITY_SLOT* f;
	ENTITY_SLOT* g;
	unsigned char kind;
	unsigned char* msg;
	int waitId;

	if (((HE_ACTION_RECORD*) action)->action_state == -1 || ((HE_ACTION_RECORD*) action)->action_state == -2) {
		he_FreeAction(action);
		return;
	}
	if (((HE_ACTION_RECORD*) action)->flags.u8 & 4) {
		return;
	}
	waitId = ((HE_ACTION_RECORD*) action)->pending_command_id;
	if (waitId != -1 && !cm_GetCommandStatus(waitId)) {
		return;
	}
	((HE_ACTION_RECORD*) action)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		kind = cm_GetCommandStatus(((HE_ACTION_RECORD*) action)->f_d4);
		if (!kind) {
			return;
		}
		a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
		b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
		c = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b4.s32);
		d = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b8);
		f = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_bc);
		g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_c0);
		if (kind == 1) {
			*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) (action + 0xc5);
			if (a->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_FormatTextBuffer(
					text,
					0x1bc0,
					b->entity_index.u16,
					action + 0x52,
					((HE_ACTION_RECORD*) action)->f_56.u16,
					c->entity_index.u16,
					d->entity_index.u16,
					f->entity_index.u16
				);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 0, 0x5f5, str_NACHRICHTEN_HS_16);
			}
			if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
				io_FormatTextBuffer(
					text,
					0x1bbf,
					a->entity_index.u16,
					action + 0x52,
					((HE_ACTION_RECORD*) action)->f_56.u16,
					c->entity_index.u16,
					d->entity_index.u16,
					f->entity_index.u16
				);
				he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 1, 0x5f5, str_NACHRICHTEN_HS_15);
			}
			io_FormatTextBuffer(
				text,
				0x1bc1,
				b->entity_index.u16,
				a->entity_index.u16,
				action + 0x52,
				((HE_ACTION_RECORD*) action)->f_56.u16
			);
			if (d->entity_state.u8 == 6 || d->entity_state.u8 == 7) {
				he_PostEntityMessage(d->entity_id.s32, d->entity_id.s32, text, 0, 0x5f5, str_NACHRICHTEN_HS_11);
			}
			if (f->entity_state.u8 == 6 || f->entity_state.u8 == 7) {
				he_PostEntityMessage(f->entity_id.s32, f->entity_id.s32, text, 0, 0x5f5, str_NACHRICHTEN_HS_11);
			}
			io_FormatTextBuffer(
				text,
				0x1bc2,
				b->entity_index.u16,
				a->entity_index.u16,
				action + 0x52,
				((HE_ACTION_RECORD*) action)->f_56.u16
			);
			if (c->entity_state.u8 == 6 || c->entity_state.u8 == 7) {
				he_PostEntityMessage(c->entity_id.s32, c->entity_id.s32, text, 0, 0x5f5, str_NACHRICHTEN_HS_12);
			}
			if (g != 0 && (g->entity_state.u8 == 6 || g->entity_state.u8 == 7)) {
				he_PostEntityMessage(g->entity_id.s32, g->entity_id.s32, text, 0, 0x5f5, str_NACHRICHTEN_HS_12);
			}
			cm_SendSetHE(1, action);
			return;
		}
		if (kind != 2) {
			return;
		}
		if (b->entity_state.u8 == 6 || a->entity_state.u8 == 7) {
			io_FormatTextBuffer(text, 0x1bbe, a->entity_index.u16);
			he_PostEntityMessage(b->entity_id.s32, b->entity_id.s32, text, 0, 0x5f5, 0);
		}
		*(pos14_7f4c00*) (action + 0x52) = *(pos14_7f4c00*) &gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_58 = ((HE_ACTION_RECORD*) action)->f_58 + 2;
		cm_SendSetHE(-1, action);
		return;
	case 1:
		waitId = ((HE_ACTION_RECORD*) action)->f_ac.s32;
		msg = (unsigned char*) pkt;
		memset(pkt, 0, sizeof(pkt));
		msg[0x74] = ((HE_ACTION_RECORD*) action)->f_c4.u8;
		*(int*) (msg + 0x7c) = ((HE_ACTION_RECORD*) action)->serial;
		*(int*) (msg + 0x34) = waitId;
		*(int*) (msg + 0x38) = ((HE_ACTION_RECORD*) action)->f_b0;
		*(int*) (msg + 0x3c) = ((HE_ACTION_RECORD*) action)->f_b4.s32;
		*(int*) (msg + 0x40) = ((HE_ACTION_RECORD*) action)->f_b8;
		*(int*) (msg + 0x44) = ((HE_ACTION_RECORD*) action)->f_bc;
		*(int*) (msg + 0x48) = ((HE_ACTION_RECORD*) action)->f_c0;
		msg[0x30] = ((((HE_ACTION_RECORD*) action)->f_c0 != -1) + 5);
		msg[8] = 2;
		msg[0x26] = 0xa2;
		*(int*) (msg + 0x14) = -1;
		*(int*) (msg + 0x0c) = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
		*(pos14_7f4c00*) (msg + 0x18) = *(pos14_7f4c00*) &gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (msg + 0x18), 0, 0x2d, 0);
		cm_EnqueueStagedPacket(pkt);
		gm_AddTime((pos14_7f4c00*) (action + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action)->pending_command_id = cm_SendSetHE(-1, action);
		return;
	}
}
