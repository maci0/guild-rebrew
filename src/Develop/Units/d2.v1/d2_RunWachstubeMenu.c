/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int d2_SelectedEntityUiFlags;
extern int g_14ad118;
extern int g_14ad168;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int sv_ClickedObjekt;

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_ShowLagerOptions(unsigned char* buildingRecord, int ownerEntityId);
void d2_OpenTransportPanel(char*);
void d2_RunEquipmentDialog(char*);
void d2_RunWorkerTrainingDialog(unsigned char* obj);

/* ADDRESS: GOLDDETL 0x00592ef0 */
/* ADDRESS: GOLDDE 0x005a4f70 */
void d2_RunWachstubeMenu(char* e)
{
	int lager;
	int transport;
	int ausruesten;
	int regen;

	lager = 0;
	transport = 0;
	ausruesten = 0;
	regen = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop((void*) d2_RunWachstubeMenu, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			ausruesten = RegisterStatusText("contact_AUSRUESTEN", g_14ad118, 0xd);
			regen = RegisterStatusText("contact_REGENERATION", g_14ad168, 0x17);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			lager = RegisterStatusText("contact_LAGER", d2_ContactLagerTextId, 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", d2_ContactTransportTextId, 0x15);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == lager) {
				d2_ShowLagerOptions(e, *(int*) (sv_SelectedBuilding + 0x14));
			}
			else if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(e);
			}
			else if (sv_ClickedObjekt == ausruesten) {
				d2_RunEquipmentDialog(e);
			}
			else if (sv_ClickedObjekt == regen) {
				d2_RunWorkerTrainingDialog(e);
			}
		}
	}
}
