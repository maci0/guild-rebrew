#ifdef REBREW_GOLD
#define CAMERA_HELPER_LIST 0x5fb5b0
#define CAMERA_HELPER_CALLBACK 0x43b670
#else
extern int d3_ActiveScene;
char __cdecl d3_InvalidateNodeRenderCacheCallback(char* p, char clearBit);
#define CAMERA_HELPER_LIST &d3_ActiveScene
#define CAMERA_HELPER_CALLBACK (int) d3_InvalidateNodeRenderCacheCallback
#endif

void __cdecl d3_VisitSceneObjects(int, int, int, int, int);

/* ADDRESS: GOLDDE 0x00431ca0 */
void __cdecl d3_InvalidateSubTreeFlags(int node, int clearBit)
{
	d3_VisitSceneObjects(*(int*) CAMERA_HELPER_LIST, node, 0x1ff, CAMERA_HELPER_CALLBACK, clearBit & 0xff);
}
