/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
/* clang-format on */

typedef struct FORM_STATE {
	char pad0[0x190];
	int used;
	int pad194;
	int ready;
	char pad19c[D2_FORM_SIZE - 0x19c];
} FORM_STATE;

#ifdef REBREW_GOLD
#define RESET_FORM_TEXTURES d2_RestoreFormPageTextures
void d2_RestoreFormPageTextures(int form);
#else
#define RESET_FORM_TEXTURES d2_ResetFormBackground
#endif

extern D2_FORM_RECORD d2_Forms[];

/* ADDRESS: GOLD 0x00474c90 */
/* ADDRESS: GOLDTL 0x004712d0 */
/* ADDRESS: GOLDDETL 0x004647d0 */
/* ADDRESS: GOLDDE 0x00474ca0 */
int d2_SetFormTextures(int formId, char* topTex, char* bottomTex)
{
	FORM_STATE* form;

	form = &((FORM_STATE*) d2_Forms)[formId];
	if (!form->used) {
		return 0;
	}
	if (!form->ready) {
		return 0;
	}
	if (topTex && bottomTex) {
		RESET_FORM_TEXTURES(formId);
		d2_CaptureFormPageTextures(formId, topTex, bottomTex);
		d2_RenderFormToTextures(formId);
	}
	return 1;
}
