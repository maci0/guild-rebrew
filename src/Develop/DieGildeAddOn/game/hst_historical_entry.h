#ifndef HST_HISTORICAL_ENTRY_H
#define HST_HISTORICAL_ENTRY_H

/* GOLDTL 0x67fbb0 (hst_HistoricalEntryCount entries, kind 0x27) and 0x67fbb4
 * (hst_HistoricalRulerEntryCount entries, kind 0x26) point to arrays of these. */
typedef struct {
	int key;
	char pad4[0x28];
} HST_HISTORICAL_ENTRY;
/* SIZE 0x2c */

#endif
