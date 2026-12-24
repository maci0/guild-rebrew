#ifndef CANNON_SHOT_H
#define CANNON_SHOT_H

typedef struct {
	float values[5];
} CannonMassEntry;

/* The computed cannon shot. The vectors in the middle are written one by one, through the gm_Cannon* names. */
typedef struct {
	int building_id;
	char vectors[0x40];
	int trajectory;
	int ammo_kind;
	int power;
	int fx_index;
	CannonMassEntry entry;
	int cost;
	int damage;
} GM_CANNON_SHOT;

extern GM_CANNON_SHOT gm_CannonShot;

#endif
