#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/vfs/vfs.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

extern int sprintf(char* buf, const char* fmt, ...);

#include "Develop/DieGildeAddOn/game/game_data.h"
extern unsigned char ch_SceneDebugSwitch;
extern int d3snd_FootstepSampleBank;

extern int d3sm_GetObjectSuperMap(char*);
extern void d3_RemoveObjectAnim(char*);
extern int d3_GetContextIndex(int);
extern int m_alloc(int, const char*);
extern void d3_GridPointToWorld(char*, int, int, float*);
extern void d3_RemoveObjectAnimation(int, char*);
extern char* ch_AttachAni(char*, char*, int);
extern char* ch_AdjustHeightToGround(char*);
extern void d3snd_PlayObjectSound(char*, char*, int, float);
extern char* sb_PrepareVoice(int, char*);
extern float d3_ComputeYawToTarget(char*, float*);
extern void d3_SetObjectEulerRotation(char*, int, int, int);
extern void m_FreeTracked(char*);

#if defined(REBREW_GOLD)
#define CH_WALK_MODEL_FIELD 0x200
#else
#define CH_WALK_MODEL_FIELD 0x204
#endif

/* ADDRESS: GOLDTL 0x0040aa00 */
/* ADDRESS: GOLD 0x00409bd0 */
/* ADDRESS: GOLDDETL 0x00409900 */
/* ADDRESS: GOLDDE 0x00409bd0 */
void ch_WalkOnPath58(char* obj)
{
	char* inst;
	char* o;
	char* p;
	char* table;
	char* q;
	int v;
	int state;
	int r;
	int i;
	int j;
	int t;
	float d;
	float f;
	float a;
	double base;
	float position[4];
	float relative[4];
	char buf[0x100];
	char name[0x80];

	v = d3sm_GetObjectSuperMap(*(char**) (obj + 0x14));
	inst = *(char**) (obj + 0x14);
	if (*(int*) (obj + 0x154) != -1) {
		if (ch_UpdateTime < *(int*) (obj + 0x154) + 200) {
			return;
		}
		if (*(int*) (inst + 0x70) != 0) {
			*(float*) (*(int*) (inst + 0x70) + 0x60) = 1.0f;
		}
		*(int*) (obj + 0x154) = -1;
	}
	if (*(int*) (obj + 0xc) == 0) {
		if (*(int*) (inst + 0x7c) != 0) {
			sprintf(buf, "morph_%i", (int) inst);
			d3_RemoveObjectAnimation(*(int*) (*(int*) (inst + 0x34) + 0x1ec) + 0xf4, buf);
			r = (int) d3_FindAnimByName(buf);
			d3_ReleaseAnim((char*) r, 1);
			*(int*) (inst + 0x7c) = 0;
		}
		d3_RemoveObjectAnim(*(char**) (inst + 0x34));
		*(float*) (inst + 0x1a4) = 1.0f;
		*(int*) (inst + 0x80) = 0;
		*(int*) (inst + 0x7c) = 0;
		*(int*) (inst + 0x70) = 0;
		*(unsigned short*) (*(char**) (obj + 0x14) + 0x8c) &= 0xfff7;
		*(int*) (obj + 0xf4) = 0;
		memset((inst + 0x90), 0, 0x80);
		i = *(int*) (obj + 0x30);
		j = *(int*) (obj + 0x34);
		r = d3_GetContextIndex(*(int*) (inst + 0x88));
		if (r != *(int*) (obj + 0x38)) {
			ch_RemoveQueueEntry(obj);
			return;
		}
		r = m_alloc(0x200, "ch_t:waypoints");
		*(int*) (obj + 0xf4) = r;
		if (r == 0) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			/* clang-format off */
			__asm {
				int 3 ; breakpoint trap
			}
			/* clang-format on */
#endif
		}
		*(int*) (obj + 0xf0) = 0x100;
		*(int*) (obj + 0xf8) = 0;
		*(int*) (obj + 0xfc) = -1;
		for (t = 0; t < 0x100; t++) {
			(*(unsigned char**) (obj + 0xf4))[t * 2] = 0;
			(*(unsigned char**) (obj + 0xf4))[t * 2 + 1] = 0;
		}
		d3_GridPointToWorld(
			(char*) v,
			*(unsigned char*) (*(int*) (obj + 0xf4)),
			*(unsigned char*) (*(int*) (obj + 0xf4) + 1),
			(float*) (obj + 0x124)
		);
		d3_GridPointToWorld((char*) v, i, j, (float*) (obj + 0x124));
		*(int*) (obj + 0x104) = 0;
		return;
	}
	if (*(int*) (obj + 0x104) == 0) {
		p = *(char**) (inst + 0x70);
		if (p == 0) {
			goto start_walk;
		}
		if ((*(unsigned char*) (p + 0x6d) & 0x20) != 0) {
			goto start_walk;
		}
		if (*(char**) (inst + 0x70) == 0) {
		start_walk:
			*(int*) (inst + 0x80) = 0;
			if (*(int*) (inst + 0x7c) != 0) {
				sprintf(buf, "morph_%i", (int) inst);
				d3_RemoveObjectAnimation(*(int*) (*(int*) (inst + 0x34) + 0x1ec) + 0xf4, buf);
				r = (int) d3_FindAnimByName(buf);
				d3_ReleaseAnim((char*) r, 1);
				*(int*) (inst + 0x7c) = 0;
			}
			d3_RemoveObjectAnim(*(char**) (inst + 0x34));
			if (*(int*) (*(int*) (inst + 0x34) + 0x1cc) == 0) {
				ch_EnsureCharacterMeshes(inst);
			}
			if (*(int*) (inst + 0x124) != 0) {
				p = ch_AttachAni(inst, "bewegung/karren_ziehen", 1);
			}
			else {
				p = ch_AttachAni(inst, "bewegung/gehen", 1);
			}
			*(char**) (inst + 0x70) = p;
			if (p == 0) {
				if (ch_SceneDebugSwitch) {
					*(unsigned char*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
				}
				if (*(int*) (obj + 0xf4) != 0) {
					m_FreeTracked(*(char**) (obj + 0xf4));
					*(int*) (obj + 0xf4) = 0;
				}
				ch_RemoveQueueEntry(obj);
				return;
			}
			*(unsigned char*) (p + 0x6d) &= 0xef;
			*(int*) (*(char**) (inst + 0x70) + 0x70) = (*(int*) (*(char**) (inst + 0x70) + 0x70) & 0xfffffffd) | 1;
			*(int*) (*(char**) (inst + 0x70) + 0x4c) = *(int*) (obj + 0x124);
			*(int*) (*(char**) (inst + 0x70) + 0x50) = *(int*) (obj + 0x128);
			*(int*) (*(char**) (inst + 0x70) + 0x54) = *(int*) (obj + 0x12c);
			if (*(int*) (inst + 4) & 8) {
				*(float*) (*(char**) (inst + 0x70) + 0x5c) = 30.0f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				*(float*) (*(char**) (inst + 0x70) + 0x5c) = 60.0f;
			}
			else {
				*(float*) (*(char**) (inst + 0x70) + 0x5c) = 15.0f;
			}
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) |= 2;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) &= 0xf7;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) |= 4;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x6d) &= 0xdf;
			*(int*) (obj + 0x104) = 1;
		}
	}
	if (*(unsigned char*) (obj + 0x190) != 0) {
		sprintf(name, "%s_%s", "bewegung/gehen", *(char**) (obj + 0x14) + 0x130);
		vfs_ToSlashes(name);
		if (*(int*) (inst + 0x70) != 0) {
			d3_RemoveObjectAnimation(
				*(int*) (*(int*) (*(char**) (obj + 0x14) + 0x34) + 0x1ec) + 0xf4,
				*(int*) (*(int*) (inst + 0x70) + 0x68)
			);
		}
		*(int*) (inst + 0x70) = 0;
		ch_AdjustHeightToGround(obj);
		if (ch_SceneDebugSwitch) {
			*(unsigned short*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (obj + 0xf4) != 0) {
			m_FreeTracked(*(char**) (obj + 0xf4));
			*(int*) (obj + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	if (*(int*) (obj + 0x104) == 0 && *(int*) (inst + 0x70) == 0) {
		if (ch_SceneDebugSwitch) {
			*(unsigned short*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (obj + 0xf4) != 0) {
			m_FreeTracked(*(char**) (obj + 0xf4));
			*(int*) (obj + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	if (*(int*) (obj + 0x104) == 0 && *(int*) (inst + 0x70) != 0) {
		return;
	}
	state = ch_AdjustHeightToGround(obj);
	p = *(char**) (inst + 0x70);
	if (p != 0 && d3snd_FootstepSampleBank != 0 && d3_ActiveScene == *(int*) (inst + 0x88) &&
		ch_RenderSceneId == *(int*) (inst + 0x2c) && *(int*) p != *(unsigned char*) (obj + 0x100) &&
		(*(int*) p == 4 || *(int*) p == 0x0c || *(int*) p == 0x12 || *(int*) p == 0x18)) {
		if ((*(unsigned char*) (inst + 4) & 1) && ch_FootstepVoicesThisFrame < 3 &&
			d3_GetContextIndex(*(int*) (inst + 0x88)) != 0) {
			o = *(char**) (inst + 0x88);
			if (*(int*) (o + 0xac) != 0) {
				strcpy(buf, "Normal_s");
				if (state == 6 || state == 0x0b) {
					strcpy(buf, "Stein_s");
				}
				else if (state == 3) {
					strcpy(buf, "Erde_s");
				}
				else if (state == 4) {
					strcpy(buf, "Wiese_s");
				}
				else if (state == 8) {
					strcpy(buf, "Stein_s");
				}
				else if (state == 0x0a) {
					strcpy(buf, "Pfuetze_s");
				}
				r = sb_PrepareVoice(d3snd_FootstepSampleBank, buf);
			}
			else {
				r = sb_PrepareVoice(d3snd_FootstepSampleBank, "normal_s");
			}
			if (r != 0) {
				d3snd_PlayObjectSound(r, *(char**) (inst + 0x34), 0x28, 500.0f);
				ch_FootstepVoicesThisFrame++;
			}
		}
		*(unsigned char*) (obj + 0x100) = *(unsigned char*) (*(char**) (inst + 0x70));
	}
	if (*(float*) (inst + 0x1a4) < 1.0) {
		*(float*) (inst + 0x1a4) += 0.01f;
	}
	if (*(int*) (obj + 0xf8) == 0 ||
		(*(int*) (inst + 0x70) != 0 && (*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) & 8) != 0)) {
		table = *(char**) (obj + 0xf4);
		i = *(int*) (obj + 0xf8) + 1;
		if (*(unsigned char*) (table + i * 2) == 0 && *(unsigned char*) (table + i * 2 + 1) == 0 &&
			i < *(int*) (obj + 0xf0)) {
			j = i;
			q = table + i * 2;
			while (j < (i + 0x20 > 0x100 ? 0x100 : i + 0x20)) {
				if (*(unsigned char*) q != 0 || *(unsigned char*) (q + 1) != 0) {
					*(int*) (obj + 0xf8) = j - 1;
					goto next;
				}
				j++;
				q += 2;
			}
			if (j != i) {
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) &= 0xfd;
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) |= 8;
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x6d) |= 0x20;
				return;
			}
		}
	next:
		i = ++*(int*) (obj + 0xf8);
		if (i >= *(int*) (obj + 0xf0)) {
			ch_FinishAni(inst);
			if (ch_SceneDebugSwitch) {
				*(unsigned char*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
			}
			if (*(int*) (obj + 0xf4) != 0) {
				m_FreeTracked(*(char**) (obj + 0xf4));
				*(int*) (obj + 0xf4) = 0;
			}
			ch_RemoveQueueEntry(obj);
			return;
		}
		j = *(unsigned char*) (table + i * 2 + 1);
		t = *(unsigned char*) (table + i * 2);
		d3_GridPointToWorld((char*) v, t, j, (float*) (obj + 0x124));
		d = d3_ComputeYawToTarget(*(char**) (inst + 0x34), (float*) (obj + 0x124));
		*(float*) (obj + 0x108) = d;
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		relative[0] = *(float*) (o + 0x4c) - *(float*) (obj + 0x124);
		relative[1] = *(float*) (o + 0x50) - *(float*) (obj + 0x128);
		relative[2] = *(float*) (o + 0x54) - *(float*) (obj + 0x12c);
		a = sqrt(relative[2] * relative[2] + relative[1] * relative[1] + relative[0] * relative[0]);
		*(float*) (obj + 0x10c) = a;
		if (*(int*) (inst + 0x70) != 0) {
			if (*(int*) (obj + 0xf8) < *(int*) (obj + 0xf0) - 1 || *(int*) (obj + 0xf0) <= 1) {
				if (*(int*) (inst + 4) & 8) {
					f = 45.0f;
				}
				else if (*(int*) (inst + 4) & 0x10) {
					f = 60.0f;
				}
				else {
					f = 15.0f;
				}
			}
			else if (*(int*) (inst + 4) & 8) {
				f = 24.0f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				f = 45.0f;
			}
			else {
				f = 8.0f;
			}
			if (*(int*) (*(int*) (inst + 0x88) + 0xac) != 0) {
				f *= 3.0;
			}
			*(int*) (*(char**) (inst + 0x70) + 0x4c) = *(int*) (obj + 0x124);
			*(int*) (*(char**) (inst + 0x70) + 0x50) = *(int*) (obj + 0x128);
			*(int*) (*(char**) (inst + 0x70) + 0x54) = *(int*) (obj + 0x12c);
			*(float*) (*(char**) (inst + 0x70) + 0x5c) = f;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) |= 2;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) &= 0xf7;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x6d) &= 0xdf;
		}
	}
	o = *(char**) (*(int*) (obj + 0x14) + 0x34);
	if (*(float*) (obj + 0x108) < 0.0f) {
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		d = d3_ComputeYawToTarget(o, (float*) (obj + 0x124));
		base = *(float*) (o + 0x88);
		*(float*) (obj + 0x108) = d;
		if (d <= 0.04 && d >= -0.04) {
			a = d + *(float*) (o + 0x88);
			*(int*) (obj + 0x108) = 0;
		}
		else {
			t = ch_UpdateTime - ch_LastUpdateTime;
			f = t * 0.9090908765792847f;
			if (*(int*) (inst + 4) & 8) {
				f *= 0.4f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				f *= 1.4f;
			}
			if (fabs(d) > 2.094395160675049 && !(*(int*) (inst + 4) & 8)) {
				a = base - f * 0.32f;
			}
			else if (fabs(d) > 1.5707963705062866) {
				a = base - f * 0.19999998807907104f;
			}
			else if (fabs(d) > 1.0471975803375244) {
				a = base - f * 0.14f;
			}
			else if (fabs(d) > 0.5235987901687622) {
				a = base - f * 0.08f;
			}
			else {
				a = base - f * 0.04f;
			}
			a = fmod(a, 6.2831855f);
			if (a < 0.0) {
				a += 6.2831855f;
			}
			if (a < d + *(float*) (o + 0x88)) {
				a = d + *(float*) (o + 0x88);
			}
		}
		d3_SetObjectEulerRotation(o, *(int*) (o + 0x84), *(int*) &a, *(int*) (o + 0x8c));
	}
	else if (*(float*) (obj + 0x108) > 0.0f) {
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		d = d3_ComputeYawToTarget(o, (float*) (obj + 0x124));
		base = *(float*) (o + 0x88);
		*(float*) (obj + 0x108) = d;
		if (d <= 0.04 && d >= -0.04) {
			a = d + *(float*) (o + 0x88);
			*(int*) (obj + 0x108) = 0;
		}
		else {
			t = ch_UpdateTime - ch_LastUpdateTime;
			f = t * 0.9090908765792847f;
			if (*(int*) (inst + 4) & 8) {
				f *= 0.4f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				f *= 1.4f;
			}
			if (fabs(d) > 2.094395160675049 && !(*(int*) (inst + 4) & 8)) {
				a = base - f * 0.32f;
			}
			else if (fabs(d) > 1.5707963705062866) {
				a = base + f * 0.19999998807907104f;
			}
			else if (fabs(d) > 1.0471975803375244) {
				a = base + f * 0.14f;
			}
			else if (fabs(d) > 0.5235987901687622) {
				a = base + f * 0.08f;
			}
			else {
				a = base + f * 0.04f;
			}
			a = fmod(a, 6.2831855f);
			if (a < 0.0) {
				a += 6.2831855f;
			}
			if (a > d + *(float*) (o + 0x88)) {
				a = d + *(float*) (o + 0x88);
			}
		}
		d3_SetObjectEulerRotation(o, *(int*) (o + 0x84), *(int*) &a, *(int*) (o + 0x8c));
	}
	else {
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		position[0] = *(float*) (o + 0x4c);
		position[1] = *(float*) (o + 0x50);
		position[2] = *(float*) (o + 0x54);
		relative[0] = position[0] - *(float*) (obj + 0x124);
		relative[1] = position[1] - *(float*) (obj + 0x128);
		relative[2] = position[2] - *(float*) (obj + 0x12c);
		if ((float) sqrt(relative[2] * relative[2] + relative[1] * relative[1] + relative[0] * relative[0]) >
			*(float*) (obj + 0x10c) * 1.2) {
			if (*(int*) (obj + 0xf8) >= *(int*) (obj + 0xf0) - 1) {
				ch_SetPosition(*(char**) (obj + 0x14), (float*) (obj + 0x124), 0);
			}
			if (*(int*) (inst + 0x70) != 0) {
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) |= 8;
			}
			sprintf(
				buf,
				"ch_WalkOnPath(): Have missed my treshhold... %s [%f %f]",
				*(char**) (*(int*) (obj + 0x14) + 0x34),
				*(float*) (obj + 0x124),
				*(float*) (obj + 0x12c)
			);
		}
	}
	if (state == 0 || state == 0x0d || *(int*) (inst + 0x70) == 0) {
		return;
	}
	p = *(char**) (inst + 0x70);
	f = 0.7f;
	if (*(int*) (inst + 0x2c) == -1 && *(int*) (*(int*) (inst + 0x34) + CH_WALK_MODEL_FIELD) != 0) {
		f = ch_GameWalkSpeedScale;
		if (*(int*) (inst + 0x124) == 0) {
			f += 0.2f;
		}
	}
	if (*(unsigned char*) (inst + 4) & 8) {
		if (state != 0x0b && state != 6) {
			f *= *(float*) (inst + 0x1a0);
			f *= *(float*) (inst + 0x1a4);
			*(float*) (p + 0x60) = f * 1.7f;
			return;
		}
		f *= *(float*) (inst + 0x1a0);
		f *= *(float*) (inst + 0x1a4);
		*(float*) (p + 0x60) = f * 1.9f;
		return;
	}
	else {
		if (state != 0x0b && state != 6) {
			f *= *(float*) (inst + 0x1a0);
			f *= *(float*) (inst + 0x1a4);
			*(float*) (p + 0x60) = f * 2.2f;
			return;
		}
		f *= *(float*) (inst + 0x1a0);
		f *= *(float*) (inst + 0x1a4);
		*(float*) (p + 0x60) = f * 2.5f;
		return;
	}
}
