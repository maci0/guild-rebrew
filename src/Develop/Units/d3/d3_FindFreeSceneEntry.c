#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLD 0x004cd350 */
/* ADDRESS: GOLDTL 0x004cded0 */
/* ADDRESS: GOLDDETL 0x004bb6b0 */
/* ADDRESS: GOLDDE 0x004cd350 */
char* d3_FindFreeSceneEntry(void)
{
	int i;
	int a;

	for (i = 0, a = (int) d3_SceneEntries; a < (int) d3_SceneEntries + 0x2b8; a += 0x57, i++) {
		if (*(int*) a == 0) {
			return (char*) ((int) d3_SceneEntries + i * 87);
		}
	}
	return 0;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
