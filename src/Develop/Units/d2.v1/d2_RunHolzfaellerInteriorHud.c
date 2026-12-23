/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern int sv_ClickedObjekt;
extern int d2_InfoPanelPlantingBtnId;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_OpenTransportPanel(char*);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_RunMetalProduktionDialog(char*);
void d2_RunWorkerTrainingDialog(unsigned char* obj);

/* ADDRESS: GOLDDETL 0x00581c40 */
/* ADDRESS: GOLDDE 0x00593b00 */
void d2_RunHolzfaellerInteriorHud(char* e)
{
	int zs;
	int sp;
	int x;
	int lager;
	int holz;
	int gelage;
	int transport;

	lager = 0;
	transport = 0;
	holz = 0;
	gelage = 0;
	sp = 0;
	zs = 0;
	d2_ClearStatusTextSlots();
	x = *(int*) (e + 0x71);
	while (main_RunFrameLoop((void*) d2_RunHolzfaellerInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			holz = RegisterStatusText("contact_PRODUKTION_HOLZ", (int) txt_TextEntries[8154], 0x13);
			gelage = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0x16);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			zs = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0xc);
			sp = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0xc);
		}
		d3_UpdateBuildingInteriorState();
		d2_HandleErnten(e, x);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == holz) {
				d2_RunMetalProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == gelage) {
				d2_RunGelageDialog(e);
			}
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			else if (sv_ClickedObjekt == zs) {
				d2_RunWorkerTrainingDialog(e);
			}
			else if (sv_ClickedObjekt == sp) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == d2_InfoPanelPlantingBtnId) {
			ob_HandleBepflanzung(e);
		}
	}
}
