#ifndef ERROR_H
#define ERROR_H

#include "../../game_common.h"

/* Error and Logging Functions */
extern void DispatchLogOutput(int output_mask, char* msg);
extern void LogMessageInternal(char* file, unsigned int line, char* msg, int level);
extern void ReportFatalError(char* msg, ...);
extern void ReportMessage(char* msg, ...);

/* Initialization */
extern int InitializeLogAndErrorHandler(void);
extern void ShutdownLogAndErrorHandler(void);


#ifndef REBREW_SERVER
void ShutdownClientLogAndErrorHandler(void);
#endif


#ifndef REBREW_SERVER
void __cdecl ShutdownClientLogAndErrorHandler(void);
#endif

#endif /* ERROR_H */
