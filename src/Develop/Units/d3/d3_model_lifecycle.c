#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/client_scene_resources.h"

extern unsigned int d3_ModelDetailMode;

char d3_FormatMeshAssetNames(char *, char *, int, char *, char *);
void d3_AddObjectDrawData(char *);
void d3_AttachObjectTextureSet(char *, int, char *);

/* ADDRESS: GOLD 0x0044c5d0 */
char *d3_FindModelByName(char *name)
{
	char *e;

	for (e = *(char **) 0xfc2ffc; e != (char *) 0xfc4a40; e = *(char **) (e + 0x1fc)) {
		if (_strnicmp(name, e, 0x3f) == 0) {
			return e;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0044cbb0 */
void d3_AssignObjectMesh(char *param_1, int param_2, char *param_3)
{
	char local_100[256];
	char cVar1;
	int n;
	int iVar3;

	if (param_2 != 0) {
		if (d3_FindModelByName(param_3) == 0)
			return;
		if (*(int *) (param_1 + 0x1ec) == 0)
			d3_AddObjectDrawData(param_1);
		d3_AttachObjectTextureSet(param_1, param_2, param_3);
		return;
	}

	d3_FormatMeshAssetNames(param_3, (char *) 0, 0, local_100, (char *) 0);
	if (d3_FindModelByName(local_100) == 0)
		return;

	if (*(int *) (param_1 + 0x1ec) == 0)
		d3_AddObjectDrawData(param_1);
	d3_AttachObjectTextureSet(param_1, *(int *) (param_1 + 0x1ec) + 0xf4, local_100);

	cVar1 = d3_FormatMeshAssetNames(param_3, (char *) 0, -1, local_100, (char *) 0);
	if (cVar1 != 0) {
		if (d3_FindModelByName(local_100) != 0) {
			d3_AttachObjectTextureSet(param_1, *(int *) (param_1 + 0x1ec) + 0x5bc, local_100);
		}
	}

	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (n = 1, iVar3 = 0x198; n < 3; n++) {
			if (iVar3 >= 0x4c8)
				return;
			cVar1 = d3_FormatMeshAssetNames(param_3, (char *) 0, n, local_100, (char *) 0);
			if (cVar1 != 0) {
				if (d3_FindModelByName(local_100) != 0) {
					d3_AttachObjectTextureSet(param_1, *(int *) (param_1 + 0x1ec) + 0xf4 + iVar3, local_100);
					iVar3 += 0x198;
				}
			}
		}
	}
}

/* Inferred name; native reference count owns the stock geometry and textures. */
/* ADDRESS: GOLD 0x0044cd40 */
void d3_ReleaseStockModel(char *model)
{
	unsigned char *released;
	int maximum;
	int i;
	int index;

	if (--*(int *) (model + 0x1dc) > 0) return;
	*(char **) (*(char **) (model + 0x1fc) + 0x200) = *(char **) (model + 0x200);
	*(char **) (*(char **) (model + 0x200) + 0x1fc) = *(char **) (model + 0x1fc);
	maximum = -1;
	for (i = 0; i < *(int *) (model + 0x4c); i++) {
		index = *(int *) (*(char **) (model + 0x48) + i * 0x38 + 0x24);
		if (index > maximum) maximum = index;
	}
	released = m_alloc(maximum + 1, (char *) 0x5fc108);
	for (i = 0; i < *(int *) (model + 0x4c); i++) {
		index = *(int *) (*(char **) (model + 0x48) + i * 0x38 + 0x24);
		if (index != -1 && released[index] == 0) {
			d3_ReleaseSceneResourceRef(&d3_TextureBank[index]);
			index = *(int *) (*(char **) (model + 0x48) + i * 0x38 + 0x24);
			released[index] = 1;
		}
	}
	m_FreeTracked(released);
	m_FreeTracked(*(void **) (model + 0x40));
	*(void **) (model + 0x40) = 0;
	m_FreeTracked(*(void **) (model + 0x48));
	*(void **) (model + 0x48) = 0;
	m_FreeTracked(*(void **) (model + 0x204));
	*(void **) (model + 0x204) = 0;
	m_FreeTracked(model);
}
