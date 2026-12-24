#ifndef CH_WALK_PATH_H
#define CH_WALK_PATH_H

/* A path over the cells of a scene map: two bytes per cell, column and row. */
/* SIZE 0xc */
struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};

/* Scratch path of the walk orders with its 512 cells. Defined in ch_BuildWalkPath.c. */
extern struct path_421350 ch_WalkPathState;
extern char ch_WalkPathCells[];

#endif
