#ifndef HEAD_SET_H
#define HEAD_SET_H

typedef struct {
	int key;
	char name[0x30];
	int head[4];
} HEAD_SET;
/* SIZE 0x44 */

extern HEAD_SET gm_WorkerMaleHeadSets[35];
extern HEAD_SET gm_WorkerFemaleHeadSets[35];
extern HEAD_SET gm_MaleHeadSets[95];
extern HEAD_SET gm_FemaleHeadSets[95];
extern HEAD_SET gm_SpyHeadSets[3];
extern HEAD_SET gm_BoyHeadSet;
extern HEAD_SET gm_GirlHeadSet;

#endif
