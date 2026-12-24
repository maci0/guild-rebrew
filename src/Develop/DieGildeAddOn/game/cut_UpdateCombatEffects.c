#include <math.h>

/* SIZE 0x4 */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V43a3f0;

#ifdef REBREW_GOLD
#define OBJECT_FLAG_BYTE 0x212
#define OBJECT_FLAG_BIT 2
#else
#define OBJECT_FLAG_BYTE 0x215
#define OBJECT_FLAG_BIT 0x80
#endif

extern char* cut_ActivePlayerEntity;
extern int cut_CombatActive;
extern volatile int gm_GameTicks;
extern char* ch_ContextCharacters[32];

char* gm_LookupWeaponSpec(int);
unsigned int cut_RandMod(unsigned int);
char* gm_GetEquippedCombatGear(char*);
int gm_GetEntityControlMask(int, char*);
unsigned char d3_SetSubtreeVisible(int, unsigned char);
void d3_ChangeObjectTransparency(char*, char*, V43a3f0);
int gm_EntitiesDifferByOwnerPtr(char*, char*);
float gm_CalcEntityFlatDistance(char*, char*);
char* gm_FindEntitySlot(char*);
char* gm_LookupEntityRecordIn32SlotTable(int);
void d3_SetObjectEulerRotation(char*, int, float, int);

/* Ages the effect timers of the 32 tracked records, then drives their
   proximity/visibility states against the current selection. */
/* ADDRESS: GOLDTL 0x004d0070 */
/* ADDRESS: GOLDDETL 0x004bd360 */
/* ADDRESS: GOLD 0x004cf000 */
/* ADDRESS: GOLDDE 0x004cf000 */
void cut_UpdateCombatEffects(void)
{
	V43a3f0 c;
	char** p;
	char** q;
	char* e;
	char* d;
	char* o;

	ENTITY_SLOT* g;
	char* s;
	unsigned int num;
	float v;
	float rot;
	float best;
	int found;
	int t;
	double dv;

	if (*(int*) (cut_ActivePlayerEntity + 4) == cut_CombatActive) {
		if ((unsigned int) gm_GameTicks % 350 == 0) {
			for (p = ch_ContextCharacters; (int) p < (int) &d3_DaylightCloudFactor; p++) {
				e = *p;
				if (e == 0) {
					continue;
				}

				if (*(unsigned char*) (e + 8) > 4 || *(unsigned char*) (e + 8) <= 0) {
					continue;
				}

				if (--*(unsigned char*) (e + 8) == 1) {
					*(unsigned char*) (e + 8) = 100;
					continue;
				}
				d = gm_LookupWeaponSpec(0x16e);
				t = (int) ((double) (cut_RandMod(((unsigned char) d[6] - (unsigned char) d[5])) +
									 (unsigned char) d[5]) *
						   *(float*) (e + 0x1c) * 0.01);
				cm_RequestReduceLifespan(*(int*) (e + 4), t, *(unsigned char*) (e + 8));
			}
		}
	}
	for (p = ch_ContextCharacters; (int) p < (int) &d3_DaylightCloudFactor; p++) {
		e = *p;
		if (e == 0) {
			continue;
		}
		s = gm_GetEquippedCombatGear(e);
		if (s != 0 && *(int*) s == 0x172) {
			t = 0;
			if (cut_ActivePlayerEntity != 0) {
				t = gm_GetEntityControlMask(*(unsigned short*) cut_ActivePlayerEntity, e);
			}
			if (t & 0x800) {
				*(unsigned int*) &c = 0;
				c.f1 = 0;
				c.r = 0x80;
				d3_SetSubtreeVisible((int) *(char**) (*(char**) (e + 0x184) + 0x34), 1);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) &= ~OBJECT_FLAG_BIT;
				d3_ChangeObjectTransparency(
					*(char**) (*(char**) (e + 0x184) + 0x34),
					*(char**) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x1cc),
					c
				);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) |= OBJECT_FLAG_BIT;
			}
			else {
				found = 0;
				best = 999999.0f;
				for (q = ch_ContextCharacters; (int) q < (int) &d3_DaylightCloudFactor; q++) {
					g = (ENTITY_SLOT*) *q;
					if (g == 0) {
						continue;
					}
					if (gm_EntitiesDifferByOwnerPtr(e, (char*) g) == 0) {
						continue;
					}
					if (g->health.c == 0) {
						continue;
					}
					v = gm_CalcEntityFlatDistance(e, *(char**) (*(char**) ((char*) g + 0x184) + 0x34));
					if (v < 100.0f) {
						found = 1;
						if (v < best) {
							best = v;
						}
					}
				}
				d3_SetSubtreeVisible((int) *(char**) (*(char**) (e + 0x184) + 0x34), found);
				if (found) {
					*(unsigned int*) &c = 0;
					c.f1 = 0;
					v = best * 0.01f;
					c.r = (unsigned char) (int) (255.0f - v * 255.0f);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) &= ~OBJECT_FLAG_BIT;
					d3_ChangeObjectTransparency(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						*(char**) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x1cc),
						c
					);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + OBJECT_FLAG_BYTE) |= OBJECT_FLAG_BIT;
				}
			}
		}
		s = gm_FindEntitySlot(e);
		if (s != 0 && *(int*) (s + 4) == 2 && s[0x1d] != 0) {
			g = (ENTITY_SLOT*) gm_LookupEntityRecordIn32SlotTable(*(int*) (s + 0x10));
			if (g != 0) {
				if (CompareVector3WithinTolerance(
						(float*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x4c),
						(float*) (*(char**) (*(char**) ((char*) g + 0x184) + 0x34) + 0x4c),
						10.0f
					) == 0) {
					v = d3_ComputeYawToTarget(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						(float*) (*(char**) (*(char**) ((char*) g + 0x184) + 0x34) + 0x4c)
					);
					o = *(char**) (e + 0x184);
					s = (char*) *(int*) (o + 0x128);
					if (s == 0 || (s[9] != 0x2d && s[9] != 0x3a)) {
						if (0.08 < fabs(v)) {
							rot = v * 0.25;
							s = *(char**) (o + 0x34);
							d3_SetObjectEulerRotation(
								s,
								*(int*) (s + 0x84),
								rot + *(float*) (s + 0x88),
								*(int*) (s + 0x8c)
							);
						}
					}
				}
			}
		}
	}
	d2_UpdateFloatingStatTexts();
}
#ifndef REBREW_GOLD
unsigned char _dpad_7e3a58[2056];
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_7e42e4[28];
unsigned char _dpad_7e4324[92];
unsigned char _dpad_7e4384[28];
#endif
