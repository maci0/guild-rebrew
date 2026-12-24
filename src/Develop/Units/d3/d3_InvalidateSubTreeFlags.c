#ifdef REBREW_GOLD
char d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
#define CAMERA_HELPER_LIST ((int) &d3_ActiveScene)
#define CAMERA_HELPER_CALLBACK ((int) d3_InvalidateNodeRenderCacheCallback)
#else
extern int d3_ActiveScene;
char d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
#define CAMERA_HELPER_LIST &d3_ActiveScene
#define CAMERA_HELPER_CALLBACK (int) d3_InvalidateNodeRenderCacheCallback
#endif

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
extern int d3_ActiveScene;

/* ADDRESS: GOLDDETL 0x00431ca0 */
/* ADDRESS: GOLDDE 0x0043b6b0 */
void d3_InvalidateSubTreeFlags(int node, int clearBit)
{
	d3_VisitSceneObjects(*(int*) CAMERA_HELPER_LIST, node, 0x1ff, CAMERA_HELPER_CALLBACK, clearBit & 0xff);
}
