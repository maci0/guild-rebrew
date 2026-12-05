#ifndef GM_MISSION_SPEC_H
#define GM_MISSION_SPEC_H

/* GOLDTL 0x680bd0: 48 entries grouped by key. */
typedef struct {
	int f0;
	int key;
	int data[5];
} GM_MISSION_SPEC;
/* Size 0x1c. */

extern GM_MISSION_SPEC gm_MissionSpecs[48];

#endif
