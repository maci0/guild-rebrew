#ifndef G_688118_H
#define G_688118_H

/* GOLDTL 0x688118: groups of zero-terminated id lists; a group whose first
 * id is 0 ends the table. */
typedef struct {
	int ids[4];
	char name[0x100];
	short score;
	char active;
	char pad113;
} IdGroup;
/* Size 0x114. */
extern IdGroup msx_LocationTrackGroups[26];

typedef struct MSX_LOCATION_TRACK_MAP {
    int kind;
    int owner;
    int season;
    char names[6][0x60];
} MSX_LOCATION_TRACK_MAP;

extern MSX_LOCATION_TRACK_MAP msx_LocationTrackTable[45];

#endif
