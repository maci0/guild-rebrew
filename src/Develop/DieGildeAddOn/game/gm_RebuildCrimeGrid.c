#include <string.h>
#include "game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a1, int a2, int a3);
int __cdecl gm_PosToStatsGrid(char* a1, int* a2, int* a3);
void __cdecl gm_GetLawEntry(unsigned char a1, char* a2);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
extern unsigned char gm_CitySkillAverages[16];
extern char cm_CrimeRecords[];
#if defined(REBREW_GOLD)
#define CRIME_GRID_START 0x91ae6c
#define CRIME_REC_END    0x925100
#elif defined(REBREW_GOLDDE)
#define CRIME_GRID_START 0x94702c
#define CRIME_REC_END    0x9512c0
#else
#define CRIME_GRID_START 0x99ef8c
#define CRIME_REC_END    0x9a9200
#endif
/* ADDRESS: GOLD 0x004f8920 */
/* ADDRESS: GOLDTL 0x004fad10 */
/* ADDRESS: GOLDDE 0x004e6af0 */
void __cdecl gm_RebuildCrimeGrid(void)
{
	int* v4;
	int* v12;

	unsigned char record[0x2d];
	int v14;
	int v15;
	int v8;
	int v19;
	int v9;
	int v10;
	int v11;





	int stats[9];
	unsigned char v3;
	BUILDING_RECORD* building;
	float v20;
	float v21;
	float* v6;
	float* v7;

	v4 = (int*) CRIME_GRID_START;
	do {
		v8 = 8;
		do {
			v4[1] = 0;
			*v4 = 0;
			v4[2] = 0;
			v4 = (int*) ((char*) v4 + 0x18);
			v8 -= 1;
		} while (v8);
	} while ((int) v4 < ((int) gm_CitySkillAverages + 0xc));
	v12 = (int*) cm_CrimeRecords;
	do {
		if (*(int*) ((char*) v12 + 0x25) != 0 && *v12 != -1) {
			memcpy(record, v12, 0x2d);
			building = gm_StartFilteredEntitySearch(1, 1, *(int*) (record + 0x21));
			if (building != 0 && building->type.u8 != 0) {
				v8 = building->f_61.s32;
				if (v8 != 0) {
					v3 = ((BUILDING_PROTOTYPE *)lpGebaeudePROT)[building->type.u8].category;
					if ((v3 < 0xb || v3 > 0xd) && v3 != 0x10) {
						if (gm_PosToStatsGrid((char*) v8 + 0x4c, &v15, &v14) != 0) {
							gm_GetLawEntry(record[0x1c], (char*) stats);
							v8 = v14 + v15 * 8;
							v20 = (float) *(short*) (record + 0x1a) / (float) stats[4] * (float) stats[3];
							v21 = v20 * 0.5f;
							*(float*) (v8 * 0x18 + CRIME_GRID_START) = v21 + *(float*) (v8 * 0x18 + CRIME_GRID_START);
							v8 = v15 + 1 <= 8 ? v15 + 1 : 8;
							v19 = v14 + 1 <= 8 ? v14 + 1 : 8;
							v9 = (unsigned int) (v15 - 1 < 0) - 1 & (unsigned int) (v15 - 1);
							if (v9 <= v8) {
								do {
									v11 = (unsigned int) (v14 - 1 < 0) - 1 & (unsigned int) (v14 - 1);
									if (v11 <= v19) {
										v6 = (float*) ((v11 + v9 * 8) * 0x18 + CRIME_GRID_START);
										v10 = (v19 - v11) + 1;
										do {
											v7 = v6 + 6;
											v10 -= 1;
											v6[1] = v20 + v6[1];
											*v6 = v21 + *v6;
											v6 = v7;
										} while (v10);
									}
									v9 += 1;
								} while (v9 <= v8);
							}
						}
					}
				}
			}
		}
		v12 = (int*) ((char*) v12 + 0x2d);
	} while ((int) v12 < CRIME_REC_END);
}
