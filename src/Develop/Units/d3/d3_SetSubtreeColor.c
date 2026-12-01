#include "Develop/Units/d3/d3_object.h"


// SIZE 0x3
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} RGB_COLOR;

extern int d3_ActiveScene;
void __cdecl d3_VisitSceneObjects(int a, char* e, int mask, void (__cdecl* cb)(void), RGB_COLOR* c);

#if defined(REBREW_GOLD)
/* Native Gold uses flags210 and sibling1f0; TL uses214 and1f4. */
#define SUBTREE_COLOR_FLAGS 0x210
#define SUBTREE_COLOR_LINK 0x1f0
char __cdecl d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (__cdecl*)(char*, void*), void*);
#define d3_VisitSceneObjects(scene, node, mask, callback, context) d3_VisitSceneObjectsUntilStopped((char*)(scene), node, mask, (char (__cdecl*)(char*, void*))(callback), context)
#define d3_ActiveScene (*(int*)0x5fb5b0)
#else
#define SUBTREE_COLOR_FLAGS 0x214
#define SUBTREE_COLOR_LINK 0x1f4
#endif

/* ADDRESS: GOLDDE 0x00413240 */
void __cdecl d3_SetSubtreeColor(char* e, unsigned char r, unsigned char g, unsigned char b)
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
