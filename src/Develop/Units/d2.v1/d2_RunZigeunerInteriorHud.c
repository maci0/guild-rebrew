/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(int);
unsigned int d2_RunProduktionDialog();
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenMeisterbriefDialog(int);
void d2_OpenBlutracheDialog(int);
void d2_ShowPersonalbuch(int, char*);

/* ADDRESS: GOLDDETL 0x005c7cb0 */
/* ADDRESS: GOLDDE 0x005d9c30 */
void d2_RunZigeunerInteriorHud(int a)
{
	int zig;
	int trans;
	int prod;
	int lager;
	int meister;
	int betteln;
	int personal;

	zig = 0;
	trans = 0;
	prod = 0;
	lager = 0;
	personal = 0;
	meister = 0;
	betteln = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunZigeunerInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			zig = RegisterStatusText("contact_ZUTATEN_SUCHEN_ZIGEUNER", (int) txt_TextEntries[16925], 0x16);
			trans = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			prod = RegisterStatusText("contact_PRODUKTION_ZIGEUNER", (int) txt_TextEntries[8054], 0x13);
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			betteln = RegisterStatusText("contact_BETTELN", (int) txt_TextEntries[16869], 0x2c);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			personal = RegisterStatusText("contact_PERSONALBUCH", (int) txt_TextEntries[TXT_PERSONALBUCH], 0xc);
			meister = RegisterStatusText("contact_MEISTERBRIEF", (int) txt_TextEntries[TXT_MEISTERBRIEF], 0xc);
		}
		if (sv_ClickedObjekt != 0) {
			if (d2_SelectedEntityUiFlags & 0x200) {
				if (sv_ClickedObjekt == zig) {
					d2_RunRohstoffsuchenDialog((unsigned char*) a);
				}
				else if (sv_ClickedObjekt == trans) {
					d2_OpenTransportPanel(a);
				}
				else if (sv_ClickedObjekt == prod) {
					d2_RunProduktionDialog(a);
				}
				else if (sv_ClickedObjekt == lager) {
					d2_ShowLagerOptions((unsigned char*) a, 0);
				}
				else if (sv_ClickedObjekt == meister) {
					d2_OpenMeisterbriefDialog(a);
				}
				else if (sv_ClickedObjekt == betteln) {
					d2_OpenBlutracheDialog(a);
				}
			}
			if (sv_ClickedObjekt == personal) {
				d2_ShowPersonalbuch(a, "ob_PERSONALBUCH");
			}
		}
		d3_UpdateBuildingInteriorState();
	}
}
