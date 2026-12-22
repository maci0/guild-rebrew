#ifndef MSX_HANDLE_OPS_H
#define MSX_HANDLE_OPS_H

int msx_InitSample(int sampleHandle);
int msx_EndSample(int sampleHandle);
int msx_SetSampleVolume(int sampleHandle, int volume);
int msx_SetSamplePan(int sampleHandle, int pan);
int msx_SetSampleLoopCount(int sampleHandle, int loopCount);
int msx_StartStream(int streamHandle);
int msx_PauseStream(int streamHandle, int paused);
int msx_SetStreamVolume(int streamHandle, int volume);
int msx_SetStreamLoopCount(int streamHandle, int loopCount);
int msx_FindStreamIndex(int streamHandle);

#endif
