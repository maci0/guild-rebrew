/* Menu action: the recruitable thief (diebesgilde) offer.  Looks the selected
   record up, finds the matching action record of type 0x3e (loesegeld) or
   0x3d, fills the payment packet and runs the modal button loop until the
   player answers. */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
/* clang-format on */
extern char* cm_PacketDeltaBase;
extern int g_14aba40;
extern int g_14aba48;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
/* clang-format on */
extern double dbl_0_75;
extern double dbl_1600000_0;
extern char str_locations_diebesgilde_diebesgilde_loesegeld[];

int d2_CheckOwnerBlocked(char*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int d2_ShowModalMessageBox(char*, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
int gm_CalcPersonWealth(unsigned short);
double gm_RandomFloat01(void);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_GetWindowListItem(int, int, int);
int io_AppendText(char*, ...);
void cm_SendCopyEntityData(char*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int main_RunFrameLoop(void*, int);
int d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_CenterTopLevelWindows(int);
void d2_FreeWindowSlot(int);
extern char* g_14408e0;
extern char* g_14408e8;
extern char g_62c170[];
extern double g_5eed10;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity.h"
/* clang-format on */
#define d2_CenterDialogWindows d2_CenterTopLevelWindows
#define d2_DestroyForm d2_FreeWindowSlot
#define RANSOM_MISSING g_14408e0
#define RANSOM_NO_ACTION g_14408e8
#define RANSOM_FORM g_62c170
#define RANSOM_OFFSET dbl_0_75
#define RANSOM_LIMIT g_5eed10
#define RANSOM_ENTITY_ID(i) (((ENTITY_SLOT*) g_slot_table)[i].entity_id.s32)
#define RANSOM_DELTA_BASE cm_PacketDeltaBase
#else
#define RANSOM_MISSING ((char*) g_14aba40)
#define RANSOM_NO_ACTION ((char*) g_14aba48)
#define RANSOM_FORM str_locations_diebesgilde_diebesgilde_loesegeld
#define RANSOM_OFFSET dbl_0_75
#define RANSOM_LIMIT dbl_1600000_0
#define RANSOM_ENTITY_ID(i) (*(int*) (gm_EntityIdField + (i) * 0x21c))
#define RANSOM_DELTA_BASE cm_PacketDeltaBase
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
	act = he_StartHandlungSearch(1, 0, 0x3e);
	while (act != 0) {
		if (act->f_ac.s32 == ent->entity_id.s32) {
			io_FormatTextBuffer(text, 0x19c9, ent->entity_index.u16);
			d2_ShowModalMessageBox(text, 0);
			return;
		}
		act = he_fn_Handlung();
	}
	act = he_StartHandlungSearch(1, 0, 0x3d);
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
	if ((gm_RandomFloat01() * 0.5 + RANSOM_OFFSET) * RANSOM_LIMIT < prob) {
		prob = (gm_RandomFloat01() * 0.5 + RANSOM_OFFSET) * RANSOM_LIMIT;
	}
	cnt = prob;
	cnt = ((double) cnt * (double) weight);
	ctx = (char*) d2_LoadForm(0, 0, RANSOM_FORM);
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
