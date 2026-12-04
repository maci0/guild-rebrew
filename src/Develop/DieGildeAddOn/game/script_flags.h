#ifndef EVT_SCRIPT_FLAGS_H
#define EVT_SCRIPT_FLAGS_H

/* Inferred names; evidence: evt_RunScript sets bit 1; PopCallFrame clears it at outermost return; RequestScriptExit tests bit 2 and sets bits 1+2 before invoking exit. */
#define evt_SCRIPT_NO_FLAGS 0x0
#define evt_SCRIPT_RUNNING 0x1
#define evt_SCRIPT_EXIT_REQUESTED 0x2
#define evt_SCRIPT_RUNNING_EXIT_REQUESTED 0x3

#endif
