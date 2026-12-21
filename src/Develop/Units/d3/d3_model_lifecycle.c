#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

extern unsigned int d3_ModelDetailMode;

char d3_FormatModelVariantName(char* baseName, int altName, int mode, char* key, char* val);
void d3_AddObjectDrawData(char*);
void d3_AttachObjectTextureSet(char*, int, char*);

/* ADDRESS: GOLD 0x0044c5d0 */
/* ADDRESS: GOLDDE 0x0044c5d0 */
char* d3_FindModelByName(char* name)
{
	char* e;

	for (e = *(char**) 0xfc2ffc; e != (char*) 0xfc4a40; e = *(char**) (e + 0x1fc)) {
		if (_strnicmp(name, e, 0x3f) == 0) {
			return e;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0044cbb0 */
/* ADDRESS: GOLDDE 0x0044cbb0 */
void d3_AssignObjectMesh(char* object, int texture_set_destination, char* asset_name)
{
	char asset_name_buffer[256];
	char has_variant_name;
	int lod_variant;
	int lod_slot_offset;

	if (texture_set_destination != 0) {
		if (d3_FindModelByName(asset_name) == 0) {
			return;
		}
		if (*(int*) (object + 0x1ec) == 0) {
			d3_AddObjectDrawData(object);
		}
		d3_AttachObjectTextureSet(object, texture_set_destination, asset_name);
		return;
	}

	d3_FormatModelVariantName(asset_name, 0, 0, asset_name_buffer, (char*) 0);
	if (d3_FindModelByName(asset_name_buffer) == 0) {
		return;
	}

	if (*(int*) (object + 0x1ec) == 0) {
		d3_AddObjectDrawData(object);
	}
	d3_AttachObjectTextureSet(object, *(int*) (object + 0x1ec) + 0xf4, asset_name_buffer);

	has_variant_name = d3_FormatModelVariantName(asset_name, 0, -1, asset_name_buffer, (char*) 0);
	if (has_variant_name != 0) {
		if (d3_FindModelByName(asset_name_buffer) != 0) {
			d3_AttachObjectTextureSet(object, *(int*) (object + 0x1ec) + 0x5bc, asset_name_buffer);
		}
	}

	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (lod_variant = 1, lod_slot_offset = 0x198; lod_variant < 3; lod_variant++) {
			if (lod_slot_offset >= 0x4c8) {
				return;
			}
			has_variant_name = d3_FormatModelVariantName(asset_name, 0, lod_variant, asset_name_buffer, (char*) 0);
			if (has_variant_name != 0) {
				if (d3_FindModelByName(asset_name_buffer) != 0) {
					d3_AttachObjectTextureSet(
						object,
						*(int*) (object + 0x1ec) + 0xf4 + lod_slot_offset,
						asset_name_buffer
					);
					lod_slot_offset += 0x198;
				}
			}
		}
	}
}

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
			d3_ReleaseSceneResourceRef(&d3_TextureBank[index]);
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
