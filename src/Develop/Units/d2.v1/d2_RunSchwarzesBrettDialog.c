/* Black-board ("schwarzes Brett") dialogue: lists up to four messages and
 * runs the modal click loop until the dialogue closes. */

#include "Develop/client_types.h"

typedef struct {
	char pad0[4];
	int handlung_id;
	char pad8[0x68];
	int action_state;
	char pad74[0x48];
	int character_entity_id;
	char padc0[1];
	unsigned char message_text_variant;
} D2_SCHWARZES_BRETT_ENTRY;
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetOverlayAnimation(int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
char* he_fn_Handlung(void);
int he_StartHandlungSearch();
unsigned short* gm_LookupEntityRecordById(int);
int d2_GetWindowListItem(int, int, int);
void d2_SetSlotVisibility(int, int);
int d2_CheckActionBlocker(char*, int);
int cm_SendSetHE(int, char*);
int cm_GetCommandStatus(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int d3_EndCameraAndUiMode(void);
int gm_ModifyHealth(int, int);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_misc_pamphlet_brett[20];

#define BLACKBOARD_ACTION_KIND 0x35
#define BLACKBOARD_ENTRY_DESCRIPTION_TEXT_ID 0x1913
#define BLACKBOARD_ENTRY_ACTION_TEXT_ID 0x1914
#define BLACKBOARD_TEXT_VARIANT_BASE 0x1916
#ifdef REBREW_GOLD
extern unsigned char d2_WindowElementIdView[];
#endif
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5a3550: addresses read from its body (D18) */
#define ADDR_6811B0 0x68ffec
#else
#define ADDR_6811B0 0x6811b0
#endif
extern int d2_CurrentElementId;
/* ADDRESS: GOLDTL 0x005c1110 */
/* ADDRESS: GOLDDETL 0x005a3550 */
void d2_RunSchwarzesBrettDialog(void)
{
	volatile int n;
	unsigned int t;
	unsigned short* p;
	int a[4];
	int b[4];
	D2_SCHWARZES_BRETT_ENTRY* ent;
	int h;
	int k;
	int i;
	int j;
	int o;
	int r;
	int* q;

	a[0] = -1;
	a[1] = -1;
	a[2] = -1;
	a[3] = -1;
	b[0] = -1;
	b[1] = -1;
	b[2] = -1;
	b[3] = -1;
	t = gm_GameTicks;
	h = d2_LoadForm(0, 0, str_misc_pamphlet_brett);
	d2_CenterDialogWindows(h);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(h, 0);
	io_AppendText((char*) (0x1912));
	*&d2_DialogButtonAction = -1;
	do {
		if (t <= (unsigned int) gm_GameTicks) {
			a[0] = -1;
			b[0] = -1;
			a[1] = -1;
			b[1] = -1;
			a[2] = -1;
			b[2] = -1;
			a[3] = -1;
			b[3] = -1;
			t = (unsigned int) gm_GameTicks + 0x1f4U;
			ent = (D2_SCHWARZES_BRETT_ENTRY*) he_StartHandlungSearch(n = 1, 0, BLACKBOARD_ACTION_KIND);
			if (ent != 0) {
				i = 2;
				k = 0;
				do {
					if (k >= 0x10) {
						goto done;
					}
					if (ent->action_state > -1) {
						p = gm_LookupEntityRecordById(ent->character_entity_id);
						if (p != 0) {
							d2_SetForm(h, i - 1);
							io_AppendText((char*) (ADDR_6811B0));
							io_AppendText(
								(char*) (0x1913),
								BLACKBOARD_TEXT_VARIANT_BASE + (int) ent->message_text_variant,
								(int) *p
							);
							d2_SetForm(h, i);
							io_AppendText((char*) (ADDR_6811B0));
							*(int*) ((char*) a + k) =
								d2_GetWindowListItem(h, i, io_AppendText((char*) (BLACKBOARD_ENTRY_ACTION_TEXT_ID), 2));
							*(int*) ((char*) b + k) = ent->handlung_id;
							d2_SetSlotVisibility(
								(int*) d2_WindowElementIdView[0xf3 * *(int*) ((char*) &d2_Forms + n * 8 + h * 0x2bc)],
								1
							);
							n++;
							k += 4;
							i += 2;
						}
					}
					ent = (D2_SCHWARZES_BRETT_ENTRY*) he_fn_Handlung();
				} while (ent != 0);
			}
			if (n >= 5) {
				goto done;
			}
			{
				q = (int*) ((char*) &d2_Forms + n * 8 + h * 0x2bc);
				j = n * 2 - 1;
				do {
					d2_SetForm(h, j);
					io_AppendText((char*) (ADDR_6811B0));
					d2_SetSlotVisibility((int*) d2_WindowElementIdView[0xf3 * *q], 0);
					j += 2;
					q += 2;
				} while (j < 9);
			}
		done:;
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		else if (*&d2_DialogButtonAction != -1 && (r = d2_CurrentElementId) != -1) {
			for (k = 0; k < 4; k++) {
				if (a[k] == r) {
					break;
				}
			}
			if (k < 4) {
				o = he_StartHandlungSearch(1, 1, b[k]);
				if (o != 0) {
					if (d2_CheckActionBlocker(
							(char*) &gm_EntitySlotTable + 0x21c * (unsigned int) *&gm_LocalPlayerSlot,
							2
						) != 0) {
						*(pos14_7f4c00*) ((char*) o + 0x52) = *&gm_GameTime;
						r = cm_SendSetHE(-1, (char*) o);
						while (r != -1 && cm_GetCommandStatus(r) == 0) {
							main_RunFrameLoop(0, 0x677c7);
						}
						if (cm_GetCommandStatus(r) == 1) {
							gm_ModifyHealth(
								*(int*) ((char*) &gm_EntitySlotTable + 4 + 0x21c * (unsigned int) *&gm_LocalPlayerSlot),
								-2
							);
						}
						t = gm_GameTicks;
					}
				}
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunSchwarzesBrettDialog, 0x677c7) != 0);
	d2_DestroyForm(h);
	d3_EndCameraAndUiMode();
}
