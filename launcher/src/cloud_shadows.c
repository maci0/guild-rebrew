#include "cloud_shadows.h"

#include "town.h"

#include <string.h>

static u8 map[ART_CELLS_X * ART_CELLS_Y];
static u32 changed[ART_CELLS_X * ART_CELLS_Y]; /* the revision that last changed the cell */
static u32 revision;
static float cast_at; /* seconds */

int shadows_due(void)
{
	return town.seconds < cast_at || town.seconds > cast_at + 0.2f;
}

static void cast_row(void* data, int y)
{
	float power = *(const float*) data;
	int x;

	for (x = 0; x < ART_CELLS_X; x++) {
		/* The pattern lies on the ground, so it is flatter near the horizon. */
		float ux = (float) x * ART_CELL - town.seconds * 15;
		float uy = (float) y * ART_CELL + town.seconds * 1.5f;
		float v = noise2(ux / 300, uy / 150, 91) * 0.72f + noise2(ux / 115, uy / 62, 92) * 0.28f;
		int at = y * ART_CELLS_X + x;
		u8 next;

		v = smooth(clampf((v - 0.44f) * 5.0f, 0, 1));
		next = (u8) (255 * (1 - power * v));
		if (next != map[at]) {
			map[at] = next;
			changed[at] = revision;
		}
	}
}

int shadows_cast(float power)
{
	int restarted = ++revision == 0;

	if (restarted) {
		memset(changed, 0, sizeof(changed));
		revision = 1;
	}
	gfx_each(cast_row, &power, ART_CELLS_Y);
	cast_at = town.seconds;
	return restarted;
}

const u8* shadows_map(void)
{
	return map;
}

u32 shadows_revision(void)
{
	return revision;
}

/* Include the neighboring samples read by the bilinear lookup. */
Box shadows_under(int picture, int y, int end)
{
	const ArtFrame* f = art_frame(picture);
	float next = f->x + 16 + (float) f->w / town.zoom;
	float top = f->y + (float) y / town.zoom;
	float bottom = f->y + (float) (end - 1) / town.zoom;

	return box_make(
		(int) clampf((f->x + 16) / ART_CELL - 1, 0, ART_CELLS_X - 2),
		(int) clampf(top / ART_CELL - 1, 0, ART_CELLS_Y - 2),
		(int) clampf(next / ART_CELL + 3, 2, ART_CELLS_X),
		(int) clampf(bottom / ART_CELL + 3, 2, ART_CELLS_Y)
	);
}

int shadows_changed(const Box* b, u32 since)
{
	int x;
	int y;

	for (y = b->y0; y < b->y1; y++) {
		for (x = b->x0; x < b->x1; x++) {
			if (changed[y * ART_CELLS_X + x] > since) {
				return 1;
			}
		}
	}
	return 0;
}
