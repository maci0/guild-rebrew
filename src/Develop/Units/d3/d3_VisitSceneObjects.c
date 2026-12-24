#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/ch_motion.h"
extern char* d3_ObjectListHead;
extern int d3_SceneRootSentinelTail;
extern char* d3_SceneRenderListHead;
extern int d3_SceneRenderListTail;
extern int d3_SceneRootSentinel;

char d3_MatchObjectTypeMask(int type, unsigned int flags);

/* ADDRESS: GOLD 0x00438d40 */
/* ADDRESS: GOLDDE 0x00438d40 */
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context)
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
				result = d3_VisitSceneObjects(scene, *(char**) (node + 0x1fc), flags & ~0x200, callback, context);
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
			*(int*) (scene + 0xa8) = d3_SceneRenderListTail;
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != (char*) &d3_SceneRootSentinel; n = *(char**) (n + 0x1f0)) {
			if (!d3_VisitSceneObjects(scene, n, flags, callback, context)) {
				return 0;
			}
		}
	}
	return 1;
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Walks a scene subtree and calls cb(node, ctx) for every node whose type
 * matches the flags; stops and returns 0 when cb returns 0. */
/* ADDRESS: GOLDTL 0x004379a0 */
/* ADDRESS: GOLDDETL 0x00430bf0 */
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, void*), void* ctx)
{
	char* n;
	char ok;

	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			ok = 1;
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				ok = cb(node, ctx);
				if (!ok) {
					return 0;
				}
			}
			if (*(char**) (node + 0x200) != 0 && (ok & 0x80) == 0) {
				ok = d3_VisitSceneObjects(scene, *(char**) (node + 0x200), flags & ~0x200, cb, ctx);
			}
			if (!ok) {
				return 0;
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + 0x1f4);
			if (node == 0) {
				break;
			}
		} while (!(node[0x214] & 1));
	}
	else {
		if (scene == ((char*) d3_ActiveScene)) {
			*(int*) (scene + 0x80) = (*(int*) &d3_ObjectListHead);
			*(int*) (scene + 0x84) = (*(int*) &d3_SceneRootSentinelTail);
			*(int*) (scene + 0xa4) = (*(int*) &d3_SceneRenderListHead);
			*(int*) (scene + 0xa8) = (*(int*) &d3_SceneRenderListTail);
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_SceneRootSentinel; n = *(char**) (n + 0x1f4)) {
			if (!d3_VisitSceneObjects(scene, n, flags, cb, ctx)) {
				return 0;
			}
		}
	}
	return 1;
}
#endif
