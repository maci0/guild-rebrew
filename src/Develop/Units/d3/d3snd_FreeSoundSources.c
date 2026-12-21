#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x004176f0 */
/* ADDRESS: GOLDTL 0x00418c60 */
/* ADDRESS: GOLDDETL 0x004169f0 */
/* ADDRESS: GOLDDE 0x004176f0 */
void d3snd_FreeSoundSources(void)
{
	if (tp_SoundSources != 0) {
		m_FreeTracked(tp_SoundSources);
	}
	tp_SoundSources = 0;
}
