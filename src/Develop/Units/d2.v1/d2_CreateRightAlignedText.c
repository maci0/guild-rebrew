#ifdef REBREW_GOLD
extern int d2_CurrentWindowId;
extern char* d2_Controls;
int d2_ShowTxt(int x, int y, char* text, int window);
void d2_SetElementFont(int elem, int font);

/* ADDRESS: GOLD 0x005bd2e0 */
/* ADDRESS: GOLDDE 0x005bd190 */
void d2_CreateRightAlignedText(int text_address, int right_x, int y, int width, int font_id)
{
	int control_id;

	control_id = d2_ShowTxt(right_x - width, y, (char*) text_address, d2_CurrentWindowId);
	*(int*) (((unsigned char*) d2_Controls) + control_id * 0x2ec + 0x60) = 1;
	*(short*) (((unsigned char*) d2_Controls) + control_id * 0x2ec + 0x14) = (short) width;
	d2_SetElementFont(control_id, font_id);
}
#else
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1[0x54];
	int f70;
	char pad2[0x280];
} Obj;

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetElementFont(int, int);

/* ADDRESS: GOLDDETL 0x005aafc0 */
void d2_CreateRightAlignedText(int text, int b, int c, int d, int e)
{
	int idx;

	idx = d2_ShowTxt(b - d, c, (char*) text, *(int*) &d2_CurrentWindowId);
	((D2_CONTROL_TL*) d2_Controls)[idx].value_070 = 1;
	((D2_CONTROL_TL*) d2_Controls)[idx].width = d;
	d2_SetElementFont(idx, e);
}
#endif
