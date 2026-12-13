/*
 * Scene walk callback: advances the building animation clocks and the walk
 * state of one object.
 *
 * The millisecond stamp drives both halves. Half one walks the building
 * extension (stride 0x4a4, three 0x7c slots each) and advances the animation
 * clock of every live slot; half two walks the path state at o+0x1d0. Both
 * halves carry the fraction of the clock into the whole-unit counter, clamp
 * the frame cursor through d3_StepAnimFrame, and finish by pushing the frame
 * position and rotation into the object.
 */

#include <math.h>

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

/* Native record strides: the walk frame is 0x58 bytes, the building frame
 * 0xc0. Indexing through these types is what turns the multiplies into the
 * lea chains MSVC emits for array subscripts. */
#include "Develop/Units/d3/d3_anim.h"
typedef struct WalkRec {
	char b[0x58];
} WalkRec;

typedef struct BldFrm {
	char b[0xc0];
} BldFrm;

typedef struct ClampBlk {
	int a;
	int b;
	int c;
} ClampBlk;

typedef struct Frame {
	unsigned char pad_00[3];	/* 0x00 */
	signed char sb;			/* 0x03 */
	float f14;			/* 0x04 */
	float f18;			/* 0x08 */
	int i0c;			/* 0x0c */
	float neg[3];			/* 0x10 */
	int i1c;			/* 0x1c */
	int i20;			/* 0x20 */
	int i24;			/* 0x24 */
	int i28;			/* 0x28 */
	int i2c;			/* 0x2c */
	int i30;			/* 0x30 */
	int i34;			/* 0x34 */
	int i38;			/* 0x38 */
	int i3c;			/* 0x3c */
	int i40;			/* 0x40 */
	float tan[3];			/* 0x44 */
	int i50;			/* 0x50 */
	int i54;			/* 0x54 */
	int i58;			/* 0x58 */
	int i5c;			/* 0x5c */
	int i60;			/* 0x60 */
	int i64;			/* 0x64 */
	int i68;			/* 0x68 */
	int i6c;			/* 0x6c */
	float vec[3];			/* 0x70 */
	int i7c;			/* 0x7c */
	int i80;			/* 0x80 */
	int i84;			/* 0x84 */
	int i88;			/* 0x88 */
	int i8c;			/* 0x8c */
	float out[3];			/* 0x90 */
	int i9c;			/* 0x9c */
	float tA0;			/* 0xa0 */
} Frame;

int d3_StepAnimFrame(ClampBlk flags, int v, int lo, int hi, int max);
void d3_InvalidateSubTreeFlags(char*, int);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_EvalAnimSlotPosition(char*, char*, int, int, float*);
void d3_TransformDirection(char*, float*, float*);
void d3_ComputeSplineTangents(void*, void*, void*);
void d3_UpdateObjectAnimPose(char*);
void d3_FreeObjectAnimation(char*);


/* Native frame slots, addressed through the aggregate. */
#define now (*(unsigned int*) ((char*) fs + 0x58))
#define delta (*(int*) ((char*) fs + 0x20))
#define i (*(int*) ((char*) fs + 0x5c))
#define j (*(int*) ((char*) fs + 0x54))
#define boff (*(int*) ((char*) fs + 0x3c))
#define hi (*(int*) ((char*) fs + 0x08))
#define lo (*(int*) ((char*) fs + 0x50))
#define max (*(int*) ((char*) fs + 0x2c))
#define bit (*(int*) ((char*) fs + 0x60))
#define off (*(int*) ((char*) fs + 0x64))
#define r (*(int*) ((char*) fs + 0x68))
#define ext (*(char**) ((char*) fs + 0x7c))
#define frames (*(char**) ((char*) fs + 0x84))
#define sfr (*(char**) ((char*) fs + 0x8c))
#define bld (*(char**) ((char*) fs + 0x1c))
#define cnt (*(int*) ((char*) fs + 0x24))
#define n (*(int*) ((char*) fs + 0x28))
#define saved (*(int*) ((char*) fs + 0x34))
#define g (*(float*) ((char*) fs + 0x6c))
#define t (*(float*) ((char*) fs + 0xa0))

#define SI(p) (*(int*) (p))
#define SF(p) (*(float*) (p))
#define SB(p) (*(unsigned char*) (p))
#define SP(p) (*(char**) (p))
#define QI(p, n) (*(int*) ((char*) (p) + (n)))
#define WR(e) ((char*) ((WalkRec*) (sfr) + (e)))
#define BF(e) ((char*) ((BldFrm*) (frames) + (e)))

/* ADDRESS: GOLDTL 0x00432480 */
/* ADDRESS: GOLDDE 0x0042ba40 */
char d3_UpdateSceneObjectAnimCallback(char* o, void* ctx)
{
	Frame frame;
	Frame* fs;
	char* slot;
	char* owner;
	char* st;
	char* nd;
	unsigned char flags;
	int cur;
	int prev;
	unsigned char boff2;
	char* frames2;
	char* sfr2;
	int cnt2;
	unsigned char bit2;
	float f;
	float t14;

	fs = &frame;
	cur = *(int*) (o + 0x40);
	now = (unsigned int) ctx & 0x7fffffff;
	delta = (int) now - cur;
	*(int*) (o + 0x40) = (int) now;
	if (delta == 0) {
		return 1;
	}
	if (*(char**) (o + 0x1ec) != 0) {
		flags = ((unsigned int) ctx >> 31) & 1;
		if (flags == 0 && *(int*) (o + 0x1cc) != 0 && !(*(unsigned char*) (*(char**) (o + 0x1ec) + 0x163d) & 0x40) &&
			*(int*) (o + 0x218) == 4) {
			d3_UpdateAnimatedTextures(o, now);
		}
		i = 0;
		if ((unsigned char) *(unsigned char*) (*(char**) (o + 0x1ec) + 0x163c) > 0) {
			boff = 0;
			do {
				if (*(unsigned char*) (*(char**) (o + 0x1ec) + boff + 0x594) != 0) {
					j = 0;
					do {
						slot = *(char**) (o + 0x1ec) + boff + 0x41c + j;
						owner = *(char**) (slot + 0x68);
						if (owner == 0) {
							goto slotnext;
						}
						if ((*(unsigned char*) (slot + 0x74) & 2) <= 0) {
							goto slotnext;
						}
						flags = *(unsigned char*) (slot + 0x6d);
						*(int*) ((char*) fs + 0x50) = ((D3_ANIM*) owner)->f_150;
						if (flags & 0x10) {
							*(int*) ((char*) fs + 0x08) = ((D3_ANIM*) owner)->f_148 - 1;
							if (*(unsigned char*) (owner + 0x169) == 0) {
								*(int*) (slot + 0xc) = 0;
							}
						}
						else {
							*(int*) ((char*) fs + 0x08) = ((D3_ANIM*) owner)->f_154;
						}
						*(int*) ((char*) fs + 0x2c) = ((D3_ANIM*) owner)->f_148;
						*(unsigned char*) (slot + 0x6d) = (flags & ~0x20);
						((D3_ANIM*) owner)->f_158 = d3_CurrentTick;
						d3_InvalidateSubTreeFlags(o, 1);

						prev = *(int*) (slot + 0x34);
						cur = *(int*) (slot + 0x38);
						fs->sb = 0;
						if (prev != cur) {
							if ((unsigned int) cur <= (unsigned int) now) {
								f = *(float*) (slot + 0x48);
								*(int*) (slot + 0x38) = 0;
								*(int*) (slot + 0x34) = 0;
								*(float*) (slot + 0x40) = f;
								if (f == 0.0) {
									fs->sb = 1;
								}
							}
							else {
								*(float*) (slot + 0x40) =
									*(float*) (slot + 0x44) +
									(*(float*) (slot + 0x48) - *(float*) (slot + 0x44)) *
										((float) (now - (unsigned int) prev) / (float) (unsigned int) (cur - prev));
							}
						}

						boff2 = *(unsigned char*) (slot + 0x74);
						bit2 = ((unsigned char) boff2 >> 1) & 1;
						f = (float) bit2 * *(float*) (slot + 0x60) * (float) delta + *(float*) (slot + 0x64);
						if (*(unsigned char*) (slot + 0x6d) & 2) {
							*(int*) (slot + 8) -= (int) f;
						}
						else {
							*(int*) (slot + 8) += (int) f;
						}
						*(float*) (slot + 0x64) = f - (float) (int) f;

					adv:
						flags = *(unsigned char*) (slot + 0x6d);
						if (flags & 2) {
							prev = *(int*) (slot + 8);
							if (prev >= 0) {
								goto geom;
							}
							if (*(int*) (slot + 4) > *(int*) ((char*) fs + 0x50)) {
								goto revhi;
							}
							if (0) {
								*(int*) (slot) = *(int*) (slot) -1;
								*(int*) (slot + 4) = d3_StepAnimFrame(
									*(ClampBlk*) (slot + 0x6c),
									*(int*) (slot),
									*(int*) ((char*) fs + 0x50),
									*(int*) ((char*) fs + 0x08),
									*(int*) ((char*) fs + 0x2c)
								);
								frames2 = ((D3_ANIM*) owner)->f_15c;
								*(int*) (slot + 8) =
									*(int*) (frames2 + *(int*) (slot + 4) * 0xc0 + 4) + *(int*) (slot + 8);
								goto geom;
							}
							boff2 &= ~0x10;
							*(unsigned char*) (slot + 0x74) = (unsigned char) boff2;
							if (flags & 1) {
								*(int*) (slot + 8) = -*(int*) (slot + 8);
								*(int*) (slot) = *(int*) ((char*) fs + 0x50);
								flags &= ~2;
								*(unsigned char*) (slot + 0x6d) = flags;
								*(int*) (slot + 4) = d3_StepAnimFrame(
									*(ClampBlk*) (slot + 0x6c),
									*(int*) ((char*) fs + 0x50),
									*(int*) ((char*) fs + 0x50),
									*(int*) ((char*) fs + 0x08),
									*(int*) ((char*) fs + 0x2c)
								);
								if ((unsigned char) *(unsigned char*) (slot + 0x6c) > 0) {
									*(unsigned char*) (slot + 0x6c) = (*(unsigned char*) (slot + 0x6c) - 1);
									if (*(unsigned char*) (slot + 0x6c) == 1) {
										*(unsigned char*) (slot + 0x6d) |= 0x10;
									}
								}
								goto geom;
							}
							if ((unsigned char) *(unsigned char*) (slot + 0x6c) > 0) {
								*(unsigned char*) (slot + 0x6c) = (*(unsigned char*) (slot + 0x6c) - 1);
								if (*(unsigned char*) (slot + 0x6c) == 1) {
									*(unsigned char*) (slot + 0x6d) = flags | 0x10;
								}
							}
							*(int*) (slot) = *(int*) ((char*) fs + 0x08);
							frames2 = ((D3_ANIM*) owner)->f_15c;
							*(int*) (slot + 8) =
								*(int*) (frames2 + *(int*) ((char*) fs + 0x08) * 0xc0 + 4) + *(int*) (slot + 8);
							goto clamp1;
						}
					revhi:
						if (*(int*) (slot + 4) > *(int*) ((char*) fs + 0x50)) {
							*(int*) (slot) = *(int*) (slot) -1;
							*(int*) (slot + 4) = d3_StepAnimFrame(
								*(ClampBlk*) (slot + 0x6c),
								*(int*) (slot),
								*(int*) ((char*) fs + 0x50),
								*(int*) ((char*) fs + 0x08),
								*(int*) ((char*) fs + 0x2c)
							);
							frames2 = ((D3_ANIM*) owner)->f_15c;
							*(int*) (slot + 8) = *(int*) (frames2 + *(int*) (slot + 4) * 0xc0 + 4) + *(int*) (slot + 8);
							goto geom;
						}

						frames2 = ((D3_ANIM*) owner)->f_15c;
						prev = *(int*) (slot);
						cnt2 = *(int*) (frames2 + prev * 0xc0 + 4);
						if (*(int*) (slot + 8) < cnt2) {
							goto geom;
						}
						cur = prev + 1;
						if (cur < *(int*) ((char*) fs + 0x08)) {
							*(int*) (slot + 8) -= cnt2;
							*(int*) (slot) = cur;
						}
						else if (flags & 0x10) {
							*(int*) (slot + 8) = cnt2 - 1;
							*(int*) ((char*) fs + 0x34) = *(int*) ((char*) fs + 0x08);
							fs->sb = 1;
						}
						else if (flags & 1) {
							*(unsigned char*) (slot + 0x6d) = (flags | 2);
							*(int*) (slot) = *(int*) (slot + 4);
							*(int*) (slot + 8) =
								*(int*) (frames2 + prev * 0xc0 + 4) - (((unsigned int) boff2 >> 1) & 1) - 1;
							if ((unsigned char) *(unsigned char*) (slot + 0x6c) > 0) {
								*(unsigned char*) (slot + 0x6c) = (*(unsigned char*) (slot + 0x6c) - 1);
								if (*(unsigned char*) (slot + 0x6c) == 1) {
									*(unsigned char*) (slot + 0x6d) |= 0x10;
								}
							}
						}
						else {
							boff2 &= ~0x10;
							*(unsigned char*) (slot + 0x74) = (unsigned char) boff2;
							if ((unsigned char) *(unsigned char*) (slot + 0x6c) > 0) {
								*(unsigned char*) (slot + 0x6c) = (*(unsigned char*) (slot + 0x6c) - 1);
								if (*(unsigned char*) (slot + 0x6c) == 1) {
									*(unsigned char*) (slot + 0x6d) = flags | 0x10;
								}
							}
							*(int*) (slot + 8) -= cnt2;
							*(int*) (slot) = *(int*) ((char*) fs + 0x50);
							if (*(unsigned char*) (owner + 0x169) == 0) {
								d3_ApplyAnimDelta(
									o,
									slot,
									*(int*) (slot + 0xc),
									*(int*) ((char*) fs + 0x08),
									(*(int*) (slot + 0x70) << 30) >> 30
								);
							}
						}
					clamp1:
						*(int*) (slot + 4) = d3_StepAnimFrame(
							*(ClampBlk*) (slot + 0x6c),
							*(int*) (slot),
							*(int*) ((char*) fs + 0x50),
							*(int*) ((char*) fs + 0x08),
							*(int*) ((char*) fs + 0x2c)
						);

					geom:
						boff2 = *(unsigned char*) (slot + 0x74);
						if (boff2 & 4) {
							frames2 = ((D3_ANIM*) owner)->f_15c;
							cur = *(int*) (slot);
							prev = *(int*) (frames2 + cur * 0xc0 + 4) / 2;
							if (*(int*) (slot + 8) >= 0 && *(int*) (slot + 8) < *(int*) (frames2 + cur * 0xc0 + 4)) {
								prev = *(int*) (slot + 8);
							}
							d3_EvalAnimSlotPosition(o, slot, cur, prev, fs->out);
							if (fabs(fs->out[0] - *(float*) (slot + 0x4c)) < *(float*) (slot + 0x5c) &&
								fabs(fs->out[2] - *(float*) (slot + 0x54)) < *(float*) (slot + 0x5c)) {
								*(unsigned char*) (slot + 0x74) |= 8;
								*(int*) (slot + 8) = prev;
								fs->sb = 1;
							}
						}
						if (fs->sb) {
							goto post;
						}
						if (*(int*) (slot + 8) < 0) {
							goto adv;
						}
						frames2 = ((D3_ANIM*) owner)->f_15c;
						prev = *(int*) (slot);
						if (*(int*) (slot + 8) >= *(int*) (frames2 + prev * 0xc0 + 4)) {
							if (!(*(unsigned char*) (slot + 0x6d) & 2)) {
								goto adv;
							}
						}
						prev = *(int*) (slot + 4);
						if (*(int*) (slot + 8) < *(int*) (frames2 + prev * 0xc0 + 4)) {
							goto post;
						}
						if (*(unsigned char*) (slot + 0x6d) & 2) {
							goto adv;
						}

					post:
						if (*(unsigned char*) (owner + 0x169) == 0) {
							d3_AccumulateAnimDelta(
								o,
								slot,
								*(int*) (slot + 8),
								*(int*) (slot),
								(*(int*) (slot + 0x70) << 30) >> 30
							);
						}
						if (*(int*) (slot + 0x14) != -1 && *(int*) (slot + 0x18) != -1 && *(int*) (slot + 0x1c) != -1 &&
							*(int*) (slot + 0x30) != 0 && *(int*) (slot) >= *(int*) (slot + 0x14)) {
							cur = *(int*) (slot);
							if (cur >= *(int*) (slot + 0x18)) {
								if (*(unsigned char*) (slot + 0x74) & 0x40) {
									*(unsigned char*) (slot + 0x74) &= ~0x40;
									*(int*) (slot + 0x30) = 0;
									*(int*) (slot + 0x1c) = -1;
									*(int*) (slot + 0x18) = -1;
									*(int*) (slot + 0x14) = -1;
								}
							}
							else {
								if (!(*(unsigned char*) (slot + 0x74) & 0x40)) {
									*(unsigned char*) (slot + 0x74) |= 0x40;
									*(int*) (slot + 0x20) = *(int*) (*(char**) (slot + 0x30) + 0x4c);
									*(int*) (slot + 0x24) = *(int*) (*(char**) (slot + 0x30) + 0x50);
									*(int*) (slot + 0x28) = *(int*) (*(char**) (slot + 0x30) + 0x54);
								}
								frames2 = ((D3_ANIM*) owner)->f_15c;
								prev = *(int*) (slot + 4);
								f = (float) *(int*) (slot + 8) / (float) *(int*) (frames2 + cur * 0xc0 + 4);
								d3_LerpVec3(
									(float*) (frames2 + cur * 0xc0 + *(int*) (slot + 0x1c) * 0x18 + 0x54),
									(float*) (frames2 + prev * 0xc0 + *(int*) (slot + 0x1c) * 0x18 + 0x54),
									f,
									fs->vec
								);
								fs->tan[0] = *(float*) (frames2 + *(int*) (slot + 0x14) * 0xc0 +
														*(int*) (slot + 0x1c) * 0x18 + 0x54) -
											 fs->vec[0];
								fs->tan[1] = *(float*) (frames2 + *(int*) (slot + 0x14) * 0xc0 +
														*(int*) (slot + 0x1c) * 0x18 + 0x58) -
											 fs->vec[1];
								fs->tan[2] = *(float*) (frames2 + *(int*) (slot + 0x14) * 0xc0 +
														*(int*) (slot + 0x1c) * 0x18 + 0x5c) -
											 fs->vec[2];
								d3_TransformDirection(o, fs->tan, fs->vec);
								nd = *(char**) (slot + 0x30);
								f = fs->vec[2] * *(float*) (nd + 0x1ac) + fs->vec[1] * *(float*) (nd + 0x19c) +
									fs->vec[0] * *(float*) (nd + 0x18c) + *(float*) (slot + 0x20);
								fs->vec[1] = fs->vec[2] * *(float*) (nd + 0x1b0) + fs->vec[1] * *(float*) (nd + 0x1a0) +
											 fs->vec[0] * *(float*) (nd + 0x190) + *(float*) (slot + 0x24);
								fs->vec[2] = fs->vec[2] * *(float*) (nd + 0x1b4) + fs->vec[1] * *(float*) (nd + 0x1a4) +
											 fs->vec[0] * *(float*) (nd + 0x194) + *(float*) (slot + 0x28);
								fs->vec[0] = f;
								d3_SetNodePosition(o, fs->vec);
							}
						}

						if (fs->sb) {
							*(unsigned char*) (slot + 0x74) &= ~2;
							if (!(*(unsigned char*) (slot + 0x6d) & 8)) {
								if (*(unsigned char*) (owner + 0x169) == 0) {
									d3_ApplyAnimDelta(
										o,
										slot,
										*(int*) (slot + 0xc),
										*(int*) ((char*) fs + 0x34),
										(*(int*) (slot + 0x70) << 30) >> 30
									);
								}
								d3_RemoveObjectAnimation(*(char**) (o + 0x1ec) + boff + 0xf4, owner);
							}
							else {
								*(unsigned char*) (slot + 0x6d) |= 0x20;
							}
						}

					slotnext:
						j += 0x7c;
					} while (j < 0x174);
				}
				i++;
				boff += 0x4a4;
			} while (i < (unsigned char) *(unsigned char*) (*(char**) (o + 0x1ec) + 0x163c));
		}
	}

	d3_UpdateObjectAnimPose(o);
	boff2 = 0;
	st = *(char**) (o + 0x1d0);
	if (st == 0) {
		return 1;
	}
	if (!(*(unsigned char*) (st + 0x34) & 2)) {
		return 1;
	}
	cnt2 = *(int*) (st);
	sfr2 = *(char**) (st + 0x40);
	flags = *(unsigned char*) (st + 0x2d);
	flags &= ~0x20;
	*(unsigned char*) (st + 0x2d) = (unsigned char) flags;
	bit2 = ((unsigned char) flags >> 1) & 1;
	if (bit2) {
		cur = *(int*) (st + 8);
		fs->f18 = (float) *(int*) (st + 0xc) / (float) *(int*) (sfr2 + cur * 0x58);
		fs->f14 = 1.0f - fs->f18;
	}
	else {
		cur = *(int*) (st + 4);
		fs->f14 = (float) *(int*) (st + 0xc) / (float) *(int*) (sfr2 + cur * 0x58);
		fs->f18 = 1.0f - fs->f14;
	}

	t14 = fs->f14;
	if (*(unsigned char*) (st + 0x2d) & 4) {
		if (bit2) {
			prev = *(int*) (st + 4);
			cur = *(int*) (st + 8);
			fs->neg[0] = -*(float*) (sfr2 + cur * 0x58 + 0x20);
			fs->neg[1] = -*(float*) (sfr2 + cur * 0x58 + 0x24);
			fs->neg[2] = -*(float*) (sfr2 + cur * 0x58 + 0x28);
			fs->tan[0] = -*(float*) (sfr2 + cur * 0x58 + 0x30);
			fs->tan[1] = -*(float*) (sfr2 + cur * 0x58 + 0x34);
			fs->tan[2] = -*(float*) (sfr2 + cur * 0x58 + 0x38);
			f = d3_EvalHermiteSpline(
				*(float*) (sfr2 + prev * 0x58 + 4),
				*(float*) (sfr2 + cur * 0x58 + 4),
				fs->tan[0],
				fs->neg[0],
				fs->f14
			);
			fs->vec[0] = f;
			f = d3_EvalHermiteSpline(
				*(float*) (sfr2 + prev * 0x58 + 8),
				*(float*) (sfr2 + cur * 0x58 + 8),
				fs->tan[1],
				fs->neg[1],
				fs->f14
			);
			fs->vec[1] = f;
			f = d3_EvalHermiteSpline(
				*(float*) (sfr2 + prev * 0x58 + 0xc),
				*(float*) (sfr2 + cur * 0x58 + 0xc),
				fs->tan[2],
				fs->neg[2],
				fs->f14
			);
			fs->vec[2] = f;
			fs->vec[0] += *(float*) (st + 0x14);
			fs->vec[1] += *(float*) (st + 0x18);
			fs->vec[2] += *(float*) (st + 0x1c);
			d3_SetNodePosition(o, fs->vec);
			if (*(int*) (o + 0x218) < 5) {
				fs->neg[0] = -*(float*) (sfr2 + cur * 0x58 + 0x40);
				fs->neg[1] = -*(float*) (sfr2 + cur * 0x58 + 0x44);
				fs->neg[2] = -*(float*) (sfr2 + cur * 0x58 + 0x48);
				fs->tan[0] = -*(float*) (sfr2 + cur * 0x58 + 0x4c);
				fs->tan[1] = -*(float*) (sfr2 + cur * 0x58 + 0x50);
				fs->tan[2] = -*(float*) (sfr2 + cur * 0x58 + 0x54);
				f = d3_EvalHermiteSpline(
					*(float*) (sfr2 + prev * 0x58 + 0x14),
					*(float*) (sfr2 + cur * 0x58 + 0x14),
					fs->tan[0],
					fs->neg[0],
					fs->f14
				);
				fs->vec[0] = f;
				f = d3_EvalHermiteSpline(
					*(float*) (sfr2 + prev * 0x58 + 0x18),
					*(float*) (sfr2 + cur * 0x58 + 0x18),
					fs->tan[1],
					fs->neg[1],
					fs->f14
				);
				fs->vec[1] = f;
				f = d3_EvalHermiteSpline(
					*(float*) (sfr2 + prev * 0x58 + 0x1c),
					*(float*) (sfr2 + cur * 0x58 + 0x1c),
					fs->tan[2],
					fs->neg[2],
					fs->f14
				);
				fs->vec[2] = f;
				fs->vec[0] += *(float*) (st + 0x20);
				fs->vec[1] += *(float*) (st + 0x24);
				fs->vec[2] += *(float*) (st + 0x28);
				d3_SetObjectRotation(o, fs->vec);
			}
		}
		else {
			prev = *(int*) (st + 4);
			cur = *(int*) (st + 8);
			f = d3_EvalHermiteSpline(
				*(float*) (sfr2 + prev * 0x58 + 4),
				*(float*) (sfr2 + cur * 0x58 + 4),
				*(float*) (sfr2 + prev * 0x58 + 0x20),
				*(float*) (sfr2 + prev * 0x58 + 0x30),
				t14
			);
			fs->vec[0] = f;
			f = d3_EvalHermiteSpline(
				*(float*) (sfr2 + prev * 0x58 + 8),
				*(float*) (sfr2 + cur * 0x58 + 8),
				*(float*) (sfr2 + prev * 0x58 + 0x24),
				*(float*) (sfr2 + prev * 0x58 + 0x34),
				t14
			);
			fs->vec[1] = f;
			f = d3_EvalHermiteSpline(
				*(float*) (sfr2 + prev * 0x58 + 0xc),
				*(float*) (sfr2 + cur * 0x58 + 0xc),
				*(float*) (sfr2 + prev * 0x58 + 0x28),
				*(float*) (sfr2 + prev * 0x58 + 0x38),
				t14
			);
			fs->vec[2] = f;
			fs->vec[0] += *(float*) (st + 0x14);
			fs->vec[1] += *(float*) (st + 0x18);
			fs->vec[2] += *(float*) (st + 0x1c);
			d3_SetNodePosition(o, fs->vec);
			if (*(int*) (o + 0x218) < 5) {
				f = d3_EvalHermiteSpline(
					*(float*) (sfr2 + prev * 0x58 + 0x14),
					*(float*) (sfr2 + cur * 0x58 + 0x14),
					*(float*) (sfr2 + prev * 0x58 + 0x40),
					*(float*) (sfr2 + prev * 0x58 + 0x4c),
					t14
				);
				fs->vec[0] = f;
				f = d3_EvalHermiteSpline(
					*(float*) (sfr2 + prev * 0x58 + 0x18),
					*(float*) (sfr2 + cur * 0x58 + 0x18),
					*(float*) (sfr2 + prev * 0x58 + 0x44),
					*(float*) (sfr2 + prev * 0x58 + 0x50),
					t14
				);
				fs->vec[1] = f;
				f = d3_EvalHermiteSpline(
					*(float*) (sfr2 + prev * 0x58 + 0x1c),
					*(float*) (sfr2 + cur * 0x58 + 0x1c),
					*(float*) (sfr2 + prev * 0x58 + 0x48),
					*(float*) (sfr2 + prev * 0x58 + 0x54),
					t14
				);
				fs->vec[2] = f;
				fs->vec[0] += *(float*) (st + 0x20);
				fs->vec[1] += *(float*) (st + 0x24);
				fs->vec[2] += *(float*) (st + 0x28);
				d3_SetObjectRotation(o, fs->vec);
			}
		}
	}
	else {
		prev = *(int*) (st + 4);
		cur = *(int*) (st + 8);
		fs->vec[0] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 4) * 0x58 + 4) * fs->f18;
		fs->vec[1] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 4) * 0x58 + 8) * fs->f18;
		fs->vec[2] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 4) * 0x58 + 0xc) * fs->f18;
		fs->vec[0] += *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 4) * fs->f14;
		fs->vec[1] += *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 8) * fs->f14;
		fs->vec[2] += *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0xc) * fs->f14;
		if (CompareVector3WithinTolerance(fs->vec, (float*) d3_ZeroVec4, 0.0f) == 0) {
			fs->vec[0] += *(float*) (st + 0x14);
			fs->vec[1] += *(float*) (st + 0x18);
			fs->vec[2] += *(float*) (st + 0x1c);
			d3_SetNodePosition(o, fs->vec);
		}
		if (*(int*) (o + 0x218) < 5) {
			fs->vec[0] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 4) * 0x58 + 0x14) * fs->f18;
			fs->vec[1] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 4) * 0x58 + 0x18) * fs->f18;
			fs->vec[2] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 4) * 0x58 + 0x1c) * fs->f18;
			fs->vec[0] += *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0x14) * fs->f14;
			fs->vec[1] += *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0x18) * fs->f14;
			fs->vec[2] += *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0x1c) * fs->f14;
			fs->vec[0] += *(float*) (st + 0x20);
			fs->vec[1] += *(float*) (st + 0x24);
			fs->vec[2] += *(float*) (st + 0x28);
			d3_SetObjectRotation(o, fs->vec);
		}
	}

	flags = *(unsigned char*) (st + 0x2d);
	fs->sb = 0;
	if ((flags & 4) && (flags & 0x10) && !(flags & 1) && !(*(unsigned char*) (st + 0x34) & 0x20)) {
		cur = *(int*) (st);
		if (*(int*) (st + 4) < cur - 1) {
			*(unsigned char*) (st + 0x34) |= 0x20;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x38) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x34) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x30) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x80) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x7c) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x78) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x18) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x14) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x10) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x64) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x60) = boff2;
			*(int*) ((char*) ((WalkRec*) (*(char**) (st + 0x40)) + *(int*) (st)) - 0x5c) = boff2;
		}
	}

	flags = *(unsigned char*) (st + 0x34);
	bit2 = (flags >> 1) & 1;
	f = (float) bit2 * *(float*) (st + 0x38) * (float) delta + *(float*) (st + 0x3c);
	if (*(unsigned char*) (st + 0x2d) & 2) {
		*(int*) (st + 0xc) -= (int) f;
	}
	else {
		*(int*) (st + 0xc) += (int) f;
	}
	*(float*) (st + 0x3c) = f - (float) (int) f;

	sfr2 = *(char**) (st + 0x40);
	flags = *(unsigned char*) (st + 0x2d);
adv2:
	if (flags & 2) {
		if (*(int*) (st + 0xc) >= boff2) {
			goto chk2;
		}
		if (*(int*) (st + 8) > 0) {
			goto back2;
		}
		if (flags & 0x10) {
			*(int*) (st + 4) = 0;
			*(int*) (st + 0xc) = 0;
			fs->sb = 1;
			goto cl2;
		}
		if (flags & 1) {
			*(int*) (st + 0xc) = -*(int*) (st + 0xc);
			*(unsigned char*) (st + 0x34) &= ~0x10;
			flags &= ~2;
			*(unsigned char*) (st + 0x2d) = flags;
			*(int*) (st + 4) = 0;
			goto dec2c;
		}
		prev = cnt2 - 1;
		*(int*) (st + 4) = prev;
		*(int*) (st + 0xc) = *(int*) (st + 0xc) + *(int*) (sfr2 + prev * 0x58);
		*(unsigned char*) (st + 0x34) &= ~0x10;
		goto dec2c;
	back2:
		prev = *(int*) (st + 4) - 1;
		if (prev == 0 && (flags & 0x10)) {
			fs->sb = 1;
			*(int*) (st + 4) = 0;
			*(int*) (st + 0xc) = 0;
			goto cl2;
		}
		*(unsigned char*) (st + 0x34) &= ~0x10;
		*(int*) (st + 0xc) = *(int*) (st + 0xc) + *(int*) (sfr2 + *(int*) (st + 8) * 0x58);
		*(int*) (st + 4) = prev;
		goto cl2;
	dec2c:
		if ((unsigned char) *(unsigned char*) (st + 0x2c) > 0) {
			*(unsigned char*) (st + 0x2c) = (*(unsigned char*) (st + 0x2c) - 1);
			if (*(unsigned char*) (st + 0x2c) == 1) {
				*(unsigned char*) (st + 0x2d) = flags | 0x10;
			}
		}
	cl2:
		*(int*) (st + 8) = d3_StepAnimFrame(*(ClampBlk*) (st + 0x2c), *(int*) (st + 4), boff2, cnt2 - 1, cnt2);
		goto place2;
	}

	cur = *(int*) (st + 4);
	nd = sfr2 + cur * 0x58;
	prev = *(int*) (st + 0xc);
	if (prev < *(int*) nd) {
		goto chk2;
	}
	if (cur + 1 < cnt2 - 1) {
		goto fwd2;
	}
	if (!(flags & 1)) {
		goto fwd2;
	}
	*(unsigned char*) (st + 0x2d) = (flags | 2);
	*(int*) (st + 4) = *(int*) (st + 8);
	*(int*) (st + 0xc) = *(int*) nd - ((*(unsigned char*) (st + 0x34) >> 1) & 1) - 1;
	goto cl2b;
fwd2:
	if (cur < cnt2 - 1) {
		if (!(cur + 1 < cnt2 - 1)) {
			if (!(flags & 0x10)) {
				goto prune;
			}
			if (!(flags & 1)) {
				goto reset;
			}
		}
	prune:
		if ((*(unsigned char*) (st + 0x34) & 0x10) && !(flags & 0x11) && (flags & 4)) {
			d3_ComputeSplineTangents(sfr2 + (*(int*) (st) -1) * 0x58, sfr2, sfr2 + 0x58);
			*(unsigned char*) (st + 0x34) &= ~0x10;
		}
		prev = *(int*) (st + 4);
		*(int*) (st + 0xc) = *(int*) (st + 0xc) - *(int*) (sfr2 + prev * 0x58);
		*(int*) (st + 4) = prev + 1;
		goto cl2b;
	}

reset:
	if (flags & 0x10) {
		if (flags & 1) {
			*(unsigned char*) (st + 0x2d) = (flags | 2);
			*(int*) (st + 4) = *(int*) (st + 8);
			*(int*) (st + 0xc) = *(int*) (sfr2 + cur * 0x58) - ((*(unsigned char*) (st + 0x34) >> 1) & 1) - 1;
			goto cl2b;
		}
		*(int*) (st) = *(int*) (st) -1;
		fs->sb = 1;
		*(int*) (st + 4) = *(int*) (st);
		*(int*) (st + 0xc) = *(int*) (sfr2 + *(int*) (st + 4) * 0x58) - 1;
		goto cl2b;
	}
	if (flags & 1) {
		*(unsigned char*) (st + 0x2d) = (flags | 2);
		*(int*) (st + 4) = *(int*) (st + 8);
		*(int*) (st + 0xc) = *(int*) nd - ((*(unsigned char*) (st + 0x34) >> 1) & 1) - 1;
		goto cl2b;
	}
	*(int*) (st + 0xc) = prev - *(int*) nd;
	*(int*) (st + 4) = 0;
	if ((unsigned char) *(unsigned char*) (st + 0x2c) > 0) {
		*(unsigned char*) (st + 0x2c) = (*(unsigned char*) (st + 0x2c) - 1);
		if (*(unsigned char*) (st + 0x2c) == 1) {
			*(unsigned char*) (st + 0x2d) |= 0x10;
		}
	}

cl2b:
	*(int*) (st + 8) = d3_StepAnimFrame(*(ClampBlk*) (st + 0x2c), *(int*) (st + 4), 0, cnt2 - 1, cnt2);
	goto place2;

place2:
	if (fs->sb) {
		fs->vec[0] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 4) + *(float*) (st + 0x14);
		fs->vec[1] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 8) + *(float*) (st + 0x18);
		fs->vec[2] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0xc) + *(float*) (st + 0x1c);
		d3_SetNodePosition(o, fs->vec);
		fs->vec[0] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0x14) + *(float*) (st + 0x20);
		fs->vec[1] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0x18) + *(float*) (st + 0x24);
		fs->vec[2] = *(float*) (*(char**) (st + 0x40) + *(int*) (st + 8) * 0x58 + 0x1c) + *(float*) (st + 0x28);
		d3_SetObjectRotation(o, fs->vec);
		if (*(unsigned char*) (st + 0x2d) & 8) {
			*(unsigned char*) (st + 0x34) &= ~2;
			*(unsigned char*) (st + 0x2d) |= 0x20;
			return 1;
		}
		d3_FreeObjectAnimation(o);
		return 1;
	}

chk2:
	if (*(int*) (st + 0xc) < boff2) {
		flags = *(unsigned char*) (st + 0x2d);
		goto adv2;
	}
	prev = *(int*) (st + 4);
	if (*(int*) (st + 0xc) >= *(int*) (sfr2 + prev * 0x58)) {
		if (!(*(unsigned char*) (st + 0x2d) & 2)) {
			flags = *(unsigned char*) (st + 0x2d);
			goto adv2;
		}
	}
	prev = *(int*) (st + 8);
	if (*(int*) (st + 0xc) >= *(int*) (sfr2 + prev * 0x58)) {
		return 1;
	}
	if (*(unsigned char*) (st + 0x2d) & 2) {
		flags = *(unsigned char*) (st + 0x2d);
		goto adv2;
	}
	return 1;
}
