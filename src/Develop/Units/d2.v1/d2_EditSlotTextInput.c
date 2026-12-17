#include <string.h>

#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d2_SlotInputArg1[];
extern char d2_SlotInputArg2[];
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int tp_d2_SelectedControl;

void d2_SetElementFont(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
int main_RunFrameLoop(void*, int);
char* d2_GetControlValue(int);
void d2_DestroyElement(int);

/* Gold native bitmap-index/argument/state operands at 0x005d4610. */
#if defined(REBREW_GOLD)
#define SLOT_INPUT_BILD_INDEX(h) (d2_Controls[h].bild_offset)
#define SLOT_INPUT_ARG1 ((char*) 0xfa6030)
#define SLOT_INPUT_ARG2 ((char*) 0xfa617c)
void d2_AssignElementFont(int, int);
void d2_DestroyGuiElement(int);
#define d2_SetElementFont d2_AssignElementFont
#define d2_DestroyElement d2_DestroyGuiElement
#else
#define SLOT_INPUT_BILD_INDEX(h) (*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[h].value_088))
#define SLOT_INPUT_ARG1 d2_SlotInputArg1
#define SLOT_INPUT_ARG2 d2_SlotInputArg2
#endif

/* ADDRESS: GOLDDETL 0x005c20a0 */
int d2_EditSlotTextInput(int input_x, int input_y, char* text)
{
	int result;
	int input_control;

	result = 0;
	input_control = d2_OpenInputIcon(input_x, input_y, 0, d2_FontHeight, 1);
	d2_SetElementFont(input_control, 0x53);
	d2_SetElementValue(input_control, text);
	d2_SelectControl(input_control);
#if defined(REBREW_GOLD)
	{
		int* index;
		index = &d2_Controls[input_control].bild_offset;
		*(int*) (SLOT_INPUT_ARG1 + *index * 0x160) = 0x80;
		*(int*) (SLOT_INPUT_ARG2 + *index * 0x160) = 0x110;
	}
#else
	*(int*) (SLOT_INPUT_ARG1 + SLOT_INPUT_BILD_INDEX(input_control) * 0x160) = 0x80;
	*(int*) (SLOT_INPUT_ARG2 + SLOT_INPUT_BILD_INDEX(input_control) * 0x160) = 0x110;
#endif
	d2_SetBildArgument(input_control, 0x1f);
	while (main_RunFrameLoop(d2_EditSlotTextInput, main_LoopFlags) != 0) {
		if ((*(unsigned char*) &io_LastKeyScancode) == 0x1c) {
			strcpy(text, d2_GetControlValue(input_control));
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		if (io_RightButtonReleased != 0 || tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyElement(input_control);
	return result;
}
