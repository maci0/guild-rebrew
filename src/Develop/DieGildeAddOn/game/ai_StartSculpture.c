int ai_CheckSculptureEligibility(char* e, unsigned short** out);
int he_StartHandlungSearch(int, int, int, int, int);
int gm_GetTypeProductValue(int k);
int gm_CalcBuildingCost(char* e, int k);
int gm_SumQueryEntryValues(int a, char b);
int ai_PrepareBuildSite(int action, char* e, int a, char* b, char* c, int d);
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);
int __ftol(void);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct { unsigned char unknown00[0x247]; unsigned char level; unsigned char unknown248[5]; } BUILDING_ROW;
typedef struct Rec6 {
	int v[6];
} Rec6;

/* ADDRESS: GOLDTL 0x0048e850 */
/* ADDRESS: GOLDDE 0x0047d720 */
int ai_StartSculpture(int action, char* ent, char* opt, char* out1, char* out2)
{
	Rec6 rec1;
	Rec6 rec2;
	int c;
	char* e;
	int need;
	int have;
	int d;
	Rec6* second;

	e = ent;
	if (ai_CheckSculptureEligibility(ent, (unsigned short**) &ent) != 0) {
		if (opt == 0 && (action == 0x43 || action == 0)) {
			if (he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) e) == 0) {
				if (ent != 0) {
					c = *(unsigned char*) ent;
					if (((BUILDING_PROTOTYPE*)lpGebaeudePROT)[c].level < 3
						&& (*(unsigned char*) (ent + 0x5a) & 0x41) == 0) {
						*(rec2.v + 1) = c + 1;
						*(rec2.v + 2) = 1;
						*(unsigned char*) rec1.v = 4;
						*(rec1.v + 1) = *(int*) (ent + 1);
						*(rec1.v + 2) = 1;
						need = ((float) gm_GetTypeProductValue(c + 1) * 0.3f);
						if (ai_PrepareBuildSite(action, e, 0, (char*) rec2.v, (char*) rec1.v, 0) != 0) {
							have = ((float) gm_SumQueryEntryValues(*(int*) (e + 0x178), gm_ActiveTownIndex) * 0.5f);
							if (have < need) {
								d = need - have;
								if ((float) d / (float) need < 0.25f) {
									*(unsigned char*) out1 = 0x12;
									*(int*) (out1 + 8) = d;
									return ((int (*)(int a, char* e, int b, char* out1, char* out2)) ai_StartKreditNehmen)(0x43, e, 0, out1, out2);
								}
							} else {
								*(Rec6*) out1 = rec2;
								second = &rec1;
								goto done;
							}
						}
					}
				} else {
					*(unsigned char*) rec1.v = 5;
					*(rec1.v + 1) = 0x54;
					*(rec1.v + 2) = 1;
					if (ai_PrepareBuildSite(action, e, 0, (char*) rec1.v, (char*) rec2.v, 1) != 0) {
						need = gm_CalcBuildingCost(e, *(rec1.v + 1));
						have = ((float) gm_SumQueryEntryValues(*(int*) (e + 0x178), gm_ActiveTownIndex) * 0.5f);
						if (have < need) {
							d = need - have;
							if ((float) d / (float) need < 0.25f) {
								*(unsigned char*) out1 = 0x12;
								*(int*) (out1 + 8) = d;
								return ((int (*)(int a, char* e, int b, char* out1, char* out2)) ai_StartKreditNehmen)(0x43, e, 0, out1, out2);
							}
						} else {
							*(Rec6*) out1 = rec1;
							second = &rec2;
							goto done;
						}
					}
				}
			}
		}
	}
	return 0;
done:
	*(Rec6*) out2 = *second;
	return 0x43;
}
