#ifndef AI_SUPPLY_CANDIDATE_H
#define AI_SUPPLY_CANDIDATE_H

/* Native candidate stride is 0x18. */
typedef struct {
	char* entity;
	int unk_04;
	int holder_slot;
	int limit;
	float score;
	int unk_14;
} AI_SUPPLY_CANDIDATE;

extern AI_SUPPLY_CANDIDATE ai_SupplyCandidates[];

#endif
