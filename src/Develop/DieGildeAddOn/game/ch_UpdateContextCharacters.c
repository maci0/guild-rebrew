/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <string.h>
/* clang-format on */

typedef struct OBJECT_COLOR {
	unsigned char a, b, c, d;
} OBJECT_COLOR;

char* gm_LookupWeaponSpec(int);
unsigned int cut_RandMod(unsigned int);
char* gm_GetEquippedCombatGear(char*);
int gm_GetEntityControlMask(int, char*);
unsigned char d3_SetSubtreeVisible(int, unsigned char);
void d3_ChangeObjectTransparency(char*, char*, OBJECT_COLOR);
char* gm_FindEntitySlot(char*);
char* gm_LookupEntityRecordIn32SlotTable(int);
void d3_SetObjectEulerRotation(char*, int, float, int);
void d2_UpdateFloatingDamagePopups(void);

/* ADDRESS: GOLDDE 0x004cf000 */
/* ADDRESS: GOLD 0x004cf000 */
void ch_UpdateContextCharacters(void)
{
	OBJECT_COLOR color;
	float rot;
	char* e;
	char* d;
	char* o;
	char* e34;
	char* g;
	char** cp;
	char** cp2;
	char* s;
	float v;
	float best;
	int found;
	int t;
	unsigned char c;

	if (*(int*) ((*(char**) &cut_ActivePlayerEntity) + 4) == (cut_CombatActive)) {
		if ((unsigned int) gm_GameTicks % 350 == 0) {
			for (cp = ch_ContextCharacters; (int) cp < (int) &d3_DaylightCloudFactor; cp++) {
				e = *cp;
				if (e == 0) {
					continue;
				}
				c = *(unsigned char*) (e + 8);
				if (c > 4 || c <= 0) {
					continue;
				}
				c -= 1;
				*(unsigned char*) (e + 8) = c;
				if (c == 1) {
					*(unsigned char*) (e + 8) = 100;
					continue;
				}
				d = gm_LookupWeaponSpec(0x16e);
				t = (cut_RandMod(((unsigned char) d[6] - (unsigned char) d[5])) + (unsigned char) d[5]) *
					*(float*) (e + 0x1c) * 0.01;
				c = *(unsigned char*) (e + 8);
				cm_RequestReduceLifespan(*(int*) (e + 4), t, c);
			}
		}
	}
	for (cp = ch_ContextCharacters; (int) cp < (int) &d3_DaylightCloudFactor; cp++) {
		e = *cp;
		if (e == 0) {
			continue;
		}
		s = gm_GetEquippedCombatGear(e);
		if (s != 0 && *(int*) s == 0x172) {
			t = 0;
			if ((*(char**) &cut_ActivePlayerEntity) != 0) {
				t = gm_GetEntityControlMask(*(unsigned short*) (*(char**) &cut_ActivePlayerEntity), e);
			}
			o = *(char**) (e + 0x184);
			if (t & 0x800) {
				*(unsigned int*) &color = 0;
				color.c = 0;
				color.a = 0x80;
				e34 = *(char**) (*(char**) (e + 0x184) + 0x34);
				d3_SetSubtreeVisible((int) e34, 1);
				e34 = *(char**) (*(char**) (e + 0x184) + 0x34);
				*(unsigned char*) (e34 + 0x212) &= 0xfd;
				e34 = *(char**) (*(char**) (e + 0x184) + 0x34);
				d3_ChangeObjectTransparency(e34, *(char**) (e34 + 0x1cc), color);
				*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x212) |= 2;
			}
			else {
				found = 0;
				best = 999999.0f;
				for (cp2 = ch_ContextCharacters; (int) cp2 < (int) &d3_DaylightCloudFactor; cp2++) {
					g = *cp2;
					if (g == 0) {
						continue;
					}
					if (gm_EntitiesDifferByOwnerPtr(e, g) == 0) {
						continue;
					}
					if (g[8] == 0) {
						continue;
					}
					v = gm_GetCharacterDistFromTarget(e, *(char**) (*(char**) (g + 0x184) + 0x34));
					if (v < flt_100_0) {
						found = 1;
						if (v < best) {
							best = v;
						}
					}
				}
				o = *(char**) (e + 0x184);
				e34 = *(char**) (o + 0x34);
				d3_SetSubtreeVisible((int) e34, found);
				if (found) {
					v = best * 0.01f;
					*(unsigned int*) &color = 0;
					color.c = 0;
					t = (int) (255.0f - v * 255.0f);
					color.a = t;
					e34 = *(char**) (*(char**) (e + 0x184) + 0x34);
					*(unsigned char*) (e34 + 0x212) &= 0xfd;
					e34 = *(char**) (*(char**) (e + 0x184) + 0x34);
					d3_ChangeObjectTransparency(e34, *(char**) (e34 + 0x1cc), color);
					*(unsigned char*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x212) |= 2;
				}
			}
		}
		s = gm_FindEntitySlot(e);
		if (s != 0 && *(int*) (s + 4) == 2 && s[0x1d] != 0) {
			g = gm_LookupEntityRecordIn32SlotTable(*(int*) (s + 0x10));
			if (g != 0) {
				if (CompareVector3WithinTolerance(
						(float*) (*(char**) (*(char**) (e + 0x184) + 0x34) + 0x4c),
						(float*) (*(char**) (*(char**) (g + 0x184) + 0x34) + 0x4c),
						10.0f
					) == 0) {
					v = d3_ComputeYawToTarget(
						*(char**) (*(char**) (e + 0x184) + 0x34),
						(float*) (*(char**) (*(char**) (g + 0x184) + 0x34) + 0x4c)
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
	d2_UpdateFloatingDamagePopups();
}
