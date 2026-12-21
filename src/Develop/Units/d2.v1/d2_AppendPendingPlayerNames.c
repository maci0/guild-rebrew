typedef struct {
	int used;
	int x4;
	int x8;
	int xc;
	int x10;
	char name[0x348];
} Player35c;
/* SIZE 0x35c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_dollar_A[];

void d2_SetForm(int, int);
int io_AppendText(char*, ...);

/* ADDRESS: GOLDDETL 0x004d1990 */
/* ADDRESS: GOLDDE 0x004e37a0 */
void d2_AppendPendingPlayerNames(unsigned char* ctx)
{
	int i;

	for (i = 0; i < ctx[0x30]; i++) {
		if (((Player35c*) cut_ParticipantSlots)[i].xc == 0 && ((Player35c*) cut_ParticipantSlots)[i].x8 != 0) {
			d2_SetForm(*(int*) (ctx + 0x2c), 0);
			io_AppendText(((Player35c*) cut_ParticipantSlots)[i].name);
			io_AppendText(str_dollar_A);
			((Player35c*) cut_ParticipantSlots)[i].xc = 1;
		}
	}
}
