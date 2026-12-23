extern char gm_GameTimeHour[];
static const float flt_0_05 = 0.05f;
static const float flt_0_5 = 0.5f;
/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_method_result.h"
/* clang-format on */
typedef struct Rec18 {
	char pad0[8];
	unsigned char x8;
	char pad9[0xf];
} Rec18;

typedef struct Bld24d {
	char pad0[0x247];
	unsigned char x247;
	char pad248[5];
} Bld24d;

extern unsigned char* lpGebaeudePROT;

int gm_AccumulateTyped2(void*);
void* gm_StartFilteredEntitySearch(int, ...);
void* gm_FindNextFilteredEntity(void);
void* gm_QueryEntities(int, ...);
unsigned short gm_RandomMod(unsigned short);
double gm_RandomFloat01(void);
int amt_GetRoleTemplate(int, Rec18*);
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode);

/* ADDRESS: GOLDTL 0x004ab1a0 */
/* ADDRESS: GOLDDETL 0x004994e0 */
/* ADDRESS: GOLDDE 0x004ab080 */
int ai_FindDunkleEckeStraftat(unsigned short* subject, AM_METHOD_RESULT* firstMessage, AM_METHOD_RESULT* secondMessage)
{
	Rec18 rec;
	int found[16];
	int* pair;
	int total;
	int val;
	int n;
	int i;
	int k;
	int tries;
	int g;
	unsigned int out2;
	unsigned int out1;
	unsigned char* ent;
	unsigned char* obj;

	if ((*(unsigned int*) ((char*) subject + 0x1cc) & 0x2000000) == 0) {
		g = *(unsigned int*) &gm_GameTimeHour;
		if ((unsigned short) g >= 0x15 && (g & 0xffff) % 3 == *(unsigned int*) ((char*) subject + 4) % 3) {
			total = gm_AccumulateTyped2(subject);
			for (k = 0; k < 16; k++) {
				found[k] = 0;
			}
			n = 0;
			ent = gm_StartFilteredEntitySearch(1, 5, 0x16);
			if (ent != 0) {
				do {
					if (*(unsigned short*) (ent + 0x27) != 0xffff && *(unsigned short*) (ent + 0x27) != *subject &&
						((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*ent].level > 1 &&
						(obj = gm_QueryEntities(*(unsigned int*) (ent + 0x5d), 1, 0, 0x120)) != 0 &&
						(obj = gm_QueryEntities(*(unsigned int*) (obj + 0x14), 1, 0, 300)) != 0) {
						found[n * 2] = (int) ent;
						found[n * 2 + 1] = (int) obj;
						n++;
					}
					ent = gm_FindNextFilteredEntity();
				} while (ent != 0);
				if (n != 0) {
					k = gm_RandomMod(n) & 0xffff;
					pair = &found[k * 2];
					i = gm_RandomMod(3);
					ent = (unsigned char*) pair[0];
					obj = (unsigned char*) pair[1];
					tries = 3;
					do {
						if (gm_GetStraftatEvidenceOffer(
								*(unsigned int*) (obj + 0x1c + i * 4),
								(void*) ((unsigned int) *(unsigned short*) (ent + 0x27) * 0x21c +
										 ((int) &gm_GameTimeHour + 0x9c)),
								&val,
								&out2,
								&out1
							) != 0 &&
							!((float) total * *&flt_0_05 < (float) val)) {
							amt_GetRoleTemplate(
								*(unsigned char*) ((out2 & 0xffff) * 0x21c + ((int) &gm_GameTimeHour + 0x202)),
								&rec
							);
							if (gm_RandomMod(0xc) > (unsigned short) rec.x8) {
								return 0;
							}
							if ((float) gm_RandomFloat01() < *&flt_0_5) {
								memset(firstMessage, 0, 0x18);
								memset(secondMessage, 0, 0x18);
							}
							else {
								firstMessage->type = 0x13;
								firstMessage->object = *(unsigned int*) (obj + 0x1c + i * 4);
								firstMessage->param = val;
								secondMessage->type = 4;
								secondMessage->object = *(unsigned int*) (ent + 1);
							}
							return 1;
						}
						tries--;
						i = (i + 1) % 3;
					} while (tries != 0);
				}
			}
		}
	}
	return 0;
}
