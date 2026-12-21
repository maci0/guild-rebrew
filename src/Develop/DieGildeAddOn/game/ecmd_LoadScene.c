/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "client_script_runtime.h"
/* clang-format on */
#if defined(REBREW_GOLD)
#define d3_LoadScene d3_LoadSceneStream
#endif

/* ADDRESS: GOLDTL 0x0040ed00 */
/* ADDRESS: GOLDDETL 0x0040db00 */
/* ADDRESS: GOLD 0x0040ddf0 */
/* ADDRESS: GOLDDE 0x0040ddf0 */
int ecmd_LoadScene(char** filename)
{
	if (!d3_LoadScene(*filename, 0, 0)) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(unsigned int*) (evt_CurrentScript + 0x118),
			"ecmd_LoadScene: Could not find scene on disk..."
		);
	}
	return 1;
}
#if defined(REBREW_GOLD)
#undef d3_LoadScene
#endif
