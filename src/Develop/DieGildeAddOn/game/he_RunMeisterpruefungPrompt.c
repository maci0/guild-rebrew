

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"







#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern float g_6652c8;
extern char g_6a5a10[];

int __cdecl gm_CompareGameTime(pos14_7f4c00*, char*);
void __cdecl d2_CloseActionPopup(char*);
void __cdecl he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/spiel.h"
void __cdecl cm_RequestMoveCredits(int, int, unsigned char, int);
void __cdecl gm_AdjustOfficeHoldersFavor(unsigned short, int);
int __cdecl d2_CreateActionPopupSlot(char*, int, int, char*, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);

/* ADDRESS: GOLDDE 0x00536bd0 */
void __cdecl he_RunMeisterpruefungPrompt(char* u)
{
	int v;

	if (*(int*) (u + 0x70) != -1 && *(int*) (u + 0x70) != -2) {
		if (gm_CompareGameTime(&gm_GameTime, u + 0x44) == -1) {
			return;
		}
		switch (*(int*) (u + 0x70)) {
		case 0:
			v = (int) (gm_CalcPersonWealth(*(unsigned short*) (u + 8)) * g_6652c8);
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
				    (int) (gm_CalcPersonWealth(*(unsigned short*) (u + 8)) * g_6652c8));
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
