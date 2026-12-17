extern char d2_PlayerFirstName[];
extern char d2_PlayerFamilyName[];
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_PlayerCoatOfArms;
extern char d2_PlayerGender;
extern char d2_PlayerFaith;
extern char d2_PlayerProfession;

/* clang-format off */
#include <string.h>
/* clang-format on */

void d2_RunChoosePlayerDialog(int, int);
void d2_ShowChooseProfessionDialog(int);

int d2_RunCreatePlayerWizard(char* p, char* s)
{
	strcpy(d2_PlayerFirstName, p + 0x30);
	strcpy(d2_PlayerFamilyName, s);
	strcpy(d2_SelectedPlayerName, "Eurer Stadt");
	d2_RunChoosePlayerDialog(0xc6, 1);
	d2_ShowChooseProfessionDialog(0xc6);
	strcpy(p + 0x30, d2_PlayerFirstName);
	strcpy(s, d2_PlayerFamilyName);
	*(short*) (p + 0xa) = 0x12;
	*(int*) (p + 0x54) = d2_PlayerCoatOfArms;
	p[9] = d2_PlayerGender;
	p[0xc] = d2_PlayerFaith;
	p[0x164] = d2_PlayerProfession;
	return 1;
}
