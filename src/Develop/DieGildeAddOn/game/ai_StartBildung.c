#include <string.h>

typedef struct {
	unsigned char mode;
	unsigned char pad0[3];
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} Out495a80;

int ai_SelectBestMethod(int, int, int, Out495a80*, Out495a80*);
int gm_CheckPrivilege(int, char*, int*);
unsigned char gm_GetCitySkillAverage(int);
int gm_QueryEntities(int, int, int, int);
int he_StartHandlungSearch(int, int, int, int, int);
unsigned short gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x00495a80 */
/* ADDRESS: GOLDDETL 0x00484520 */
/* ADDRESS: GOLDDE 0x004960b0 */
int ai_StartBildung(int unused, char* actorEntity, int mode, char* out1, char* out2)
{
	int left;
	unsigned int i;
	int sel;
	int r;
	int keep[5];
	int used[5];
	unsigned int weight[5];
	int buf[0x88];
	union {
		struct {
			Out495a80 extra, action;
		} msg;
		struct {
			float ratios[6];
			unsigned int count[6];
		} arr;
	} u;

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
		u.msg.extra.mode = 0;
		u.msg.extra.f1 = 0;
		u.msg.extra.f2 = 0;
		u.msg.extra.f5 = 0x3f28f5c3;
		u.msg.action.mode = 0;
		u.msg.action.f1 = 0;
		u.msg.action.f2 = 0;
		r = ai_SelectBestMethod(4, *(unsigned short*) actorEntity, 1, &u.msg.extra, &u.msg.action);
		if (r != 0) {
			*(Out495a80*) out1 = u.msg.extra;
			*(Out495a80*) out2 = u.msg.action;
		}
		return r;
	}
	if (he_StartHandlungSearch(2, 2, *(unsigned short*) actorEntity, 0, 0x60) != 0) {
		return 0;
	}
	if (*out1 == 0x0e) {
		int slot;
		float f;

		memset(buf, 0, sizeof(buf));
		i = *(int*) (out1 + 4);
		buf[0] = 1;
		r = gm_CheckPrivilege(keep[i], actorEntity, buf);
		f = (r & 2) ? (-1.0f) : 0.0f;
		if (*(unsigned char*) (actorEntity + i + 0x80) < 0x2a) {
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
		if (slot < *(int*) (actorEntity + 0x194)) {
			return 0;
		}
		if ((float) *(unsigned char*) (actorEntity + i + 0x80) == 252.0f) {
			return 0;
		}
		*(int*) (out1 + 0x10) = slot;
		return 4;
	}
	for (i = 0; (unsigned int) i < 5; i++) {
		float f;
		float fv;

		memset(buf, 0, sizeof(buf));
		buf[0] = 1;
		used[i] = 1;
		u.arr.count[i] = gm_GetCitySkillAverage(i);
		if (u.arr.count[i] == 0) {
			u.arr.count[i] = 0xfc;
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
		else {
			fv = (float) *(unsigned char*) (actorEntity + 0x80 + i);
			if (fv == 252.0f) {
				used[i] = 0;
				left--;
			}
			else {
				u.arr.ratios[i] = fv / (float) u.arr.count[i];
			}
		}
	}
	if (left == 0) {
		return 0;
	}
	sel = gm_RandomMod(5);
	while (used[sel] == 0) {
		sel = (sel + 1) % 5;
	}
	if (actorEntity[2] == 3) {
		if (sel == 4) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 4) == 0) {
				return 0;
			}
		}
		else if (sel == 3) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 8) == 0) {
				return 0;
			}
		}
		else if (sel == 2) {
			if ((*(unsigned char*) (actorEntity + 0x1e8) & 2) == 0) {
				return 0;
			}
		}
		goto fill;
	}
	if (sel > 1) {
		int slot;

		if (sel == 4) {
			slot = 0x15;
		}
		else {
			slot = (sel == 3) ? 0x17 : 0x14;
		}
		if (gm_QueryEntities(*(int*) (*(char**) (actorEntity + 0x170) + 0x5d), 1, 0, slot) == 0) {
			u.msg.extra.mode = 2;
			u.msg.extra.f1 = slot;
			u.msg.extra.f2 = 1;
			u.msg.extra.f5 = 0x3ee147ae;
			u.msg.action.mode = 4;
			u.msg.action.f1 = *(int*) (*(char**) (actorEntity + 0x170) + 1);
			u.msg.action.f2 = 1;
			r = ai_SelectBestMethod(4, *(unsigned short*) actorEntity, 1, &u.msg.extra, &u.msg.action);
			if (r != 0) {
				*(Out495a80*) out1 = u.msg.extra;
				*(Out495a80*) out2 = u.msg.action;
			}
			return r;
		}
	}
fill:
	*(unsigned char*) out1 = 0x0e;
	*(int*) (out1 + 4) = sel;
	*(int*) (out1 + 0x10) = weight[sel];
	return 4;
}
