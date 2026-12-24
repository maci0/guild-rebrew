/* The native callers 0x434970, 0x436A00 and 0x4339E0 keep live register state across
 * calls to 0x4321A0 (d3_StepAnimFrame), which MSVC 6 only emits when the
 * callee is defined in the same translation unit. The scene callback 0x432480
 * (Gold 0x432750) keeps edx across its call in the same way. The bodies live
 * in this file in ascending VA order. d3_CreateObjectAnimation compiles like
 * native only with its two native neighbours in front of it. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_object_animation.h"

void d3_CalculateAnimNormals(char* anim, char* mesh);
int d3_CreateObjectMesh(char* e);
void d3_UpdateObjectAnimPose(int obj);
void d3_InvalidateSubTreeFlags(int node, int clearBit);
void d3_FreeObjectAnimation(char* object);
void d3_BuildAnimSplineTangents(int* state);

/* ADDRESS: GOLD 0x004324e0 */
/* ADDRESS: GOLDTL 0x004321a0 */
/* ADDRESS: GOLDDETL 0x0042b7d0 */
/* ADDRESS: GOLDDE 0x004324e0 */
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS flags, int v, int lo, int hi, int max)
{
	unsigned char f;

	f = flags.layer;
	if (f & 2) {
		if (v > lo) {
			return v - 1;
		}
		return lo + 1;
	}
	if (v >= hi) {
		if (f & 0x10) {
			v++;
			if (v > max - 1) {
				return max - 1;
			}
			return v;
		}
		if (f & 1) {
			return v - 1;
		}
		return lo;
	}
	return v + 1;
}

#include <math.h>

/* Inferred names. One tracked point of a building frame. */
typedef struct ANIM_TRACK {
	float unbekannt_00[3]; /* 0x00 */
	float position[3];     /* 0x0c */
} ANIM_TRACK;

/* SIZE 0xc0 */
typedef struct ANIM_FRAME {
	int unbekannt_00;        /* 0x00 */
	int duration;            /* 0x04 */
	char unbekannt_08[0x40]; /* 0x08 */
	ANIM_TRACK tracks[5];    /* 0x48 */
} ANIM_FRAME;

/* SIZE 0x7c */
typedef struct ANIM_SLOT {
	int frame;                    /* 0x00 */
	int next_frame;               /* 0x04 */
	int time;                     /* 0x08 */
	int start_frame;              /* 0x0c */
	int unbekannt_10;             /* 0x10 */
	int grab_frame;               /* 0x14 */
	int release_frame;            /* 0x18 */
	int track;                    /* 0x1c */
	float node_position[4];       /* 0x20 */
	char* node;                   /* 0x30 */
	unsigned int fade_start;      /* 0x34 */
	unsigned int fade_end;        /* 0x38 */
	unsigned int update_interval; /* 0x3c */
	float weight;                 /* 0x40 */
	float weight_from;            /* 0x44 */
	float weight_to;              /* 0x48 */
	float target[4];              /* 0x4c */
	float target_radius;          /* 0x5c */
	float speed;                  /* 0x60 */
	float time_rest;              /* 0x64 */
	D3_ANIM* anim;                /* 0x68 */
	D3_ANIMATION_OPTIONS options; /* 0x6c */
	int unbekannt_78;             /* 0x78 */
} ANIM_SLOT;

/* SIZE 0x58 */
typedef struct WALK_KEY {
	int duration;          /* 0x00 */
	float position[4];     /* 0x04 */
	float rotation[3];     /* 0x14 */
	float position_in[4];  /* 0x20 */
	float position_out[4]; /* 0x30 */
	float rotation_in[3];  /* 0x40 */
	float rotation_out[3]; /* 0x4c */
} WALK_KEY;

/* SIZE 0x44 */
typedef struct WALK_STATE {
	int count;                    /* 0x00 */
	int frame;                    /* 0x04 */
	int next_frame;               /* 0x08 */
	int time;                     /* 0x0c */
	unsigned int update_interval; /* 0x10 */
	float position[3];            /* 0x14 */
	float rotation[3];            /* 0x20 */
	D3_ANIMATION_OPTIONS options; /* 0x2c */
	float speed;                  /* 0x38 */
	float time_rest;              /* 0x3c */
	WALK_KEY* keys;               /* 0x40 */
} WALK_STATE;

/* options.layer */
#define OPT_PINGPONG 1
#define OPT_REVERSE 2
#define OPT_SPLINE 4
#define OPT_KEEP 8
#define OPT_STOP 0x10
#define OPT_DONE 0x20

/* Byte 8 of the options. */
#define OPT_STATUS(p) (*(unsigned char*) ((char*) &(p)->options + 8))
#define ST_ACTIVE 2
#define ST_TARGET 4
#define ST_REACHED 8
#define ST_FIRST_PASS 0x10
#define ST_ENDS_CLEARED 0x20
#define ST_ATTACHED 0x40

/* The two axis bits of the options as a signed field. */
#define OPT_AXES(p) ((*(int*) ((char*) &(p)->options + 4) << 30) >> 30)

#define OBJ_DATA(o) (*(char**) ((o) + 0x1ec))
#define OBJ_WALK(o) (*(WALK_STATE**) ((o) + 0x1d0))
#define OBJ_TICK(o) (*(unsigned int*) ((o) + 0x40))
#define OBJ_LAST_UPDATE(o) (*(unsigned int*) ((o) + 0x44))
#define OBJ_KIND(o) (*(int*) ((o) + 0x218))

/* Building parts: animation records at +0xf4 and three slots per part. */
#if defined(REBREW_GOLD)
#define PART_COUNT(data) (*(unsigned char*) ((data) + 0x96c))
#define PART_FLAGS(data) ((data)[0x96d])
#define PART_STRIDE 0x198
#define PART_SLOTS_OFFSET 0x110
#else
#define PART_COUNT(data) (*(unsigned char*) ((data) + 0x163c))
#define PART_FLAGS(data) ((data)[0x163d])
#define PART_STRIDE 0x4a4
#define PART_SLOTS_OFFSET 0x41c
#endif
#define PART_ANIMATIONS(data, i) ((data) + (i) * PART_STRIDE + 0xf4)
#define PART_SLOTS(data, i) ((ANIM_SLOT*) ((data) + (i) * PART_STRIDE + PART_SLOTS_OFFSET))
#define PART_SLOT_COUNT(data, i) ((data)[(i) * PART_STRIDE + PART_SLOTS_OFFSET + 0x178])
#define FRAMES(anim) ((ANIM_FRAME*) (anim)->frame_data)

void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_TransformDirection(char*, float*, float*);
void d3_ComputeSplineTangents(void*, void*, void*);
#if defined(REBREW_GOLD)
void d3_EvaluateAnimationPosition(char*, char*, int, int, float*);
void d3_UpdateAnimatedObjectLighting(char* object, char* morph_frame);
#define d3_EvalAnimSlotPosition d3_EvaluateAnimationPosition
#else
void d3_EvalAnimSlotPosition(char*, char*, int, int, float*);
#endif

/*
 * Scene walk callback: advances the building animation clocks and the walk
 * state of one object. Gold also refreshes its lighting when an update is
 * overdue.
 *
 * The millisecond stamp drives both halves. Half one walks the animation slots
 * of the drawing parts; half two walks the keyframe path at o+0x1d0. Both
 * carry the fraction of the clock into the whole-unit counter, move the frame
 * cursor through d3_StepAnimFrame, and finish by pushing the frame position
 * and rotation into the object.
 */
/* ADDRESS: GOLD 0x00432750 */
/* ADDRESS: GOLDTL 0x00432480 */
/* ADDRESS: GOLDDETL 0x0042ba40 */
/* ADDRESS: GOLDDE 0x00432750 */
char d3_UpdateSceneObjectAnimCallback(char* o, void* ctx)
{
	unsigned int now;
	unsigned int delta;
	int max;
	int last;
	unsigned char keep_textures;
#if defined(REBREW_GOLD)
	unsigned char slot_expired;
	unsigned char walk_expired;
#endif
	char completed;
#if defined(REBREW_GOLD)
	char* morph_frame;
#endif
	float vec[4];
	float current;
	float next;
	int i;
	int j;
	WALK_STATE* walk;

	now = (unsigned int) ctx & 0x7fffffff;
#if defined(REBREW_GOLD)
	keep_textures = ((unsigned int) ctx >> 31) & 1;
#endif
	delta = now - OBJ_TICK(o);
	OBJ_TICK(o) = now;
	if (delta == 0) {
		return 1;
	}
#if defined(REBREW_GOLD)
	slot_expired = 0;
	walk_expired = 0;
	morph_frame = 0;
#endif
	if (OBJ_DATA(o) != 0) {
#if !defined(REBREW_GOLD)
		keep_textures = (unsigned char) ((unsigned int) ctx >> 31);
		if (!(keep_textures & 1) && *(int*) (o + 0x1cc) != 0 && !(PART_FLAGS(OBJ_DATA(o)) & 0x40) && OBJ_KIND(o) == 4) {
#else
		if (!keep_textures && *(int*) (o + 0x1cc) != 0 && !(PART_FLAGS(OBJ_DATA(o)) & 0x40) && OBJ_KIND(o) == 4) {
#endif
			d3_UpdateAnimatedTextures(o, now);
		}
		for (i = 0; i < PART_COUNT(OBJ_DATA(o)); i++) {
			if (PART_SLOT_COUNT(OBJ_DATA(o), i) != 0) {
				for (j = 0; j < 3; j++) {
					ANIM_SLOT* slot;
					D3_ANIM* anim;
					unsigned char status;
#if defined(REBREW_GOLD)
					unsigned char removed;
#endif
					int lo;
					int hi;
					int time;

					slot = PART_SLOTS(OBJ_DATA(o), i) + j;
					anim = slot->anim;
					if (anim != 0 && (OPT_STATUS(slot) & ST_ACTIVE) > 0) {
#if defined(REBREW_GOLD)
						if (now - OBJ_LAST_UPDATE(o) > slot->update_interval) {
							slot_expired = 1;
						}
#endif
						lo = anim->first_frame;
						if (slot->options.layer & OPT_STOP) {
							hi = anim->frame_count - 1;
							if (anim->loop == 0) {
								slot->start_frame = 0;
							}
						}
						else {
							hi = anim->last_frame;
						}
						max = anim->frame_count;
						slot->options.layer &= ~OPT_DONE;
						anim->last_used_tick = d3_CurrentTick;
						d3_InvalidateSubTreeFlags((int) o, 1);

						completed = 0;
						if (slot->fade_start != slot->fade_end) {
							if (slot->fade_end <= now) {
								slot->fade_start = slot->fade_end = 0;
								slot->weight = slot->weight_to;
								if (slot->weight == 0.0) {
									completed = 1;
								}
							}
							else {
								slot->weight = slot->weight_from + (slot->weight_to - slot->weight_from) *
																	   ((float) (now - slot->fade_start) /
																		(float) (slot->fade_end - slot->fade_start));
							}
						}

						status = OPT_STATUS(slot);
						slot->time_rest = (float) ((status >> 1) & 1) * slot->speed * (float) delta + slot->time_rest;
						if (slot->options.layer & OPT_REVERSE) {
							slot->time -= (int) slot->time_rest;
						}
						else {
							slot->time += (int) slot->time_rest;
						}
						slot->time_rest -= (float) (int) slot->time_rest;

						do {
							if (slot->options.layer & OPT_REVERSE) {
								if (slot->time < 0) {
									if (slot->next_frame <= lo) {
										status &= ~ST_FIRST_PASS;
										OPT_STATUS(slot) = status;
										if (slot->options.layer & OPT_PINGPONG) {
											slot->time = -slot->time;
											slot->options.layer &= ~OPT_REVERSE;
											slot->frame = lo;
											slot->next_frame = d3_StepAnimFrame(slot->options, lo, lo, hi, max);
											if (slot->options.mode > 0) {
												slot->options.mode--;
												if (slot->options.mode == 1) {
													slot->options.layer |= OPT_STOP;
												}
											}
										}
										else {
											if (slot->options.mode > 0) {
												slot->options.mode--;
												if (slot->options.mode == 1) {
													slot->options.layer |= OPT_STOP;
												}
											}
											slot->frame = hi;
											slot->time += FRAMES(anim)[hi].duration;
											slot->next_frame =
												d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
										}
									}
									else {
										slot->frame--;
										slot->next_frame = d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
										slot->time += FRAMES(anim)[slot->next_frame].duration;
									}
								}
							}
							else if (slot->time >= FRAMES(anim)[slot->frame].duration) {
								if (slot->frame + 1 >= hi) {
									if (slot->options.layer & OPT_STOP) {
										slot->time = FRAMES(anim)[slot->frame].duration - 1;
										completed = 1;
										last = hi;
									}
									else if (slot->options.layer & OPT_PINGPONG) {
										slot->options.layer |= OPT_REVERSE;
										slot->time = FRAMES(anim)[slot->frame].duration - ((status >> 1) & 1) - 1;
										slot->frame = slot->next_frame;
										if (slot->options.mode > 0) {
											slot->options.mode--;
											if (slot->options.mode == 1) {
												slot->options.layer |= OPT_STOP;
											}
										}
									}
									else {
										status &= ~ST_FIRST_PASS;
										OPT_STATUS(slot) = status;
										if (slot->options.mode > 0) {
											slot->options.mode--;
											if (slot->options.mode == 1) {
												slot->options.layer |= OPT_STOP;
											}
										}
										slot->time -= FRAMES(anim)[slot->frame].duration;
										slot->frame = lo;
										if (anim->loop == 0) {
											d3_ApplyAnimDelta(o, (char*) slot, slot->start_frame, hi, OPT_AXES(slot));
										}
									}
								}
								else {
									slot->time -= FRAMES(anim)[slot->frame].duration;
									slot->frame++;
								}
								slot->next_frame = d3_StepAnimFrame(slot->options, slot->frame, lo, hi, max);
							}

							status = OPT_STATUS(slot);
							if (status & ST_TARGET) {
								float position[4];

								time = FRAMES(anim)[slot->frame].duration / 2;
								if (slot->time >= 0 && slot->time < FRAMES(anim)[slot->frame].duration) {
									time = slot->time;
								}
								d3_EvalAnimSlotPosition(o, (char*) slot, slot->frame, time, position);
								if (fabs(position[0] - slot->target[0]) < slot->target_radius &&
									fabs(position[2] - slot->target[2]) < slot->target_radius) {
									slot->time = time;
									OPT_STATUS(slot) |= ST_REACHED;
									completed = 1;
								}
							}
						} while (!completed && (slot->time < 0 ||
												(slot->time >= FRAMES(anim)[slot->frame].duration &&
												 !(slot->options.layer & OPT_REVERSE)) ||
												(slot->time >= FRAMES(anim)[slot->next_frame].duration &&
												 (slot->options.layer & OPT_REVERSE))));

						if (anim->loop != 0) {
							d3_AccumulateAnimDelta(o, (char*) slot, slot->time, slot->frame, OPT_AXES(slot));
						}
						if (slot->grab_frame != -1 && slot->release_frame != -1 && slot->track != -1 &&
							slot->node != 0 && slot->frame >= slot->grab_frame) {
							char* node;
							float offset[4];

							node = slot->node;
							if (slot->frame >= slot->release_frame) {
								if (OPT_STATUS(slot) & ST_ATTACHED) {
									OPT_STATUS(slot) &= ~ST_ATTACHED;
									slot->node = 0;
									slot->grab_frame = slot->release_frame = slot->track = -1;
								}
							}
							else {
								float point[4];
								float world[4];
								float grab[4];

								if (!(OPT_STATUS(slot) & ST_ATTACHED)) {
									OPT_STATUS(slot) |= ST_ATTACHED;
									slot->node_position[0] = *(float*) (node + 0x4c);
									slot->node_position[1] = *(float*) (node + 0x50);
									slot->node_position[2] = *(float*) (node + 0x54);
								}
								d3_LerpVec3(
									FRAMES(anim)[slot->frame].tracks[slot->track].position,
									FRAMES(anim)[slot->next_frame].tracks[slot->track].position,
									(float) slot->time / (float) FRAMES(anim)[slot->frame].duration,
									point
								);
								grab[0] = FRAMES(anim)[slot->grab_frame].tracks[slot->track].position[0];
								grab[1] = FRAMES(anim)[slot->grab_frame].tracks[slot->track].position[1];
								grab[2] = FRAMES(anim)[slot->grab_frame].tracks[slot->track].position[2];
								offset[0] = grab[0] - point[0];
								offset[1] = grab[1] - point[1];
								offset[2] = grab[2] - point[2];
								d3_TransformDirection(o, offset, world);
								offset[0] = world[0] * *(float*) (node + 0x18c) + world[1] * *(float*) (node + 0x19c) +
											world[2] * *(float*) (node + 0x1ac);
								offset[1] = world[0] * *(float*) (node + 0x190) + world[1] * *(float*) (node + 0x1a0) +
											world[2] * *(float*) (node + 0x1b0);
								offset[2] = world[0] * *(float*) (node + 0x194) + world[1] * *(float*) (node + 0x1a4) +
											world[2] * *(float*) (node + 0x1b4);
								offset[0] += slot->node_position[0];
								offset[1] += slot->node_position[1];
								offset[2] += slot->node_position[2];
								d3_SetNodePosition(node, offset);
							}
						}
#if defined(REBREW_GOLD)
						removed = 0;
#endif
						if (completed) {
							OPT_STATUS(slot) &= ~ST_ACTIVE;
							if (!(slot->options.layer & OPT_KEEP)) {
#if defined(REBREW_GOLD)
								removed = 1;
#endif
								if (anim->loop == 0) {
									d3_ApplyAnimDelta(o, (char*) slot, slot->start_frame, last, OPT_AXES(slot));
								}
								d3_RemoveObjectAnimation(PART_ANIMATIONS(OBJ_DATA(o), i), (char*) anim);
							}
							else {
								slot->options.layer |= OPT_DONE;
							}
						}
#if defined(REBREW_GOLD)
						if (slot_expired && !removed) {
							morph_frame = (char*) &FRAMES(slot->anim)[slot->frame];
						}
#endif
					}
				}
			}
		}
	}

	d3_UpdateObjectAnimPose((int) o);
	walk = OBJ_WALK(o);
	if (walk != 0 && (OPT_STATUS(walk) & ST_ACTIVE)) {
		unsigned char reverse;
		int next_frame;

		max = walk->count;
		reverse = walk->options.layer & ~OPT_DONE;
		walk->options.layer = reverse;
		reverse = (reverse >> 1) & 1;
		if (reverse) {
			next = (float) walk->time / (float) walk->keys[walk->next_frame].duration;
			current = 1.0f - next;
		}
		else {
			current = (float) walk->time / (float) walk->keys[walk->frame].duration;
			next = 1.0f - current;
		}

		if (walk->options.layer & OPT_SPLINE) {
			if (reverse) {
				float in[4];
				float out[4];

				in[0] = -walk->keys[walk->next_frame].position_in[0];
				in[1] = -walk->keys[walk->next_frame].position_in[1];
				in[2] = -walk->keys[walk->next_frame].position_in[2];
				out[0] = -walk->keys[walk->next_frame].position_out[0];
				out[1] = -walk->keys[walk->next_frame].position_out[1];
				out[2] = -walk->keys[walk->next_frame].position_out[2];
				out[0] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[0],
					walk->keys[walk->next_frame].position[0],
					out[0],
					in[0],
					current
				);
				out[1] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[1],
					walk->keys[walk->next_frame].position[1],
					out[1],
					in[1],
					current
				);
				out[2] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[2],
					walk->keys[walk->next_frame].position[2],
					out[2],
					in[2],
					current
				);
				out[0] += walk->position[0];
				out[1] += walk->position[1];
				out[2] += walk->position[2];
				d3_SetNodePosition(o, out);
				if (OBJ_KIND(o) < 5) {
					in[0] = -walk->keys[walk->next_frame].rotation_in[0];
					in[1] = -walk->keys[walk->next_frame].rotation_in[1];
					in[2] = -walk->keys[walk->next_frame].rotation_in[2];
					out[0] = -walk->keys[walk->next_frame].rotation_out[0];
					out[1] = -walk->keys[walk->next_frame].rotation_out[1];
					out[2] = -walk->keys[walk->next_frame].rotation_out[2];
					out[0] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[0],
						walk->keys[walk->next_frame].rotation[0],
						out[0],
						in[0],
						current
					);
					out[1] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[1],
						walk->keys[walk->next_frame].rotation[1],
						out[1],
						in[1],
						current
					);
					out[2] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[2],
						walk->keys[walk->next_frame].rotation[2],
						out[2],
						in[2],
						current
					);
					out[0] += walk->rotation[0];
					out[1] += walk->rotation[1];
					out[2] += walk->rotation[2];
					d3_SetObjectRotation(o, out);
				}
			}
			else {
				vec[0] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[0],
					walk->keys[walk->next_frame].position[0],
					walk->keys[walk->frame].position_in[0],
					walk->keys[walk->frame].position_out[0],
					current
				);
				vec[1] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[1],
					walk->keys[walk->next_frame].position[1],
					walk->keys[walk->frame].position_in[1],
					walk->keys[walk->frame].position_out[1],
					current
				);
				vec[2] = d3_EvalHermiteSpline(
					walk->keys[walk->frame].position[2],
					walk->keys[walk->next_frame].position[2],
					walk->keys[walk->frame].position_in[2],
					walk->keys[walk->frame].position_out[2],
					current
				);
				vec[0] += walk->position[0];
				vec[1] += walk->position[1];
				vec[2] += walk->position[2];
				d3_SetNodePosition(o, vec);
				if (OBJ_KIND(o) < 5) {
					vec[0] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[0],
						walk->keys[walk->next_frame].rotation[0],
						walk->keys[walk->frame].rotation_in[0],
						walk->keys[walk->frame].rotation_out[0],
						current
					);
					vec[1] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[1],
						walk->keys[walk->next_frame].rotation[1],
						walk->keys[walk->frame].rotation_in[1],
						walk->keys[walk->frame].rotation_out[1],
						current
					);
					vec[2] = d3_EvalHermiteSpline(
						walk->keys[walk->frame].rotation[2],
						walk->keys[walk->next_frame].rotation[2],
						walk->keys[walk->frame].rotation_in[2],
						walk->keys[walk->frame].rotation_out[2],
						current
					);
					vec[0] += walk->rotation[0];
					vec[1] += walk->rotation[1];
					vec[2] += walk->rotation[2];
					d3_SetObjectRotation(o, vec);
				}
			}
		}
		else {
			float part[4];

			vec[0] = walk->keys[walk->frame].position[0] * next;
			vec[1] = walk->keys[walk->frame].position[1] * next;
			vec[2] = walk->keys[walk->frame].position[2] * next;
			part[0] = walk->keys[walk->next_frame].position[0] * current;
			part[1] = walk->keys[walk->next_frame].position[1] * current;
			part[2] = walk->keys[walk->next_frame].position[2] * current;
			vec[0] += part[0];
			vec[1] += part[1];
			vec[2] += part[2];
			if (!CompareVector3WithinTolerance(vec, (float*) d3_ZeroVec4, 0.0f)) {
				vec[0] += walk->position[0];
				vec[1] += walk->position[1];
				vec[2] += walk->position[2];
				d3_SetNodePosition(o, vec);
			}
			if (OBJ_KIND(o) < 5) {
				vec[0] = walk->keys[walk->frame].rotation[0] * next;
				vec[1] = walk->keys[walk->frame].rotation[1] * next;
				vec[2] = walk->keys[walk->frame].rotation[2] * next;
				part[0] = walk->keys[walk->next_frame].rotation[0] * current;
				part[1] = walk->keys[walk->next_frame].rotation[1] * current;
				part[2] = walk->keys[walk->next_frame].rotation[2] * current;
				vec[0] += part[0];
				vec[1] += part[1];
				vec[2] += part[2];
				vec[0] += walk->rotation[0];
				vec[1] += walk->rotation[1];
				vec[2] += walk->rotation[2];
				d3_SetObjectRotation(o, vec);
			}
		}

		completed = 0;
		if ((walk->options.layer & OPT_SPLINE) && (walk->options.layer & OPT_STOP) &&
			!(walk->options.layer & OPT_PINGPONG) && !(OPT_STATUS(walk) & ST_ENDS_CLEARED) &&
			walk->frame < walk->count - 1) {
			OPT_STATUS(walk) |= ST_ENDS_CLEARED;
			walk->keys[walk->count - 1].position_in[0] = 0;
			walk->keys[walk->count - 1].position_in[1] = 0;
			walk->keys[walk->count - 1].position_in[2] = 0;
			walk->keys[walk->count - 2].position_out[0] = 0;
			walk->keys[walk->count - 2].position_out[1] = 0;
			walk->keys[walk->count - 2].position_out[2] = 0;
			walk->keys[walk->count - 1].rotation_in[0] = 0;
			walk->keys[walk->count - 1].rotation_in[1] = 0;
			walk->keys[walk->count - 1].rotation_in[2] = 0;
			walk->keys[walk->count - 2].rotation_out[0] = 0;
			walk->keys[walk->count - 2].rotation_out[1] = 0;
			walk->keys[walk->count - 2].rotation_out[2] = 0;
		}

#if defined(REBREW_GOLD)
		if (now - OBJ_LAST_UPDATE(o) > walk->update_interval) {
			walk_expired = 1;
		}
#endif
		walk->time_rest = (float) ((OPT_STATUS(walk) >> 1) & 1) * walk->speed * (float) delta + walk->time_rest;
		if (walk->options.layer & OPT_REVERSE) {
			walk->time -= (int) walk->time_rest;
		}
		else {
			walk->time += (int) walk->time_rest;
		}
		walk->time_rest -= (float) (int) walk->time_rest;

		do {
			if (walk->options.layer & OPT_REVERSE) {
				if (walk->time >= 0) {
					continue;
				}
				next_frame = walk->next_frame;
				if (next_frame <= 0) {
					if (walk->options.layer & OPT_STOP) {
						walk->frame = 0;
						walk->time = 0;
						completed = 1;
					}
					else if (walk->options.layer & OPT_PINGPONG) {
						walk->time = -walk->time;
						OPT_STATUS(walk) &= ~ST_FIRST_PASS;
						walk->frame = 0;
						walk->options.layer &= ~OPT_REVERSE;
						if (walk->options.mode > 0) {
							walk->options.mode--;
							if (walk->options.mode == 1) {
								walk->options.layer |= OPT_STOP;
							}
						}
					}
					else {
						walk->frame = max - 1;
						walk->time += walk->keys[walk->frame].duration;
						OPT_STATUS(walk) &= ~ST_FIRST_PASS;
						if (walk->options.mode > 0) {
							walk->options.mode--;
							if (walk->options.mode == 1) {
								walk->options.layer |= OPT_STOP;
							}
						}
					}
				}
				else if (walk->frame - 1 == 0 && (walk->options.layer & OPT_STOP)) {
					completed = 1;
					walk->frame = 0;
					walk->time = 0;
				}
				else {
					OPT_STATUS(walk) &= ~ST_FIRST_PASS;
					walk->time += walk->keys[next_frame].duration;
					walk->frame--;
				}
				walk->next_frame = d3_StepAnimFrame(walk->options, walk->frame, 0, max - 1, max);
			}
			else {
				if (walk->time < walk->keys[walk->frame].duration) {
					continue;
				}
				if (walk->frame + 1 >= max - 1 && (walk->options.layer & OPT_PINGPONG)) {
					walk->options.layer |= OPT_REVERSE;
					walk->time = walk->keys[walk->frame].duration - ((OPT_STATUS(walk) >> 1) & 1) - 1;
					walk->frame = walk->next_frame;
				}
				else if (
					walk->frame < max - 1 && (walk->frame + 1 < max - 1 || !(walk->options.layer & OPT_STOP) ||
											  (walk->options.layer & OPT_PINGPONG))
				) {
					if ((OPT_STATUS(walk) & ST_FIRST_PASS) && !(walk->options.layer & (OPT_STOP | OPT_PINGPONG)) &&
						(walk->options.layer & OPT_SPLINE)) {
						d3_ComputeSplineTangents(&walk->keys[walk->count - 1], &walk->keys[0], &walk->keys[1]);
						OPT_STATUS(walk) &= ~ST_FIRST_PASS;
					}
					walk->time -= walk->keys[walk->frame].duration;
					walk->frame++;
				}
				else if (walk->options.layer & OPT_STOP) {
					if (walk->options.layer & OPT_PINGPONG) {
					turn:
						walk->options.layer |= OPT_REVERSE;
						walk->time = walk->keys[walk->frame].duration - ((OPT_STATUS(walk) >> 1) & 1) - 1;
						walk->frame = walk->next_frame;
					}
					else {
						completed = 1;
						walk->frame = walk->count - 1;
						walk->time = walk->keys[walk->frame].duration - 1;
					}
				}
				else if (walk->options.layer & OPT_PINGPONG) {
					goto turn;
				}
				else {
					walk->time -= walk->keys[walk->frame].duration;
					walk->frame = 0;
					if (walk->options.mode > 0) {
						walk->options.mode--;
						if (walk->options.mode == 1) {
							walk->options.layer |= OPT_STOP;
						}
					}
				}
				walk->next_frame = d3_StepAnimFrame(walk->options, walk->frame, 0, max - 1, max);
			}
			if (completed) {
				vec[0] = walk->keys[walk->next_frame].position[0] + walk->position[0];
				vec[1] = walk->keys[walk->next_frame].position[1] + walk->position[1];
				vec[2] = walk->keys[walk->next_frame].position[2] + walk->position[2];
				d3_SetNodePosition(o, vec);
				vec[0] = walk->keys[walk->next_frame].rotation[0] + walk->rotation[0];
				vec[1] = walk->keys[walk->next_frame].rotation[1] + walk->rotation[1];
				vec[2] = walk->keys[walk->next_frame].rotation[2] + walk->rotation[2];
				d3_SetObjectRotation(o, vec);
				if (!(walk->options.layer & OPT_KEEP)) {
					d3_FreeObjectAnimation(o);
				}
				else {
					OPT_STATUS(walk) &= ~ST_ACTIVE;
					walk->options.layer |= OPT_DONE;
				}
#if !defined(REBREW_GOLD)
				return 1;
#else
				break;
#endif
			}
		} while (walk->time < 0 ||
				 (walk->time >= walk->keys[walk->frame].duration && !(walk->options.layer & OPT_REVERSE)) ||
				 (walk->time >= walk->keys[walk->next_frame].duration && (walk->options.layer & OPT_REVERSE)));
#if defined(REBREW_GOLD)
	}
	if ((walk_expired || slot_expired) && !keep_textures && OBJ_KIND(o) == 4 && OBJ_DATA(o) != 0 &&
		*(char**) (o + 0x1cc) != 0 && !(PART_FLAGS(OBJ_DATA(o)) & 0x40)) {
		if (morph_frame != 0) {
			ANIM_SLOT* base;

			base = (ANIM_SLOT*) d3_SelectBaseMorphSlot(*(char**) (o + 0x1cc));
			if (base != 0) {
				morph_frame = (char*) &FRAMES(base->anim)[base->frame];
			}
		}
		d3_UpdateAnimatedObjectLighting(o, morph_frame);
#endif
	}
	return 1;
}

void m_FreeTracked(int);

/* ADDRESS: GOLD 0x00433b10 */
/* ADDRESS: GOLDTL 0x00433780 */
/* ADDRESS: GOLDDETL 0x0042cd40 */
/* ADDRESS: GOLDDE 0x00433b10 */
void d3_FreeObjectAnimation(char* object)
{
	if (*(int*) ((char*) object + 0x1d0) != 0) {
		m_FreeTracked(*(int*) ((char*) *(int*) ((char*) object + 0x1d0) + 0x40));
		*(int*) ((char*) *(int*) ((char*) object + 0x1d0) + 0x40) = 0;
		m_FreeTracked(*(int*) ((char*) object + 0x1d0));
		*(int*) ((char*) object + 0x1d0) = 0;
	}
}

/* ADDRESS: GOLD 0x00433b50 */
/* ADDRESS: GOLDTL 0x004337c0 */
/* ADDRESS: GOLDDETL 0x0042cd80 */
/* ADDRESS: GOLDDE 0x00433b50 */
void d3_BuildAnimSplineTangents(int* state)
{
	int i;
	int j;

	if (state == 0) {
		return;
	}
	if ((((D3_OBJECT_ANIMATION*) state)->f_2d & 4) == 0) {
		return;
	}
	if (*state <= 2) {
		i = 0;
		if (*state > 0) {
			for (; i < *state; i++) {
				if ((((D3_OBJECT_ANIMATION*) state)->f_34 & 1) != 0 && i < *state - 1) {
					d3_WrapEulerAnglesPi(
						(float*) (i * 0x58 + (char*) state[0x10] + 0x6c),
						(float*) (i * 0x58 + (char*) state[0x10] + 0x14),
						(float*) (i * 0x58 + (char*) state[0x10] + 0x6c),
						(float*) (i * 0x58 + (char*) state[0x10] + 0x14)
					);
				}
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x20) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x24) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x28) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x30) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x34) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x38) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x40) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x44) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x48) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x4c) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x50) = 0;
				*(int*) (i * 0x58 + (char*) state[0x10] + 0x54) = 0;
			}
		}
	}
	else {
		for (j = 0; j < *state; j++) {
			if ((((D3_OBJECT_ANIMATION*) state)->f_34 & 1) != 0 && j < *state - 1) {
				d3_WrapEulerAnglesPi(
					(float*) ((char*) state[0x10] + j * 0x58 + 0x6c),
					(float*) ((char*) state[0x10] + j * 0x58 + 0x14),
					(float*) ((char*) state[0x10] + j * 0x58 + 0x6c),
					(float*) ((char*) state[0x10] + j * 0x58 + 0x14)
				);
			}
			if (j == 0) {
				*(int*) ((char*) state[0x10] + 0x20) = 0;
				*(int*) ((char*) state[0x10] + 0x24) = 0;
				*(int*) ((char*) state[0x10] + 0x28) = 0;
				*(int*) ((char*) state[0x10] + 0x40) = 0;
				*(int*) ((char*) state[0x10] + 0x44) = 0;
				*(int*) ((char*) state[0x10] + 0x48) = 0;
			}
			else if (j < *state - 1) {
				if (j == *state - 2) {
					if ((((D3_OBJECT_ANIMATION*) state)->f_2d & 0x10) || (((D3_OBJECT_ANIMATION*) state)->f_2d & 1)) {
						*(int*) ((char*) state[0x10] + j * 0x58 + 0x30) = 0;
						*(int*) ((char*) state[0x10] + j * 0x58 + 0x34) = 0;
						*(int*) ((char*) state[0x10] + j * 0x58 + 0x38) = 0;
						*(int*) ((char*) state[0x10] + j * 0x58 + 0x4c) = 0;
						*(int*) ((char*) state[0x10] + j * 0x58 + 0x50) = 0;
						*(int*) ((char*) state[0x10] + j * 0x58 + 0x54) = 0;
					}
				}
				d3_ComputeSplineTangents(
					(int*) ((char*) state[0x10] + j * 0x58 - 0x58),
					(int*) ((char*) state[0x10] + j * 0x58),
					(int*) ((char*) state[0x10] + (j + 1) * 0x58)
				);
			}
			else {
				if ((((D3_OBJECT_ANIMATION*) state)->f_2d & 0x10) == 0 &&
					(((D3_OBJECT_ANIMATION*) state)->f_2d & 1) == 0) {
					d3_ComputeSplineTangents(
						(int*) ((char*) state[0x10] + j * 0x58 - 0x58),
						(int*) ((char*) state[0x10] + j * 0x58),
						(int*) state[0x10]
					);
				}
				else {
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x20) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x24) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x28) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x30) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x34) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x38) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x40) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x44) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x48) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x4c) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x50) = 0;
					*(int*) ((char*) state[0x10] + j * 0x58 + 0x54) = 0;
				}
			}
		}
	}
}

#if defined(REBREW_GOLD)
/* Gold also accepts object kind 4 at +0x21c. */
#define D3_OBJECT_TAKES_ANIMATION(object)                                                                              \
	(*(int*) ((object) + 0x218) == 4 || *(int*) ((object) + 0x218) == 3 || *(int*) ((object) + 0x21c) == 4)
#else
#define D3_OBJECT_TAKES_ANIMATION(object) (*(int*) ((object) + 0x218) == 4 || *(int*) ((object) + 0x218) == 3)
#endif

/* ADDRESS: GOLDTL 0x004339e0 */
/* ADDRESS: GOLD 0x00433d70 */
/* ADDRESS: GOLDDETL 0x0042cfa0 */
/* ADDRESS: GOLDDE 0x00433d70 */
int* d3_CreateObjectAnimation(char* object, D3_ANIMATION_OPTIONS flags, int frameCount, void* srcFrames)
{
	int* animation;
	int* frame_data;
	int last_frame;
	int i;
	int copy_count;

	animation = 0;
	if (*(int*) (object + 0x1d0) != 0) {
		d3_FreeObjectAnimation(object);
	}
	if (D3_OBJECT_TAKES_ANIMATION(object)) {
		animation = (int*) m_alloc(0x44, "d3_int:CreateObjAnim");
		animation[0] = frameCount;
		*(D3_ANIMATION_OPTIONS*) (animation + 0xb) = flags;
		animation[4] = 100;
		*(unsigned char*) ((char*) animation + 0x2d) = *(unsigned char*) ((char*) animation + 0x2d) & 0xdf;
		*(unsigned char*) ((char*) animation + 0x34) = *(unsigned char*) ((char*) animation + 0x34) & 0xdf | 0x10;
		animation[0xe] = 0x3f800000;
		animation[0xf] = 0;
		frame_data = (int*) m_alloc(frameCount * 0x58, "d3_int:CrObjAnimFrameData");
		animation[0x10] = (int) frame_data;
		copy_count = *animation * 0x58;
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (frame_data);
			const char* copy_src_ = (const char*) (srcFrames);
			int copy_len_ = (int) (copy_count);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, frame_data   ; edi = destination
			mov esi, srcFrames    ; esi = source
			mov ebx, copy_count   ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L_copy_tail ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		L_copy_tail:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
		/* clang-format on */
#endif
		*(int*) (animation[0x10] - 0x58 + *animation * 0x58) = *(int*) (animation[0x10] + *animation * 0x58 - 0xb0);
		for (i = 0; i < *animation; i++) {
			*(int*) (animation[0x10] + i * 0x58) *= 3;
		}
		animation[5] = *(int*) (object + 0x4c);
		animation[6] = *(int*) (object + 0x50);
		animation[7] = *(int*) (object + 0x54);
		animation[8] = *(int*) (object + 0x84);
		animation[9] = *(int*) (object + 0x88);
		animation[10] = *(int*) (object + 0x8c);
		if ((*(unsigned char*) ((char*) animation + 0x2d) & 2) == 0) {
			animation[1] = 0;
			animation[3] = 0;
			animation[2] = 1;
		}
		else {
			last_frame = *animation - 1;
			animation[1] = last_frame;
			animation[3] = *(int*) (animation[0x10] + last_frame * 0x58) - 1;
			animation[2] =
				d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (animation + 0xb), last_frame, 0, last_frame, last_frame);
		}
		d3_BuildAnimSplineTangents(animation);
	}
	*(int**) (object + 0x1d0) = animation;
	*(int*) (object + 0x40) = gm_GameTicks;
	return animation;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00435550 */
/* ADDRESS: GOLDDE 0x00435550 */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options)
{
	D3_ANIM* object;
	char* base;
	char* entry;
	char* scan;
	int slot;
	int table;

	if (context != 0) {
		object = (D3_ANIM*) d3_FindAnimByName(name);
		for (slot = 0, scan = context + 0x84; slot < 3; slot++, scan += 0x7c) {
			if (*(int*) scan == 0) {
				break;
			}
		}
		if (object != 0) {
			if (object->vertex_count == *(int*) (context + 0x8)) {
				if (slot < 3) {
					d3_SceneRenderLock++;
					entry = context + 0x1c + slot * 0x7c;
					table = *(int*) (context + 0x18);
					base = (char*) table;
					*(int*) (table + 0x40) = gm_GameTicks;
					context[0x194] = 1;
					*(char**) (entry + 0x68) = (char*) object;
					*(float*) (entry + 0x60) = 1.0f;
					*(int*) (entry + 0x64) = 0;
					*(int*) (entry + 0x3c) = 100;
					object->reference_count += 1;
					object->last_used_tick = d3_CurrentTick;
					if (object->normals_calculated == 0) {
						if (*(int*) (context + 0x10) != 0) {
							d3_CalculateAnimNormals((char*) object, *(char**) (context + 0x10));
							object->normals_calculated = 1;
						}
					}
					*(D3_ANIMATION_OPTIONS*) (entry + 0x6c) = options;
					*(unsigned char*) (entry + 0x6d) &= 0xdf;
					*(unsigned char*) (entry + 0x74) = (*(unsigned char*) (entry + 0x74) & 0xb7) | 0x10;
					if (options.mode == 1) {
						*(unsigned char*) (entry + 0x6d) |= 0x10;
					}
					*(int*) (entry + 0x1c) = -1;
					*(int*) (entry + 0x18) = -1;
					*(int*) (entry + 0x14) = -1;
					*(int*) (entry + 0x30) = 0;
					*(int*) (entry + 0x38) = 0;
					*(int*) (entry + 0x34) = 0;
					*(float*) (entry + 0x48) = 1.0f;
					*(float*) (entry + 0x44) = 1.0f;
					*(float*) (entry + 0x40) = 1.0f;
					*(int*) (entry + 0x10) = 0;
					if (object->loop != 0) {
						*(int*) (entry + 0xc) = 0;
					}
					else {
						*(int*) (entry + 0xc) = object->first_frame;
					}
					if (*(unsigned char*) (entry + 0x6d) & 2) {
						*(int*) entry = object->frame_count - 1;
						*(int*) (entry + 8) = *(int*) (object->frame_data + *(int*) entry * 0xc0 + 4) - 1;
						*(int*) (entry + 4) = d3_StepAnimFrame(
							*(D3_ANIMATION_OPTIONS*) (entry + 0x6c),
							*(int*) entry,
							object->first_frame,
							object->last_frame,
							object->frame_count
						);
					}
					else {
						*(int*) (entry + 8) = 0;
						*(int*) entry = 0;
						*(int*) (entry + 4) = 1;
					}
					d3_BindAnimTrackNodes(base);
					d3_UpdateObjectAnimPose((int) base);
					d3_SceneRenderLock--;
					return entry;
				}
			}
		}
	}
	return 0;
}
#else
#include "Develop/Units/d3/d3_mesh.h"

/* Claims the first free animation slot of the context, fills it from the
 * named animation and the 12-byte options block, and returns the slot. */
/* ADDRESS: GOLDTL 0x00434970 */
/* ADDRESS: GOLDDETL 0x0042df30 */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options)
{
	D3_ANIM* object;
	char* base;
	char* entry;
	char* scan;
	int slot;
	int table;

	if (context != 0) {
		object = (D3_ANIM*) d3_FindAnimByName(name);
		for (slot = 0, scan = context + 0x390; slot < 3; slot++, scan += 0x7c) {
			if (*(int*) scan == 0) {
				break;
			}
		}
		if (object != 0) {
			if (object->vertex_count == *(int*) (context + 0x310)) {
				if (slot < 3) {
					d3_SceneRenderLock++;
					entry = context + 0x328 + slot * 0x7c;
					table = *(int*) (context + 0x320);
					base = (char*) table;
					*(int*) (table + 0x40) = gm_GameTicks;
					context[0x4a0] = 1;
					*(char**) (entry + 0x68) = (char*) object;
					*(float*) (entry + 0x60) = 1.0f;
					*(int*) (entry + 0x64) = 0;
					*(int*) (entry + 0x3c) = 100;
					object->reference_count += 1;
					object->last_used_tick = d3_CurrentTick;
					if (object->normals_calculated == 0) {
						if (*(int*) (context + 0x318) != 0) {
							d3_CalculateAnimNormals((char*) object, *(char**) (context + 0x318));
							object->normals_calculated = 1;
						}
					}
					*(D3_ANIMATION_OPTIONS*) (entry + 0x6c) = options;
					*(unsigned char*) (entry + 0x6d) &= 0xdf;
					*(unsigned char*) (entry + 0x74) = (*(unsigned char*) (entry + 0x74) & 0xb7) | 0x10;
					if (options.mode == 1) {
						*(unsigned char*) (entry + 0x6d) |= 0x10;
					}
					*(int*) (entry + 0x1c) = -1;
					*(int*) (entry + 0x18) = -1;
					*(int*) (entry + 0x14) = -1;
					*(int*) (entry + 0x30) = 0;
					*(int*) (entry + 0x38) = 0;
					*(int*) (entry + 0x34) = 0;
					*(float*) (entry + 0x48) = 1.0f;
					*(float*) (entry + 0x44) = 1.0f;
					*(float*) (entry + 0x40) = 1.0f;
					*(int*) (entry + 0x10) = 0;
					if (object->loop != 0) {
						*(int*) (entry + 0xc) = 0;
					}
					else {
						*(int*) (entry + 0xc) = object->first_frame;
					}
					if (*(unsigned char*) (entry + 0x6d) & 2) {
						*(int*) entry = object->frame_count - 1;
						*(int*) (entry + 8) = *(int*) (object->frame_data + *(int*) entry * 0xc0 + 4) - 1;
						*(int*) (entry + 4) = d3_StepAnimFrame(
							*(D3_ANIMATION_OPTIONS*) (entry + 0x6c),
							*(int*) entry,
							object->first_frame,
							object->last_frame,
							object->frame_count
						);
					}
					else {
						*(int*) (entry + 8) = 0;
						*(int*) entry = 0;
						*(int*) (entry + 4) = 1;
					}
					if (*(int*) (context + 0x318) != 0) {
						table = *(int*) (context + 0x318);
						if (((D3_MESH*) table)->originalMesh != 0) {
							if (((D3_MESH*) table)->flags & 2) {
								if (((D3_MESH*) table)->blendedMesh == 0) {
									((D3_MESH*) *(int*) (context + 0x318))->blendedMesh =
										(void*) d3_CreateObjectMesh(*(char**) (context + 0x318));
								}
							}
						}
					}

					d3_BindAnimTrackNodes(base);
					d3_UpdateObjectAnimPose((int) base);
					d3_SceneRenderLock--;
					return entry;
				}
			}
		}
	}
	return 0;
}
#endif

/* ADDRESS: GOLD 0x00435950 */
/* ADDRESS: GOLDTL 0x00436a00 */
/* ADDRESS: GOLDDETL 0x0042ff20 */
/* ADDRESS: GOLDDE 0x00435950 */
void d3_SetAnimFrame(int object, char* animState, int index)
{
	char* owner;
	int count;

	if (animState != 0 && (owner = *(char**) (animState + 0x68)) != 0) {
		count = *(int*) (owner + 0x154);
		if (index >= count) {
			index = count - 1;
		}
		if (index < 0) {
			index = count - 1;
		}
		if (index + 1 >= count) {
			*(int*) (animState + 8) = *(int*) (*(char**) (owner + 0x15c) + index * 0xc0 + 4) - 1;
		}
		else {
			*(int*) (animState + 8) = 0;
		}
		*(int*) animState = index;
		*(int*) (animState + 4) = d3_StepAnimFrame(
			*(D3_ANIMATION_OPTIONS*) (animState + 0x6c),
			index,
			*(int*) (owner + 0x150),
			*(int*) (owner + 0x154),
			*(int*) (owner + 0x148)
		);
		d3_InvalidateSubTreeFlags(object, 1);
	}
}
