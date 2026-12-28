#ifndef ERROR_H
#define ERROR_H

#include "../../game_common.h"

/* Error and Logging Functions */
extern void err_DoOut(const char* msg, int output_mask, int level);
extern void err_DoLog(char* file, unsigned int line, char* msg, int level);
extern void err_DoMessage(char* modulePath, unsigned int lineNumber, char* message);
extern void err_Inform(const char* msg);

/* Initialization */
#ifdef REBREW_SERVERDE
/* MSVC 6 uses this declaration when allocating registers in gm_Open. */
void err_Init(int a, int b, unsigned int c, unsigned int d);
#endif
extern void err_Close(void);

#ifndef REBREW_SERVER
void err_Close(void);
void tr_log(void);
#endif

extern char str_Error[6];

#if !defined(REBREW_SERVER)
/* Client trace stack. Server declaration order affects gm_AllocSpieler. */
extern char* err_TraceStackBase;
extern char* err_TraceStackEnd;
void PushErrorContext(char* msg, char* module, int line);
void PopErrorContext(void);
#endif

#endif /* ERROR_H */
