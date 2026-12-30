/* Measures the drawing: "Guild Launcher.exe" --benchmark [threads]. */
#ifndef LAUNCHER_BENCHMARK_H
#define LAUNCHER_BENCHMARK_H

#include "win.h"

/* Sets the hour, the season and the motion that every measurement shares. */
void benchmark_ready(void);
/* Prints the time of a frame and a checksum of the last one. Returns the exit code. */
int benchmark(void);

#endif
