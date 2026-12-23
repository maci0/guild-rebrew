typedef struct {
	char pad0[0x247];
	unsigned char x247;
	char pad248[5];
} Shop;
/* SIZE 0x24d */

extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#if !defined(REBREW_GOLD)
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_SetSubtreeVisible(int, int);
int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_StartEinbruchTargetSelect(unsigned char*);
void d2_OpenAngriffDialog(unsigned char*);
void d2_ShowPersonalbuch(unsigned char*, char*);
void d2_OpenMeisterbriefDialog(unsigned char*);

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
			d3_SetSubtreeVisible(r, 1);
		}
	}
	else {
		r = (int) d3_FindSceneObject(0, 0xc0, 0, "ub_GROSSSCHWERT");
		if (r != 0) {
			d3_SetSubtreeVisible(r, 0);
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
