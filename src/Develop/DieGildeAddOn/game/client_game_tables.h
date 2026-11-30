#ifndef CLIENT_GAME_TABLES_H
#define CLIENT_GAME_TABLES_H

extern float g_696540[4]; /* Season-indexed opening hours. */
extern float g_696550[4]; /* Season-indexed closing hours. */

typedef struct {
    int kind;
    float value;
    int flags;
} SeasonKindRecord;

extern SeasonKindRecord g_696560[10];

typedef struct {
    int key;
    unsigned char lo;
    unsigned char hi;
    short pad;
} BuildingHours;

extern BuildingHours g_6aa0b0[19];

typedef struct {
    float height;
    float angle;
} CameraPreset;

extern CameraPreset g_6a2528[3];
extern CameraPreset g_6a2540[3];

#endif
