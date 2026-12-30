/* Sounds of the launcher: a small mixer without any system calls. speaker.c plays what it makes. */
#ifndef LAUNCHER_SOUND_H
#define LAUNCHER_SOUND_H

#include "gfx.h"

#define SOUND_RATE 22050

/* In the order of tools/make_sounds.py. */
enum {
	SOUND_HOVER,
	SOUND_TICK,
	SOUND_UNTICK,
	SOUND_CIRCLE,
	SOUND_PRESS,
	SOUND_PAGE,
	SOUND_UNROLL,
	SOUND_SLIDE,
	SOUND_TYPE,
	SOUND_POUR,
	SOUND_STAMP,
	SOUND_LEAF,
	SOUND_ERROR,
	SOUND_CHEST,
	SOUND_BELL,
	SOUND_CHIME,
	SOUND_DOVES,
	SOUND_SPLASH,
	SOUND_GOOSE,
	SOUND_SMITH,
	SOUND_CAT,
	SOUND_CRANE,
	SOUND_DRAGON,
	SOUND_THUNDER,
	SOUND_ROCKET,
	SOUND_BURST,
	SOUND_STAR,
	SOUND_FANFARE,
	SOUND_QUACK,
	SOUND_HOLE,
	SOUND_LUTE,
	SOUND_DAY,
	SOUND_NIGHT,
	SOUND_RAIN,
	SOUND_WIND,
	SOUNDS
};
#define SOUND_BEDS SOUND_HOLE /* from here on they loop */

/* The data must stay. Returns 0 if it is damaged. */
int sound_load(const void* data, u32 size);
/* Plays one of the takes. `pan` runs from -1, left, to 1. Drops the sound if too many wait. */
void sound_play(int sound, float volume, float pan);
/* How far right a point of the window sounds. */
float sound_pan(float x);
/* Fades a loop to this volume. */
void sound_bed(int bed, float volume);
void sound_on(int on);
/* Fades out while nobody looks, and back. */
void sound_rest(int rest);
/* Writes the next stereo frames. May run in another thread than the rest. */
void sound_mix(short* out, int frames);

/* speaker.c */

int sound_open(void);
void sound_close(void);

#endif
