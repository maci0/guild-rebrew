#include "benchmark.h"

#include "../scene.h"
#include "display.h"
#include "pool.h"

#include <stdio.h>

enum {
	WARMUP = 120,
	FRAMES = 300
};

void benchmark_ready(void)
{
	ui.motion = 1;
	ui.hour = 14;
	ui.minute = 0;
	ui.season = WINTER;
	display_measure();
}

/* Returns 0 if the window was closed. */
static int pump(void)
{
	MSG message;

	while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
		if (message.message == WM_QUIT) {
			return 0;
		}
		DispatchMessageA(&message);
	}
	return 1;
}

static u32 checksum(const Image* im)
{
	u32 sum = 2166136261u;
	int i;

	for (i = 0; i < im->w * im->h; i++) {
		sum = (sum ^ im->px[i]) * 16777619u;
	}
	return sum;
}

static double ticks_between(LARGE_INTEGER start, LARGE_INTEGER end)
{
	return (double) (end.QuadPart - start.QuadPart);
}

int benchmark(void)
{
	const Image* frame = display_frame();
	LARGE_INTEGER frequency;
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	double elapsed = 0;
	double scale; /* from the ticks of all frames to the microseconds of one */
	Blits blits;
	int i;

	if (!QueryPerformanceFrequency(&frequency)) {
		return 2;
	}
	for (i = -WARMUP; i < FRAMES; i++) {
		if (!pump() || (i == 0 && display_measured().shown != WARMUP)) {
			return 2;
		}
		QueryPerformanceCounter(&start);
		ui_tick(1.0f / 60);
		display_draw();
		display_later();
		/* Drain both batches so every timed frame includes its presentation. */
		if (!pool_workers() || i == -1 || i == FRAMES - 1) {
			display_present();
		}
		QueryPerformanceCounter(&end);
		if (i >= 0) {
			elapsed += ticks_between(start, end);
		}
	}
	blits = display_measured();
	if (blits.shown != FRAMES) {
		return 2;
	}
	scale = 1e6 / ((double) frequency.QuadPart * FRAMES);
	printf(
		"%d x %d, %d render thread(s), %d frames: %.2f us total (includes %.2f us blit), %.2f frames/s, pixels %08lx\n",
		frame->w,
		frame->h,
		pool_workers() + 1,
		FRAMES,
		elapsed * scale,
		blits.ticks * scale,
		(double) frequency.QuadPart * FRAMES / elapsed,
		(unsigned long) checksum(frame)
	);
	return 0;
}
