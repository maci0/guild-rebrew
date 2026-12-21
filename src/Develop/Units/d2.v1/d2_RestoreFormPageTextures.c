#include "Develop/client_types.h"

extern D2_FORM_RECORD d2_Forms[];

void* d3_FindTextureByName(char* name);
int d2_BlitSurfaceClipped(int x, int y, int w, int h, char* s, int sx, int sy, int* dds);

/* ADDRESS: GOLD 0x00474d00 */
/* ADDRESS: GOLDDE 0x00474d10 */
void d2_RestoreFormPageTextures(int slot)
{
	int i;
	char* form;
	char* name;
	char* tex;
	int size;

	form = (char*) d2_Forms + slot * 0x2ac;
	for (i = 0; i < 2; i++) {
		if (i == 0) {
			name = form + 0x1ac;
		}
		else if (i == 1) {
			name = form + 0x1ec;
		}
		else {
			continue;
		}
		if (*name != 0) {
			tex = d3_FindTextureByName(name);
			if (tex != 0) {
				size = *(int*) (tex + 0x74);
				if (i == 0) {
					d2_BlitSurfaceClipped(0, 0, size, size, *(void**) (form + 0x1a8), 0, 0, *(void**) (tex + 0x60));
				}
				else {
					d2_BlitSurfaceClipped(0, size, size, size, *(void**) (form + 0x1a8), 0, 0, *(void**) (tex + 0x60));
				}
			}
		}
	}
	form[0x1ac] = 0;
	form[0x1ec] = 0;
}
