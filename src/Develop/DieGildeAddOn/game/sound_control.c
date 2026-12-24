#include "Develop/DieGildeAddOn/game/sound.h"
#include "Develop/Units/vfs/vfs.h"

int sb_PrepareVoice(int, char*);
int d3snd_AttachSoundSource(int, int, int, float);
void d3snd_PlaySource(int, int, int, int);

#include "Develop/Units/d3/d3_object.h"
void d3snd_StopSourceVoice(int);

/* ADDRESS: GOLD 0x004c30e0 */
/* ADDRESS: GOLDTL 0x004c39b0 */
/* ADDRESS: GOLDDETL 0x004b1460 */
/* ADDRESS: GOLDDE 0x004c30e0 */
void snd_PlayMarketAmbient(void)
{
	int h;
	int t;

	if (snd_MarketAmbientVoice == 0) {
		h = *(int*) (gm_MarketEntity + 0x61);
		if (h != 0) {
			t = sb_PrepareVoice(0, "Athmo_Marktplatz_Mono_4Bit");
			snd_MarketAmbientVoice = (void*) d3snd_AttachSoundSource(t, h, 0x7f, 2200.0f);
			if (snd_MarketAmbientVoice != 0) {
				SetSoundControlValue((int) snd_MarketAmbientVoice, 1);
				d3snd_PlaySource((int) snd_MarketAmbientVoice, 0, 0, 0);
			}
		}
	}
}

/* ADDRESS: GOLD 0x004c3140 */
/* ADDRESS: GOLDTL 0x004c3a10 */
/* ADDRESS: GOLDDETL 0x004b14c0 */
/* ADDRESS: GOLDDE 0x004c3140 */
void snd_StopMarketAmbient(void)
{
	if (snd_MarketAmbientVoice != 0) {
		SetSoundControlValue((int) snd_MarketAmbientVoice, 0);
		/* The native call passes a second argument that the callee does not read. */
		((void (*)(void*, int)) d3snd_StopObjectVoice)(snd_MarketAmbientVoice, 1);
		d3snd_StopSourceVoice((int) snd_MarketAmbientVoice);
		snd_MarketAmbientVoice = 0;
	}
}
