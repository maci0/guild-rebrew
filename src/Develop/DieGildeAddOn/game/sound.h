#ifndef SOUND_H
#define SOUND_H

#ifndef REBREW_SERVER
extern void* snd_MarketAmbientVoice;
extern char* gm_MarketEntity;
extern char str_Athmo_Marktplatz_Mono_4Bit[];
void snd_InitMarket(void);
void snd_DestroyMarket(void);
#endif

#endif /* SOUND_H */
