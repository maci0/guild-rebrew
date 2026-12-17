#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern int gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char* cm_PacketDeltaBase;

int d2_RunCityScrollMapDialog(int a, int* dlg, char* txt, int c, int d);
void io_FormatTextBuffer(char* buf, int fmt, ...);
void cm_SendCopyEntityData(char* msg);
void cm_BeginPacketFieldDelta(int a, int b);
int cm_AppendPacketFieldDelta(unsigned char a, unsigned char b, unsigned short c, char* d);
void cm_RequestChangeAttribute(void);
void gm_ApplyRandomDisease(char* slot, int a, int b);
int gm_HasActiveSpecialObject(char* slot, int mode);
double gm_RandomFloat01(void);
int gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
void he_PostEntityMessage(int a, int b, char* buf, int c, int d, int e);

/* Handles the two result kinds of a diebesgilde spionage dialog: report the
 * outcome packet and tear the slot down. Native body: 869 bytes. */
extern char gm_EntitySlotTable[];
/* ADDRESS: GOLDTL 0x005dc270 */
/* ADDRESS: GOLDDETL 0x005bd810 */
/* ADDRESS: GOLD 0x005cfd50 */
int gm_ObjInflictTargetAffliction(char* cmd, char* action)
{
	int dlg[0x14];
	char txt[0x100];
	char msg[0xf8];
	char line[0x800];
	char* esi;
	char* slot;
	short h;
	int i;

	if ((unsigned char) cmd[2] == 6) {
		memset(dlg, 0, 0x50);
		for (i = 7; i < 15; i++) {
			dlg[i] = -1;
		}
		io_FormatTextBuffer(txt, 0x9a);
		dlg[0] = 1;
		dlg[1] = -1;
		dlg[4] = 6;
		dlg[2] = 4;
		esi = (char*) d2_RunCityScrollMapDialog(1, dlg, txt, 0, 0);
		if (esi == 0 || ((BUILDING_RECORD*) esi)->slot_index.s16 == 0) {
			return 0;
		}
		((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (cmd + 4);
		((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime;
		((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
		((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
		*(int*) (msg + 0x58) = ((BUILDING_RECORD*) esi)->entity_id.s32;
		*(short*) (msg + 0x6e) = 0x177;
		msg[4] = 0x76;
		((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
		msg[0x36] = 0xa;
		cm_SendCopyEntityData(msg);
		cm_BeginPacketFieldDelta(*(int*) action, *(int*) (*(int*) action + 2));
		h = *(short*) action;
		cm_AppendPacketFieldDelta(4, 1, h - (int) cm_PacketDeltaBase + 0x25, esi + 1);
		cm_RequestChangeAttribute();
		slot = (gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c);
		gm_ApplyRandomDisease(slot, 0, 0);
		if (((gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c))[2] == 6 ||
			((gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c))[2] == 7) {
			io_FormatTextBuffer(line, 0xff1);
			slot = (gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c);
			he_PostEntityMessage(((ENTITY_SLOT*) slot)->entity_id.s32, -1, line, 0, 0x5fb, 0);
		}
		return 1;
	}
	esi = (char*) gm_StartFilteredEntitySearch(1, 1, *(int*) (action + 4));
	if (esi == 0 || ((BUILDING_RECORD*) esi)->slot_index.s16 == 0) {
		return 0;
	}
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (cmd + 4);
	((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime;
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTimeHour;
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	esi = esi;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x58) = ((BUILDING_RECORD*) esi)->entity_id.s32;
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
	msg[4] = 0x76;
	msg[0x36] = 0xa;
	*(short*) (msg + 0x6e) = 0x177;
	cm_SendCopyEntityData(msg);
	cm_BeginPacketFieldDelta(*(int*) action, *(int*) (*(int*) action + 2));
	h = *(short*) action;
	cm_AppendPacketFieldDelta(4, 1, h - (int) cm_PacketDeltaBase + 0x25, esi + 1);
	cm_RequestChangeAttribute();
	if (gm_HasActiveSpecialObject(gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c, 0x2c4) == 0 ||
		0.75f < (float) gm_RandomFloat01()) {
		gm_ApplyRandomDisease(gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c, 0, 0);
	}
	if (((gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c))[2] == 6 ||
		((gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c))[2] == 7) {
		io_FormatTextBuffer(line, 0xff1);
		he_PostEntityMessage(
			((ENTITY_SLOT*) (gm_EntitySlotTable + ((BUILDING_RECORD*) esi)->slot_index.u16 * 0x21c))->entity_id.s32,
			-1,
			line,
			0,
			0x5fb,
			0
		);
	}
	return 1;
}
