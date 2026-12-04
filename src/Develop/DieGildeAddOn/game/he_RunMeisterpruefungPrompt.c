

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"







#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_6652c8;
extern char g_6a5a10[];

int gm_CompareGameTime(pos14_7f4c00*, char*);
void d2_CloseActionPopup(char*);
void he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/spiel.h"
void cm_RequestMoveCredits(int, int, unsigned char, int);
void gm_AdjustOfficeHoldersFavor(unsigned short, int);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDE 0x00536bd0 */
void he_RunMeisterpruefungPrompt(char* u)
{
	int v;

	if (*(int*) (u + 0x70) != -1 && *(int*) (u + 0x70) != -2) {
		if (gm_CompareGameTime(&gm_GameTime, u + 0x44) == -1) {
			return;
		}
		switch (*(int*) (u + 0x70)) {
		case 0:
			v = (gm_CalcPersonWealth(*(unsigned short*) (u + 8)) * g_6652c8);
			if (*(char**) (u + 0x74) == 0) {
				d2_CreateActionPopupSlot(u, 0, 0, g_6a5a10, 0x5ec);
			}
			d2_SetForm(*(int*) (*(char**) (u + 0x74) + 8), 0);
			io_AppendText((char*) ((int) str_dollar_C));
			io_AppendText((char*) (0x10b1), *(unsigned short*) (u + 8), v);
			*(int*) (u + 0x70) = 1;
			break;
		case 1:
			if (*(char**) (u + 0x74) == 0) {
				*(int*) (u + 0x70) = 0;
				return;
			}
			if (g_100f884 != *(int*) (*(char**) (u + 0x74) + 8) || d2_DialogButtonAction == -1) {
				return;
			}
			if (d2_DialogButtonAction == 2) {
				cm_RequestMoveCredits(*(int*) (gm_CityEntity + 4), ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[*(unsigned short*) (u + 8)].entity_id, gm_ActiveTownIndex,
				    (gm_CalcPersonWealth(*(unsigned short*) (u + 8)) * g_6652c8));
				gm_AdjustOfficeHoldersFavor(*(unsigned short*) (u + 8), 8);
				d2_CloseActionPopup(u);
				he_FreeAction(u);
				return;
			}
			if (d2_DialogButtonAction == 1) {
				gm_AdjustOfficeHoldersFavor(*(unsigned short*) (u + 8), -6);
				d2_CloseActionPopup(u);
				he_FreeAction(u);
			}
			break;
		}
	} else {
		if (*(char**) (u + 0x74) != 0) {
			d2_CloseActionPopup(u);
		}
		he_FreeAction(u);
	}
}
