/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern char main_WindowActivated;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_SelectSceneContext(int, int);
/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

#if defined(REBREW_GOLD)
void d3_FreeSlotBufferTables(void);
#define SHUTDOWN_ACTIVE_FLAG main_WindowActivated
#define SHUTDOWN_FREE_BUFFERS d3_FreeSlotBufferTables
#else
#define SHUTDOWN_ACTIVE_FLAG main_WindowActivated
#define SHUTDOWN_FREE_BUFFERS d3_FreeRenderVertexBuffers
#endif
/* ADDRESS: GOLDDETL 0x0051fa30 */
/* ADDRESS: GOLD 0x005316c0 */
/* ADDRESS: GOLDDE 0x00531690 */
void main_ShutdownSubsystems(void)
{
	SHUTDOWN_ACTIVE_FLAG = 0;
	d2_SuppressOverlay = 1;
	d2_ShutdownOverlayState();
	io_SaveIniSettings();
	vfs_ShutdownResources();
	d3_SelectSceneContext(0, 1);
	SHUTDOWN_FREE_BUFFERS();
	d3_Shutdown();
#if !defined(REBREW_GOLD)
	d3_ReleaseGraphicsInterfaces();
#endif
	io_ShutdownInput();
}
#undef SHUTDOWN_ACTIVE_FLAG
#undef SHUTDOWN_FREE_BUFFERS
