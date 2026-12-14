#ifndef ERROR_H
#define ERROR_H

#include "../../game_common.h"

/* Error and Logging Functions */
extern void DispatchLogOutput(const char* msg, int output_mask, int level);
extern void LogMessageInternal(char* file, unsigned int line, char* msg, int level);
extern void ReportFatalError(char* modulePath, unsigned int lineNumber, char* message);
extern void ReportMessage(char* msg);

/* Initialization */
#ifdef REBREW_SERVERDE
/* MSVC 6 uses this declaration when allocating registers in gm_Open. */
void InitializeLogAndErrorHandler(int a, int b, unsigned int c, unsigned int d);
#endif
extern void ShutdownLogAndErrorHandler(void);

#ifndef REBREW_SERVER
void ShutdownClientLogAndErrorHandler(void);
void DumpErrorContext(void);
#endif

extern char str_Error[6];

#endif /* ERROR_H */
