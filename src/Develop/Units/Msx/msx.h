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

int msx_GetStreamMsPosition(int streamHandle, int outMsPos);
void msx_PauseStream(int handle, int mode);
void msx_CloseStream(int handle);

void msx_SetTrackVolume(Chan_14cc460* track, int mode);

void msx_StartTrackFade(Chan_14cc460* hTrack, int mode);
void msx_StopTrack(Chan_14cc460* hTrack, int fade);
void msx_StopAmbientTrack(Chan_14cc460* hTrack);
Chan_14cc460* msx_StartAmbientTrack(const char* name, int mode);

int msx_StartTrackInternal(Chan_14cc460* track, int restart);
Chan_14cc460* msx_StartTrack(const char* name, int mode);
Chan_14cc460* msx_FindActiveTrack(void);

void SetTrackPath(const char* path);

Chan_14cc460* FindTrackByName(const char* name);
Chan_14cc460* FindFreeTrack(void);

#ifndef REBREW_SERVER
void sb_SetMasterVolume(int volume);
#endif

#ifndef REBREW_SERVER
int* sb_FindBankByName(int key);
#endif

#ifndef REBREW_SERVER
int* sb_FindBankByPath(int needle);
#endif

#ifndef REBREW_SERVER
void sb_ResumeOrStartVoice(int* voice);
#endif

#ifndef REBREW_SERVER
int msx_OpenStream(int* device, int filename, int* outHandle);
#endif

#ifndef REBREW_SERVER
int msx_ReleaseDigitalHandle(int* audio);
#endif

#ifndef REBREW_SERVER
void msx_OverrideMusicTrack(char* snd);
int msx_GetStreamLengthMs(int streamHandle, int outLengthMs);
int msx_ReleaseAllDrivers(void);
int* sbs_GetFirstRootSample(int dst, int size);
int msx_SetMasterVolume(int* audio, int value);
char* sbs_GetFirstSetSample(char* name, char* dst, int n);
#endif
int msx_CloseAllWaveDrivers(void);
int msx_RegisterAILShutdown(void);
int msx_ShutdownAIL(void);
int sb_IsSampleType2(int bank, int name);
void msx_ReacquireWaveDriver(int* audio, int window, unsigned int message);
int msx_StopSample(int key);
char* sbs_FindSetSample(int id, const char* name);
char* sb_FindSampleBank(char* key);

void cut_RunCombatFlightOutro(void);
void sb_SetVoiceLoopCount(int* p, int value);
#endif
