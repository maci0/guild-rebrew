#ifndef MSX_HANDLE_OPS_H
#define MSX_HANDLE_OPS_H

int msx_InitSampleChecked(int sampleHandle);
int msx_EndSampleChecked(int sampleHandle);
int msx_SetSampleVolumeChecked(int sampleHandle, int volume);
int msx_SetSamplePanChecked(int sampleHandle, int pan);
int msx_SetSampleLoopCountChecked(int sampleHandle, int loopCount);
int msx_StartStreamChecked(int streamHandle);
int msx_PauseStreamChecked(int streamHandle, int paused);
int msx_SetStreamVolumeChecked(int streamHandle, int volume);
int msx_SetStreamLoopCountChecked(int streamHandle, int loopCount);
int msx_FindRegisteredStreamIndex(int streamHandle);

#endif
