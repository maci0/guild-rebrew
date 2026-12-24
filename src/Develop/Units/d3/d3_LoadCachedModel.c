#ifdef REBREW_GOLD
#include <string.h>
extern char* d3_ComputeNodeBoundsBox(char* object, char* mesh, float* matrix);
extern void d3_BlendObjectMorphVertices(char* object, char* mesh, float* matrix);
extern void d3_ReleaseStockModel(int);
extern float d3_GetModelRadius(int unused, char* node);
extern void d3_TransformMeshNormalsToView(char* object, char* mesh);

extern int g_fc4c40;
extern int g_fc4a40;

char* d3_AppendVfsAssetPath(int, char*);
void d3_LoadTextureSet(char* name, char** tex, int* width, int* height);
char* d3_LoadAGF();
void m_FreeTracked(int);
/* ADDRESS: GOLD 0x0044df40 */
/* ADDRESS: GOLDDE 0x0044df40 */
int d3_LoadCachedModel(int model_asset_name, int texture_asset_name)
{
	int loaded_texture_set;
	char* model_vfs_path;
	int model_template;
	int texture_set;
	int texture_height;
	int texture_width;
	char model_path_buffer[256];

	model_template = 0;
	model_vfs_path = d3_AppendVfsAssetPath(model_asset_name, ".bgf");
	if (model_vfs_path != (char*) 0) {
		texture_width = 0;
		texture_height = 0;
		texture_set = 0;
		strcpy(model_path_buffer, model_vfs_path);
		d3_LoadTextureSet((char*) texture_asset_name, (char**) &texture_set, &texture_width, &texture_height);
		if (texture_set == 0) {
			d3_LoadTextureSet((char*) model_asset_name, (char**) &texture_set, &texture_width, &texture_height);
		}
		loaded_texture_set = texture_set;
		model_template =
			(int) d3_LoadAGF(model_path_buffer, texture_asset_name, texture_set, texture_width, texture_height);
		if (model_template != 0) {
			if ((loaded_texture_set != 0) && (*(int*) (model_template + 0x204) != loaded_texture_set)) {
				m_FreeTracked(loaded_texture_set);
			}
			*(int*) (model_template + 0x1e8) = ((int) d3_ReleaseStockModel);
			*(int*) (model_template + 0x1ec) = ((int) d3_TransformMeshNormalsToView);
			*(int*) (model_template + 0x1f0) = ((int) d3_BlendObjectMorphVertices);
			*(int*) (model_template + 0x1f4) = ((int) d3_ComputeNodeBoundsBox);
			*(int*) (model_template + 0x1f8) = ((int) d3_GetModelRadius);
		}
		else {
			if (loaded_texture_set != 0) {
				m_FreeTracked(loaded_texture_set);
			}
		}
		if (model_template != 0) {
			*(int*) (model_template + 0x200) = g_fc4c40;
			g_fc4c40 = model_template;
			*(int*) (model_template + 0x1fc) = (int) &g_fc4a40;
			*(int*) (*(int*) (model_template + 0x200) + 0x1fc) = model_template;
		}
	}
	return model_template;
}
#else
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

extern char* d3_ModelListTail;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

char* d3_AppendVfsAssetPath(char* s, char* sub);
void d3_LoadTextureSet(char* name, int* a, int* b, int* c);
char* d3_LoadAGF();
void m_FreeTracked(int p);
void d3_ComputeNodeBoundsBox(void);

/* ADDRESS: GOLDTL 0x0044c0e0 */
/* ADDRESS: GOLDDETL 0x00442580 */
char* d3_LoadCachedModel(char* path, char* name)
{
	char* r;
	char* p;
	int x;
	int a;
	int c;
	int b;
	char buf[0x100];

	r = 0;
	p = d3_AppendVfsAssetPath(path, ".bgf");
	if (p != 0) {
		b = 0;
		c = 0;
		a = 0;
		strcpy(buf, p);
		d3_LoadTextureSet(name, &a, &b, &c);
		if (a == 0) {
			d3_LoadTextureSet(path, &a, &b, &c);
		}
		x = a;
		r = d3_LoadAGF(buf, name, x, b, c);
		if (r != 0) {
			if (x != 0 && *(int*) (r + 0x200) != x) {
				m_FreeTracked(x);
			}
			*(void**) (r + 0x1ec) = (void*) d3_ReleaseAGFMesh;
			*(void**) (r + 0x1f0) = (void*) d3_ComputeNodeBoundsBox;
			*(void**) (r + 0x1f4) = (void*) d3_GetModelRadius;
		}
		else if (x != 0) {
			m_FreeTracked(x);
		}
		if (r != 0) {
			*(char**) (r + 0x1fc) = d3_ModelListTail;
			d3_ModelListTail = r;
			*(char**) (r + 0x1f8) = d3_ModelListSentinel;
			*(char**) (*(char**) (r + 0x1fc) + 0x1f8) = r;
		}
	}
	return r;
}
#endif
