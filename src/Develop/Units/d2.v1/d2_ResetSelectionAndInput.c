#include "Develop/Units/d2.v1/d2_gui.h"
extern char io_LastKeyScancode[];
void io_ClearInputState(void);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00476b60 */
/* ADDRESS: GOLDDE 0x00476b70 */
void d2_ResetSelectionAndInput(void)
{
	d2_DialogButtonAction = 0xffffffff;
	io_ClearInputState();
	io_LastKeyScancode[0] = 0;
}
#else
/* ADDRESS: GOLDTL 0x00473660 */
/* ADDRESS: GOLDDETL 0x004663c0 */
void d2_ResetSelectionAndInput(void)
{
	*&d2_DialogButtonAction = 0xffffffff;
	io_ClearInputState();
	*(char*) &io_LastKeyScancode = 0;
}
#endif
