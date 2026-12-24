#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
extern char d3_ModelListSentinel[];
extern char* d3_ModelListHead;

extern unsigned int d3_ModelDetailMode;

char d3_FormatModelVariantName(char* baseName, int altName, int mode, char* key, char* val);
void d3_AddObjectDrawData(char*);
void d3_AttachModelPart();

/* Inferred name; native reference count owns the stock geometry and textures. */
/* ADDRESS: GOLD 0x0044cd40 */
/* ADDRESS: GOLDDE 0x0044cd40 */
void d3_ReleaseStockModel(char* model)
{
	unsigned char* released;
	int maximum;
	int i;
	int index;

	if (--*(int*) (model + 0x1dc) > 0) {
		return;
	}
	*(char**) (*(char**) (model + 0x1fc) + 0x200) = *(char**) (model + 0x200);
	*(char**) (*(char**) (model + 0x200) + 0x1fc) = *(char**) (model + 0x1fc);
	maximum = -1;
	for (i = 0; i < *(int*) (model + 0x4c); i++) {
		index = *(int*) (*(char**) (model + 0x48) + i * 0x38 + 0x24);
		if (index > maximum) {
			maximum = index;
		}
	}
	released = m_alloc(maximum + 1, "d3_io_t:DeleteStockObject");
	for (i = 0; i < *(int*) (model + 0x4c); i++) {
		index = *(int*) (*(char**) (model + 0x48) + i * 0x38 + 0x24);
		if (index != -1 && released[index] == 0) {
			d3_ReleaseTexture(&d3_TextureBank[index]);
			index = *(int*) (*(char**) (model + 0x48) + i * 0x38 + 0x24);
			released[index] = 1;
		}
	}
	m_FreeTracked(released);
	m_FreeTracked(*(void**) (model + 0x40));
	*(void**) (model + 0x40) = 0;
	m_FreeTracked(*(void**) (model + 0x48));
	*(void**) (model + 0x48) = 0;
	m_FreeTracked(*(void**) (model + 0x204));
	*(void**) (model + 0x204) = 0;
	m_FreeTracked(model);
}
