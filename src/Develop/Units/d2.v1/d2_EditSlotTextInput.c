

#include <string.h>

extern char* d2_Controls;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_102d150[];
extern char g_102d29c[];
extern int main_LoopFlags;
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int tp_d2_SelectedControl;

void __cdecl d2_SetElementFont(int, int);
#include "Develop/Units/d2.v1/d2_gui.h"
int __cdecl main_RunFrameLoop(void*, int);
char* __cdecl d2_GetControlValue(int);
void __cdecl d2_DestroyElement(int);

/* Gold native bitmap-index/argument/state operands at 0x005d4610. */
#if defined(REBREW_GOLD)
#define SLOT_INPUT_BILD_INDEX(h) (g_00f8f080[h].bild_offset)
#define SLOT_INPUT_ARG1 ((char*) 0xfa6030)
#define SLOT_INPUT_ARG2 ((char*) 0xfa617c)
#define d2_FontHeight (*(int*) 0xf8f084)
void __cdecl d2_AssignElementFont(int, int);
void __cdecl d2_DestroyGuiElement(int);
#define d2_SetElementFont d2_AssignElementFont
#define d2_DestroyElement d2_DestroyGuiElement
#else
#define SLOT_INPUT_BILD_INDEX(h) (*(int*) ((char*) &((D2_CONTROL_TL*) d2_Controls)[h].value_088))
#define SLOT_INPUT_ARG1 g_102d150
#define SLOT_INPUT_ARG2 g_102d29c
#endif

/* ADDRESS: GOLDDE 0x005c20a0 */
int __cdecl d2_EditSlotTextInput(int a, int b, char* text)
{
	int result;
	int h;

	result = 0;
	h = d2_OpenInputIcon(a, b, 0, d2_FontHeight, 1);
	d2_SetElementFont(h, 0x53);
	d2_SetElementValue(h, text);
	d2_SelectControl(h);
#if defined(REBREW_GOLD)
	{
		int* index;
		index = &g_00f8f080[h].bild_offset;
		*(int*) (SLOT_INPUT_ARG1 + *index * 0x160) = 0x80;
		*(int*) (SLOT_INPUT_ARG2 + *index * 0x160) = 0x110;
	}
#else
	*(int*) (SLOT_INPUT_ARG1 + SLOT_INPUT_BILD_INDEX(h) * 0x160) = 0x80;
	*(int*) (SLOT_INPUT_ARG2 + SLOT_INPUT_BILD_INDEX(h) * 0x160) = 0x110;
#endif
	d2_SetBildArgument(h, 0x1f);
	while (main_RunFrameLoop(d2_EditSlotTextInput, main_LoopFlags) != 0) {
		if ((*(unsigned char*)&io_LastKeyScancode) == 0x1c) {
			strcpy(text, d2_GetControlValue(h));
			d2_DialogCloseRequested = 1;
			result = 1;
		}
		if (io_RightButtonReleased != 0 || tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyElement(h);
	return result;
}
