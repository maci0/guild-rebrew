#include "Develop/Units/d2.v1/gold_gui.h"

extern GuiObj d2_Forms[];
void d2_RestoreFormPageTextures(int index);
void d2_CaptureFormPageTextures(int index, void* a, void* b);
void d2_RenderFormToTextures(int index);

/* ADDRESS: GOLD 0x00474c90 */
/* ADDRESS: GOLDDE 0x00474ca0 */
int d2_UpdateFormPageTextures(int index, void* a, void* b)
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
