#include "Develop/Units/d3/d3_object.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/vfs/txt_text_ids.h"

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
char* gm_QueryEntities(int, int, int, int, int);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenTransportPanel(char*);
void d2_RunEquipmentDialog(char*);
void d2_RunWorkerTrainingDialog(unsigned char* obj);
void d2_SelectPickpocketTarget(char*);

/* ADDRESS: GOLDDETL 0x00582f90 */
/* ADDRESS: GOLDDE 0x00594e50 */
void d2_RunRaeuberInteriorHud(char* e)
{
	int a;
	int b;
	int c;
	int d;
	int f;
	int g;
	int h;
	int i;
	int j;
	int k;
	int l;
	int m;

	k = 0;
	j = 0;
	h = 0;
	i = 0;
	a = 0;
	f = 0;
	d = 0;
	b = 0;
	c = 0;
	g = 0;
	l = 0;
	m = 0;
	d2_ClearStatusTextSlots();
	if (main_RunFrameLoop((void*) d2_RunRaeuberInteriorHud, 0x67fff) != 0) {
		do {
			if (d2_SelectedEntityUiFlags & 0x200) {
				a = RegisterStatusText("contact_AUSRUESTEN", (int) txt_TextEntries[8062], 0xd);
				b = RegisterStatusText("contact_AUF_LAUER_LEGEN", (int) txt_TextEntries[8060], 0x15);
				c = RegisterStatusText("contact_ANGRIFF", (int) txt_TextEntries[8058], 0x17);
				if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x35) != 0) {
					d = RegisterStatusText("ob_STROHPUPPE", (int) txt_TextEntries[6724], 0x17);
				}
				if (gm_QueryEntities(*(int*) (e + 0x5d), 2, 6, 0, 0x34) != 0) {
					f = RegisterStatusText("ob_ZIELSCHEIBE", (int) txt_TextEntries[6723], 0x17);
				}
				k = RegisterStatusText("contact_SCHUTZGELD_ERPRESSEN", (int) txt_TextEntries[8084], 0x17);
				l = RegisterStatusText("contact_GEBAEUDE_AUSSPIONIEREN", (int) txt_TextEntries[8072], 0x17);
				m = RegisterStatusText("contact_RAUBUEBERFALL", (int) txt_TextEntries[6786], 0x17);
				g = RegisterStatusText("contact_REGENERATION", (int) txt_TextEntries[8082], 0x17);
			}
			if (d2_SelectedEntityUiFlags & 0x400) {
				h = RegisterStatusText("contact_LAGER", (int) txt_TextEntries[TXT_CONTACT_LAGER], 0xe);
				i = RegisterStatusText("contact_GELAGE", (int) txt_TextEntries[8050], 0xe);
				j = RegisterStatusText("TRANSPORT", (int) txt_TextEntries[TXT_CONTACT_TRANSPORT], 0x15);
			}
			d3_UpdateBuildingInteriorState();
			if (sv_ClickedObjekt != 0) {
				if (sv_ClickedObjekt == h) {
					d2_ShowLagerOptions(e, *(int*) (e + 0x5d));
				}
				else if (sv_ClickedObjekt == i) {
					d2_RunGelageDialog(e);
				}
				else if (sv_ClickedObjekt == j) {
					d2_OpenTransportPanel(e);
				}
				else if (sv_ClickedObjekt == a) {
					d2_RunEquipmentDialog(e);
				}
				else if (sv_ClickedObjekt == f || sv_ClickedObjekt == d || sv_ClickedObjekt == g) {
					d2_RunWorkerTrainingDialog(e);
				}
				else if (sv_ClickedObjekt == b) {
					d2_OpenUeberfallDialog(e);
				}
				else if (sv_ClickedObjekt == c) {
					d2_SelectPickpocketTarget(e);
				}
				else if (sv_ClickedObjekt == k) {
					d2_SelectSchutzgeldTarget(e);
				}
				else if (sv_ClickedObjekt == l) {
					d2_SelectBriberyTarget((int) e);
				}
				else if (sv_ClickedObjekt == m) {
					d2_StartRaubzugTargetSelect(e);
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunRaeuberInteriorHud, 0x67fff) != 0);
	}
}
