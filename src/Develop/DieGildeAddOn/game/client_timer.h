#ifndef CLIENT_TIMER_H
#define CLIENT_TIMER_H

/* Inferred interface and field names; native slots have a 12-byte stride. */
typedef void (* TIMER_CALLBACK)(void);

typedef struct {
    TIMER_CALLBACK funktion;
    unsigned int periode;
    int pausiert;
} TIMER_CALLBACK_SLOT;

/* Declarations only; the table's storage owner remains unresolved. */
/* ADDRESS: GOLDTL 0x01052c60 */
/* ADDRESS: GOLD 0x00fe7aa0 */
extern TIMER_CALLBACK_SLOT tb_TimerCallbacks[32];

int tb_OpenFunction(TIMER_CALLBACK callback, unsigned int period);
int tb_CloseFunction(TIMER_CALLBACK callback);
int tb_SetCallbackPaused(TIMER_CALLBACK callback, int paused);
int tb_IsCallbackPaused(TIMER_CALLBACK callback);

#ifndef REBREW_SERVER
void tb_ShutdownTimer(void);
void __stdcall tb_TimerCallback(unsigned int id, unsigned int msg, unsigned long user, unsigned long dw1, unsigned long dw2);
extern unsigned int tb_TimerDelay;
extern int tb_TimerId;
extern volatile int tb_TimerOneshot;
#endif

#endif
