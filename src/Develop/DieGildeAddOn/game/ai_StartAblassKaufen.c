#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern unsigned char gm_ActiveTownIndex;

int __cdecl gm_SumStraftatSeverity(int);
int __cdecl gm_CountStraftatenForEntity(int);
unsigned short __cdecl gm_RandomMod(int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_AddObjekt(void);
int __cdecl gm_GetSeasonTreasury(char*, unsigned char);
#include "Develop/DieGildeAddOn/game/spiel.h"
float __cdecl gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
int __cdecl gm_HasActiveSpecialObject(void*, int);

#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#define MINV(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x0049c310 */
/* ADDRESS: GOLDDE 0x0048ad50 */
int __cdecl ai_StartAblassKaufen(int unused, char* e, int busy, char* out, char* kind)
{
	int v1;
	int funds;
	char* list[8];
	int v2;
	int n;
	int h;
	int amt;
	char* p;
	char* t;
	float f1;

	if (busy == 0 && (*(unsigned int*) (e + 4) & 3) == (unsigned int)((*(int*)&gm_GameTime) % 4) &&
	    (*(unsigned int*) (e + 4) & 7) == (unsigned int)(((*(int*)&gm_GameTimeHour) & 0xffff) % 8)) {
		v1 = gm_SumStraftatSeverity(*(int*) (e + 4));
		v2 = gm_CountStraftatenForEntity(*(int*) (e + 4));
		if (gm_RandomMod(8) + 8 <= v1) {
			n = 0;
			p = gm_StartFilteredEntitySearch(1, 5, 7);
			if (p != 0) {
				do {
					if (((BUILDING_RECORD*) p)->slot_index.u16 != 0xffff &&
					    ((BUILDING_RECORD*) p)->slot_index.u16 != *(unsigned short*) e && !(p[0x5a] & 1)) {
						list[n] = p;
						n++;
					}
					p = gm_FindNextFilteredEntity();
				} while (p != 0);
				if (n != 0) {
					t = list[gm_RandomMod(n)];
					if (*(int*) (e + 0x194) < 4) {
						funds = gm_GetSeasonTreasury(e, gm_ActiveTownIndex);
						f1 = gm_CalcPersonWealth(*(unsigned short*) e) * 0.005f;
						amt = (v1 * ((200.0f - gm_CalcEntityFavor(*(unsigned short*) e,
							*(unsigned short*) (t + 0x27), 1)) * 0.01f) * f1);
						amt = (int) MINV(MAXV(amt * 0.01, 3200.0), 320000.0);
						if (gm_HasActiveSpecialObject(e, 0x2c6) != 0) {
							amt /= 2;
						}
						if (!(amt > funds * 0.44f)) {
							if (v2 <= 1) {
								v2 = 1;
							}
							out[0] = 4;
							*(int*) (out + 4) = *(int*) (t + 1);
							*(int*) (out + 0x10) = amt;
							*(float*) (out + 0x14) = v2;
							*kind = 0x12;
							return 0x26;
						}
					} else {
						h = *(int*) (e + 0x194) / 2;
						h += h & 1;
						amt = h / 2;
						if (amt > v2) {
							amt = v2;
							h = v2 * 2;
						}
						out[0] = 4;
						*(int*) (out + 4) = *(int*) (t + 1);
						*(int*) (out + 0x10) = h;
						*(float*) (out + 0x14) = amt;
						*kind = 0xf;
						return 0x26;
					}
				}
			}
		}
	}
	return 0;
}
