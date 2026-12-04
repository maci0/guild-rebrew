#include <math.h>
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/d3/d3_object_animation.h"
extern float d3_ZeroVec4[4];

int __cdecl d3_StepAnimFrame(D3_ANIMATION_OPTIONS flags, int v, int lo, int hi, int max);
void __cdecl d3_InvalidateSubTreeFlags(char*, int);
void __cdecl d3_SetNodePosition(char*, float*);
void __cdecl d3_SetObjectRotation(char*, float*);
void __cdecl d3_ApplyAnimDelta(char*, char*, int, int, int);
void __cdecl d3_AccumulateAnimDelta(char*, char*, int, int, int);
void __cdecl d3_EvalAnimSlotPosition(char*, char*, int, int, float*);
void __cdecl d3_LerpVec3(float*, float*, float, float*);
void __cdecl d3_TransformDirection(char*, float*, float*);
float __cdecl d3_EvalHermiteSpline(float, float, float, float, float);
int __cdecl CompareVector3WithinTolerance(float*, float*, float);
void __cdecl d3_ComputeSplineTangents(void*, void*, void*);
void __cdecl d3_UpdateObjectTrackPose(int);
void __cdecl d3_FreeObjectAnimation(char*);
void __cdecl d3_RemoveObjectAnimation(char*, char*);
char __cdecl d3_UpdateAnimatedTextures(char*, unsigned int);


char* __cdecl d3_SelectBaseMorphSlot(char*);
#define d3_EvalAnimSlotPosition ((void (__cdecl *)(char*, char*, int, int, float*))0x432190)

#define SI(p) (*(int*) (p))
#define SF(p) (*(float*) (p))
#define SB(p) (*(unsigned char*) (p))
#define SP(p) (*(char**) (p))
#define QI(p, n) (*(int*) ((char*) (p) + (n)))
#define WR(e) ((sfr) + (e) * 0x58)
#define BF(e) ((frames) + (e) * 0xc0)


/* Inferred Gold scene callback; clocks, animation poses and expiry updates. */
char __cdecl d3_AdvanceSceneObjectAnimation(char* o, void* ctx)
{
	char* slot;
	char* owner;
	char* st;
	int flags;
	int cur;
	int prev;
	char* nd;
	float f;
	unsigned int now;
	int delta, i, j, boff, hi, lo, max, bit, off, r, cnt, n, saved;
	char *ext, *frames, *sfr, *bld;
	float g, t;
	signed char completed;
	float fractionCurrent, fractionNext;
	float negative[3], tangent[3], vector[3], sampled[3];
	int buildingExpired, walkExpired, detached;
	char *specialFrame, *selected;

	prev = SI(o + 0x40);
	now = (unsigned int) ctx & 0x7fffffff;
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
		if ((int) ctx >= 0 && SI(o + 0x1cc) != 0 &&
		    !(SB(ext + 0x96d) & 0x40) && SI(o + 0x218) == 4) {
			d3_UpdateAnimatedTextures(o, now);
		}
		n = (unsigned char) SB(ext + 0x96c);
		if (n != 0) {
			i = 0;
			boff = 0;
	bldloop:
			ext = SP(o + 0x1ec);
			bld = ext + boff;
			if (SB(bld + 0x288) != 0) {
				j = 0;
	slotloop:
				slot = bld + 0x110 + j;
				owner = SP(slot + 0x68);
				if (owner == 0 || !(SB(slot + 0x74) & 2)) {
					goto slotnext;
				}
				if (now - *(unsigned int*) (o + 0x44) > *(unsigned int*) (slot + 0x3c))
					buildingExpired = 1;
				flags = SB(slot + 0x6d);
				lo = ((D3_ANIM*) owner)->f_150;
				if (flags & 0x10) {
					hi = ((D3_ANIM*) owner)->f_148 - 1;
					if (SB(owner + 0x169) == 0) {
						SI(slot + 0xc) = 0;
					}
				} else {
					hi = ((D3_ANIM*) owner)->f_154;
				}
				max = ((D3_ANIM*) owner)->f_148;
				SB(slot + 0x6d) = (flags & ~0x20);
				((D3_ANIM*) owner)->f_158 = (*(int*) 0x63343c);
				d3_InvalidateSubTreeFlags(o, 1);

				/* interval to clock fraction */
				cur = SI(slot + 0x34);
				prev = SI(slot + 0x38);
				completed = 0;
				if (cur != prev) {
					if ((unsigned int) prev <= now) {
						f = SF(slot + 0x48);
						SI(slot + 0x38) = 0;
						SI(slot + 0x34) = 0;
						SF(slot + 0x40) = f;
						if (f == 0.0f) {
							completed = 1;
						}
					} else {
						SF(slot + 0x40) = SF(slot + 0x44) +
							(SF(slot + 0x48) - SF(slot + 0x44)) *
							((float) (unsigned int) ((int) now - cur) /
							 (float) (unsigned int) (prev - cur));
					}
				}

				/* clock carry */
				flags = SB(slot + 0x74);
				bit = (flags >> 1) & 1;
				f = (float) bit * SF(slot + 0x60) * (float) delta +
					SF(slot + 0x64);
				SF(slot + 0x64) = f;
				if (SB(slot + 0x6d) & 2) {
					SI(slot + 8) -= (int) f;
				} else {
					SI(slot + 8) += (int) f;
				}
				SF(slot + 0x64) = f - (float) (int) f;

				/* cursor step, retried until the cursor lands in range */
	adv:
				flags = SB(slot + 0x6d);
				if (flags & 2) {
					if (SI(slot + 8) >= 0) {
						goto geom;
					}
					if (SI(slot + 4) > lo) {
						SI(slot) = SI(slot) - 1;
						SI(slot + 4) = d3_StepAnimFrame(
							*(D3_ANIMATION_OPTIONS*) (slot + 0x6c),
							SI(slot), lo, hi, max);
						frames = ((D3_ANIM*) owner)->f_15c.p;
						SI(slot + 8) = QI(frames +
							SI(slot + 4) * 0xc0, 4) + SI(slot + 8);
						goto geom;
					}
					SB(slot + 0x74) &= ~0x10;
					if (flags & 1) {
						SI(slot + 8) = -SI(slot + 8);
						SI(slot) = lo;
						flags &= ~2;
						SB(slot + 0x6d) = flags;
						SI(slot + 4) = d3_StepAnimFrame(
							*(D3_ANIMATION_OPTIONS*) (slot + 0x6c),
							lo, lo, hi, max);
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
							SB(slot + 0x6d) |= 0x10;
						}
					}
					SI(slot) = hi;
					frames = ((D3_ANIM*) owner)->f_15c.p;
					SI(slot + 8) = QI(BF(hi), 4) + SI(slot + 8);
					goto clamp1;
				}

				/* forward step */
				frames = ((D3_ANIM*) owner)->f_15c.p;
				cur = SI(slot);
				if (SI(slot + 8) < QI(BF(cur), 4)) {
					goto geom;
				}
				prev = cur + 1;
				if (prev < hi) {
					SI(slot + 8) -= QI(BF(cur), 4);
					SI(slot) = prev;
				} else if (flags & 0x10) {
					SI(slot + 8) = QI(BF(cur), 4) - 1;
					saved = hi;
					completed = 1;
				} else if (flags & 1) {
					SB(slot + 0x6d) = (flags | 2);
					SI(slot) = SI(slot + 4);
					SI(slot + 8) = QI(BF(cur), 4) -
						((SB(slot + 0x74) >> 1) & 1) - 1;
					if ((unsigned char) SB(slot + 0x6c) > 0) {
						SB(slot + 0x6c) = (SB(slot + 0x6c) - 1);
						if (SB(slot + 0x6c) == 1) {
							SB(slot + 0x6d) |= 0x10;
						}
					}
				} else {
					SB(slot + 0x74) &= ~0x10;
					if ((unsigned char) SB(slot + 0x6c) > 0) {
						SB(slot + 0x6c) = (SB(slot + 0x6c) - 1);
						if (SB(slot + 0x6c) == 1) {
							SB(slot + 0x6d) |= 0x10;
						}
					}
					SI(slot + 8) -= QI(BF(cur), 4);
					SI(slot) = lo;
					if (SB(owner + 0x169) == 0) {
						d3_ApplyAnimDelta(o, slot, SI(slot + 0xc), hi,
							(SI(slot + 0x70) << 30) >> 30);
					}
				}
	clamp1:
				SI(slot + 4) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (slot + 0x6c),
					SI(slot), lo, hi, max);

	geom:
				if (SB(slot + 0x74) & 4) {
					frames = ((D3_ANIM*) owner)->f_15c.p;
					cur = SI(slot);
					r = QI(BF(cur), 4) / 2;
					if (SI(slot + 8) >= 0 &&
					    SI(slot + 8) < QI(BF(cur), 4)) {
						r = SI(slot + 8);
					}
					d3_EvalAnimSlotPosition(o, slot, cur, r, sampled);
					if (fabs(sampled[0] - SF(slot + 0x4c)) <
					    SF(slot + 0x5c) &&
					    fabs(sampled[2] - SF(slot + 0x54)) <
					    SF(slot + 0x5c)) {
						SB(slot + 0x74) |= 8;
						SI(slot + 8) = r;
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
				frames = ((D3_ANIM*) owner)->f_15c.p;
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
					d3_AccumulateAnimDelta(o, slot, SI(slot + 8), SI(slot),
						(SI(slot + 0x70) << 30) >> 30);
				}
				if (SI(slot + 0x14) != -1 && SI(slot + 0x18) != -1 &&
				    SI(slot + 0x1c) != -1 && SI(slot + 0x30) != 0 &&
				    SI(slot) >= SI(slot + 0x14)) {
					cur = SI(slot);
					if (cur >= SI(slot + 0x18)) {
						if (SB(slot + 0x74) & 0x40) {
							SB(slot + 0x74) &= ~0x40;
							SI(slot + 0x30) = 0;
							SI(slot + 0x1c) = -1;
							SI(slot + 0x18) = -1;
							SI(slot + 0x14) = -1;
						}
					} else {
						if (!(SB(slot + 0x74) & 0x40)) {
							SB(slot + 0x74) |= 0x40;
							SI(slot + 0x20) = QI(SP(slot + 0x30), 0x4c);
							SI(slot + 0x24) = QI(SP(slot + 0x30), 0x50);
							SI(slot + 0x28) = QI(SP(slot + 0x30), 0x54);
						}
						frames = ((D3_ANIM*) owner)->f_15c.p;
						prev = SI(slot + 4);
						t = (float) SI(slot + 8) /
							(float) QI(BF(cur), 4);
						d3_LerpVec3(
							(float*) (BF(cur) +
								SI(slot + 0x1c) * 0x18 + 0x54),
							(float*) (BF(prev) +
								SI(slot + 0x1c) * 0x18 + 0x54),
							t, vector);
						tangent[0] = SF(BF(SI(slot + 0x14)) +
							SI(slot + 0x1c) * 0x18 + 0x54) - vector[0];
						tangent[1] = SF(BF(SI(slot + 0x14)) +
							SI(slot + 0x1c) * 0x18 + 0x58) - vector[1];
						tangent[2] = SF(BF(SI(slot + 0x14)) +
							SI(slot + 0x1c) * 0x18 + 0x5c) - vector[2];
						d3_TransformDirection(o, tangent, vector);
						nd = SP(slot + 0x30);
						tangent[0] = vector[2] * SF(nd + 0x1ac) + vector[1] * SF(nd + 0x19c) + vector[0] * SF(nd + 0x18c);
						tangent[1] = vector[2] * SF(nd + 0x1b0) + vector[1] * SF(nd + 0x1a0) + vector[0] * SF(nd + 0x190);
						tangent[2] = vector[2] * SF(nd + 0x1b4) + vector[1] * SF(nd + 0x1a4) + vector[0] * SF(nd + 0x194) + SF(slot + 0x28);
						tangent[0] += SF(slot + 0x20);
						tangent[1] += SF(slot + 0x24);
						d3_SetNodePosition(nd, tangent);
					}
				}

				detached = 0;
				if (completed) {
					SB(slot + 0x74) &= ~2;
					if (!(SB(slot + 0x6d) & 8)) {
						if (SB(owner + 0x169) == 0) {
							d3_ApplyAnimDelta(o, slot, SI(slot + 0xc),
								saved,
								(SI(slot + 0x70) << 30) >> 30);
						}
						d3_RemoveObjectAnimation(ext + boff + 0xf4, owner);
						detached = 1;
					} else {
						SB(slot + 0x6d) |= 0x20;
					}
				}

				if (buildingExpired && !detached)
					specialFrame = SP(SP(slot + 0x68) + 0x15c) + SI(slot) * 0xc0;

	slotnext:
				j += 0x7c;
				if (j < 0x174) {
					goto slotloop;
				}
			}
			i++;
			boff += 0x198;
			if (i < (unsigned char) SB(SP(o + 0x1ec) + 0x96c)) {
				goto bldloop;
			}
		}
	}

	/* half two: walk state */
	d3_UpdateObjectTrackPose((int) o);
	st = SP(o + 0x1d0);
	if (st == 0) {
		goto finish;
	}
	if (!(((D3_OBJECT_ANIMATION*) st)->f_34 & 2)) {
		goto finish;
	}
	cnt = ((D3_OBJECT_ANIMATION*) st)->f_0;
	sfr = ((D3_OBJECT_ANIMATION*) st)->f_40.p;
	flags = ((D3_OBJECT_ANIMATION*) st)->f_2d;
	((D3_OBJECT_ANIMATION*) st)->f_2d = (flags & ~0x20);
	bit = ((flags & ~0x20) >> 1) & 1;
	if (!(bit)) {
		cur = ((D3_OBJECT_ANIMATION*) st)->f_4;
		fractionCurrent = (float) ((D3_OBJECT_ANIMATION*) st)->f_c / (float) QI(WR(cur), 0);
		fractionNext = 1.0f - fractionCurrent;
	} else {
		cur = ((D3_OBJECT_ANIMATION*) st)->f_8;
		fractionNext = (float) ((D3_OBJECT_ANIMATION*) st)->f_c / (float) QI(WR(cur), 0);
		fractionCurrent = 1.0f - fractionNext;
	}

	if (((D3_OBJECT_ANIMATION*) st)->f_2d & 4) {
		if (bit) {
			prev = ((D3_OBJECT_ANIMATION*) st)->f_4;
			cur = ((D3_OBJECT_ANIMATION*) st)->f_8;
			negative[0] = -SF(WR(cur) + 0x20);
			negative[1] = -SF(WR(cur) + 0x24);
			negative[2] = -SF(WR(cur) + 0x28);
			tangent[0] = -SF(WR(cur) + 0x30);
			tangent[1] = -SF(WR(cur) + 0x34);
			tangent[2] = -SF(WR(cur) + 0x38);
			vector[0] = d3_EvalHermiteSpline(SF(sfr + prev * 0x58 + 4),
				SF(sfr + cur * 0x58 + 4), tangent[0], negative[0], fractionCurrent);
			vector[1] = d3_EvalHermiteSpline(SF(sfr + prev * 0x58 + 8),
				SF(sfr + cur * 0x58 + 8), tangent[1], negative[1], fractionCurrent);
			vector[2] = d3_EvalHermiteSpline(SF(WR(prev) + 0xc),
				SF(WR(cur) + 0xc), tangent[2], negative[2], fractionCurrent);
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
				vector[0] = d3_EvalHermiteSpline(SF(WR(prev) + 0x14),
					SF(WR(cur) + 0x14), tangent[0], negative[0], fractionCurrent);
				vector[1] = d3_EvalHermiteSpline(SF(WR(prev) + 0x18),
					SF(WR(cur) + 0x18), tangent[1], negative[1], fractionCurrent);
				vector[2] = d3_EvalHermiteSpline(SF(WR(prev) + 0x1c),
					SF(WR(cur) + 0x1c), tangent[2], negative[2], fractionCurrent);
				vector[0] += SF(st + 0x20);
				vector[1] += SF(st + 0x24);
				vector[2] += SF(st + 0x28);
				d3_SetObjectRotation(o, vector);
			}
		} else {
			prev = ((D3_OBJECT_ANIMATION*) st)->f_4;
			cur = ((D3_OBJECT_ANIMATION*) st)->f_8;
			g = fractionNext;
			vector[0] = d3_EvalHermiteSpline(SF(sfr + cur * 0x58 + 4),
				SF(sfr + prev * 0x58 + 4),
				-SF(WR(prev) + 0x30),
				-SF(WR(prev) + 0x20), g);
			vector[1] = d3_EvalHermiteSpline(SF(sfr + cur * 0x58 + 8),
				SF(sfr + prev * 0x58 + 8),
				-SF(WR(prev) + 0x34),
				-SF(WR(prev) + 0x24), g);
			vector[2] = d3_EvalHermiteSpline(SF(WR(cur) + 0xc),
				SF(WR(prev) + 0xc),
				-SF(WR(prev) + 0x38),
				-SF(WR(prev) + 0x28), g);
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
			if (SI(o + 0x218) < 5) {
				vector[0] = d3_EvalHermiteSpline(SF(WR(cur) + 0x14),
					SF(WR(prev) + 0x14),
					-SF(WR(prev) + 0x4c),
					-SF(WR(prev) + 0x40), g);
				vector[1] = d3_EvalHermiteSpline(SF(WR(cur) + 0x18),
					SF(WR(prev) + 0x18),
					-SF(WR(prev) + 0x50),
					-SF(WR(prev) + 0x44), g);
				vector[2] = d3_EvalHermiteSpline(SF(WR(cur) + 0x1c),
					SF(WR(prev) + 0x1c),
					-SF(WR(prev) + 0x54),
					-SF(WR(prev) + 0x48), g);
				vector[0] += SF(st + 0x20);
				vector[1] += SF(st + 0x24);
				vector[2] += SF(st + 0x28);
				d3_SetObjectRotation(o, vector);
			}
		}
	} else {
		prev = ((D3_OBJECT_ANIMATION*) st)->f_4;
		cur = ((D3_OBJECT_ANIMATION*) st)->f_8;
		vector[0] = SF(sfr + prev * 0x58 + 4) * fractionNext +
			SF(sfr + cur * 0x58 + 4) * fractionCurrent;
		vector[1] = SF(sfr + prev * 0x58 + 8) * fractionNext +
			SF(sfr + cur * 0x58 + 8) * fractionCurrent;
		vector[2] = SF(WR(prev) + 0xc) * fractionNext +
			SF(WR(cur) + 0xc) * fractionCurrent;
		if (CompareVector3WithinTolerance(vector, d3_ZeroVec4, 0.0f) == 0) {
			vector[0] += SF(st + 0x14);
			vector[1] += SF(st + 0x18);
			vector[2] += SF(st + 0x1c);
			d3_SetNodePosition(o, vector);
		}
		if (SI(o + 0x218) < 5) {
			vector[0] = SF(WR(prev) + 0x14) * fractionNext +
				SF(WR(cur) + 0x14) * fractionCurrent +
				SF(st + 0x20);
			vector[1] = SF(WR(prev) + 0x18) * fractionNext +
				SF(WR(cur) + 0x18) * fractionCurrent +
				SF(st + 0x24);
			vector[2] = SF(WR(prev) + 0x1c) * fractionNext +
				SF(WR(cur) + 0x1c) * fractionCurrent +
				SF(st + 0x28);
			d3_SetObjectRotation(o, vector);
		}
	}

	/* drop the frame table of the segment that just ended */
	flags = ((D3_OBJECT_ANIMATION*) st)->f_2d;
	completed = 0;
	if ((flags & 4) && (flags & 0x10) && !(flags & 1) &&
	    !(((D3_OBJECT_ANIMATION*) st)->f_34 & 0x20)) {
		cur = ((D3_OBJECT_ANIMATION*) st)->f_0;
		if (((D3_OBJECT_ANIMATION*) st)->f_4 < cur - 1) {
			((D3_OBJECT_ANIMATION*) st)->f_34 |= 0x20;
			sfr = ((D3_OBJECT_ANIMATION*) st)->f_40.p + cur * 0x58;
			SI(sfr - 0x38) = 0;
			SI(sfr - 0x34) = 0;
			SI(sfr - 0x30) = 0;
			SI(sfr - 0x80) = 0;
			SI(sfr - 0x7c) = 0;
			SI(sfr - 0x78) = 0;
			SI(sfr - 0x18) = 0;
			SI(sfr - 0x14) = 0;
			SI(sfr - 0x10) = 0;
			SI(sfr - 0x64) = 0;
			SI(sfr - 0x60) = 0;
			SI(sfr - 0x5c) = 0;
		}
	}

	if (now - *(unsigned int*) (o + 0x44) > *(unsigned int*) (st + 0x10))
		walkExpired = 1;

	/* walk clock carry */
	flags = ((D3_OBJECT_ANIMATION*) st)->f_34;
	bit = (flags >> 1) & 1;
	f = (float) bit * SF(st + 0x38) * (float) delta + SF(st + 0x3c);
	SF(st + 0x3c) = f;
	if (((D3_OBJECT_ANIMATION*) st)->f_2d & 2) {
		((D3_OBJECT_ANIMATION*) st)->f_c -= (int) f;
	} else {
		((D3_OBJECT_ANIMATION*) st)->f_c += (int) f;
	}
	SF(st + 0x3c) = f - (float) (int) f;

	sfr = ((D3_OBJECT_ANIMATION*) st)->f_40.p;
	flags = ((D3_OBJECT_ANIMATION*) st)->f_2d;
adv2:
	if (flags & 2) {
		if (((D3_OBJECT_ANIMATION*) st)->f_c >= 0) {
			goto chk2;
		}
		if (((D3_OBJECT_ANIMATION*) st)->f_8 > 0) {
			goto back2;
		}
		if (flags & 0x10) {
			((D3_OBJECT_ANIMATION*) st)->f_4 = 0;
			((D3_OBJECT_ANIMATION*) st)->f_c = 0;
			completed = 1;
			goto cl2;
		}
		if (flags & 1) {
			((D3_OBJECT_ANIMATION*) st)->f_c = -((D3_OBJECT_ANIMATION*) st)->f_c;
			((D3_OBJECT_ANIMATION*) st)->f_34 &= ~0x10;
			((D3_OBJECT_ANIMATION*) st)->f_2d = (flags & ~2);
			((D3_OBJECT_ANIMATION*) st)->f_4 = 0;
			goto dec2c;
		}
		prev = cnt - 1;
		((D3_OBJECT_ANIMATION*) st)->f_4 = prev;
		((D3_OBJECT_ANIMATION*) st)->f_c = ((D3_OBJECT_ANIMATION*) st)->f_c + QI(WR(prev), 0);
		((D3_OBJECT_ANIMATION*) st)->f_34 &= ~0x10;
		goto dec2c;
	back2:
		prev = ((D3_OBJECT_ANIMATION*) st)->f_4 - 1;
		if (prev == 0 && (flags & 0x10)) {
			completed = 1;
			((D3_OBJECT_ANIMATION*) st)->f_4 = 0;
			((D3_OBJECT_ANIMATION*) st)->f_c = 0;
			goto cl2;
		}
		((D3_OBJECT_ANIMATION*) st)->f_34 &= ~0x10;
		((D3_OBJECT_ANIMATION*) st)->f_c = ((D3_OBJECT_ANIMATION*) st)->f_c + QI(sfr + ((D3_OBJECT_ANIMATION*) st)->f_8 * 0x58, 0);
		((D3_OBJECT_ANIMATION*) st)->f_4 = prev;
		goto cl2;
	dec2c:
		if ((unsigned char) ((D3_OBJECT_ANIMATION*) st)->f_2c > 0) {
			((D3_OBJECT_ANIMATION*) st)->f_2c = (((D3_OBJECT_ANIMATION*) st)->f_2c - 1);
			if (((D3_OBJECT_ANIMATION*) st)->f_2c == 1) {
				((D3_OBJECT_ANIMATION*) st)->f_2d |= 0x10;
			}
		}
	cl2:
		((D3_OBJECT_ANIMATION*) st)->f_8 = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (st + 0x2c),
			((D3_OBJECT_ANIMATION*) st)->f_4, 0, cnt - 1, cnt);
		goto place2;
	}

	/* forward step */
	cur = ((D3_OBJECT_ANIMATION*) st)->f_4;
	off = ((D3_OBJECT_ANIMATION*) st)->f_c;
	if (off < QI(WR(cur), 0)) {
		goto chk2;
	}
	prev = cur + 1;
	if (prev < cnt - 1) {
		goto fwd2;
	}
	if (!(flags & 1)) {
		goto fwd2;
	}
	((D3_OBJECT_ANIMATION*) st)->f_2d = (flags | 2);
	((D3_OBJECT_ANIMATION*) st)->f_4 = ((D3_OBJECT_ANIMATION*) st)->f_8;
	((D3_OBJECT_ANIMATION*) st)->f_c = QI(WR(cur), 0) -
		((((D3_OBJECT_ANIMATION*) st)->f_34 >> 1) & 1) - 1;
	goto cl2b;
fwd2:
	if (cur < cnt - 1) {
		if (!(prev < cnt - 1)) {
			if (!(flags & 0x10)) {
				goto prune;
			}
			if (!(flags & 1)) {
				goto reset;
			}
		}
	prune:
		if ((((D3_OBJECT_ANIMATION*) st)->f_34 & 0x10) && !(flags & 0x11) && (flags & 4)) {
			d3_ComputeSplineTangents(sfr + (((D3_OBJECT_ANIMATION*) st)->f_0 - 1) * 0x58, sfr, sfr + 0x58);
			((D3_OBJECT_ANIMATION*) st)->f_34 &= ~0x10;
		}
		((D3_OBJECT_ANIMATION*) st)->f_c = ((D3_OBJECT_ANIMATION*) st)->f_c - QI(sfr + ((D3_OBJECT_ANIMATION*) st)->f_4 * 0x58, 0);
		((D3_OBJECT_ANIMATION*) st)->f_4 = ((D3_OBJECT_ANIMATION*) st)->f_4 + 1;
		goto cl2b;
	}

reset:
	if (flags & 0x10) {
		if (flags & 1) {
			((D3_OBJECT_ANIMATION*) st)->f_2d = (flags | 2);
			((D3_OBJECT_ANIMATION*) st)->f_4 = ((D3_OBJECT_ANIMATION*) st)->f_8;
			((D3_OBJECT_ANIMATION*) st)->f_c = QI(WR(cur), 0) -
				((((D3_OBJECT_ANIMATION*) st)->f_34 >> 1) & 1) - 1;
			goto cl2b;
		}
		((D3_OBJECT_ANIMATION*) st)->f_0 = ((D3_OBJECT_ANIMATION*) st)->f_0 - 1;
		completed = 1;
		((D3_OBJECT_ANIMATION*) st)->f_4 = ((D3_OBJECT_ANIMATION*) st)->f_0;
		((D3_OBJECT_ANIMATION*) st)->f_c = QI(sfr + ((D3_OBJECT_ANIMATION*) st)->f_4 * 0x58, 0) - 1;
		goto cl2b;
	}
	if (flags & 1) {
		((D3_OBJECT_ANIMATION*) st)->f_2d = (flags | 2);
		((D3_OBJECT_ANIMATION*) st)->f_4 = ((D3_OBJECT_ANIMATION*) st)->f_8;
		((D3_OBJECT_ANIMATION*) st)->f_c = QI(WR(cur), 0) -
			((((D3_OBJECT_ANIMATION*) st)->f_34 >> 1) & 1) - 1;
		goto cl2b;
	}
	((D3_OBJECT_ANIMATION*) st)->f_c = off - QI(WR(cur), 0);
	((D3_OBJECT_ANIMATION*) st)->f_4 = 0;
	if ((unsigned char) ((D3_OBJECT_ANIMATION*) st)->f_2c > 0) {
		((D3_OBJECT_ANIMATION*) st)->f_2c = (((D3_OBJECT_ANIMATION*) st)->f_2c - 1);
		if (((D3_OBJECT_ANIMATION*) st)->f_2c == 1) {
			((D3_OBJECT_ANIMATION*) st)->f_2d |= 0x10;
		}
	}

cl2b:
	((D3_OBJECT_ANIMATION*) st)->f_8 = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (st + 0x2c),
		((D3_OBJECT_ANIMATION*) st)->f_4, 0, cnt - 1, cnt);
	goto place2;

place2:
	if (completed) {
		frames = sfr + ((D3_OBJECT_ANIMATION*) st)->f_8 * 0x58;
		vector[0] = SF(frames + 4) + SF(st + 0x14);
		vector[1] = SF(frames + 8) + SF(st + 0x18);
		vector[2] = SF(frames + 0xc) + SF(st + 0x1c);
		d3_SetNodePosition(o, vector);
		vector[0] = SF(frames + 0x14) + SF(st + 0x20);
		vector[1] = SF(frames + 0x18) + SF(st + 0x24);
		vector[2] = SF(frames + 0x1c) + SF(st + 0x28);
		d3_SetObjectRotation(o, vector);
		if (((D3_OBJECT_ANIMATION*) st)->f_2d & 8) {
			((D3_OBJECT_ANIMATION*) st)->f_34 &= ~2;
			((D3_OBJECT_ANIMATION*) st)->f_2d |= 0x20;
			goto finish;
		}
		d3_FreeObjectAnimation(o);
		goto finish;
	}

chk2:
	if (((D3_OBJECT_ANIMATION*) st)->f_c < 0) {
		flags = ((D3_OBJECT_ANIMATION*) st)->f_2d;
		goto adv2;
	}
	if (((D3_OBJECT_ANIMATION*) st)->f_c >= QI(sfr + ((D3_OBJECT_ANIMATION*) st)->f_4 * 0x58, 0)) {
		if (!(((D3_OBJECT_ANIMATION*) st)->f_2d & 2)) {
			flags = ((D3_OBJECT_ANIMATION*) st)->f_2d;
			goto adv2;
		}
	}
	if (((D3_OBJECT_ANIMATION*) st)->f_c >= QI(sfr + ((D3_OBJECT_ANIMATION*) st)->f_8 * 0x58, 0)) {
		goto finish;
	}
	if (((D3_OBJECT_ANIMATION*) st)->f_2d & 2) {
		flags = ((D3_OBJECT_ANIMATION*) st)->f_2d;
		goto adv2;
	}
	goto finish;
finish:
	if ((walkExpired || buildingExpired) && (int) ctx >= 0 && SI(o + 0x218) == 4 && SP(o + 0x1ec) != 0 && SP(o + 0x1cc) != 0 && !(SB(SP(o + 0x1ec) + 0x96d) & 0x40)) {
		if (specialFrame != 0) {
			selected = d3_SelectBaseMorphSlot(SP(o + 0x1cc));
			if (selected != 0)
				specialFrame = SP(SP(selected + 0x68) + 0x15c) + SI(selected) * 0xc0;
		}
		((void (__cdecl *)(char*, char*)) 0x4535a0)(o, specialFrame);
	}
	return 1;
}
