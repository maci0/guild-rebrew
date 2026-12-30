/* Threads that share the drawing. */
#ifndef LAUNCHER_POOL_H
#define LAUNCHER_POOL_H

#include "win.h"

#define WORKERS_MAX 15

/* Starts up to `limit` threads beside the caller, no more than there are processors, and lets gfx_each and the scene
 * use them. The caller runs `meanwhile` once the others have begun with the first pass of a frame. */
void pool_open(int limit, void (*meanwhile)(void));
int pool_workers(void);

#endif
