#ifndef MSX_H
#define MSX_H

#include "Develop/client_types.h"

#include <stddef.h>
#include <windows.h>

typedef char MSX_TRACK_SIZE_CHECK[(sizeof(MSX_TRACK_CHANNEL) == 0x128) ? 1 : -1];
typedef char MSX_LOCK_SIZE_CHECK[(sizeof(CRITICAL_SECTION) == 24) ? 1 : -1];

typedef char MSX_OFFSET_IS_AMBIENT[(offsetof(MSX_TRACK_CHANNEL, is_ambient) == 0x106) ? 1 : -1];
typedef char MSX_OFFSET_FADE_START_MS[(offsetof(MSX_TRACK_CHANNEL, fade_start_ms) == 0x110) ? 1 : -1];
typedef char MSX_OFFSET_FADE_MODE[(offsetof(MSX_TRACK_CHANNEL, fade_mode) == 0x114) ? 1 : -1];
typedef char MSX_OFFSET_TARGET_VOLUME[(offsetof(MSX_TRACK_CHANNEL, target_volume) == 0x118) ? 1 : -1];
typedef char MSX_OFFSET_CURRENT_VOLUME[(offsetof(MSX_TRACK_CHANNEL, current_volume) == 0x11c) ? 1 : -1];
typedef char MSX_OFFSET_FADE_START_VOLUME[(offsetof(MSX_TRACK_CHANNEL, fade_start_volume) == 0x120) ? 1 : -1];
typedef char MSX_OFFSET_NEXT[(offsetof(MSX_TRACK_CHANNEL, next) == 0x124) ? 1 : -1];

extern MSX_TRACK_CHANNEL msx_trackCache[10];
extern MSX_TRACK_CHANNEL msx_DummyTrack;
extern char msx_rootPath[];
extern int msx_TrackDriver;
extern int msx_AmbientDriver;
extern CRITICAL_SECTION msx_cs;

int sfx_GetStreamMsPosition(int streamHandle, int* outMsPos);
int sfx_PauseStream(int handle, int mode);
int sfx_CloseStream(int handle);

void msx_SetTrackVolumeByHandle(MSX_TRACK_CHANNEL* track, int mode);

void msx_FadeTrack(MSX_TRACK_CHANNEL* hTrack, int mode);
void msx_StopTrackByHandle(MSX_TRACK_CHANNEL* hTrack, int fade);
void msx_StopAmbient(MSX_TRACK_CHANNEL* hTrack);
MSX_TRACK_CHANNEL* msx_PlayAmbient(const char* name, int mode);

int msx_PlayTrackByHandle(MSX_TRACK_CHANNEL* track, int restart);
MSX_TRACK_CHANNEL* msx_PlayTrackByName(const char* name, int mode);
MSX_TRACK_CHANNEL* msx_FindActiveTrack(void);

void msx_SetRootPath(const char* path);

MSX_TRACK_CHANNEL* msx_FindTrack(const char* name);
MSX_TRACK_CHANNEL* FindFreeTrack(void);

#ifndef REBREW_SERVER
void sb_SetMasterVolume(int volume);
#endif

#ifndef REBREW_SERVER
int* sb_GetSampleBankHandle(int key);
#endif

#ifndef REBREW_SERVER
int* sb_GetSampleBankByFilename(int needle);
#endif

#ifndef REBREW_SERVER
void sb_Resume(int* voice);
#endif

#ifndef REBREW_SERVER
int sfx_OpenStream(int* device, int filename, int* outHandle);
#endif

#ifndef REBREW_SERVER
int sfx_TempReleaseDigOutput(int* audio);
#endif

#ifndef REBREW_SERVER
void msx_OverrideMusicTrack(char* snd);
int sfx_GetStreamMsLength(int streamHandle, int outLengthMs);
int sfx_TempReleaseAllDigOutputs(void);
int* sbs_GetFirstRootSample(int dst, int size);
int sfx_SetMasterVolume(int* audio, int value);
char* sbs_GetFirstSetSample(char* name, char* dst, int n);
#endif
int sfx_CloseAllDigOutputs(void);
int sfx_Exit(void);
int sb_IsEntryVariation(int bank, int name);
void sfx_ReacquireDigOutput(int* audio, int window, unsigned int message);
int sfx_StopSample(int key);
char* sbs_FindSampleInVariation(int id, const char* name);
char* sb_GetSamplebankHandleWithEntry(char* key);

void cmb_Outro(void);
void sb_SetLoopCount(int* p, int value);

#ifndef REBREW_SERVER
void msx_Fade(float fade, int time);
void opt_SetSfxOptions(void);
int msx_CountActiveWaveDrivers(void);
int sfx_EndSample(int sampleHandle);
void msx_FadeMasterVolumeIfTrackActive(float volume, int duration);
int msx_FindActiveGroup(void);
int msx_FindFreeWaveDriver(void);
int snd_GetTrackByGebType(int key);
int getDigDriverSlotBySampleHandle(int id);
int getSampleSlotByHandle(int key);
int getDigDriverSlotByStreamHandle(int id);
int getStreamSlotByHandle(int key);
int msx_FindWaveDriverIndex(int a1);
int sfx_GetSampleStatus(int sampleHandle);
int sfx_GetStreamStatus(int streamIdArg);
extern unsigned int msx_MasterFadeDuration;
extern float msx_MasterFadeScale;
extern float msx_MasterFadeStart;
extern int msx_MasterFadeStartTime;
extern float msx_MasterFadeTarget;
extern int msx_MasterVolume;
extern int msx_MusicEnabled;
extern int msx_MusicOverrideActive;
void sfx_ReacquireAllDigOutputs(int window, int message);
int sfx_DestroySample(int handle);
void msx_RestoreMusicIfAllowed(void);
void msx_RestoreMusicVolume(void);
int sfx_ResumeSample(int a);
extern int msx_SampleHandleLimit;
extern int msx_SavedTrackState;
void snd_TriggerSeasonMsx(void);
void msx_SetFadeMsTime(int value);
void msx_SetFadeMsTime(int v);
int sfx_SetNamedSample(int sampleHandle, int fileExt, int data, int size);
int msx_SetSampleHandleLimit(int value);
int sfx_SetStreamLoopCount(int streamHandle, int loopCount);
int sfx_SetStreamMsPosition(int streamHandle, int msPos);
int sfx_SetStreamVolume(int streamHandle, int volume);
void msx_Exit(void);
void snd_TriggerLocationMsx(void);
int sfx_StartStream(int a1);
void msx_PositionTracker(void);
extern SOUND_VOICE sb_DummyHPLAYBACK;
extern char* sb_BankListHead;
int sb_FreeMem(int need);
char* sb_GetLruEntry(void);
char* sb_GetLastSampleBank(void);
void sb_LoadBuildingVoiceBanks(unsigned char* b);
int sb_LoadLocalizedSampleBank(char* name, int flags);
void sb_SetSampleBankRootPath(char* path);
extern int sb_WaveDriver;
int sbs_GetPhysicalSize(void);
int sbs_CountRootSamples(void);
int sbs_SamplesInVariationCount(char* name);
int sbs_CountSets(void);
int sbs_GetCompiledSampleName(char* path, char* out, int n);
void* sbs_GetLastSet(void);
char* sbs_GetLastSampleInVariation(int set_id);
char* sbs_GetNextSample(char* p, char* dst, int n);
char* sbs_GetNextSet(char* p, char* dst, int n);
int sbs_IsInitialized(void);
int sbs_UpdateSampleSizes(char* lang);
int getSampleSlotByHandle(int key);
#endif

#ifndef REBREW_SERVER
void msx_SetMasterVolume(int vol);
extern int msx_ActiveAmbientTrackIdx;
extern int msx_CurAmbientMasterVolume;
extern int msx_Initialized;
extern int msx_LastLocationCheckTick;
extern int msx_LastMusicSeason;
extern char msx_LastOutdoorTrackName[];
extern int msx_LastReportedDelayPeak;
extern char* msx_LastSelectedBuilding;
struct MSX_COUNTER;
extern char* msx_LastVisitedBuilding;
extern char msx_LocationTrackLogBuf[];
extern float msx_MusicFrequency;
extern char msx_OutdoorTrackLogBuf[];
extern int msx_PauseLengthMs;
extern int msx_PauseStartTime;
extern __int64 msx_PerfCounterFreq;
extern int* sfx_ppSamples[16];
extern char msx_SeasonTrackLogBuf[];
extern int* sfx_ppStreams[16];
extern int msx_ThreadStopFlag;
extern int msx_TrackFadeDuration;
extern char msx_TrackLogBuffer[];
extern char msx_VolumeLogBuffer[];
extern int* sfx_pOutputDevs[16];
extern int sb_Mem;
extern char sb_rootPath[];
extern int sb_SampleFadeDuration;
extern int sb_StopAllFadeDuration;
extern int sb_VoicesFadingOut;
extern void* sbs_ActivePreviewSample;
extern void* sbs_PreviewSampleData;
#endif

#endif
