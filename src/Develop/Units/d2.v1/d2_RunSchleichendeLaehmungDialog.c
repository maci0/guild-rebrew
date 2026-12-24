/* Domicile cabinet: lets the player pick a target, then offers a priced spy
 * order in a dialog and sends it when confirmed. */

#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"

#include <string.h>

/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/he_message_99.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
typedef struct {
	char p0[4];
	int f4;
	char p8[0x21c - 8];
} KABINETT_ENTITY_SLOT;

typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

extern KABINETT_ENTITY_SLOT gm_EntitySlotTable[];
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;
extern int io_RightButtonReleased;

int gm_CalcPersonWealth(unsigned short);
char* d2_OpenTargetPicker(int*, int, int, int);
int he_HasNoActiveAction0x9b(char*);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(char*, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int gm_CheckEntityStock(KABINETT_ENTITY_SLOT*, int, unsigned char);
int d2_CheckActionBlocker(KABINETT_ENTITY_SLOT*, int);
int he_HasNoActiveAssassinAction(char*);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(KABINETT_ENTITY_SLOT*);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void gm_ModifyHealth(int, int);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
int cm_SendCopyEntityData(char*);
int main_RunFrameLoop(void*, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void d2_DestroyForm(int);

#include "Develop/Units/vfs/txt_text_ids.h"
#if defined(REBREW_GOLDDETL)
#define D2_LAEHMUNG_PICKER_TITLE ((int) txt_TextEntries[16428])
#elif defined(REBREW_GOLD)
#define D2_LAEHMUNG_PICKER_TITLE ((int) txt_TextEntries[16428])
#else
#define D2_LAEHMUNG_PICKER_TITLE ((int) txt_TextEntries[16428])
#endif

/* ADDRESS: GOLDTL 0x0058a6b0 */
/* ADDRESS: GOLDDETL 0x00570370 */
/* ADDRESS: GOLDDE 0x00581db0 */
/* ADDRESS: GOLD 0x00582070 */
void d2_RunSchleichendeLaehmungDialog(int gebaeudeArg)
{
	int id;

	int dlg;
	int h2;
	int h1;
	struct {
		int kind, mask, pad[2], mode, pad2[2], slots[8], tail[5];
	} query;
	char text[0x400];
	int base;
	char* current;
	int price;
	char* sel;
	ENTITY_TABLE_ENTRY* rec;
	F8 f;
	char* gebaeude;

	gebaeude = (char*) gebaeudeArg;

	base = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	memset(&query, 0, sizeof(query));
	memset(query.slots, 0xff, 8 * sizeof(int));
	query.kind = 1;
	query.mask = 0x400;
	query.mode = 6;
	sel = d2_OpenTargetPicker(&query.kind, D2_LAEHMUNG_PICKER_TITLE, 0, 0);
	if (he_HasNoActiveAction0x9b(sel) == 0) {
		((void (*)(char*, int, unsigned short))
			 io_FormatTextBuffer)(text, 0x4030, ((ENTITY_SLOT*) sel)->entity_index.u16);
		d2_ShowModalMessageBox(text, 0);
		return;
	}
	if (sel == 0) {
		return;
	}
	price = (gm_CalcPersonWealth(((ENTITY_SLOT*) sel)->entity_index.u16) + base) * 0.02f;
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText("$C");
	io_AppendText((char*) (0x402e), 0x402b, price, ((ENTITY_SLOT*) sel)->entity_index.u16);
	d2_SetForm(dlg, 2);
	h2 = io_AppendText((char*) (0x402f));
	h1 = d2_GetWindowListItem(dlg, 2, h2);
	h2 = d2_GetWindowListItem(dlg, 2, h2 + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == h1) {
				if (gm_CheckEntityStock(&gm_EntitySlotTable[gm_LocalPlayerSlot], price, gm_ActiveTownIndex) != 0 &&
					d2_CheckActionBlocker(&gm_EntitySlotTable[gm_LocalPlayerSlot], 0x10) == 1 &&
					he_HasNoActiveAssassinAction(gebaeude) != 0) {
					rec = gm_GetEntityTableEntry(&gm_EntitySlotTable[gm_LocalPlayerSlot]);
					if (rec != 0) {
						rec->f_28 += price;
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						gm_EntitySlotTable[gm_LocalPlayerSlot].f4,
						gm_ActiveTownIndex,
						price
					);
					gm_ModifyHealth(gm_EntitySlotTable[gm_LocalPlayerSlot].f4, -0x10);
					{
						char msg[0xf8];

						memset(msg, 0, sizeof(msg));
						((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
							gm_EntitySlotTable[*(unsigned short*) (gebaeude + 0x27)].f4;
						((HE_MESSAGE_HEADER*) msg)->f_c.s32 = id = *(int*) (gebaeude + 1);
						((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
						((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
						((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
						((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
						msg[4] = 0x99;
						msg[0x36] = 2;
						((HE_MESSAGE_99*) msg)->f_60 = ((ENTITY_SLOT*) sel)->entity_id.s32;
						((HE_MESSAGE_99*) msg)->f_64 = -1;
						((HE_MESSAGE_99*) msg)->f_68 = 4;
						((HE_MESSAGE_99*) msg)->f_5c = id;
						current = ((ENTITY_SLOT*) sel)->current_building.p;
						((HE_MESSAGE_99*) msg)->f_6c = 0;
						if (current != 0) {
							((HE_MESSAGE_99*) msg)->f_58 = *(int*) (current + 1);
						}
						else if (((ENTITY_SLOT*) sel)->home_building.p != 0) {
							((HE_MESSAGE_99*) msg)->f_58 = *(int*) (((ENTITY_SLOT*) sel)->home_building.p + 1);
						}
						else {
							int tmp = -1;
							f.mask = 0x7b4c4a0;
							f.b = 0;
							((int (*)(KABINETT_ENTITY_SLOT* p, int kind, F8 f, int c, float r, int* out))
								 ai_FindEntityInFavorRange)(
								&gm_EntitySlotTable[gm_LocalPlayerSlot],
								0,
								f,
								0,
								100.0f,
								&tmp
							);
							((HE_MESSAGE_99*) msg)->f_58 = tmp;
						}
						id = cm_SendCopyEntityData(msg);
					}
					while (id != -1 && cm_GetCommandStatus(id) == 0) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", -1);
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == h2) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSchleichendeLaehmungDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
