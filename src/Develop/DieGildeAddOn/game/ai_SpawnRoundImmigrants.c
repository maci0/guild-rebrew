/*
 * Reconstruction of the native body at 0x00547770.
 *
 * Building-mix driven economic command selection. The function counts 256
 * building records by type and ownership, derives a command slot from the
 * world counter modulo five, applies randomised thresholds to pick one of the
 * counted groups, then creates or polls the request and serialises the
 * resulting command.
 *
 * The five case blocks share a shape: a mask of scarce-group bits, an optional
 * zero-count mask, a random pick against the threshold, then one command per
 * set bit.
 */

#include <string.h>
extern float flt_4_0;

typedef int i32;
typedef unsigned int u32;
typedef unsigned short u2;
typedef unsigned char u8;
typedef unsigned int u4;

typedef struct { u8 kind; u8 unknown01[0x246]; u8 level; u8 unknown248[5]; } BuildingProtoEntry;
extern u8* lpGebaeudePROT;
extern char* lpGebaeudeINST;
extern char* gm_CityEntity;
extern int gm_DifficultyLevel;
extern int gm_GameTime;
extern unsigned char gm_ActiveTownIndex;

extern void *memset(void *p, int v, u32 n);
int rand(void);

int gm_RandomMod();
float gm_RandomFloat01();
int cm_GetCommandStatus();
int cm_GetCommandResult();
int cm_BeginPacketFieldDelta();
int cm_AppendPacketFieldDelta();
int cm_RequestAllocSpieler();
int cm_RequestMoveCredits();
int cm_RequestChangeAttribute();
int gm_GetRangeStatId();
int gm_CalculateGebaeudeValue();
int gm_GetTypeProductValue();
int cm_StepCommandQueue();
int gm_ReplenishPersonFunds();

#define REC_SIZE 0xa9

#define FIND_REC(T)                                                          \
    rp = (u8*) lpGebaeudeINST;                                                   \
    tb = lpGebaeudePROT;                                                   \
    wp = (u2*) gm_CityEntity;                                                   \
    for (m = 0; m < 0x100; m++, rp += REC_SIZE) {                            \
        if (*rp != 0) {                                                      \
            q = (u8*) &((BuildingProtoEntry*) tb)[*rp];                                 \
            if (*q == (T)) {                                                 \
                w = *(u2 *)(rp + 0x27);                                      \
                if ((w == 0xffff) || (w == *wp)) {                           \
                    break;                                                   \
                }                                                            \
            }                                                                \
        }                                                                    \
    }

#if defined(REBREW_GOLDDE)
#define IMM_SLOT_F0C   0x79cd4c
#else
#define IMM_SLOT_F0C   0x7f4cac
#endif

/* ADDRESS: GOLDTL 0x00547770 */
/* ADDRESS: GOLD 0x0053f910 */
/* ADDRESS: GOLDDE 0x0052dcd0 */
void ai_SpawnRoundImmigrants(void)
{
	int cnt2[33];
	int cnt[33];
	float thr;
	int n7a;
	int n7b;
	int sel;
	int sw;
	int a;
	int b;
	int c;
	int wi;
	int j;
	int m;
	int u;
	int e2;
	int lvl;
	int* p;
	int cm_RequestMoveCredits(int, int, u8, int);
	int r;
	int v;
	float p1;
	float p2;
	float p3;
	float p4;
	u8* rp;
	u8* tb;
	u8* q;
	u8 t;
	u2 w;
	u2* wp;
	int msk;
	int zer;
	u2 v2;

	wi = gm_DifficultyLevel;
	n7b = 0;
	n7a = 0;
	sel = 0;
	if (wi > 4) {
		wi = 4;
	}
	if (wi <= 0) {
		wi = 0;
	}
	a = gm_GameTime / 4 + 1;
	thr = (float) a / ((float) a + ((float*) &flt_4_0)[wi]);
	gm_ReplenishPersonFunds();
	memset(cnt, 0, 0x84);
	memset(cnt2, 0, 0x84);
	rp = (u8*) lpGebaeudeINST;
	tb = lpGebaeudePROT;
	for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
		if (*rp != 0) {
			q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
			if (*q < 0x21) {
				cnt[*q]++;
				wp = (u2*) gm_CityEntity;
				w = *(u2*) (rp + 0x27);
				tb = lpGebaeudePROT;
				if ((w == 0xffff) || (w == *wp)) {
					cnt2[*q]++;
				}
				else if (*q == 7) {
					if (*(u8*) ((u32) w * 0x21c + IMM_SLOT_F0C) == 0) {
						n7a++;
					}
					else {
						n7b++;
					}
				}
			}
		}
	}
	sw = gm_GameTime % 5;
	if (sw == 1) {
		a = cnt[4] - cnt2[4];
		c = cnt[16] - cnt2[16];
		b = cnt[19] - cnt2[19];
		msk = 0;
		zer = 0;
		if (a < 3) {
			msk |= 1;
		}
		if (a == 0) {
			zer |= 1;
		}
		if (b < 3) {
			msk |= 2;
		}
		if (b == 0) {
			zer |= 2;
		}
		if (c < 3) {
			msk |= 4;
		}
		if (c == 0) {
			zer |= 4;
		}
		if (zer != 0) {
			r = (u2) gm_RandomMod(3);
			j = 3;
			while (j != 0) {
				if ((msk & (1 << r)) != 0) {
					sel = msk = 1 << r;
					break;
				}
				j--;
				r = (r + 1) % 3;
			}
		}
		else {
			if (gm_RandomFloat01() > thr) {
				return;
			}
			if (a + c > b * 2) {
				if ((msk & 2) != 0) {
					sel = 2;
					goto L_24a;
				}
			}
			if (a + c < b * 2) {
				if (a < c) {
					if ((msk & 1) != 0) {
						sel = 1;
						goto L_24a;
					}
				}
				else if ((msk & 4) != 0) {
					sel = 4;
					goto L_24a;
				}
			}
			else {
				sel = 1 << gm_RandomMod(3);
			}
		}
	L_24a:
		if ((sel & msk) != 0) {
			if (sel == 1) {
				if (cnt[4] < 3) {
					e2 = gm_GetTypeProductValue(0xb) * 2;
					lvl = 6;
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (4)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(0xb, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (sel == 2) {
				if (cnt[19] < 3) {
					e2 = gm_GetTypeProductValue(0x2c) * 2;
					lvl = 0x39;
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x13)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(0xa, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else {
				lvl = 0x2d;
				e2 = gm_GetTypeProductValue(0x27) * 2;
			}
			u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, 0);
			if (u != -1) {
				while (1) {
					if (cm_GetCommandStatus(u) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(u) == 1) {
				int two = 2;
				p = (int*) cm_GetCommandResult(u);
				cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
				cm_BeginPacketFieldDelta(p, p[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
				return;
			}
		}
		return;
	}
	else if (sw == 2) {
		p1 = cnt[18] > 0 ? (float) cnt2[18] / (float) cnt[18] : 0.0f;
		p2 = cnt[21] > 0 ? (float) cnt2[21] / (float) cnt[21] : 0.0f;
		p3 = cnt[20] > 0 ? (float) cnt2[20] / (float) cnt[20] : 0.0f;
		p4 = cnt[14] > 0 ? (float) cnt2[14] / (float) cnt[14] : 0.0f;
		sel = 0;
		zer = 0;
		if ((cnt[18] < 3) || (p1 >= 0.5f)) {
			sel |= 1;
			if (cnt[18] == 0) {
				zer |= 1;
			}
		}
		if ((cnt[21] < 3) || (p2 >= 0.5f)) {
			sel |= 2;
			if (cnt[21] == 0) {
				zer |= 2;
			}
		}
		if ((cnt[20] < 3) || (p3 >= 0.5f)) {
			sel |= 4;
			if (cnt[20] == 0) {
				zer |= 4;
			}
		}
		if ((cnt[14] < 3) || (p4 >= 0.5f)) {
			sel |= 8;
			if (cnt[14] == 0) {
				zer |= 8;
			}
		}
		if (zer != 0) {
			sel = zer;
		}
		else {
			if (gm_RandomFloat01() > thr) {
				return;
			}
			r = (u2) gm_RandomMod(4);
			j = 4;
			while (j != 0) {
				if ((sel & (1 << r)) != 0) {
					sel = 1 << r;
					break;
				}
				j--;
				r = (r + 1) % 4;
			}
		}
		for (j = 0; j < 4; j++) {
			if (sel == 0) {
				return;
			}
			r = sel & (1 << j);
			if (r == 1) {
				if (cnt[18] < 3) {
					e2 = gm_GetTypeProductValue(0x29) * 2;
					lvl = gm_GetRangeStatId(1, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x12)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(1, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 2) {
				if (cnt[21] < 3) {
					e2 = gm_GetTypeProductValue(0x32) * 2;
					lvl = gm_GetRangeStatId(3, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x15)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(3, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 4) {
				if (cnt[20] < 3) {
					e2 = gm_GetTypeProductValue(0x2f) * 2;
					lvl = gm_GetRangeStatId(2, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x14)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(2, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 8) {
				if (cnt[14] < 3) {
					e2 = gm_GetTypeProductValue(0x21) * 2;
					lvl = gm_GetRangeStatId(5, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0xe)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(5, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, gm_RandomMod(2));
			if (u != -1) {
				while (1) {
					if (cm_GetCommandStatus(u) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(u) == 1) {
				int two = 2;
				p = (int*) cm_GetCommandResult(u);
				cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
				cm_BeginPacketFieldDelta(p, p[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	else if (sw == 3) {
		p1 = cnt[8] > 0 ? (float) cnt2[8] / (float) cnt[8] : 0.0f;
		p2 = cnt[22] > 0 ? (float) cnt2[22] / (float) cnt[22] : 0.0f;
		sel = 0;
		zer = 0;
		if ((cnt[8] < 3) || (p1 >= 0.5f)) {
			sel |= 1;
			if (cnt[8] == 0) {
				zer |= 1;
			}
		}
		if ((cnt[22] < 3) || (p2 >= 0.5f)) {
			sel |= 2;
			if (cnt[22] == 0) {
				zer |= 2;
			}
		}
		if (zer != 0) {
			sel = zer;
		}
		else {
			if (gm_RandomFloat01() > thr) {
				return;
			}
			r = (u2) gm_RandomMod(2);
			j = 2;
			while (j != 0) {
				if ((sel & (1 << r)) != 0) {
					sel = 1 << r;
					break;
				}
				j--;
				r = (r + 1) % 2;
			}
		}
		for (j = 0; j < 2; j++) {
			if (sel == 0) {
				return;
			}
			r = sel & (1 << j);
			if (r == 1) {
				if (cnt[8] < 3) {
					e2 = gm_GetTypeProductValue(0x17) * 2;
					lvl = gm_GetRangeStatId(6, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (8)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(6, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 2) {
				if (cnt[22] < 3) {
					e2 = gm_GetTypeProductValue(0x35) * 2;
					lvl = gm_GetRangeStatId(4, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x16)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(4, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, gm_RandomMod(2));
			if (u != -1) {
				while (1) {
					if (cm_GetCommandStatus(u) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(u) == 1) {
				int two = 2;
				p = (int*) cm_GetCommandResult(u);
				cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
				cm_BeginPacketFieldDelta(p, p[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	else if (sw == 0) {
		p1 = cnt[9] > 0 ? (float) cnt2[9] / (float) cnt[9] : 0.0f;
		p2 = cnt[5] > 0 ? (float) cnt2[5] / (float) cnt[5] : 0.0f;
		sel = 0;
		zer = 0;
		v = (u2) gm_RandomMod(2);
		if ((cnt[9] < 2) || (p1 >= 0.5f)) {
			sel |= 1;
			if (cnt[9] == 0) {
				zer |= 1;
			}
		}
		if ((cnt[7] < 2) || ((cnt[7] < 3) && ((n7a == 0) || (n7b == 0)))) {
			sel |= 2;
			if (cnt[7] == 0) {
				zer |= 2;
			}
		}
		if ((cnt[5] < 2) || (p2 >= 0.5f)) {
			sel |= 4;
			if (cnt[5] == 0) {
				zer |= 4;
			}
		}
		if (zer != 0) {
			sel = zer;
		}
		else {
			if (gm_RandomFloat01() > thr) {
				return;
			}
			r = (u2) gm_RandomMod(3);
			j = 3;
			while (j != 0) {
				if ((sel & (1 << r)) != 0) {
					sel = 1 << r;
					break;
				}
				j--;
				r = (r + 1) % 3;
			}
		}
		for (j = 0; j < 3; j++) {
			if (sel == 0) {
				return;
			}
			r = sel & (1 << j);
			if (r == 1) {
				if (cnt[9] < 2) {
					e2 = gm_GetTypeProductValue(0x1a) * 2;
					lvl = gm_GetRangeStatId(8, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (9)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(8, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 2) {
				if (n7a < n7b) {
					v = 0;
				}
				else if (n7a > n7b) {
					v = 1;
				}
				rp = (u8*) lpGebaeudeINST;
				tb = lpGebaeudePROT;
				wp = (u2*) gm_CityEntity;
				for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
					if (*rp != 0) {
						q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
						if (*q == (7)) {
							w = *(u2*) (rp + 0x27);
							if ((w == 0xffff) || (w == *wp)) {
								goto Lf7found;
							}
						}
					}
				}
				goto Lf7fallback;
			Lf7found:
				e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
				lvl = gm_GetRangeStatId(7, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				if (j < 0x100) {
					goto Lf7alloc;
				}
			Lf7fallback:
				if (cnt[7] < 2) {
					e2 = gm_GetTypeProductValue(0x14) * 2;
					lvl = gm_GetRangeStatId(7, 1);
				}
				else {
					e2 = gm_GetTypeProductValue(0x15) * 2;
					lvl = gm_GetRangeStatId(7, 3);
				}
			Lf7alloc:;
			}
			else if (r == 4) {
				if (cnt[5] < 1) {
					e2 = gm_GetTypeProductValue(0xe) * 2;
					lvl = gm_GetRangeStatId(9, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (5)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(9, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, gm_RandomMod(2));
			if (u != -1) {
				while (1) {
					if (cm_GetCommandStatus(u) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(u) == 1) {
				int two = 2;
				p = (int*) cm_GetCommandResult(u);
				cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
				cm_BeginPacketFieldDelta(p, p[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_AppendPacketFieldDelta(1, 1, 0xc, &v);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	else if (sw == 4) {
		p1 = cnt[32] > 0 ? (float) cnt2[32] / (float) cnt[32] : 0.0f;
		p2 = cnt[31] > 0 ? (float) cnt2[31] / (float) cnt[31] : 0.0f;
		p3 = cnt[29] > 0 ? (float) cnt2[29] / (float) cnt[29] : 0.0f;
		sel = 0;
		zer = 0;
		if ((cnt[32] < 3) || (p1 >= 0.5f)) {
			sel |= 1;
			if (cnt[32] == 0) {
				zer |= 1;
			}
		}
		if ((cnt[31] < 3) || (p2 >= 0.5f)) {
			sel |= 2;
			if (cnt[31] == 0) {
				zer |= 2;
			}
		}
		if ((cnt[29] < 3) || (p3 >= 0.5f)) {
			sel |= 4;
			if (cnt[29] == 0) {
				zer |= 4;
			}
		}
		if (zer != 0) {
			sel = zer;
		}
		else {
			if (gm_RandomFloat01() > thr) {
				return;
			}
			r = (u2) gm_RandomMod(3);
			j = 3;
			while (j != 0) {
				if ((sel & (1 << r)) != 0) {
					sel = 1 << r;
					break;
				}
				j--;
				r = (r + 1) % 3;
			}
		}
		for (j = 0; j < 3; j++) {
			if (sel == 0) {
				return;
			}
			v2 = 0;
			r = sel & (1 << j);
			if (r == 1) {
				v2 = gm_RandomMod(2);
				if (cnt[32] < 3) {
					e2 = gm_GetTypeProductValue(0x51) * 2;
					lvl = gm_GetRangeStatId(0xf, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x20)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(0xf, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 2) {
				if (cnt[31] < 3) {
					e2 = gm_GetTypeProductValue(0x4e) * 2;
					lvl = gm_GetRangeStatId(0xe, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x1f)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(0xe, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else if (r == 4) {
				if (cnt[29] < 3) {
					e2 = gm_GetTypeProductValue(0x48) * 2;
					lvl = gm_GetRangeStatId(0xd, 1);
				}
				else {
					rp = (u8*) lpGebaeudeINST;
					tb = lpGebaeudePROT;
					wp = (u2*) gm_CityEntity;
					for (j = 0; j < 0x100; j++, rp += REC_SIZE) {
						if (*rp != 0) {
							q = (u8*) &((BuildingProtoEntry*) tb)[*rp];
							if (*q == (0x1d)) {
								w = *(u2*) (rp + 0x27);
								if ((w == 0xffff) || (w == *wp)) {
									break;
								}
							}
						}
					}
					m = j;
					if (m >= 0x100) {
						return;
					}
					e2 = gm_CalculateGebaeudeValue(rp, 0x64) * 2;
					lvl = gm_GetRangeStatId(0xd, (u32) ((BuildingProtoEntry*) q)->level * 2 - 1);
				}
			}
			else {
				continue;
			}
			u = cm_RequestAllocSpieler(4, -1, -1, gm_RandomMod(4) + 0xf, -1, lvl, 0, v2);
			if (u != -1) {
				while (1) {
					if (cm_GetCommandStatus(u) != 0) {
						break;
					}
					cm_StepCommandQueue();
				}
			}
			if (cm_GetCommandStatus(u) == 1) {
				int two = 2;
				p = (int*) cm_GetCommandResult(u);
				cm_RequestMoveCredits(p[1], -1, gm_ActiveTownIndex, e2);
				cm_BeginPacketFieldDelta(p, p[1]);
				cm_AppendPacketFieldDelta(1, 1, 0xd, &two);
				cm_RequestChangeAttribute();
			}
		}
		return;
	}
	return;
}
