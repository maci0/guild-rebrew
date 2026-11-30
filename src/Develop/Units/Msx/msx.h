#ifndef MSX_H
#define MSX_H

#include <windows.h>
#include <stddef.h>
#include "Develop/client_types.h"

typedef char MSX_TRACK_SIZE_CHECK[(sizeof(Chan_14cc460) == 0x128) ? 1 : -1];
typedef char MSX_LOCK_SIZE_CHECK[(sizeof(CRITICAL_SECTION) == 24) ? 1 : -1];

typedef char MSX_OFFSET_BAMBIENT[(offsetof(Chan_14cc460, bAmbient) == 0x106) ? 1 : -1];
typedef char MSX_OFFSET_F110[(offsetof(Chan_14cc460, f110) == 0x110) ? 1 : -1];
typedef char MSX_OFFSET_F114[(offsetof(Chan_14cc460, f114) == 0x114) ? 1 : -1];
typedef char MSX_OFFSET_F118[(offsetof(Chan_14cc460, f118) == 0x118) ? 1 : -1];
typedef char MSX_OFFSET_F11C[(offsetof(Chan_14cc460, f11c) == 0x11c) ? 1 : -1];
typedef char MSX_OFFSET_F120[(offsetof(Chan_14cc460, f120) == 0x120) ? 1 : -1];
typedef char MSX_OFFSET_NEXT[(offsetof(Chan_14cc460, next) == 0x124) ? 1 : -1];

extern Chan_14cc460 msx_Tracks[10];
extern Chan_14cc460 msx_NullTrack;
extern char msx_TrackPath[];
extern int msx_TrackDriver;
extern int msx_AmbientDriver;
extern CRITICAL_SECTION msx_TrackLock;

int __cdecl msx_GetStreamMsPosition(int streamHandle, int outMsPos);
void __cdecl msx_PauseStream(int handle, int mode);
void __cdecl msx_CloseStream(int handle);

void __cdecl msx_SetTrackVolume(Chan_14cc460* track, int mode);

void __cdecl msx_StartTrackFade(Chan_14cc460* hTrack, int mode);
void __cdecl msx_StopTrack(Chan_14cc460* hTrack, int fade);
void __cdecl msx_StopAmbientTrack(Chan_14cc460* hTrack);
Chan_14cc460* __cdecl msx_StartAmbientTrack(const char* name, int mode);

int __cdecl msx_StartTrackInternal(Chan_14cc460* track, int restart);
Chan_14cc460* __cdecl msx_StartTrack(const char* name, int mode);
Chan_14cc460* __cdecl msx_FindActiveTrack(void);

void __cdecl SetTrackPath(const char* path);

Chan_14cc460* __cdecl FindTrackByName(const char* name);
Chan_14cc460* __cdecl FindFreeTrack(void);

#ifndef REBREW_SERVER
void __cdecl sb_SetMasterVolume(int volume);
#endif

#ifndef REBREW_SERVER
int* __cdecl sb_FindBankByName(int key);
#endif

#ifndef REBREW_SERVER
int* __cdecl sb_FindBankByPath(int needle);
#endif

#ifndef REBREW_SERVER
void __cdecl sb_ResumeOrStartVoice(int* voice);
#endif

#ifndef REBREW_SERVER
int __cdecl msx_OpenStream(int* device, int filename, int* outHandle);
#endif

#ifndef REBREW_SERVER
int __cdecl msx_ReleaseDigitalHandle(int* audio);
#endif

#ifndef REBREW_SERVER
void __cdecl msx_OverrideMusicTrack(char* snd);
int __cdecl msx_GetStreamLengthMs(int streamHandle, int outLengthMs);
int __cdecl msx_ReleaseAllDrivers(void);
int* __cdecl sbs_GetFirstRootSample(int dst, int size);
int __cdecl msx_SetMasterVolume(int* audio, int value);
char* __cdecl sbs_GetFirstSetSample(char* name, char* dst, int n);
#endif
int __cdecl msx_CloseAllWaveDrivers(void);
int __cdecl msx_RegisterAILShutdown(void);
int __cdecl msx_ShutdownAIL(void);
int __cdecl sb_IsSampleType2(int bank, int name);
void __cdecl msx_ReacquireWaveDriver(int* audio, int window, unsigned int message);
int __cdecl msx_StopSample(int key);
char* __cdecl sbs_FindSetSample(int id, const char* name);
char* __cdecl sb_FindSampleBank(char* key);

void __cdecl cut_RunCombatFlightOutro(void);
void __cdecl sb_SetVoiceLoopCount(int* p, int value);
#endif
