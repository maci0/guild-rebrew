


#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
extern int g_14b5458;
extern int g_14ad0f8;
extern int g_14b5400;
extern int g_14b53fc;
extern int g_14b59d0[];

void __cdecl d2_ClearStatusTextSlots(void);
int __cdecl main_RunFrameLoop(void (__cdecl*)(char*, char*), int);
int __cdecl RegisterStatusText(char*, int, int);
void __cdecl d2_OpenTransportPanel(char*);
void __cdecl d2_ShowLagerOptions(char*, int);
void __cdecl d2_RunDomizilKabinettDialog(char*, char*);
int __cdecl he_GetActionProgress(char*, int*, float*, int);
void __cdecl d2_ShowModalMessageBox(int, int);
void __cdecl d2_RunProduktionDialog(char*);
#ifdef REBREW_GOLD
#define d2_ShowAlchemyFormulaBook fcn_0057c950
#endif

void __cdecl d2_ShowAlchemyFormulaBook(char*);
void __cdecl d2_RunAlchemistryWorkshopDialog(char*);
void __cdecl d2_RunAlchemyDialog(char*);

/* ADDRESS: GOLDDE 0x00570790 */
void __cdecl d2_RunAlchemistMenu(char* a, char* b)
{
	int book;
	int alch;
	int x;
	int y;
	int contract;
	int store;
	int transport;
	int alchcontract;
	int r;

	contract = 0;
	store = 0;
	transport = 0;
	book = 0;
	alchcontract = 0;
	alch = 0;
	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunAlchemistMenu, 0x67fff) != 0) {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_SelectedEntityUiFlags & 0x200) {
			alch = RegisterStatusText("contact_REZEPTBUCH", g_14b5458, 0x16);
			book = RegisterStatusText("contact_PRODUKTION_ALCHIMIST", g_14ad0f8, 0x13);
		}
		if (d2_SelectedEntityUiFlags & 0x400) {
			contract = RegisterStatusText("contact_CONTRACT", g_14b5400, 0xe);
			store = RegisterStatusText("contact_LAGER", g_14ad0f0, 0xe);
			transport = RegisterStatusText("contact_TRANSPORT", g_14ad100, 0x15);
			alchcontract = RegisterStatusText("contact_ALCHIMISTENVERTRAG", g_14b53fc, 0x16);
		}
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == transport) {
				d2_OpenTransportPanel(a);
			} else if (sv_ClickedObjekt == store) {
				d2_ShowLagerOptions(a, *(int*) (a + 0x5d));
			} else if (*(int*) (b + 0x1c) != 0) {
				d2_RunDomizilKabinettDialog(a, b);
			} else if (sv_ClickedObjekt == book) {
				r = he_GetActionProgress(a, &y, (float*) &x, 0);
				if (r != 0) {
					d2_ShowModalMessageBox(g_14b59d0[r], 0x100);
				} else {
					d2_RunProduktionDialog(a);
				}
			} else if (sv_ClickedObjekt == alch) {
				d2_ShowAlchemyFormulaBook(a);
			} else if (sv_ClickedObjekt == alchcontract) {
				d2_RunAlchemistryWorkshopDialog(a);
			} else if (sv_ClickedObjekt == contract) {
				d2_RunAlchemyDialog(a);
			}
		}
	}
}
