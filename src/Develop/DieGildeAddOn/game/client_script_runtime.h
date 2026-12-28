#ifndef CLIENT_SCRIPT_RUNTIME_H
#define CLIENT_SCRIPT_RUNTIME_H

#include "Develop/DieGildeAddOn/game/ch_motion.h"

void evt_LogScriptError(char* script, unsigned int position, const char* message);

int ecmd_AttachAnimLooped(char** character, char** animation, int* kind);

int CallUserFunction(int** pp, int** pp2);

int ecmd_CameraFlight(int* a1, int* a2, int* a3);

int ecmd_CreateObjectAtDummy(int* a1, char** dummy);

int ecmd_DeleteRain(int* arg);
int GetSampleHandle(int* a, int* b);
int* SpeechQueued(int* code, int* bank, int* sample_name, int* variation, int* delay);

int GetRndObjectHandle(char** name);

char* RunScript(int* scriptName);

int ecmd_CalcLight(char* p);
int ecmd_AttachAnim(char** character, char** animation, int* kind);
int CallUserFunctionExtended(int** pp, int** pp2, int** pp3);
char* RunScriptInt2(int* a, int* b, int* c);
int ecmd_GetSubObjectHandle(int* parent, char** name);
int ecmd_ReplaceObject(char** a, int* v);
char* RunScriptInt(int* script_name, int* argument);
int evt_ExecuteStatements(char* g);
int evt_TrySkipIfFalseBlock(void);

#ifndef REBREW_SERVER
int evt_LoadAndRunGfxScript(int a1, int a2, int script_name);
#endif

#ifndef REBREW_SERVER
int evt_ParseIfHead(void);
#endif

#ifndef REBREW_SERVER
int evt_SkipBlock(char dir);
#endif

#ifndef REBREW_SERVER
int evt_CalcScriptMemSize(void* s);
#endif
int evt_RunScript(char* script);

#ifndef REBREW_SERVER
struct script_427b40;
int evt_PopCallFrame(struct script_427b40* s);
#endif

#endif
