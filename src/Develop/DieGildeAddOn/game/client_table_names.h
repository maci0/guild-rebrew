#ifndef CLIENT_TABLE_NAMES_H
#define CLIENT_TABLE_NAMES_H

extern char g_AmbushLocationNames[8][32];
extern char he_ActionNames[115][32];
extern char hst_CommandNames[27][64];
extern char hst_ContextNames[15][64];

typedef struct {
    int key;
    char names[36][48];
} BuildingMotionSet;

extern BuildingMotionSet ch_BuildingMotionSets[19];

#endif
