#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
#include <stdio.h>

/* Character task fields used by this body. */
extern int ch_UpdateTime;    /* game tick counter */
extern char ch_SceneDebugSwitch;   /* scene debug switch */
extern int d3_CurrentContextIndex;    /* scripted-motion mode */

/* Shared float pool reached through raw .rdata addresses. */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern double dbl_1_0_alt;
extern float flt_0_7;
extern float flt_1_7;
extern float flt_1_9;
extern float g_6629b4;
extern float flt_2_5;
extern float ch_GameWalkSpeedScale;

extern char str_s_s_4[]; /* "%s_%s" */
extern char str_bewegung_gehen[]; /* "bewegung/gehen" */

int __cdecl d3sm_GetObjectSuperMap(char*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
int __cdecl ch_AdjustHeightToGround(char*);
int __cdecl ch_StartWalkAnimation(char*, int);
int __cdecl ch_UpdateWalkOnPath(char*, int);
void __cdecl d3_FreeObjectAnimation(void*);
void __cdecl d3_SetNodePosition(char*, int*);
#include "Develop/DieGildeAddOn/game/ch_ground.h"

/* ADDRESS: GOLDTL 0x0040a600 */
/* ADDRESS: GOLDDE 0x00409500 */
/* ADDRESS: GOLD 0x004097d0 */
void __cdecl ch_WalkOnPath(char* obj)
{
#if defined(REBREW_GOLD)
#define CH_WALK_MODEL_FIELD 0x200
#define dbl_1_0_alt 1.0
#define flt_0_7 (*(float*) 0x5eb8a0)
#define flt_1_7 (*(float*) 0x5eb89c)
#define flt_1_9 (*(float*) 0x5eb898)
#define g_6629b4 (*(float*) 0x5eb894)
#define flt_2_5 (*(float*) 0x5eb890)
#define ch_GameWalkSpeedScale (*(float*) 0x5f1290)
#define str_s_s_4 ((char*) 0x5f148c)
#define str_bewegung_gehen ((char*) 0x5f1384)
#else
#define CH_WALK_MODEL_FIELD 0x204
#endif
	char buf[256];
	char* inst;
	char* anim;
	int res;
	int cell;
	float speed;

	res = d3sm_GetObjectSuperMap(*(char**) (obj + 0x14));
	inst = *(char**) (obj + 0x14);
	if ((*(unsigned char*) (obj + 0x160) & 0x80) != 0) {
		anim = *(char**) (inst + 0x7c);
		if (anim != 0) {
			if ((anim[0x6d] & 0x20) == 0) {
				return;
			}
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	if (obj[0x190] != 0) {
		sprintf(buf, str_s_s_4, str_bewegung_gehen, inst + 0x130);
		vfs_ToSlashes(buf);
		anim = *(char**) (inst + 0x70);
		if (anim != 0) {
			d3_RemoveObjectAnimation(*(char**) (*(char**) (*(char**) (obj + 0x14) + 0x34) + 0x1ec) + 0xf4,
			             *(char**) (anim + 0x68));
		}
		*(char**) (inst + 0x70) = 0;
		ch_AdjustHeightToGround(obj);
		if (ch_SceneDebugSwitch != 0) {
			*(*(char**) (obj + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (obj + 0xf4) != 0) {
			m_FreeTracked(*(void**) (obj + 0xf4));
			*(int*) (obj + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	else {
		if (*(int*) (obj + 0x154) != -1) {
			if (ch_UpdateTime < *(int*) (obj + 0x154) + 225) {
				return;
			}
			anim = *(char**) (inst + 0x70);
			if (anim != 0) {
				*(float*) (anim + 0x60) = 1.0f;
			}
			*(int*) (obj + 0x154) = -1;
		}
		if (*(unsigned int*) (obj + 0x160) & 0x20) {
			*(int*) (obj + 0xc) = 0;
			*(unsigned int*) (obj + 0x160) &= ~0x20;
		}
		if (*(int*) (obj + 0xc) == 0) {
			if (*(*(char**) (inst + 0x88) + 0x3d5) != 0) {
				ch_RemoveQueueEntry(obj);
				return;
			}
			if (!ch_BuildWalkPath(obj, res)) {
				return;
			}
		}
		if (*(unsigned int*) (obj + 0x160) & 0x40) {
			anim = *(char**) (inst + 0x70);
			if (anim != 0 && (anim[0x6d] & 0x20) != 0) {
				d3_RemoveObjectAnimation(*(char**) (*(char**) (inst + 0x34) + 0x1ec) + 0xf4,
				             *(char**) (anim + 0x68));
				d3_FreeObjectAnimation(*(char**) (inst + 0x34));
				*(int*) (inst + 0x78) = 0;
				*(unsigned int*) (obj + 0x160) &= ~0x40;
			} else {
				if (*(char**) (inst + 0x70) != 0) {
					return;
				}
				*(unsigned int*) (obj + 0x160) &= ~0x40;
			}
		}
		if (*(int*) (obj + 0x104) == 0) {
			/* native re-tests anim after the bit test; the chain reproduces that block */
			anim = *(char**) (inst + 0x70);
			if (anim == 0) {
				goto _Lc9;
			}
			if ((anim[0x6d] & 0x20) != 0) {
				goto _Lc9;
			}
			if (*(char**) (inst + 0x70) != 0) {
				goto _Lj9;
			}
		_Lc9:
			if (!ch_StartWalkAnimation(obj, res)) {
				return;
			}
		_Lj9:
			;
		}
		if (*(int*) (obj + 0x104) == 0) {
			if (*(char**) (inst + 0x70) == 0) {
				if (ch_SceneDebugSwitch != 0) {
					*(*(char**) (obj + 0x14) + 0x8c) |= 8;
				}
				if (*(int*) (obj + 0xf4) != 0) {
					m_FreeTracked(*(void**) (obj + 0xf4));
					*(int*) (obj + 0xf4) = 0;
				}
				ch_RemoveQueueEntry(obj);
				return;
			}
		}
		if (*(int*) (obj + 0x104) == 0) {
			if (*(char**) (inst + 0x70) != 0) {
				return;
			}
		}
		cell = ch_AdjustHeightToGround(obj);
		ch_PlayFootstepSound(obj, cell);
		if (*(float*) (inst + 0x1a4) < dbl_1_0_alt) {
			speed = *(float*) (inst + 0x1a4);
			*(float*) (inst + 0x1a4) = speed + 0.01f;
		}
		if (*(int*) (obj + 0xf4) != 0 && !ch_UpdateWalkOnPath(obj, res)) {
			return;
		}
		if (*(int*) (obj + 0xf4) == 0 &&
		    (*(unsigned int*) (obj + 0x160) & 0x10) != 0) {
			anim = *(char**) (inst + 0x70);
			if (anim != 0 && (anim[0x74] & 8) != 0) {
				ch_FinishAni(inst);
				if (ch_SceneDebugSwitch != 0) {
					*(unsigned short*) (*(char**) (obj + 0x14) + 0x8c) |= 8;
				}
				*(unsigned int*) (obj + 0x160) |= 0x80;
				d3_SetNodePosition(*(char**) (inst + 0x34), (int*) (obj + 0x144));
				ch_PlaceOnGround(inst, d3_CurrentContextIndex != 0);
				return;
			}
		}
		ch_WalkOnPathRotation(obj);
		if (cell == 0 || cell == 0xd) {
			return;
		}
		anim = *(char**) (inst + 0x70);
		if (anim == 0) {
			return;
		}
		speed = flt_0_7;
		if (*(int*) (inst + 0x2c) == -1 &&
		    *(int*) (*(char**) (inst + 0x34) + CH_WALK_MODEL_FIELD) != 0) {
			speed = ch_GameWalkSpeedScale;
		}
		if (*(unsigned int*) (inst + 4) & 8) {
			if (cell != 0xb && cell != 6) {
				*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) *
				                            *(float*) (inst + 0x1a4)) * speed) *
				                          flt_1_7;
				return;
			}
			*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) *
			                            *(float*) (inst + 0x1a4)) * speed) *
			                          flt_1_9;
			return;
		}
		if (cell != 0xb && cell != 6) {
			*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) *
			                            *(float*) (inst + 0x1a4)) * speed) *
			                          g_6629b4;
			return;
		}
		*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) *
		                            *(float*) (inst + 0x1a4)) * speed) *
		                          flt_2_5;
	}
#undef CH_WALK_MODEL_FIELD
#if defined(REBREW_GOLD)
#undef ch_UpdateTime
#undef d3_CurrentContextIndex
#undef dbl_1_0_alt
#undef flt_0_7
#undef flt_1_7
#undef flt_1_9
#undef g_6629b4
#undef flt_2_5
#undef ch_GameWalkSpeedScale
#undef str_s_s_4
#undef str_bewegung_gehen
#endif
}
char ch_SceneDebugSwitch = 0;
unsigned char _dpad_6b5c28[148] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00
};
