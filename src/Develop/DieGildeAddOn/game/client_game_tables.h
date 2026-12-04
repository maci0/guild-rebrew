#ifndef CLIENT_GAME_TABLES_H
#define CLIENT_GAME_TABLES_H

extern float gm_BuildingOpenHours[4]; /* Season-indexed opening hours. */
extern float gm_BuildingCloseHours[4]; /* Season-indexed closing hours. */

typedef struct {
    int kind;
    float value;
    int flags;
} SeasonKindRecord;

extern SeasonKindRecord gm_SeasonKindRecords[10];

typedef struct {
    int key;
    unsigned char lo;
    unsigned char hi;
    short pad;
} BuildingHours;

extern BuildingHours gm_BuildingHoursTable[19];

typedef struct {
    float height;
    float angle;
} CameraPreset;

extern CameraPreset d3_CameraPosPresets[3];
extern CameraPreset d3_CameraDirPresets[3];

#endif
