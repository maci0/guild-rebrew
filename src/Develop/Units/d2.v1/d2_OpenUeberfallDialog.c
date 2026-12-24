/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

#include "Develop/Units/vfs/txt_text_ids.h"
#if defined(REBREW_GOLD)
void d2_InitPlayerBar(char*, int);
#else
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
		d2_InitPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6804], (void*) d2_ConfirmUeberfall, 0);
#else
		d2_InitPlayerBar(a, 0);
		d2_RunCityScrollMapDialog(4, 0, (int) txt_TextEntries[6804], (void*) d2_ConfirmUeberfall, 0);
#endif
		d2_RestoreHudAfterDialog();
		sv_ClearObjectSelection();
	}
}
