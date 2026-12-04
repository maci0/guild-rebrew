/* Shared positional sound API. Header name is reconstructed, not attested. */
#ifndef CLIENT_SOUND_H
#define CLIENT_SOUND_H

#include "Develop/client_types.h"

/* Positional sound record, reconstructed from shared users.
 * Size 0x54 on the Win32 targets. The constructor copies 50 name bytes;
 * the array extent is inferred from that bound, with native pointer alignment.
 * +0x34 voice, +0x38 emitting object, +0x3c idle counter,
 * +0x40 volume, +0x44 playback control, +0x48 range,
 * +0x4c replay control, +0x50 voice retention control. */
typedef struct SOUND_SOURCE {
    char name[0x32];
    char* voice;
    char* objekt;
    int idleCounter;
    int volume;
    int playbackControl;
    float range;
    int replay;
    int keepVoice;
} SOUND_SOURCE;

extern int d3snd_SourceCount;
extern SOUND_SOURCE* tp_SoundSources;
extern Chan_14cc460* tp_cut_CombatAmbientTrack;
extern Chan_14cc460* tp_msx_CurrentTrack;
extern Chan_14cc460* tp_msx_BackgroundTrack;
extern Chan_14cc460* tp_msx_MusicTrack;

/* Read-only eight-byte scale view; native storage owner is unresolved. */
extern const double dbl_0_0254;

void __cdecl d3snd_SetVoiceFlag0x10(int* voice, int enabled);
SOUND_SOURCE* __cdecl d3snd_FindFreeSource(void);
SOUND_SOURCE* __cdecl d3snd_AttachSoundSource(char* voice, char* objekt, int volume, float range);
void __cdecl d3snd_StopSourceVoice(SOUND_SOURCE* source);
void __cdecl d3_UpdateSoundSourcePan(SOUND_SOURCE* source);
void __cdecl d3_UpdateSoundSourceVolume(SOUND_SOURCE* source);

int __cdecl d3snd_PlayObjectSound(char* obj, void* label, int mode, float amount);

void __cdecl PlayEntitySound(char* cmd);

int __cdecl PlaySample3D(int* a, int* b, int* c, int* d);
#endif
