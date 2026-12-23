#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
void d3_SetSubtreeVisible(void*, int);
int main_GetLanguage(void);
int main_RunFrameLoop(int, int);
char* RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenMeisterbriefDialog(char*);

extern int d2_SelectedEntityUiFlags;
extern char* sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/vfs/txt_text_ids.h"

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
		d3_SetSubtreeVisible(obj, 0);
	}
	obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH");
	if (obj != 0) {
		d3_SetSubtreeVisible(obj, 0);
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
		d3_SetSubtreeVisible(obj, 1);
	}
	else {
#if !defined(REBREW_GOLDDETL) && !defined(REBREW_GOLDDE)
		strcpy(name, "ob_KARTENTISCH");
#endif

		obj = d3_FindSceneObject(0, 0xc0, 0, "ob_KARTENTISCH");
		if (obj != 0) {
			d3_SetSubtreeVisible(obj, 1);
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
		active = sv_ClickedObjekt;
		if (active != 0) {
			if (active == first) {
				d2_OpenTransportPanel(app);
				active = sv_ClickedObjekt;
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
