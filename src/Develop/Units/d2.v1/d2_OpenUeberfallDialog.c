/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#if defined(REBREW_GOLD)
extern char* txt_TextEntries[];
void d2_OpenPlayerBar(char*, int);
#else
extern int g_14abd70;
void d2_InitPlayerBar(char*, int);
#endif

int d2_CheckOwnerBlocked(char*);
void d2_RunCityScrollMapDialog(int, void*, int, void*, int);
void sv_ClearObjectSelection(void);

/* ADDRESS: GOLD 0x00594260 */
/* ADDRESS: GOLDDETL 0x005822c0 */
/* ADDRESS: GOLDDE 0x00594180 */
void d2_OpenUeberfallDialog(char* a)
{
	if (d2_CheckOwnerBlocked(a) == 0) {
#if defined(REBREW_GOLD)
		d2_OpenPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6804], (void*) d2_ConfirmUeberfall, 0);
#else
		d2_InitPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, g_14abd70, (void*) d2_ConfirmUeberfall, 0);
#endif
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}
