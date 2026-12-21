#include "Develop/DieGildeAddOn/game/ch_motion.h"
extern char* d3_ObjectListHead;
extern int d3_SceneRootSentinelTail;
extern char* d3_SceneRenderListHead;
extern int g_fb9598;
extern int d3_SceneRootSentinel;

char d3_MatchObjectTypeMask(int type, unsigned int flags);

/* ADDRESS: GOLD 0x00438d40 */
/* ADDRESS: GOLDDE 0x00438d40 */
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
)
{
	char* n;
	char result;
	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			result = 1;
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				result = callback(node, context);
				if (!result) {
					return 0;
				}
			}
			if (*(char**) (node + 0x1fc) != 0 && (result & 0x80) == 0) {
				result = d3_VisitSceneObjectsUntilStopped(
					scene,
					*(char**) (node + 0x1fc),
					flags & ~0x200,
					callback,
					context
				);
			}
			if (!result) {
				return 0;
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + 0x1f0);
			if (node == 0) {
				break;
			}
		} while (!(node[0x210] & 1));
	}
	else {
		if (scene == (char*) d3_ActiveScene) {
			*(int*) (scene + 0x80) = (int) d3_ObjectListHead;
			*(int*) (scene + 0x84) = d3_SceneRootSentinelTail;
			*(int*) (scene + 0xa4) = (int) d3_SceneRenderListHead;
			*(int*) (scene + 0xa8) = g_fb9598;
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != (char*) &d3_SceneRootSentinel; n = *(char**) (n + 0x1f0)) {
			if (!d3_VisitSceneObjectsUntilStopped(scene, n, flags, callback, context)) {
				return 0;
			}
		}
	}
	return 1;
}
