/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Offsets of the links to the next and the first child object and of the flags. */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#define OBJECT_CHILD 0x1fc
#define OBJECT_LIST_FLAGS 0x210
#else
#define OBJECT_NEXT 0x1f4
#define OBJECT_CHILD 0x200
#define OBJECT_LIST_FLAGS 0x214
#endif

/* Walks a scene subtree and calls cb(node, ctx) for every node whose type
 * matches the flags; stops and returns 0 when cb returns 0. */
/* ADDRESS: GOLD 0x00438d40 */
/* ADDRESS: GOLDTL 0x004379a0 */
/* ADDRESS: GOLDDETL 0x00430bf0 */
/* ADDRESS: GOLDDE 0x00438d40 */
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
			if (*(char**) (node + OBJECT_CHILD) != 0 && (ok & 0x80) == 0) {
				ok = d3_VisitSceneObjects(scene, *(char**) (node + OBJECT_CHILD), flags & ~0x200, cb, ctx);
			}
			if (!ok) {
				return 0;
			}
			if (flags & 0x200) {
				break;
			}
			node = *(char**) (node + OBJECT_NEXT);
			if (node == 0) {
				break;
			}
		} while (!(node[OBJECT_LIST_FLAGS] & 1));
	}
	else {
		if (scene == (char*) d3_ActiveScene) {
			*(int*) (scene + 0x80) = *(int*) &d3_ObjectListHead;
			*(int*) (scene + 0x84) = *(int*) &d3_SceneRootSentinelTail;
			*(int*) (scene + 0xa4) = *(int*) &d3_SceneRenderListHead;
			*(int*) (scene + 0xa8) = *(int*) &d3_SceneRenderListTail;
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_SceneRootSentinel; n = *(char**) (n + OBJECT_NEXT)) {
			if (!d3_VisitSceneObjects(scene, n, flags, cb, ctx)) {
				return 0;
			}
		}
	}
	return 1;
}
