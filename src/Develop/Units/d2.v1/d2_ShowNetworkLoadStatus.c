#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_LoadingScreenFormId;
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);

/* ADDRESS: GOLD 0x00510e50 */
/* ADDRESS: GOLDTL 0x00514570 */
/* ADDRESS: GOLDDE 0x004ff010 */
void __cdecl d2_ShowNetworkLoadStatus(unsigned int message)
{
	d2_SetForm(*&d2_LoadingScreenFormId, 2);
	io_AppendText((char*) ((int) &str_dollar_C));
	io_AppendText((char*) (message));
	d2_RenderAndPresentFrame();
}
