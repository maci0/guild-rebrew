#ifndef CH_WALK_PATH_H
#define CH_WALK_PATH_H

/* The path of the last search. */
struct path_421350 {
	int n;
	int max;
	unsigned char* cells;
};
extern struct path_421350 ch_WalkPathState;
extern char ch_WalkPathCells[];

#endif
