#ifndef SOUND_H
#define SOUND_H

#ifndef REBREW_SERVER
extern void* snd_MarketAmbientVoice;
extern char* gm_MarketEntity;
extern char str_Athmo_Marktplatz_Mono_4Bit[];
void snd_PlayMarketAmbient(void);
void snd_StopMarketAmbient(void);
#endif

#endif /* SOUND_H */
