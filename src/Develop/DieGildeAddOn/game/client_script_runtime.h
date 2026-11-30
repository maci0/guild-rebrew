#ifndef CLIENT_SCRIPT_RUNTIME_H
#define CLIENT_SCRIPT_RUNTIME_H

#include "Develop/DieGildeAddOn/game/ch_motion.h"

void __cdecl evt_LogScriptError(char* script, unsigned int position, const char* message);

int __cdecl AttachAnimLooped(char** character, char** animation, int* kind);

int __cdecl CallUserFunction(int** pp, int** pp2);

int __cdecl CameraFlight(int* a1, int* a2, int* a3);

int __cdecl CreateObjectAtDummy(int* a1, char** dummy);

int __cdecl DeleteRain(int* arg);
int __cdecl GetSampleHandle(int* a, int* b);
int* __cdecl SpeechQueued(int* a1, int* a2, int* a3, int* a4, int* a5);

int __cdecl GetRndObjectHandle(char** name);

char* __cdecl RunScript(int* scriptName);

int __cdecl LightCalc(char* p);
int __cdecl AttachAnim(char** character, char** animation, int* kind);
int __cdecl CallUserFunctionExtended(int** pp, int** pp2, int** pp3);
char* __cdecl RunScriptInt2(int* a, int* b, int* c);

#endif
