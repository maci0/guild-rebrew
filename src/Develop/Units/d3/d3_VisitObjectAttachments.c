#include "Develop/Units/d3/d3_object.h"
extern int d3_ActiveScene;

int d3_VisitSceneObjectsUntilStopped(int scene, int node, int flags, int callback, int context);
void d3_VisitSceneObjects(int scene, int node, int flags, int callback, int context);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043d690 */
/* ADDRESS: GOLDDE 0x0043d690 */
void d3_VisitObjectAttachments(int objectHandle, int callbackContext)
{
	if (objectHandle != 0) {
		d3_VisitSceneObjectsUntilStopped(
			d3_ActiveScene,
			objectHandle,
			0x240,
			(int) d3_SetObjectColorCallback,
			callbackContext
		);
	}
}
#else
/* ADDRESS: GOLDTL 0x0043a5a0 */
/* ADDRESS: GOLDDETL 0x004334b0 */
void d3_VisitObjectAttachments(int objectHandle, int callbackContext)
{
	if (objectHandle == 0) {
		return;
	}
	d3_VisitSceneObjects(d3_ActiveScene, objectHandle, 0x240, (int) d3_SetObjectColorCallback, callbackContext);
}
#endif
