/* Who walks in the street and climbs to the church. */
#ifndef LAUNCHER_PEOPLE_H
#define LAUNCHER_PEOPLE_H

#include "town.h"

enum {
	HAT_NONE,
	HAT_CAP,
	HAT_BRIM,
	HAT_HELMET,
	HAT_HOOD,
	HAT_COIF,
	HAT_TONSURE,
	HAT_FUR
};
enum {
	ITEM_NONE,
	ITEM_SACK,
	ITEM_BASKET,
	ITEM_HALBERD,
	ITEM_LANTERN,
	ITEM_STAFF,
	ITEM_HOOP,
	ITEM_BARREL,
	ITEM_PURSE
};

typedef struct {
	u32 coat;
	u32 hose;
	unsigned char hat;
	unsigned char robe;
	unsigned char item;
	unsigned char size; /* percent */
} Look;

/* Someone stands at a point and looks along `dir`, 1 or -1. `step` is the angle of the stride.
 * Only a watchman with a halberd needs `paint`, for the arms on the shield. */
void person(Gfx* g, float x, float y, float dir, float step, const Look* look, ArmsPaint* paint);
/* A horse steps in front of a two-wheeled cart. The hooves stand at `y`, the nose points along `dir`. `way` is how far
 * they have come. */
void cart(Gfx* g, float x, float y, float dir, float way);
void people_draw(Gfx* g, ArmsPaint* paint);
/* At vespers the brothers climb to the church with torches, first in front of the houses and then between them. */
void procession_draw(Gfx* g, int layer);

#endif
