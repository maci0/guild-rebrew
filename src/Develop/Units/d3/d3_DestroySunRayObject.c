/* clang-format off */
#include "Develop/Units/d3/d3_object_view_tl.h"
/* clang-format on */
extern int d3_ActiveScene;
extern int SonnenstrahlenAktiv;
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

int d3_GetContextIndex(int);
void d3_SelectSceneContext(int, int);

/* ADDRESS: GOLDDETL 0x004168e0 */
void d3_DestroySunRayObject(char* p)
{
	int k;
	int save;

	save = *(int*) ((int) &SonnenstrahlenAktiv + 0x2314);
	k = -1;
	if (((D3_OBJECT_VIEW_TL*) p)->f_20c.s32 != d3_ActiveScene) {
		k = d3_GetContextIndex(((D3_OBJECT_VIEW_TL*) p)->f_20c.s32);
		d3_SelectSceneContext(k, 1);
	}
	d3_DestroyObject((D3_OBJECT*) (p));
	*&SonnenstrahlenAktiv = 0;
	if (k != -1) {
		d3_SelectSceneContext(save, 1);
	}
}
