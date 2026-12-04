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

#ifndef REBREW_SERVER
void __cdecl FadeMasterVolume(float fade, int time);
extern int d3snd_SourceCount;
void __cdecl msx_ApplyAudioSettings(void);
int __cdecl msx_CountActiveWaveDrivers(void);
int __cdecl msx_EndSample(int sampleHandle);
void __cdecl msx_FadeMasterVolumeIfTrackActive(float volume, int duration);
int __cdecl msx_FindActiveGroup(void);
int __cdecl msx_FindFreeWaveDriver(void);
int __cdecl msx_FindGroupByKey(int key);
int __cdecl msx_FindSampleDriverIndex(int id);
int __cdecl msx_FindSampleHandleIndex(int key);
int __cdecl msx_FindStreamDriverIndex(int id);
int __cdecl msx_FindStreamIndex(int key);
int __cdecl msx_FindWaveDriverIndex(int a1);
int __cdecl msx_GetSampleStatus(int sampleHandle);
int __cdecl msx_GetStreamStatus(int streamIdArg);
extern int msx_Initialized;
extern unsigned int msx_MasterFadeDuration;
extern float msx_MasterFadeScale;
extern float msx_MasterFadeStart;
extern int msx_MasterFadeStartTime;
extern float msx_MasterFadeTarget;
extern int msx_MasterVolume;
extern int msx_MusicEnabled;
extern int msx_MusicOverrideActive;
void __cdecl msx_ReacquireAllWaveDrivers(int window, int message);
int __cdecl msx_ReleaseSampleHandle(int handle);
void __cdecl msx_RestoreMusicIfAllowed(void);
void __cdecl msx_RestoreMusicVolume(void);
int __cdecl msx_ResumeSample(int a);
extern int msx_SampleHandleLimit;
extern int msx_SavedTrackState;
void __cdecl msx_SelectOutdoorTrack(void);
void __cdecl msx_SetAudioFadeDuration(int value);
void __cdecl msx_SetFadeDuration(int v);
int __cdecl msx_SetSampleData(int sampleHandle, int fileExt, int data, int size);
int __cdecl msx_SetSampleHandleLimit(int value);
int __cdecl msx_SetStreamLoopCount(int streamHandle, int loopCount);
int __cdecl msx_SetStreamMsPosition(int streamHandle, int msPos);
int __cdecl msx_SetStreamVolume(int streamHandle, int volume);
void __cdecl msx_ShutdownDrivers(void);
void __cdecl msx_ShutdownMilesAtexit(void);
void __cdecl msx_StartLocationTrack(void);
int __cdecl msx_StartStream(int a1);
extern int * msx_StreamHandles[16];
void __cdecl msx_UpdateTracks(void);
extern int * msx_WaveDrivers[16];
extern SOUND_VOICE sb_DummyVoice;
int __cdecl sb_EnsureSampleMemory(int need);
char* __cdecl sb_FindOldestUnusedSample(void);
char* __cdecl sb_GetLastBank(void);
void __cdecl sb_LoadBuildingVoiceBanks(unsigned char* b);
int __cdecl sb_LoadLocalizedSampleBank(char* name, int flags);
extern char sb_LogBuffer[256];
extern char sb_NullSampleBank[];
void __cdecl sb_SetSampleBasePath(char* path);
extern int sb_VoiceCount;
extern int sb_WaveDriver;
extern char* sbs_BankManager;
int __cdecl sbs_CalcCompiledSize(void);
int __cdecl sbs_CountRootSamples(void);
int __cdecl sbs_CountSetEntries(char* name);
int __cdecl sbs_CountSets(void);
int __cdecl sbs_ExtractBaseName(char* path, char* out, int n);
void* __cdecl sbs_GetLastSet(void);
char* __cdecl sbs_GetLastSetSample(int set_id);
char* __cdecl sbs_GetNextSample(char* p, char* dst, int n);
char* __cdecl sbs_GetNextSet(char* p, char* dst, int n);
int __cdecl sbs_IsReady(void);
int __cdecl sbs_UpdateSampleSizes(char* lang);
#endif

#endif
