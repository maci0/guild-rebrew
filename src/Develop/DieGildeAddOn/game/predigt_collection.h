#ifndef PREDIGT_COLLECTION_H
#define PREDIGT_COLLECTION_H

#include "Develop/DieGildeAddOn/game/building_record.h"

/* SIZE 0x21c */
typedef struct {
	unsigned short entity_index;
	unsigned char kind;
	char pad3;
	int entity_id;
	char pad8[4];
	unsigned char side;
	char padd[0x1b0 - 0xd];
	unsigned char rank;
	char pad1b1[0x1d0 - 0x1b1];
	float mood;
	char pad1d4[0x21c - 0x1d4];
} PREDIGT_ENTITY;

typedef struct {
	int donor_count;
	int total_donations;
	PREDIGT_ENTITY* preacher;
} PREDIGT_RESULT;

int gm_ApplyPredigtCollection(BUILDING_RECORD* building, PREDIGT_RESULT* out);

#endif
