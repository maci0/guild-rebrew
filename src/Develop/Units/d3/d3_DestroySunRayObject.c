/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* Offset of the scene of an object. */
#ifdef REBREW_GOLD
#define OBJECT_SCENE 0x208
#else
#define OBJECT_SCENE 0x20c
#endif

extern int d3_ActiveScene;
extern int SonnenstrahlenAktiv;
extern int d3_CurrentContextIndex;

int d3_GetContextIndex(int scene);
void d3_SelectSceneContext(int context, int mode);

/* ADDRESS: GOLD 0x00417560 */
/* ADDRESS: GOLDDETL 0x004168e0 */
/* ADDRESS: GOLDDE 0x00417560 */
void d3_DestroySunRayObject(char* object)
{
	int context;
	int saved;

	saved = d3_CurrentContextIndex;
	context = -1;
	if (*(int*) (object + OBJECT_SCENE) != d3_ActiveScene) {
		context = d3_GetContextIndex(*(int*) (object + OBJECT_SCENE));
		d3_SelectSceneContext(context, 1);
	}
	d3_DestroyObject((void*) object);
	SonnenstrahlenAktiv = 0;
	if (context != -1) {
		d3_SelectSceneContext(saved, 1);
	}
}
