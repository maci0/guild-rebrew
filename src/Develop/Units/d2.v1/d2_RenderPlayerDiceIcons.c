/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d2_ClearWindowChildren(int, int);
int io_AppendText(char*, ...);
void d2_AddElementToWindow(int, int, int, int);

/* ADDRESS: GOLDDETL 0x00585a60 */
/* ADDRESS: GOLDDE 0x00597920 */
void d2_RenderPlayerDiceIcons(int text, unsigned char* player)
{
	int i;
	int x;
	int y;

	d2_ClearWindowChildren(d2_CurrentWindowId, 1);
	io_AppendText(str_CZ_s, text);
	i = 0;
	x = 0x1c;
	if (*(char*) (*(int*) player + 2) == 6) {
		y = 0x1d;
		while (i < player[4]) {
			d2_AddElementToWindow(x, y, player[0xc + i] + 0x75a, d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = i > 7 ? 0x46 : 0x1d;
		}
	}
	else {
		y = 0x1d;
		while (i < player[4]) {
			d2_AddElementToWindow(x, y, 0x761, d2_CurrentWindowId);
			i++;
			if (i % 8 == 0) {
				x = 0;
			}
			else {
				x += 0x3a;
			}
			y = i > 7 ? 0x46 : 0x1d;
		}
	}
}
