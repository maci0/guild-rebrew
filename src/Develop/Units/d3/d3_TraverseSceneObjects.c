/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* Walks a scene subtree and calls cb for every node whose type matches the
 * flags; flag 0x200 limits the walk to the given node. */

/* Offsets of the links to the next and the first child object and of the flags; list sentinels */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#define OBJECT_CHILD 0x1fc
#define OBJECT_LIST_FLAGS 0x210
#else
#define OBJECT_NEXT 0x1f4
#define OBJECT_CHILD 0x200
#define OBJECT_LIST_FLAGS 0x214
#endif
#ifdef REBREW_GOLD
extern int g_fb9598;
#define d3_SceneRenderListTail g_fb9598
#define d3_SceneObjectSentinel d3_SceneRootSentinel
#endif

/* ADDRESS: GOLDTL 0x00437ac0 */
/* ADDRESS: GOLDDETL 0x00430d10 */
/* ADDRESS: GOLD 0x00438e60 */
/* ADDRESS: GOLDDE 0x00438e60 */
char d3_TraverseSceneObjects(char* scene, char* node, unsigned int flags, void (*cb)(char*))
{
	char* n;

	if (flags == 0) {
		return 0;
	}
	if (node != 0) {
		do {
			if (d3_MatchObjectTypeMask(*(int*) (node + 0x218), flags)) {
				cb(node);
			}
			if (*(char**) (node + OBJECT_CHILD) != 0) {
				d3_TraverseSceneObjects(scene, *(char**) (node + OBJECT_CHILD), flags & ~0x200, cb);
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
		if (scene == ((char*) d3_ActiveScene)) {
			*(int*) (scene + 0x80) = (*(int*) &d3_ObjectListHead);
			*(int*) (scene + 0x84) = (*(int*) &d3_SceneRootSentinelTail);
			*(int*) (scene + 0xa4) = (*(int*) &d3_SceneRenderListHead);
			*(int*) (scene + 0xa8) = (*(int*) &d3_SceneRenderListTail);
		}
		for (n = *(char**) (scene + 0x80); n != 0 && n != d3_SceneObjectSentinel; n = *(char**) (n + OBJECT_NEXT)) {
			d3_TraverseSceneObjects(scene, n, flags, cb);
		}
	}
	return 1;
}
