#ifndef D2_GOLD_GAUGE_CALLS_H
#define D2_GOLD_GAUGE_CALLS_H

#ifdef REBREW_GOLD
void d2_SetValueGaugeFlags(int index, volatile int flags);
void d2_SetValueGaugeLabel(int index, char* label);

/* Gold targets 0x46bdc0, 0x46bc60 and 0x46bc90 in these dialogs. */
#define d2_SetValueGaugeLabel(index, label) d2_SetValueGaugeLabel((index), (char*) (label))
#endif

#endif
