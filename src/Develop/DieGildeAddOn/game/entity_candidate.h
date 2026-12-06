#ifndef ENTITY_CANDIDATE_H
#define ENTITY_CANDIDATE_H

typedef struct ENTITY_CANDIDATE {
    char *entity;
    float score;
    int flags;
} ENTITY_CANDIDATE;
/* SIZE 0x0c */

extern ENTITY_CANDIDATE ai_ActionCandidates[];

typedef struct {
	ENTITY_CANDIDATE* cur;
	int step;
} ENTITY_CANDIDATE_RING;
extern ENTITY_CANDIDATE_RING* ai_CandidateRingPtr;

#endif
