#ifndef PLANT_H
#define PLANT_H

char* plt_GetInfo(int key);
char* plt_FindPlantEntry(char* base, unsigned int type1, unsigned int type2);
char* plt_FindPlantByObject(char* base, int owner);
char* plt_FindPlantById(char* base, int id);
int plt_FindPlantEntryWithSize(char* base, int x, int y);
int plt_PlantEntryValid(int zone_table, unsigned int x, unsigned int y, int footprint_width);
#if !defined(REBREW_SERVER) && defined(PLANT_DECLARE_CLIENT_SETTER)
char* plt_SetPlantMap(void* tab, unsigned int map_x, unsigned int map_y, int id, unsigned int mode);
#else
int plt_SetPlantMap(int zone_table, unsigned int x, unsigned int y, int plant_id, int extra);
char* plt_SetPlantMapSlot(void* tab, unsigned int map_x, unsigned int map_y, int id, unsigned int mode);
#endif
void init_SetPflanzenMap(char* slot, int mode);
extern int plt_NextPlantSlotId;
extern int plt_NextDynamicMapEntryId;

#endif
