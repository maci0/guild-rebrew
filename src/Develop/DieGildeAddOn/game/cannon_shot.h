#ifndef CANNON_SHOT_H
#define CANNON_SHOT_H

typedef struct {
	float values[5];
} CannonMassEntry;

/* The computed cannon shot cached for the active actor and building. */
typedef struct {
	int actor_id;
	int building_id;
	float origin[4];
	float velocity[4];
	float spread_axis[4];
	float direction[4];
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
