#ifndef PLANT_H
#define PLANT_H

char* plt_FindPlantInfo(int key);
char* plt_FindRecord(char* base, unsigned int type1, unsigned int type2);
char* plt_FindRecordByOwner(char* base, int owner);
char* plt_FindRecordById(char* base, int id);
int plt_FindCoveringPlant(char* base, int x, int y);
int plt_CheckZoneAvailability(int zone_table, unsigned int x, unsigned int y, int footprint_width);
int plt_SetPlantMap(int zone_table, unsigned int x, unsigned int y, int plant_id, int extra);
char* plt_SetPlantMapSlot(void* tab, unsigned int map_x, unsigned int map_y, int id, unsigned int mode);
void init_SetPflanzenMap(char* slot, int mode);
extern int plt_NextPlantSlotId;
extern int plt_NextDynamicMapEntryId;

#endif
