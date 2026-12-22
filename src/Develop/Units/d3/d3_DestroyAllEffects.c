/* d3_DestroyAllEffects -- while([0xfb98f4] != 0xfb9280) d3_FreeMeshObject([0xfb98f4]). */

#include "Develop/DieGildeAddOn/game/game_data.h"
int d3_FreeMeshObject(int);

/* ADDRESS: GOLDDE 0x004556b0 */
void d3_DestroyAllEffects(void)
{
	int v;

	v = *(int*) &d3_SceneRenderListHead;
	if (v != ((int) d3_SceneRenderListTailSentinel)) {
		do {
			d3_FreeMeshObject(v);
			v = *(int*) &d3_SceneRenderListHead;
		} while (v != ((int) d3_SceneRenderListTailSentinel));
	}
}
