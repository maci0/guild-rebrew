/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern int sv_ClickedObjekt;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
int gm_QueryEntities(int, int, int, int, int);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_RunProductionTradeDialog(char*);
void d2_OpenTransportPanel(char*);
void d2_RunMetalProduktionDialog(char*);
void d2_RunWorkerTrainingDialog(unsigned char* obj);

/* ADDRESS: GOLDDETL 0x00581de0 */
/* ADDRESS: GOLDDE 0x00593ca0 */
void d2_RunSteinbruchInteriorHud(char* e)
{
	int gelage;
	int transport;
	int prod;
	int zs;
	int sp;
	int lager;
	int abbau;
	int suchen;

	lager = 0;
	prod = 0;
	suchen = 0;
	transport = 0;
	abbau = 0;
	gelage = 0;
	sp = 0;
	zs = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunSteinbruchInteriorHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			lager = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
			abbau = RegisterStatusText("contact_ABBAU", (int) txt_TextEntries[8122], 0xa);
			suchen = RegisterStatusText("contact_SUCHEN_STEIN", (int) txt_TextEntries[8134], 0x16);
			prod = RegisterStatusText("contact_PRODUKTION", (int) txt_TextEntries[8054], 0x13);
			transport = RegisterStatusText("contact_TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			gelage = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0x16);
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x35) != 0) {
				sp = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0x17);
			}
			if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x34) != 0) {
				zs = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0x17);
			}
		}
		d3_UpdateBuildingInteriorState();
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
			}
			else if (sv_ClickedObjekt == gelage) {
				d2_RunGelageDialog(e);
			}
			else if (sv_ClickedObjekt == abbau) {
				d2_RunProductionTradeDialog(e);
			}
			else if (sv_ClickedObjekt == suchen) {
				d2_ShowProductionDialog(e);
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == prod) {
				d2_RunMetalProduktionDialog(e);
			}
			else if (sv_ClickedObjekt == zs || sv_ClickedObjekt == sp) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
	}
}
