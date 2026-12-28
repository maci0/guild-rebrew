/* A small reader for baseline JPEG pictures, the form in which the rendered town is stored. */
#ifndef LAUNCHER_JPEG_H
#define LAUNCHER_JPEG_H

#include "gfx.h"

typedef struct {
	int w;
	int h;
	int parts;   /* 1 for gray, 3 for red, green and blue */
	u8* part[3]; /* w * h samples each */
} Picture;

/* Reads a picture, at half its size if `half` is set. Returns 0 if the data is damaged or not baseline.
   `to` must start zeroed. */
int jpeg_read(Picture* to, const u8* data, u32 size, int half);
void picture_free(Picture* p);

#endif
