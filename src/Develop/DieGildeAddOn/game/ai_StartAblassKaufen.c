#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/building_record.h"
extern pos14_7f4c00 gm_GameTime;

unsigned short gm_RandomMod(int);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
int gm_GetSeasonTreasury(char*, unsigned char);
#include "Develop/DieGildeAddOn/game/spiel.h"
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int gm_HasActiveSpecialObject(void*, int);

#define MAXV(a, b) ((a) > (b) ? (a) : (b))
#define MINV(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x0049c310 */
/* ADDRESS: GOLDDETL 0x0048ad50 */
/* ADDRESS: GOLDDE 0x0049c8e0 */
int ai_StartAblassKaufen(int unused, char* e, int busy, char* out, char* kind)
{
	int crime_severity;
	int funds;
	char* list[8];
	int crime_count;
	int n;
	int h;
	int amt;
	char* p;
	char* t;
	float wealth_scale;

	if (busy == 0 && (*(unsigned int*) (e + 4) & 3) == (unsigned int) ((*(int*) &gm_GameTime) % 4) &&
		(*(unsigned int*) (e + 4) & 7) == (unsigned int) (((*(int*) &gm_GameTimeHour) & 0xffff) % 8)) {
		crime_severity = gm_SumStraftatSeverity(*(int*) (e + 4));
		crime_count = gm_CountStraftatenForEntity(*(int*) (e + 4));
		if (gm_RandomMod(8) + 8 <= crime_severity) {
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
						wealth_scale = gm_CalcPersonWealth(*(unsigned short*) e) * 0.005f;
						amt =
							(crime_severity *
							 ((200.0f - gm_CalcEntityFavor(*(unsigned short*) e, *(unsigned short*) (t + 0x27), 1)) *
							  0.01f) *
							 wealth_scale);
						amt = (int) MINV(MAXV(amt * 0.01, 3200.0), 320000.0);
						if (gm_HasActiveSpecialObject(e, 0x2c6) != 0) {
							amt /= 2;
						}
						if (!(amt > funds * 0.44f)) {
							if (crime_count <= 1) {
								crime_count = 1;
							}
							out[0] = 4;
							*(int*) (out + 4) = *(int*) (t + 1);
							*(int*) (out + 0x10) = amt;
							*(float*) (out + 0x14) = crime_count;
							*kind = 0x12;
							return 0x26;
						}
					}
					else {
						h = *(int*) (e + 0x194) / 2;
						h += h & 1;
						amt = h / 2;
						if (amt > crime_count) {
							amt = crime_count;
							h = crime_count * 2;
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
