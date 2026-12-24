/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
/* clang-format on */

/* Callbacks, list links and texture set of a cached model. */
#ifdef REBREW_GOLD
typedef struct CACHED_MODEL {
	char pad0[0x1e8];
	void* release;
	void* transform_normals;
	void* blend_vertices;
	void* compute_bounds;
	void* get_radius;
	struct CACHED_MODEL* prev;
	struct CACHED_MODEL* next;
	int texture_set;
} CACHED_MODEL;

void d3_ReleaseStockModel(int model);
#define RELEASE_MODEL d3_ReleaseStockModel
#else
typedef struct CACHED_MODEL {
	char pad0[0x1ec];
	void* release;
	void* compute_bounds;
	void* get_radius;
	struct CACHED_MODEL* prev;
	struct CACHED_MODEL* next;
	int texture_set;
} CACHED_MODEL;

#define RELEASE_MODEL d3_ReleaseAGFMesh
#endif

char* d3_AppendVfsAssetPath(char* name, char* extension);
void d3_LoadTextureSet(char* name, int* texture_set, int* width, int* height);
char* d3_LoadAGF();
void d3_ComputeNodeBoundsBox(void);
#ifdef REBREW_GOLD
void d3_TransformMeshNormalsToView(char* object, char* mesh);
#endif

/* ADDRESS: GOLD 0x0044df40 */
/* ADDRESS: GOLDTL 0x0044c0e0 */
/* ADDRESS: GOLDDETL 0x00442580 */
/* ADDRESS: GOLDDE 0x0044df40 */
char* d3_LoadCachedModel(char* path, char* name)
{
	CACHED_MODEL* model;
	char* file;
	int loaded_set;
	int texture_set;
	int height;
	int width;
	char buffer[0x100];

	model = 0;
	file = d3_AppendVfsAssetPath(path, ".bgf");
	if (file != 0) {
		width = 0;
		height = 0;
		texture_set = 0;
		strcpy(buffer, file);
		d3_LoadTextureSet(name, &texture_set, &width, &height);
		if (texture_set == 0) {
			d3_LoadTextureSet(path, &texture_set, &width, &height);
		}
		loaded_set = texture_set;
		model = (CACHED_MODEL*) d3_LoadAGF(buffer, name, loaded_set, width, height);
		if (model != 0) {
			if (loaded_set != 0 && model->texture_set != loaded_set) {
				m_FreeTracked((void*) loaded_set);
			}
			model->release = (void*) RELEASE_MODEL;
#ifdef REBREW_GOLD
			model->transform_normals = (void*) d3_TransformMeshNormalsToView;
			model->blend_vertices = (void*) d3_BlendObjectMorphVertices;
#endif
			model->compute_bounds = (void*) d3_ComputeNodeBoundsBox;
			model->get_radius = (void*) d3_GetModelRadius;
		}
		else if (loaded_set != 0) {
			m_FreeTracked((void*) loaded_set);
		}
		if (model != 0) {
			model->next = ((CACHED_MODEL*) d3_ModelListSentinel)->next;
			((CACHED_MODEL*) d3_ModelListSentinel)->next = model;
			model->prev = (CACHED_MODEL*) d3_ModelListSentinel;
			model->next->prev = model;
		}
	}
	return (char*) model;
}
