/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"
/* clang-format on */

typedef struct {
	unsigned char mode;
	unsigned char pad0[3];
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} Out495a80;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_method_selector.h"
/* clang-format on */
int gm_CheckPrivilege(int, char*, int*);
int gm_GetCitySkillAverage(int); /* 0x4fbd20, metadata name is stale */
int gm_QueryEntities(int, int, int, int);
int he_StartHandlungSearch(int, int, int, int, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x00495a80 */
/* ADDRESS: GOLDDETL 0x00484520 */
int ai_StartBildung(int unused, char* actorEntity, int mode, char* out1, char* out2)
{
	register int _dummy_reg_9 = 0;
	int _cond_378;
	register int _dummy_reg_19 = 0;
	register int _dummy_reg_56 = 0;
	int _cond_989;
	unsigned short _mk_17 = 0x194;
	int _dummy_reg_45;
	int _dummy_reg_13 = 0;
	unsigned int left;
	int i;
	register int k;
	int r;
	int keep[5];
	int used[5];
	unsigned int weight[5];
	int buf[0x88];
	union {
		Out495a80 msg;
		unsigned int count[5];
	} action;
	union {
		Out495a80 msg;
		float ratios[5];
	} extra;
	_dummy_reg_45 &= 0;

	(void) unused;
	left = 5;
	keep[0] = 0x3a;
	keep[1] = 0x1a;
	keep[2] = 0x17;
	keep[3] = 0x18;
	keep[4] = 0x19;
	if (mode != 0) {
		return 0;
	}
	if (*(int*) (actorEntity + 0x170) == 0 && actorEntity[2] != 3) {
		if (0) {
		}
		extra.msg.mode = 0;
		extra.msg.f1 = 0;
		extra.msg.f2 = 0;
		extra.msg.f5 = 0x3f28f5c3;
		action.msg.mode = 0;
		action.msg.f2 = 0;
		action.msg.f1 = 0;
		r = ai_SelectBestMethod(4, *(unsigned short*) actorEntity, 1, &extra.msg, &action.msg);
		if (r != 0) {
			*(Out495a80*) out1 = extra.msg;
			*(Out495a80*) out2 = action.msg;
		}
		return r;
	}
	if (he_StartHandlungSearch(2, 2, *(unsigned short*) actorEntity, 0, 0x60) != 0) {
		return 0;
	}
	if (*out1 == 0x0e) {
		int slot;
		float f;

		i = *(int*) (out1 + 4);
		for (k = 0; k < 0x88; k++) {
			buf[k] = 0;
		}
		buf[0] = 1;
		r = gm_CheckPrivilege(i[keep], actorEntity, buf);
		f = (r & 2) ? (-1.0f) : 0.0f;
		_cond_989 = (*(unsigned char*) (actorEntity + i + 0x80) < 0x2a);
		if (_cond_989) {
			slot = 1;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0x54) {
			slot = 2;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0x7e) {
			slot = 4;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0xa8) {
			slot = 6;
		}
		else if (*(unsigned char*) (actorEntity + i + 0x80) < 0xd2) {
			slot = 9;
		}
		else {
			slot = 12;
		}
		/* native: fild; fadd; call _ftol (0x64d228) */
		slot = ((float) slot + f);
		if (slot < *(int*) (actorEntity + _mk_17)) {
			return 0;
		}
		if ((float) *(unsigned char*) (actorEntity + i + 0x80) == 252.0f) {
			return 0;
		}
		*(int*) (out1 + 0x10) = slot;
		return 4;
	}
	for (i = 0; i < 5u; i++) {
		float f;

		for (k = 0; k < 0x88; ++k) {
			buf[k] = 0;
		}
		buf[0] = 1;
		used[i] = 1;
		action.count[i] = gm_GetCitySkillAverage(i) & 0xff;
		if (action.count[i] == 0) {
			action.count[i] = 0xfc;
		}
		r = gm_CheckPrivilege(keep[i], actorEntity, buf);
		f = (r & 2) ? (-1.0f) : 0.0f;
		if (*(unsigned char*) (actorEntity + 0x80 + i) < 0x2a) {
			weight[i] = 1;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0x54) {
			weight[i] = 2;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0x7e) {
			weight[i] = 4;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0xa8) {
			weight[i] = 6;
		}
		else if (*(unsigned char*) (actorEntity + 0x80 + i) < 0xd2) {
			weight[i] = 9;
		}
		else {
			weight[i] = 12;
		}
		/* native: fild qword; fadd; call _ftol (0x64d228) */
		weight[i] = ((float) weight[i] + f);
		if (weight[i] > *(unsigned int*) (actorEntity + 0x194)) {
			used[i] = 0;
			left--;
		}
		else if ((float) *(unsigned char*) (actorEntity + 0x80 + i) == 252.0f) {
			used[i] = 0;
			left--;
		}
		else {
			extra.ratios[i] = (float) *(unsigned char*) (actorEntity + 0x80 + i) / (float) (action).count[i];
		}
	}
	if (left == 0) {
		return 0;
	}
	i = gm_RandomMod(5);
_loop_735:
	if (!(used[i] == 0)) {
		goto _end_735;
	}
	i = (i + 1) % 5;
	goto _loop_735;
_end_735:;
	if (actorEntity[2] == 3) {
		if (i == 4) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 4) == 0) {
				return 0;
			}
		}
		else if (i == 3) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 8) == 0) {
				if (0) {
				}
				return 0;
			}
		}
		else if (i == 2) {
			if ((2 & (*(unsigned char*) (actorEntity + 0x1e8))) == 0) {
				return 0;
			}
		}
		goto fill;
	}
	if (i > 1) {
		int slot;

		if (i == 4) {
			slot = 0x15;
		}
		else {
			slot = 0x17 - (i == 3 ? 0 : 3);
		}
		if (gm_QueryEntities(*(int*) (*(char**) (actorEntity + 0x170) + 0x5d), 1, 0, slot) == 0) {
			extra.msg.mode = 2;
			extra.msg.f1 = slot;
			extra.msg.f2 = 1;
			extra.msg.f5 = 0x3ee147ae;
			action.msg.mode = 4;
			action.msg.f2 = 1;
			action.msg.f1 = *(int*) (*(char**) (actorEntity + 0x170) + 1);
			r = ai_SelectBestMethod(4, *(unsigned short*) actorEntity, 1, &extra.msg, &action.msg);
			_cond_378 = (r != 0);
			if (_cond_378) {
				*(Out495a80*) out1 = extra.msg;
				*(Out495a80*) out2 = action.msg;
			}
			return r;
		}
	}
fill:
	*(unsigned char*) out1 = 0x0e;
	*(int*) (out1 + 4) = i;
	*(int*) (out1 + 0x10) = weight[i];
	return 4;
}
