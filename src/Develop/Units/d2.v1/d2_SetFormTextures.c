#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"

extern GuiObj d2_Forms[];
void d2_RestoreFormPageTextures(int index);
void d2_CaptureFormPageTextures(int index, void* a, void* b);
void d2_RenderFormToTextures(int index);

/* ADDRESS: GOLD 0x00474c90 */
/* ADDRESS: GOLDDE 0x00474ca0 */
int d2_SetFormTextures(int index, void* a, void* b)
{
	char* record;
	record = (char*) &d2_Forms[index];
	if (*(int*) (record + 0x190) == 0) {
		return 0;
	}
	if (*(int*) (record + 0x198) == 0) {
		return 0;
	}
	if (a != 0 && b != 0) {
		d2_RestoreFormPageTextures(index);
		d2_CaptureFormPageTextures(index, a, b);
		d2_RenderFormToTextures(index);
	}
	return 1;
}
#else
typedef struct Obj {
	char pad0[0x190];
	int used;
	int pad194;
	int ready;
	char pad19c[0x1ac - 0x19c];
	int h1;
	char* h2;
	char name1[0x40];
	char name2[0x40];
	char pad234[0x2bc - 0x234];
} Obj;
/* SIZE 0x2bc */

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern D2_FORM_RECORD d2_Forms[];

/* ADDRESS: GOLDTL 0x004712d0 */
/* ADDRESS: GOLDDETL 0x004647d0 */
int d2_SetFormTextures(int formId, char* topTex, char* bottomTex)
{
	Obj* form;

	form = &((Obj*) d2_Forms)[formId];
	if (!form->used) {
		return 0;
	}
	if (!form->ready) {
		return 0;
	}
	if (topTex && bottomTex) {
		d2_ResetFormBackground(formId);
		d2_CaptureFormPageTextures(formId, topTex, bottomTex);
		d2_RenderFormToTextures(formId);
	}
	return 1;
}
#endif
