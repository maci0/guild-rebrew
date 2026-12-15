#ifndef CLIENT_STRAFTAT_H
#define CLIENT_STRAFTAT_H

#pragma pack(push, 1)
typedef struct {
	int id;
	char timestamp[14];
	int owner_id;
	int target_id;
	short count;
	unsigned char kind;
	int reported_value;
	int location_entity_id;
	unsigned int state;
	char random_seed[4];
} STRAFTAT_RECORD;
#pragma pack(pop)
/* SIZE 0x2d */

extern STRAFTAT_RECORD cm_CrimeRecords[512];

int cm_SendAddStraftat(void* crimeRecord);

#endif
