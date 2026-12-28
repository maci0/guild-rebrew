#ifndef CLIENT_METHOD_RESULT_H
#define CLIENT_METHOD_RESULT_H

typedef struct AM_METHOD_RESULT {
	unsigned char type;
	char pad1[3];
	unsigned int object;
	char pad8[8];
	unsigned int param;
	char pad14[4];
} AM_METHOD_RESULT;

int ai_FindDunkleEckeTarget(unsigned short* actor, AM_METHOD_RESULT* firstResult, AM_METHOD_RESULT* secondResult);
int ai_FindDunkleEckeStraftat(unsigned short* actor, AM_METHOD_RESULT* firstResult, AM_METHOD_RESULT* secondResult);
int amt_EvalDesireDunkleEcke(
	float* firstScore,
	float* secondScore,
	int method,
	unsigned short* actor,
	int skip,
	AM_METHOD_RESULT* firstResult,
	AM_METHOD_RESULT* secondResult
);
int ai_StartDunkleEcke(
	int action,
	unsigned short* actor,
	int busy,
	AM_METHOD_RESULT* firstResult,
	AM_METHOD_RESULT* secondResult
);

#endif
