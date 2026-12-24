/* The native callers 0x434970, 0x436A00 and 0x4339E0 keep live register state across
 * calls to 0x4321A0 (d3_StepAnimFrame), which MSVC 6 only emits when the
 * callee is defined in the same translation unit. The Gold scene callback
 * 0x432750 keeps edx across its call in the same way. The bodies live in this
 * file in ascending VA order. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_object.h"

void d3_CalculateAnimNormals(char* anim, char* mesh);
int d3_CreateObjectMesh(char* e);
void d3_UpdateObjectAnimPose(int obj);
void d3_InvalidateSubTreeFlags(int node, int clearBit);
void d3_FreeObjectAnimation(char* object);
void d3_BuildAnimSplineTangents(void* animation);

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

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_gold_cache_views.h"

#include <math.h>
extern void d3_EvaluateAnimationPosition(char*, char*, int, int, float*);

void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_TransformDirection(char*, float*, float*);
void d3_ComputeSplineTangents(void*, void*, void*);
void d3_UpdateAnimatedObjectLighting(char* object, char* morph_frame);

#define d3_EvalAnimSlotPosition ((void (*)(char*, char*, int, int, float*)) d3_EvaluateAnimationPosition)

#define SI(p) (*(int*) (p))
#define SF(p) (*(float*) (p))
#define SB(p) (*(unsigned char*) (p))
#define SP(p) (*(char**) (p))
#define QI(p, n) (*(int*) ((char*) (p) + (n)))
#define WR(e) ((sfr) + (e) * 0x58)
/* Key frame e of the walk state, and the one whose index is stored at offset n. */
#define KEY(e) (SP(st + 0x40) + (e) * 0x58)
#define KEY_AT(n) KEY(SI(st + (n)))
#define BF(e) ((frames) + (e) * 0xc0)

/* Inferred Gold scene callback; clocks, animation poses and expiry updates. */
/* ADDRESS: GOLD 0x00432750 */
/* ADDRESS: GOLDDE 0x00432750 */
char d3_UpdateSceneObjectAnimCallback(char* o, void* ctx)
{
	char* slot;
	char* owner;
	char* st;
	unsigned char flags;
	int cur;
	int prev;
	char* nd;
	float f;
	unsigned int now;
	int delta, i, j, boff, hi, lo, max, bit, off, r, cnt, saved;
	unsigned char n;
	char *ext, *frames, *sfr, *bld;
	float t;
	signed char completed;
	float fractionCurrent, fractionNext;
	float negative[4], tangent[4], vector[4], sampled[6];
	unsigned char buildingExpired, walkExpired, detached;
	unsigned char signBit;
	char *specialFrame, *selected;
	unsigned char f74;
	int zero;

	now = (unsigned int) ctx & 0x7fffffff;
	signBit = ((unsigned int) ctx >> 31) & 1;
	prev = SI(o + 0x40);
	delta = (int) now - prev;
	SI(o + 0x40) = now;
	if (delta == 0) {
		return 1;
	}
	buildingExpired = 0;
	walkExpired = 0;
	specialFrame = 0;
	ext = SP(o + 0x1ec);
	if (ext != 0) {
		if (!signBit && SI(o + 0x1cc) != 0 && !(SB(ext + 0x96d) & 0x40) && SI(o + 0x218) == 4) {
			d3_UpdateAnimatedTextures(o, now);
		}
		i = 0;
		ext = SP(o + 0x1ec);
		n = (unsigned char) SB(ext + 0x96c);
		if (n > 0) {
			boff = 0;
		bldloop:
			bld = ext + boff;
			if (SB(bld + 0x288) != 0) {
				j = 0;
			slotloop:
				slot = SP(o + 0x1ec) + boff + 0x110 + j;
				owner = SP(slot + 0x68);
				if (owner == 0 || (SB(slot + 0x74) & 2) == 0) {
					goto slotnext;
				}
				if (now - *(unsigned int*) (o + 0x44) > *(unsigned int*) (slot + 0x3c)) {
					buildingExpired = 1;
				}
				flags = SB(slot + 0x6d);
				lo = ((D3_ANIM*) owner)->first_frame;
				zero = 0;
				if (flags & 0x10) {
					hi = ((D3_ANIM*) owner)->frame_count - 1;
					if (SB(owner + 0x169) == 0) {
						SI(slot + 0xc) = zero;
					}
				}
				else {
					hi = ((D3_ANIM*) owner)->last_frame;
				}
				max = ((D3_ANIM*) owner)->frame_count;
				SB(slot + 0x6d) = (flags & ~0x20);
				((D3_ANIM*) owner)->last_used_tick = (*(int*) GOLD_D3_TICK_ADDRESS);
				d3_InvalidateSubTreeFlags((int) o, 1);

				/* interval to clock fraction */
				cur = SI(slot + 0x34);
				prev = SI(slot + 0x38);
				completed = 0;
				if (cur != prev) {
					if ((unsigned int) prev <= now) {
						f = SF(slot + 0x48);
						SI(slot + 0x38) = zero;
						SI(slot + 0x34) = zero;
						SF(slot + 0x40) = f;
						if (f == 0.0) {
							completed = 1;
						}
					}
					else {
						SF(slot + 0x40) = SF(slot + 0x44) + (SF(slot + 0x48) - SF(slot + 0x44)) *
																((float) (unsigned int) ((int) now - cur) /
																 (float) (unsigned int) (prev - cur));
					}
				}

				/* clock carry */
				f74 = SB(slot + 0x74);
				saved = delta;
				bit = (f74 >> 1) & 1;
				flags = SB(slot + 0x6d);
				f = (float) bit * SF(slot + 0x60) * (float) saved + SF(slot + 0x64);
				SF(slot + 0x64) = f;
				if (flags & 2) {
					SI(slot + 8) -= (int) f;
				}
				else {
					SI(slot + 8) += (int) f;
				}
				SF(slot + 0x64) = f - (float) (int) f;

				/* cursor step, retried until the cursor lands in range */
			adv:
				flags = SB(slot + 0x6d);
				off = SI(slot + 8);
				if (flags & 2) {
					if (off >= 0) {
						goto geom;
					}
					if (SI(slot + 4) <= lo) {
						f74 &= ~0x10;
						SB(slot + 0x74) = f74;
						if (flags & 1) {
							SI(slot + 8) = -off;
							SI(slot) = lo;
							flags &= ~2;
							SB(slot + 0x6d) = flags;
							SI(slot + 4) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (slot + 0x6c), lo, lo, hi, max);
							if ((unsigned char) SB(slot + 0x6c) > 0) {
								SB(slot + 0x6c) = (SB(slot + 0x6c) - 1);
								if (SB(slot + 0x6c) == 1) {
									SB(slot + 0x6d) = flags | 0x10;
								}
							}
							goto geom;
						}
						if ((unsigned char) SB(slot + 0x6c) > 0) {
							SB(slot + 0x6c) = (SB(slot + 0x6c) - 1);
							if (SB(slot + 0x6c) == 1) {
								SB(slot + 0x6d) = flags | 0x10;
							}
						}
						SI(slot) = hi;
						frames = ((D3_ANIM*) owner)->frame_data;
						SI(slot + 8) = QI(BF(hi), 4) + off;
						goto clamp1;
					}
					SI(slot) = SI(slot) - 1;
					SI(slot + 4) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (slot + 0x6c), SI(slot), lo, hi, max);
					frames = ((D3_ANIM*) owner)->frame_data;
					SI(slot + 8) = QI(frames + SI(slot + 4) * 0xc0, 4) + off;
					goto geom;
				}

				/* forward step */
				cur = SI(slot);
				frames = ((D3_ANIM*) owner)->frame_data;
				if (SI(slot + 8) < QI(BF(cur), 4)) {
					goto geom;
				}
				prev = cur + 1;
				if (hi > prev) {
					goto fwdadv;
				}
				if (1) {
					if (flags & 0x10) {
						completed = 1;
						saved = hi;
						SI(slot + 8) = QI(BF(cur), 4) - 1;
					}
					else if (flags & 1) {
						flags |= 2;
						SB(slot + 0x6d) = flags;
						off = QI(BF(cur), 4) - ((f74 >> 1) & 1) - 1;
						SI(slot) = SI(slot + 4);
						SI(slot + 8) = off;
						if ((unsigned char) SB(slot + 0x6c) > 0) {
							SB(slot + 0x6c) = (SB(slot + 0x6c) - 1);
							if (SB(slot + 0x6c) == 1) {
								SB(slot + 0x6d) = flags | 0x10;
							}
						}
					}
					else {
						f74 &= ~0x10;
						SB(slot + 0x74) = f74;
						if ((unsigned char) SB(slot + 0x6c) > 0) {
							SB(slot + 0x6c) = (SB(slot + 0x6c) - 1);
							if (SB(slot + 0x6c) == 1) {
								SB(slot + 0x6d) = flags | 0x10;
							}
						}
						SI(slot + 8) -= QI(BF(cur), 4);
						SI(slot) = lo;
						if (SB(owner + 0x169) == 0) {
							d3_ApplyAnimDelta(o, slot, SI(slot + 0xc), hi, (SI(slot + 0x70) << 30) >> 30);
						}
					}
				}
				else {
					goto fwdadv;
				}
				goto clamp1;
			fwdadv:
				SI(slot + 8) -= QI(BF(cur), 4);
				SI(slot) = prev;
			clamp1:
				SI(slot + 4) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (slot + 0x6c), SI(slot), lo, hi, max);

			geom:
				f74 = SB(slot + 0x74);
				if (f74 & 4) {
					frames = ((D3_ANIM*) owner)->frame_data;
					cur = SI(slot);
					r = QI(BF(cur), 4) / 2;
					if (SI(slot + 8) >= 0 && SI(slot + 8) < QI(BF(cur), 4)) {
						r = SI(slot + 8);
					}
					d3_EvaluateAnimationPosition(o, slot, cur, r, sampled);
					if (fabs(SF(slot + 0x4c) - sampled[0]) < SF(slot + 0x5c) &&
						fabs(SF(slot + 0x54) - sampled[2]) < SF(slot + 0x5c)) {
						SI(slot + 8) = r;
						SB(slot + 0x74) |= 8;
						completed = 1;
					}
				}
				if (completed) {
					goto post;
				}
				off = SI(slot + 8);
				if (off < 0) {
					goto adv;
				}
				frames = ((D3_ANIM*) owner)->frame_data;
				if (off >= QI(BF(SI(slot)), 4)) {
					if (!(SB(slot + 0x6d) & 2)) {
						goto adv;
					}
				}
				if (off < QI(BF(SI(slot + 4)), 4)) {
					goto post;
				}
				if (SB(slot + 0x6d) & 2) {
					goto adv;
				}

			post:
				if (SB(owner + 0x169) != 0) {
					d3_AccumulateAnimDelta(o, slot, SI(slot + 8), SI(slot), (SI(slot + 0x70) << 30) >> 30);
				}
				if (SI(slot + 0x14) != -1 && SI(slot + 0x18) != -1 && SI(slot + 0x1c) != -1 && SI(slot + 0x30) != 0 &&
					SI(slot) >= SI(slot + 0x14)) {
					nd = SP(slot + 0x30);
					cur = SI(slot);
					f74 = SB(slot + 0x74);
					if (cur >= SI(slot + 0x18)) {
						if (f74 & 0x40) {
							SB(slot + 0x74) = f74 & ~0x40;
							SI(slot + 0x30) = 0;
							SI(slot + 0x1c) = -1;
							SI(slot + 0x18) = -1;
							SI(slot + 0x14) = -1;
						}
					}
					else {
						float tangent[3];
						if (!(f74 & 0x40)) {
							f74 |= 0x40;
							SB(slot + 0x74) = f74;
							SI(slot + 0x20) = QI(nd, 0x4c);
							SI(slot + 0x24) = QI(nd, 0x50);
							SI(slot + 0x28) = QI(nd, 0x54);
						}
						frames = ((D3_ANIM*) owner)->frame_data;
						prev = SI(slot + 4);
						t = (float) SI(slot + 8) / (float) QI(BF(cur), 4);
						d3_LerpVec3(
							(float*) (BF(cur) + SI(slot + 0x1c) * 0x18 + 0x54),
							(float*) (BF(prev) + SI(slot + 0x1c) * 0x18 + 0x54),
							t,
							vector
						);
						frames = ((D3_ANIM*) owner)->frame_data;
						tangent[0] = SF(BF(SI(slot + 0x14)) + SI(slot + 0x1c) * 0x18 + 0x54) - vector[0];
						tangent[1] = SF(BF(SI(slot + 0x14)) + SI(slot + 0x1c) * 0x18 + 0x58) - vector[1];
						tangent[2] = SF(BF(SI(slot + 0x14)) + SI(slot + 0x1c) * 0x18 + 0x5c) - vector[2];
						d3_TransformDirection(o, tangent, vector);
						tangent[0] =
							SF(nd + 0x1ac) * vector[2] + SF(nd + 0x19c) * vector[1] + SF(nd + 0x18c) * vector[0];
						tangent[1] =
							SF(nd + 0x1b0) * vector[2] + SF(nd + 0x1a0) * vector[1] + SF(nd + 0x190) * vector[0];
						tangent[2] =
							SF(nd + 0x1b4) * vector[2] + SF(nd + 0x1a4) * vector[1] + SF(nd + 0x194) * vector[0];
						tangent[0] += SF(slot + 0x20);
						tangent[1] += SF(slot + 0x24);
						tangent[2] += SF(slot + 0x28);
						d3_SetNodePosition(nd, tangent);
					}
				}

				detached = 0;
				if (completed) {
					f74 = SB(slot + 0x74) & ~2;
					SB(slot + 0x74) = f74;
					if (!(SB(slot + 0x6d) & 8)) {
						if (SB(owner + 0x169) == 0) {
							d3_ApplyAnimDelta(o, slot, SI(slot + 0xc), saved, (SI(slot + 0x70) << 30) >> 30);
						}
						detached = 1;
						d3_RemoveObjectAnimation(SP(o + 0x1ec) + boff + 0xf4, owner);
					}
					else {
						SB(slot + 0x6d) |= 0x20;
					}
				}

				if (buildingExpired && !detached) {
					specialFrame = SP(SP(slot + 0x68) + 0x15c) + SI(slot) * 0xc0;
				}

			slotnext:
				j += 0x7c;
				if (0x174 > j) {
					goto slotloop;
				}
			}
			ext = SP(o + 0x1ec);
			boff += 0x198;
			i++;
			if (i < (unsigned char) SB(ext + 0x96c)) {
				goto bldloop;
			}
		}
	}

	/* half two: walk state */
	d3_UpdateObjectAnimPose((int) o);
	st = SP(o + 0x1d0);
	if (st == 0) {
		goto finish;
	}
	if (!(SB(st + 0x34) & 2)) {
		goto finish;
	}
	cnt = SI(st);
	hi = cnt - 1;
	sfr = SP(st + 0x40);
	flags = SB(st + 0x2d) & ~0x20;
	SB(st + 0x2d) = flags;
	flags >>= 1;
	flags &= 1;
	if (flags) {
		cur = SI(st + 8);
		fractionNext = (float) SI(st + 0xc) / (float) QI(WR(cur), 0);
		fractionCurrent = 1.0f - fractionNext;
	}
	else {
		cur = SI(st + 4);
		fractionCurrent = (float) SI(st + 0xc) / (float) QI(WR(cur), 0);
		fractionNext = 1.0f - fractionCurrent;
	}

	if (SB(st + 0x2d) & 4) {
		if (flags) {
			negative[0] = -SF(KEY_AT(8) + 0x20);
			negative[1] = -SF(KEY_AT(8) + 0x24);
			negative[2] = -SF(KEY_AT(8) + 0x28);
			tangent[0] = -SF(KEY_AT(8) + 0x30);
			tangent[1] = -SF(KEY_AT(8) + 0x34);
			tangent[2] = -SF(KEY_AT(8) + 0x38);
			vector[0] =
				d3_EvalHermiteSpline(SF(KEY_AT(4) + 4), SF(KEY_AT(8) + 4), tangent[0], negative[0], fractionCurrent);
			vector[1] =
				d3_EvalHermiteSpline(SF(KEY_AT(4) + 8), SF(KEY_AT(8) + 8), tangent[1], negative[1], fractionCurrent);
			vector[2] = d3_EvalHermiteSpline(
				SF(KEY_AT(4) + 0xc),
				SF(KEY_AT(8) + 0xc),
				tangent[2],
				negative[2],
				fractionCurrent
			);
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
			if (SI(o + 0x218) < 5) {
				negative[0] = -SF(KEY_AT(8) + 0x40);
				negative[1] = -SF(KEY_AT(8) + 0x44);
				negative[2] = -SF(KEY_AT(8) + 0x48);
				tangent[0] = -SF(KEY_AT(8) + 0x4c);
				tangent[1] = -SF(KEY_AT(8) + 0x50);
				tangent[2] = -SF(KEY_AT(8) + 0x54);
				vector[0] = d3_EvalHermiteSpline(
					SF(KEY_AT(4) + 0x14),
					SF(KEY_AT(8) + 0x14),
					tangent[0],
					negative[0],
					fractionCurrent
				);
				vector[1] = d3_EvalHermiteSpline(
					SF(KEY_AT(4) + 0x18),
					SF(KEY_AT(8) + 0x18),
					tangent[1],
					negative[1],
					fractionCurrent
				);
				vector[2] = d3_EvalHermiteSpline(
					SF(KEY_AT(4) + 0x1c),
					SF(KEY_AT(8) + 0x1c),
					tangent[2],
					negative[2],
					fractionCurrent
				);
				vector[0] += SF(st + 0x20);
				vector[1] += SF(st + 0x24);
				vector[2] += SF(st + 0x28);
				d3_SetObjectRotation(o, vector);
			}
		}
		else {
			vector[0] = d3_EvalHermiteSpline(
				SF(KEY_AT(4) + 4),
				SF(KEY_AT(8) + 4),
				SF(KEY_AT(4) + 0x20),
				SF(KEY_AT(4) + 0x30),
				fractionCurrent
			);
			vector[1] = d3_EvalHermiteSpline(
				SF(KEY_AT(4) + 8),
				SF(KEY_AT(8) + 8),
				SF(KEY_AT(4) + 0x24),
				SF(KEY_AT(4) + 0x34),
				fractionCurrent
			);
			vector[2] = d3_EvalHermiteSpline(
				SF(KEY_AT(4) + 0xc),
				SF(KEY_AT(8) + 0xc),
				SF(KEY_AT(4) + 0x28),
				SF(KEY_AT(4) + 0x38),
				fractionCurrent
			);
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
			if (SI(o + 0x218) < 5) {
				vector[0] = d3_EvalHermiteSpline(
					SF(KEY_AT(4) + 0x14),
					SF(KEY_AT(8) + 0x14),
					SF(KEY_AT(4) + 0x40),
					SF(KEY_AT(4) + 0x4c),
					fractionCurrent
				);
				vector[1] = d3_EvalHermiteSpline(
					SF(KEY_AT(4) + 0x18),
					SF(KEY_AT(8) + 0x18),
					SF(KEY_AT(4) + 0x44),
					SF(KEY_AT(4) + 0x50),
					fractionCurrent
				);
				vector[2] = d3_EvalHermiteSpline(
					SF(KEY_AT(4) + 0x1c),
					SF(KEY_AT(8) + 0x1c),
					SF(KEY_AT(4) + 0x48),
					SF(KEY_AT(4) + 0x54),
					fractionCurrent
				);
				vector[0] += SF(st + 0x20);
				vector[1] += SF(st + 0x24);
				vector[2] += SF(st + 0x28);
				d3_SetObjectRotation(o, vector);
			}
		}
	}
	else {
		vector[0] = SF(KEY_AT(4) + 4) * fractionNext + SF(KEY_AT(8) + 4) * fractionCurrent;
		vector[1] = SF(KEY_AT(4) + 8) * fractionNext + SF(KEY_AT(8) + 8) * fractionCurrent;
		vector[2] = SF(KEY_AT(4) + 0xc) * fractionNext + SF(KEY_AT(8) + 0xc) * fractionCurrent;
		if (CompareVector3WithinTolerance(vector, (float*) d3_ZeroVec4, 0.0f) == 0) {
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
		}
		if (SI(o + 0x218) < 5) {
			vector[0] = SF(KEY_AT(4) + 0x14) * fractionNext + SF(KEY_AT(8) + 0x14) * fractionCurrent + SF(st + 0x20);
			vector[1] = SF(KEY_AT(4) + 0x18) * fractionNext + SF(KEY_AT(8) + 0x18) * fractionCurrent + SF(st + 0x24);
			vector[2] = SF(KEY_AT(4) + 0x1c) * fractionNext + SF(KEY_AT(8) + 0x1c) * fractionCurrent + SF(st + 0x28);
			d3_SetObjectRotation(o, vector);
		}
	}

	/* drop the frame table of the segment that just ended */
	flags = SB(st + 0x2d);
	completed = 0;
	if ((flags & 4) && (flags & 0x10) && !(flags & 1) && !(SB(st + 0x34) & 0x20)) {
		cur = SI(st);
		if (SI(st + 4) < cur - 1) {
			SB(st + 0x34) |= 0x20;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x38) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x34) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x30) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x80) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x7c) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x78) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x18) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x14) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x10) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x64) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x60) = 0;
			SI(SP(st + 0x40) + SI(st) * 0x58 - 0x5c) = 0;
		}
	}

	if (now - *(unsigned int*) (o + 0x44) > *(unsigned int*) (st + 0x10)) {
		walkExpired = 1;
	}

	/* walk clock carry */
	flags = SB(st + 0x34);
	saved = delta;
	bit = (flags >> 1) & 1;
	n = SB(st + 0x2d);
	f = (float) bit * SF(st + 0x38) * (float) saved + SF(st + 0x3c);
	SF(st + 0x3c) = f;
	if (n & 2) {
		SI(st + 0xc) -= (int) f;
	}
	else {
		SI(st + 0xc) += (int) f;
	}
	SF(st + 0x3c) = f - (float) (int) f;

	flags = SB(st + 0x2d);
adv2:
	if (flags & 2) {
		if (SI(st + 0xc) >= 0) {
			goto chk2;
		}
		if (SI(st + 8) > 0) {
			goto back2;
		}
		if (flags & 0x10) {
			SI(st + 4) = 0;
			SI(st + 0xc) = 0;
			completed = 1;
			goto cl2;
		}
		if (flags & 1) {
			SI(st + 0xc) = -SI(st + 0xc);
			SB(st + 0x34) &= ~0x10;
			flags &= ~2;
			SB(st + 0x2d) = flags;
			SI(st + 4) = 0;
			goto dec2c;
		}
		prev = cnt - 1;
		SI(st + 4) = prev;
		SI(st + 0xc) = SI(st + 0xc) + QI(KEY(prev), 0);
		SB(st + 0x34) &= ~0x10;
		goto dec2c;
	back2:
		prev = SI(st + 4) - 1;
		if (prev == 0 && (flags & 0x10)) {
			completed = 1;
			SI(st + 4) = 0;
			SI(st + 0xc) = 0;
			goto cl2;
		}
		SB(st + 0x34) &= ~0x10;
		SI(st + 0xc) = SI(st + 0xc) + QI(KEY_AT(8), 0);
		SI(st + 4) = prev;
		goto cl2;
	dec2c:
		if ((unsigned char) SB(st + 0x2c) > 0) {
			SB(st + 0x2c) = (SB(st + 0x2c) - 1);
			if (SB(st + 0x2c) == 1) {
				SB(st + 0x2d) = flags | 0x10;
			}
		}
	cl2:
		SI(st + 8) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (st + 0x2c), SI(st + 4), 0, cnt - 1, cnt);
		goto place2;
	}

	/* forward step */
	cur = SI(st + 4);
	off = SI(st + 0xc);
	if (off < QI(KEY(cur), 0)) {
		goto chk2;
	}
	prev = cur + 1;
	if (prev < hi) {
		goto fwd2;
	}
	if (!(flags & 1)) {
		goto fwd2;
	}
reverse2:
	SB(st + 0x2d) = (flags | 2);
	SI(st + 4) = SI(st + 8);
	SI(st + 0xc) = QI(KEY(cur), 0) - ((SB(st + 0x34) >> 1) & 1) - 1;
	goto cl2b;
fwd2:
	if (cur < hi) {
		if (!(prev < hi)) {
			if (!(flags & 0x10)) {
				goto prune;
			}
			if (!(flags & 1)) {
				goto reset;
			}
		}
	prune:
		if ((SB(st + 0x34) & 0x10) && !(flags & 0x11) && (flags & 4)) {
			d3_ComputeSplineTangents(KEY(SI(st) - 1), KEY(0), KEY(1));
			SB(st + 0x34) &= ~0x10;
		}
		SI(st + 0xc) = SI(st + 0xc) - QI(KEY_AT(4), 0);
		SI(st + 4) = SI(st + 4) + 1;
		goto cl2b;
	}

reset:
	if (flags & 0x10) {
		if (flags & 1) {
			goto reverse2;
		}
		completed = 1;
		SI(st + 4) = SI(st) - 1;
		SI(st + 0xc) = QI(KEY_AT(4), 0) - 1;
		goto cl2b;
	}
	if (flags & 1) {
		goto reverse2;
	}
	SI(st + 0xc) = off - QI(KEY(cur), 0);
	SI(st + 4) = 0;
	if ((unsigned char) SB(st + 0x2c) > 0) {
		SB(st + 0x2c) = (SB(st + 0x2c) - 1);
		if (SB(st + 0x2c) == 1) {
			SB(st + 0x2d) = flags | 0x10;
		}
	}

cl2b:
	SI(st + 8) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (st + 0x2c), SI(st + 4), 0, hi, cnt);
	goto place2;

place2:
	if (completed) {
		vector[0] = SF(KEY_AT(8) + 4) + SF(st + 0x14);
		vector[1] = SF(KEY_AT(8) + 8) + SF(st + 0x18);
		vector[2] = SF(KEY_AT(8) + 0xc) + SF(st + 0x1c);
		d3_SetNodePosition(o, vector);
		vector[0] = SF(KEY_AT(8) + 0x14) + SF(st + 0x20);
		vector[1] = SF(KEY_AT(8) + 0x18) + SF(st + 0x24);
		vector[2] = SF(KEY_AT(8) + 0x1c) + SF(st + 0x28);
		d3_SetObjectRotation(o, vector);
		if (SB(st + 0x2d) & 8) {
			SB(st + 0x34) &= ~2;
			SB(st + 0x2d) |= 0x20;
			goto finish;
		}
		d3_FreeObjectAnimation(o);
		goto finish;
	}

chk2:
	if (SI(st + 0xc) < 0) {
		flags = SB(st + 0x2d);
		goto adv2;
	}
	if (SI(st + 0xc) >= QI(KEY_AT(4), 0)) {
		if (!(SB(st + 0x2d) & 2)) {
			flags = SB(st + 0x2d);
			goto adv2;
		}
	}
	if (SI(st + 0xc) >= QI(KEY_AT(8), 0)) {
		goto finish;
	}
	if (SB(st + 0x2d) & 2) {
		flags = SB(st + 0x2d);
		goto adv2;
	}
	goto finish;
finish:
	if ((walkExpired || buildingExpired) && !signBit && SI(o + 0x218) == 4 && SP(o + 0x1ec) != 0 &&
		SP(o + 0x1cc) != 0 && !(SB(SP(o + 0x1ec) + 0x96d) & 0x40)) {
		if (specialFrame != 0) {
			selected = d3_SelectBaseMorphSlot(SP(o + 0x1cc));
			if (selected != 0) {
				specialFrame = SP(SP(selected + 0x68) + 0x15c) + SI(selected) * 0xc0;
			}
		}
		d3_UpdateAnimatedObjectLighting(o, specialFrame);
	}
	return 1;
}
#endif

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
