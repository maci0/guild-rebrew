/* Everything that flies and burns out: gold, embers, drops and the fires of a rocket. */
#ifndef LAUNCHER_SPARKS_H
#define LAUNCHER_SPARKS_H

#include "town.h"

enum {
	SPARK_BALL,
	SPARK_SHAPE,
	SPARK_ROCKET,
	SPARK_GOLD,
	SPARK_STREAM,
	SPARK_DROP,
	SPARK_EMBER
};

/* Drawn in this order, with other parts of the scene in between. */
enum {
	SPARK_SKY_LAYER,
	SPARK_CHARTER_LAYER,
	SPARK_RAIN_LAYER,
	SPARK_EMBER_LAYER,
	SPARK_LAYERS
};

typedef struct {
	float x, y;
	float vx, vy;
	float tx, ty; /* where a shape or a stream leads */
	float age, span;
	float size;
	u32 color;
	int kind;
} Spark;

/* The one source of chance for sparks, rockets, lightning and falling stars. */
float roll(float low, float high);

/* Lights a spark, which replaces the oldest one. Its target is where it starts until the caller sets another. */
Spark* spark_new(int kind, float x, float y, float vx, float vy, float span, float size, u32 color);
/* Gold dust from a point, a stream of light from one point to another, and one ember. */
void sparks_gold(float x, float y, int count, float speed);
void sparks_stream(float x0, float y0, float x1, float y1, u32 color);
void sparks_ember(float x, float y);

void sparks_step(float step);
/* Sorts the sparks into their layers. Call it before threads draw. */
void sparks_ready(void);
void sparks_draw(Gfx* g, int layer);

/* The sparks that fly over the charter, and whether there are any. */
void sparks_over_charter(Gfx* g);
int sparks_charter_alive(void);

#endif
