#ifndef MSX_H
#define MSX_H

#include "Develop/client_types.h"

#include <stddef.h>
#include <windows.h>

typedef char MSX_TRACK_SIZE_CHECK[(sizeof(Chan_14cc460) == 0x128) ? 1 : -1];
typedef char MSX_LOCK_SIZE_CHECK[(sizeof(CRITICAL_SECTION) == 24) ? 1 : -1];

typedef char MSX_OFFSET_IS_AMBIENT[(offsetof(Chan_14cc460, is_ambient) == 0x106) ? 1 : -1];
typedef char MSX_OFFSET_FADE_START_MS[(offsetof(Chan_14cc460, fade_start_ms) == 0x110) ? 1 : -1];
typedef char MSX_OFFSET_FADE_MODE[(offsetof(Chan_14cc460, fade_mode) == 0x114) ? 1 : -1];
typedef char MSX_OFFSET_TARGET_VOLUME[(offsetof(Chan_14cc460, target_volume) == 0x118) ? 1 : -1];
typedef char MSX_OFFSET_CURRENT_VOLUME[(offsetof(Chan_14cc460, current_volume) == 0x11c) ? 1 : -1];
typedef char MSX_OFFSET_FADE_START_VOLUME[(offsetof(Chan_14cc460, fade_start_volume) == 0x120) ? 1 : -1];
typedef char MSX_OFFSET_NEXT[(offsetof(Chan_14cc460, next) == 0x124) ? 1 : -1];

extern Chan_14cc460 msx_Tracks[10];
extern Chan_14cc460 msx_NullTrack;
extern char msx_TrackPath[];
extern int msx_TrackDriver;
extern int msx_AmbientDriver;
extern CRITICAL_SECTION msx_CritSec;

int msx_GetStreamMsPosition(int streamHandle, int* outMsPos);
int msx_PauseStream(int handle, int mode);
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
int msx_ShutdownAIL(void);
int sb_IsSampleType2(int bank, int name);
void msx_ReacquireWaveDriver(int* audio, int window, unsigned int message);
int msx_StopSample(int key);
char* sbs_FindSetSample(int id, const char* name);
char* sb_FindSampleBank(char* key);

void cut_RunCombatFlightOutro(void);
void sb_SetVoiceLoopCount(int* p, int value);

#ifndef REBREW_SERVER
void FadeMasterVolume(float fade, int time);
void msx_ApplyAudioSettings(void);
int msx_CountActiveWaveDrivers(void);
int msx_EndSample(int sampleHandle);
void msx_FadeMasterVolumeIfTrackActive(float volume, int duration);
int msx_FindActiveGroup(void);
int msx_FindFreeWaveDriver(void);
int msx_FindGroupByKey(int key);
int msx_FindSampleDriverIndex(int id);
int msx_FindSampleHandleIndex(int key);
int msx_FindStreamDriverIndex(int id);
int msx_FindStreamIndex(int key);
int msx_FindWaveDriverIndex(int a1);
int msx_GetSampleStatus(int sampleHandle);
int msx_GetStreamStatus(int streamIdArg);
extern unsigned int msx_MasterFadeDuration;
extern float msx_MasterFadeScale;
extern float msx_MasterFadeStart;
extern int msx_MasterFadeStartTime;
extern float msx_MasterFadeTarget;
extern int msx_MasterVolume;
extern int msx_MusicEnabled;
extern int msx_MusicOverrideActive;
void msx_ReacquireAllWaveDrivers(int window, int message);
int msx_ReleaseSampleHandle(int handle);
void msx_RestoreMusicIfAllowed(void);
void msx_RestoreMusicVolume(void);
int msx_ResumeSample(int a);
extern int msx_SampleHandleLimit;
extern int msx_SavedTrackState;
void msx_SelectOutdoorTrack(void);
void msx_SetFadeDuration(int value);
void msx_SetFadeDuration(int v);
int msx_SetSampleData(int sampleHandle, int fileExt, int data, int size);
int msx_SetSampleHandleLimit(int value);
int msx_SetStreamLoopCount(int streamHandle, int loopCount);
int msx_SetStreamMsPosition(int streamHandle, int msPos);
int msx_SetStreamVolume(int streamHandle, int volume);
void msx_ShutdownDrivers(void);
void msx_StartLocationTrack(void);
int msx_StartStream(int a1);
void msx_UpdateTracks(void);
extern SOUND_VOICE sb_DummyVoice;
extern char* sb_BankListHead;
int sb_EnsureSampleMemory(int need);
char* sb_FindOldestUnusedSample(void);
char* sb_GetLastBank(void);
void sb_LoadBuildingVoiceBanks(unsigned char* b);
int sb_LoadLocalizedSampleBank(char* name, int flags);
extern char sb_LogBuffer[256];
extern char sb_NullSampleBank[];
void sb_SetSampleBasePath(char* path);
extern int sb_WaveDriver;
int sbs_CalcCompiledSize(void);
int sbs_CountRootSamples(void);
int sbs_CountSetEntries(char* name);
int sbs_CountSets(void);
int sbs_ExtractBaseName(char* path, char* out, int n);
void* sbs_GetLastSet(void);
char* sbs_GetLastSetSample(int set_id);
char* sbs_GetNextSample(char* p, char* dst, int n);
char* sbs_GetNextSet(char* p, char* dst, int n);
int sbs_IsReady(void);
int sbs_UpdateSampleSizes(char* lang);
int msx_FindSampleHandleIndex(int key);
#endif

#ifndef REBREW_SERVER
void SetMasterVolume(int vol);
extern int msx_ActiveAmbientTrackIdx;
extern int msx_AmbientVolume;
extern unsigned char msx_AudioExtraSettings[4];
extern int msx_Initialized;
extern int msx_LastLocationCheckTick;
extern int msx_LastMusicSeason;
extern char msx_LastOutdoorTrackName[];
extern int msx_LastReportedDelayPeak;
extern char* msx_LastSelectedBuilding;
/* An 8-byte counter on a 4-byte boundary: all four clients place msx_LastThreadUpdateTick so, which neither
 * __int64 nor LARGE_INTEGER gives with the default packing. The original type is not known. */
#pragma pack(push, 4)
typedef struct {
	__int64 QuadPart;
} MSX_COUNTER;
#pragma pack(pop)
extern char* msx_LastVisitedBuilding;
extern char msx_LocationTrackLogBuf[];
extern float msx_MusicFrequency;
extern char msx_OutdoorTrackLogBuf[];
extern int msx_PauseLengthMs;
extern int msx_PauseStartTime;
extern __int64 msx_PerfCounterFreq;
extern int* msx_SampleHandles[16];
extern char msx_SeasonTrackLogBuf[];
extern int* msx_StreamHandles[16];
extern int msx_ThreadStopFlag;
extern int msx_TrackFadeDuration;
extern char msx_TrackLogBuffer[];
extern char msx_VolumeLogBuffer[];
extern int* msx_WaveDrivers[16];
extern int sb_MaxSampleMemory;
extern char sb_SampleBasePath[];
extern int sb_SampleFadeDuration;
extern int sb_StopAllFadeDuration;
extern int sb_VoicesFadingOut;
extern void* sbs_ActivePreviewSample;
extern void* sbs_PreviewSampleData;
#endif

#endif
