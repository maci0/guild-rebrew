#include "Develop/Units/vfs/vfs.h"
extern int snd_MarketAmbientVoice;
extern char* gm_MarketEntity;
extern char str_Athmo_Marktplatz_Mono_4Bit[];

int __cdecl sb_PrepareVoice(int, char*);
int __cdecl d3snd_AttachSoundSource(int, int, int, float);
void __cdecl d3snd_PlaySource(int, int, int, int);

#include "Develop/Units/d3/d3_object.h"
void __cdecl d3snd_StopSourceVoice(int);

/* ADDRESS: GOLD 0x004c30e0 */
/* ADDRESS: GOLDTL 0x004c39b0 */
/* ADDRESS: GOLDDE 0x004b1460 */
void __cdecl snd_PlayMarketAmbient(void)
{
	int h;
	int t;

	if (snd_MarketAmbientVoice == 0) {
		h = *(int*) (gm_MarketEntity + 0x61);
		if (h != 0) {
			t = sb_PrepareVoice(0, str_Athmo_Marktplatz_Mono_4Bit);
			snd_MarketAmbientVoice = d3snd_AttachSoundSource(t, h, 0x7f, 2200.0f);
			if (snd_MarketAmbientVoice != 0) {
				SetSoundControlValue(snd_MarketAmbientVoice, 1);
				d3snd_PlaySource(snd_MarketAmbientVoice, 0, 0, 0);
			}
		}
	}
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004c3140 */
void __cdecl snd_StopMarketAmbient(void)
{
	if (*(int*) 0x6f0b80 != 0) {
		SetSoundControlValue(*(int*) 0x6f0b80, 0);
		d3snd_StopObjectVoice(*(int*) 0x6f0b80, 1);
		d3snd_StopSourceVoice(*(int*) 0x6f0b80);
		*(int*) 0x6f0b80 = 0;
	}
}
#else
/* ADDRESS: GOLDTL 0x004c3a10 */
/* ADDRESS: GOLDDE 0x004b14c0 */
void __cdecl snd_StopMarketAmbient(void)
{
	if (snd_MarketAmbientVoice != 0) {
		SetSoundControlValue(snd_MarketAmbientVoice, 0);
		d3snd_StopObjectVoice(snd_MarketAmbientVoice, 1);
		d3snd_StopSourceVoice(snd_MarketAmbientVoice);
		snd_MarketAmbientVoice = 0;
	}
}
#endif
