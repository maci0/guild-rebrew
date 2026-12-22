#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d3/d3_object.h"

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, char* node, int mask, void (*cb)(void), RGB_COLOR* context);
#endif

#if defined(REBREW_GOLD)
/* Native Gold uses flags210 and sibling1f0; TL uses214 and1f4. */
#define SUBTREE_COLOR_FLAGS 0x210
#define SUBTREE_COLOR_LINK 0x1f0
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
#define d3_VisitSceneObjects(scene, node, mask, callback, context)                                                     \
	d3_VisitSceneObjects((char*) (scene), node, mask, (char (*)(char*, void*))(callback), context)
#else
#define SUBTREE_COLOR_FLAGS 0x214
#define SUBTREE_COLOR_LINK 0x1f4
#endif

/* ADDRESS: GOLDDETL 0x00413240 */
/* ADDRESS: GOLDDE 0x00413640 */
void d3_SetSubtreeColor(char* e, unsigned char r, unsigned char g, unsigned char b)
{
	RGB_COLOR c;
	int saved;

	c.r = r;
	c.g = g;
	c.b = b;
	if (e == 0) {
		return;
	}
	if ((*(unsigned char*) (e + SUBTREE_COLOR_FLAGS) & 1) == 0) {
		saved = *(int*) (e + SUBTREE_COLOR_LINK);
		*(int*) (e + SUBTREE_COLOR_LINK) = 0;
		d3_VisitSceneObjects(d3_ActiveScene, e, 0x1ff, d3_SetObjectColorBytes, &c);
		*(int*) (e + SUBTREE_COLOR_LINK) = saved;
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, e, 0x1ff, d3_SetObjectColorBytes, &c);
}
