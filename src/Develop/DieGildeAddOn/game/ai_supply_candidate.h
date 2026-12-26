#ifndef AI_SUPPLY_CANDIDATE_H
#define AI_SUPPLY_CANDIDATE_H

/* Native candidate stride is 0x18. */
typedef struct {
	char* entity;
	int holder;
	int holder_slot;
	int limit;
	float score;
	int has_lager_stock;
} AI_SUPPLY_CANDIDATE;

extern AI_SUPPLY_CANDIDATE ai_SupplyCandidates[];

#endif
