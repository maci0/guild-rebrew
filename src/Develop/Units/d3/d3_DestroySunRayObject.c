#ifdef REBREW_GOLD
#include "Develop/DieGildeAddOn/game/game_data.h"

int d3_GetContextIndex(char*);
char d3_SelectSceneContext(int, char);
void d3_DestroyObject(void*);

/* ADDRESS: GOLD 0x00417560 */
/* ADDRESS: GOLDDE 0x00417560 */
void d3_DestroySunRayObject(void* obj)
{
	int found;
	int handle;
	int sun;

	sun = d3_CurrentContextIndex;
	found = -1;
	handle = *(int*) ((char*) obj + 0x208);
	if (handle != d3_ActiveScene) {
		handle = d3_GetContextIndex((char*) handle);
		d3_SelectSceneContext(handle, 1);
		found = handle;
	}
	d3_DestroyObject(obj);
	SonnenstrahlenAktiv = 0;
	if (found != -1) {
		d3_SelectSceneContext(sun, 1);
	}
}
#else
/* clang-format off */
#include "Develop/Units/d3/d3_object_view_tl.h"
/* clang-format on */
extern int d3_ActiveScene;
extern int SonnenstrahlenAktiv;
extern int d3_CurrentContextIndex;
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

	save = d3_CurrentContextIndex;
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
#endif
