/* SIZE 0x8 */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_quadtree_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct Link {
	char* e;
	struct Link* next;
} Link;

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, void* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_SplitQuadtreeNode(unsigned int* node, unsigned int splitLimit, unsigned int depth, unsigned int maxDepth);

/* ADDRESS: GOLD 0x004582c0 */
/* ADDRESS: GOLDTL 0x00454c00 */
/* ADDRESS: GOLDDETL 0x0044a4b0 */
/* ADDRESS: GOLDDE 0x004582d0 */
char* d3_BuildSceneQuadtree(int node, int mask, int split_limit, int max_depth)
{
	char* ctx;
	Link* l;

	ctx = m_PoolAlloc(d3_QuadtreeNodePool, 0x48, 0x40);
	((D3_QUADTREE_RECORD*) ctx)->scene_object_mask = mask;
	((D3_QUADTREE_RECORD*) ctx)->split_limit = split_limit;
	((D3_QUADTREE_RECORD*) ctx)->max_depth = max_depth;
	d3_VisitSceneObjects(d3_ActiveScene, node, mask, d3_CollectActiveMeshObjects, ctx);
	d3_SplitQuadtreeNode((unsigned int*) ctx, split_limit, 1, max_depth);
	if (((D3_QUADTREE_RECORD*) ctx)->object_count == 0) {
		m_pool_free(d3_QuadtreeNodePool, ctx);
		return 0;
	}
	for (l = *(Link**) (ctx + 0x3c); l != 0; l = l->next) {
		*(int*) (*(char**) (l->e + 0x1ec) + 0xb0) = -1;
	}
	return ctx;
}
