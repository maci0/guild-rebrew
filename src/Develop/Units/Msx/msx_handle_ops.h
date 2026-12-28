#ifndef MSX_HANDLE_OPS_H
#define MSX_HANDLE_OPS_H

int sfx_InitSample(int sampleHandle);
int sfx_EndSample(int sampleHandle);
int sfx_SetSampleVolume(int sampleHandle, int volume);
int sfx_SetSamplePan(int sampleHandle, int pan);
int sfx_SetSampleLoopCount(int sampleHandle, int loopCount);
int sfx_StartStream(int streamHandle);
int sfx_PauseStream(int streamHandle, int paused);
int sfx_SetStreamVolume(int streamHandle, int volume);
int sfx_SetStreamLoopCount(int streamHandle, int loopCount);
int getStreamSlotByHandle(int streamHandle);

#endif
