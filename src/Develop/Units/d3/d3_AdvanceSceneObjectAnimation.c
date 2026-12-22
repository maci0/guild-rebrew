#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_gold_cache_views.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
extern void d3_EvaluateAnimationPosition(char*, char*, int, int, float*);
extern float d3_ZeroVec4[4];

int d3_StepAnimFrame(D3_ANIMATION_OPTIONS flags, int v, int lo, int hi, int max);
void d3_InvalidateSubTreeFlags(char*, int);
void d3_SetNodePosition(char*, float*);
void d3_SetObjectRotation(char*, float*);
void d3_EvalAnimSlotPosition(char*, char*, int, int, float*);
void d3_TransformDirection(char*, float*, float*);
void d3_ComputeSplineTangents(void*, void*, void*);
void d3_FreeObjectAnimation(char*);

#define d3_EvalAnimSlotPosition ((void (*)(char*, char*, int, int, float*)) d3_EvaluateAnimationPosition)

#define SI(p) (*(int*) (p))
#define SF(p) (*(float*) (p))
#define SB(p) (*(unsigned char*) (p))
#define SP(p) (*(char**) (p))
#define QI(p, n) (*(int*) ((char*) (p) + (n)))
#define WR(e) ((sfr) + (e) * 0x58)
#define BF(e) ((frames) + (e) * 0xc0)

extern void d3_EvaluateAnimationPosition(char*, char*, int, int, float*);
/* Inferred Gold scene callback; clocks, animation poses and expiry updates. */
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
	float negative[3], tangent[3], vector[3], sampled[3];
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
				if (*(unsigned int*) (slot + 0x3c) < now - *(unsigned int*) (o + 0x44)) {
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
				d3_InvalidateSubTreeFlags(o, 1);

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
									SB(slot + 0x6d) |= 0x10;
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
						SB(slot + 0x6d) = (flags | 2);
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
						if (!(f74 & 0x40)) {
							f74 |= 0x40;
							SB(slot + 0x74) = f74;
							SI(slot + 0x20) = QI(SP(slot + 0x30), 0x4c);
							SI(slot + 0x24) = QI(SP(slot + 0x30), 0x50);
							SI(slot + 0x28) = QI(SP(slot + 0x30), 0x54);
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
						tangent[0] = SF(BF(SI(slot + 0x14)) + SI(slot + 0x1c) * 0x18 + 0x54) - vector[0];
						tangent[1] = SF(BF(SI(slot + 0x14)) + SI(slot + 0x1c) * 0x18 + 0x58) - vector[1];
						tangent[2] = SF(BF(SI(slot + 0x14)) + SI(slot + 0x1c) * 0x18 + 0x5c) - vector[2];
						d3_TransformDirection(o, tangent, vector);
						nd = SP(slot + 0x30);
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
						d3_RemoveObjectAnimation(ext + boff + 0xf4, owner);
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
	if (!flags) {
		cur = SI(st + 4);
		fractionCurrent = (float) SI(st + 0xc) / (float) QI(WR(cur), 0);
		fractionNext = 1.0f - fractionCurrent;
	}
	else {
		cur = SI(st + 8);
		fractionNext = (float) SI(st + 0xc) / (float) QI(WR(cur), 0);
		fractionCurrent = 1.0f - fractionNext;
	}

	if (SB(st + 0x2d) & 4) {
		if (flags) {
			prev = SI(st + 4);
			cur = SI(st + 8);
			negative[0] = -SF(WR(cur) + 0x20);
			negative[1] = -SF(WR(cur) + 0x24);
			negative[2] = -SF(WR(cur) + 0x28);
			tangent[0] = -SF(WR(cur) + 0x30);
			tangent[1] = -SF(WR(cur) + 0x34);
			tangent[2] = -SF(WR(cur) + 0x38);
			vector[0] = d3_EvalHermiteSpline(
				SF(sfr + prev * 0x58 + 4),
				SF(sfr + cur * 0x58 + 4),
				tangent[0],
				negative[0],
				fractionCurrent
			);
			vector[1] = d3_EvalHermiteSpline(
				SF(sfr + prev * 0x58 + 8),
				SF(sfr + cur * 0x58 + 8),
				tangent[1],
				negative[1],
				fractionCurrent
			);
			vector[2] =
				d3_EvalHermiteSpline(SF(WR(prev) + 0xc), SF(WR(cur) + 0xc), tangent[2], negative[2], fractionCurrent);
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
			if (SI(o + 0x218) < 5) {
				negative[0] = -SF(WR(cur) + 0x40);
				negative[1] = -SF(WR(cur) + 0x44);
				negative[2] = -SF(WR(cur) + 0x48);
				tangent[0] = -SF(WR(cur) + 0x4c);
				tangent[1] = -SF(WR(cur) + 0x50);
				tangent[2] = -SF(WR(cur) + 0x54);
				vector[0] = d3_EvalHermiteSpline(
					SF(WR(prev) + 0x14),
					SF(WR(cur) + 0x14),
					tangent[0],
					negative[0],
					fractionCurrent
				);
				vector[1] = d3_EvalHermiteSpline(
					SF(WR(prev) + 0x18),
					SF(WR(cur) + 0x18),
					tangent[1],
					negative[1],
					fractionCurrent
				);
				vector[2] = d3_EvalHermiteSpline(
					SF(WR(prev) + 0x1c),
					SF(WR(cur) + 0x1c),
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
			prev = SI(st + 4);
			cur = SI(st + 8);
			vector[0] = d3_EvalHermiteSpline(
				SF(sfr + cur * 0x58 + 4),
				SF(sfr + prev * 0x58 + 4),
				SF(WR(prev) + 0x30),
				SF(WR(prev) + 0x20),
				fractionNext
			);
			vector[1] = d3_EvalHermiteSpline(
				SF(sfr + cur * 0x58 + 8),
				SF(sfr + prev * 0x58 + 8),
				SF(WR(prev) + 0x34),
				SF(WR(prev) + 0x24),
				fractionNext
			);
			vector[2] = d3_EvalHermiteSpline(
				SF(WR(cur) + 0xc),
				SF(WR(prev) + 0xc),
				SF(WR(prev) + 0x38),
				SF(WR(prev) + 0x28),
				fractionNext
			);
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
			if (SI(o + 0x218) < 5) {
				vector[0] = d3_EvalHermiteSpline(
					SF(WR(cur) + 0x14),
					SF(WR(prev) + 0x14),
					SF(WR(prev) + 0x4c),
					SF(WR(prev) + 0x40),
					fractionNext
				);
				vector[1] = d3_EvalHermiteSpline(
					SF(WR(cur) + 0x18),
					SF(WR(prev) + 0x18),
					SF(WR(prev) + 0x50),
					SF(WR(prev) + 0x44),
					fractionNext
				);
				vector[2] = d3_EvalHermiteSpline(
					SF(WR(cur) + 0x1c),
					SF(WR(prev) + 0x1c),
					SF(WR(prev) + 0x54),
					SF(WR(prev) + 0x48),
					fractionNext
				);
				vector[0] += SF(st + 0x20);
				vector[1] += SF(st + 0x24);
				vector[2] += SF(st + 0x28);
				d3_SetObjectRotation(o, vector);
			}
		}
	}
	else {
		prev = SI(st + 4);
		cur = SI(st + 8);
		vector[0] = SF(sfr + prev * 0x58 + 4) * fractionNext + SF(sfr + cur * 0x58 + 4) * fractionCurrent;
		vector[1] = SF(sfr + prev * 0x58 + 8) * fractionNext + SF(sfr + cur * 0x58 + 8) * fractionCurrent;
		vector[2] = SF(WR(prev) + 0xc) * fractionNext + SF(WR(cur) + 0xc) * fractionCurrent;
		if (CompareVector3WithinTolerance(vector, d3_ZeroVec4, 0.0f) == 0) {
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
		}
		if (SI(o + 0x218) < 5) {
			vector[0] = SF(WR(prev) + 0x14) * fractionNext + SF(WR(cur) + 0x14) * fractionCurrent + SF(st + 0x20);
			vector[1] = SF(WR(prev) + 0x18) * fractionNext + SF(WR(cur) + 0x18) * fractionCurrent + SF(st + 0x24);
			vector[2] = SF(WR(prev) + 0x1c) * fractionNext + SF(WR(cur) + 0x1c) * fractionCurrent + SF(st + 0x28);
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
			sfr = SP(st + 0x40) + cur * 0x58;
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

	sfr = SP(st + 0x40);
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
		SI(st + 0xc) = SI(st + 0xc) + QI(WR(prev), 0);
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
		SI(st + 0xc) = SI(st + 0xc) + QI(sfr + SI(st + 8) * 0x58, 0);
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
	if (off < QI(WR(cur), 0)) {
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
	SI(st + 0xc) = QI(WR(cur), 0) - ((SB(st + 0x34) >> 1) & 1) - 1;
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
			d3_ComputeSplineTangents(sfr + (SI(st) - 1) * 0x58, sfr, sfr + 0x58);
			SB(st + 0x34) &= ~0x10;
		}
		SI(st + 0xc) = SI(st + 0xc) - QI(sfr + SI(st + 4) * 0x58, 0);
		SI(st + 4) = SI(st + 4) + 1;
		goto cl2b;
	}

reset:
	if (flags & 0x10) {
		if (flags & 1) {
			goto reverse2;
		}
		SI(st) = SI(st) - 1;
		completed = 1;
		SI(st + 4) = SI(st);
		SI(st + 0xc) = QI(sfr + SI(st + 4) * 0x58, 0) - 1;
		goto cl2b;
	}
	if (flags & 1) {
		goto reverse2;
	}
	SI(st + 0xc) = off - QI(WR(cur), 0);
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
		frames = sfr + SI(st + 8) * 0x58;
		vector[0] = SF(SP(st + 0x40) + SI(st + 8) * 0x58 + 4) + SF(st + 0x14);
		vector[1] = SF(SP(st + 0x40) + SI(st + 8) * 0x58 + 8) + SF(st + 0x18);
		vector[2] = SF(SP(st + 0x40) + SI(st + 8) * 0x58 + 0xc) + SF(st + 0x1c);
		d3_SetNodePosition(o, vector);
		vector[0] = SF(SP(st + 0x40) + SI(st + 8) * 0x58 + 0x14) + SF(st + 0x20);
		vector[1] = SF(SP(st + 0x40) + SI(st + 8) * 0x58 + 0x18) + SF(st + 0x24);
		vector[2] = SF(SP(st + 0x40) + SI(st + 8) * 0x58 + 0x1c) + SF(st + 0x28);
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
	if (QI(sfr + SI(st + 4) * 0x58, 0) <= SI(st + 0xc)) {
		if (!(SB(st + 0x2d) & 2)) {
			flags = SB(st + 0x2d);
			goto adv2;
		}
	}
	if (SI(st + 0xc) >= QI(sfr + SI(st + 8) * 0x58, 0)) {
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
		((void (*)(char*, char*)) 0x4535a0)(o, specialFrame);
	}
	return 1;
}
