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
