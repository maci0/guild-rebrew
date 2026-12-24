/* Aggregate the resident/visitor occupancy statistics into the caller's
   result block.  Entity counts come from the record array at 0x7f4ca0, the
   per-kind totals from the kind table at 0x696178, and the weight sums from
   the cell table at 0x99ef90. */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "game_data.h"
typedef struct StatsProto {
	unsigned char kind;
	char pad1[0x246];
	unsigned char field247, field248;
	char tail[4];
} StatsProto;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern CRIME_GRID_CELL gm_CrimeGrid[9][8];
extern float flt_0_7;
extern unsigned char* g_entity_ptr;
extern unsigned short plt_PairTable[]; /* per-kind limits, 4 words each */
#if defined(REBREW_GOLD)
#define g_7f4e0c ((int*) ((char*) gm_EntitySlotTable + 0x16c))
#define lpGebaeudeINST (*(char**) &g_entity_ptr)
#define g_99ef90 ((float*) ((char*) gm_CrimeGrid + 0x10))
#define g_99ef94 ((float*) ((char*) gm_CrimeGrid + 0x14))
#else
extern int g_7f4e0c[];   /* record array base + 0x16c, stride 0x21c */
extern float g_99ef90[]; /* cell table, 6 floats per entry */
extern float g_99ef94[];
extern float flt_0_7;
#endif
extern char gm_LastCityPopTime[];
#define ADDR_99F590 ((int) gm_LastCityPopTime)

int gm_PosToStatsGrid(char*, int*, int*);
double gm_CalcLaw00And01Factor(int*);

/* ADDRESS: GOLD 0x004f8ae0 */
/* ADDRESS: GOLDTL 0x004faed0 */
/* ADDRESS: GOLDDETL 0x004e6cb0 */
/* ADDRESS: GOLDDE 0x004f8ae0 */
void gm_CollectOccupancyStats(float* out)
{
	char* rec;
	int slot;
	char* ent;
	char* pos;
	unsigned char type;
	BUILDING_PROTOTYPE* proto;
	int total;
	int slot0_count;
	int slot1_count;
	int sum_a;
	int sum_b;
	int sum_d;
	int slot0_e;
	int slot1_e;
	int sum_c;
	int n;
	int idx;
	int limit;
	int* oi;
	int weight_a;
	float accum;
	float scale;
	float cell;
	float lit;
	int weight_b;
	float f;
	int buf_a[12];

	oi = (int*) out;
	total = 0;
	slot1_count = 0;
	slot0_count = 0;
	weight_a = 0;
	sum_c = 0;
	weight_b = 0;
	cell = 0.0f;
	accum = 0.0f;
	gm_RebuildCrimeGrid();
	for (slot = (int) (gm_EntitySlotTable + 0x16c); slot < (int) (gm_EntitySlotTable + 0x16c + 0x65400);
		 slot += 0x21c) {
		if (*(unsigned short*) (slot - 0x16c) != 0xffff &&
			((type = *(unsigned char*) (slot - 0x16a)) == 0 || type == 1)) {
			total++;
			if (*(char**) slot != 0) {
				type = **(unsigned char**) slot;
				proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT;
				proto += type;
				pos = *(char**) (*(char**) slot + 0x61);
				slot0_count++;
				if (pos != 0) {
					int x;
					int y;
					if ((proto->category < 0x0b || proto->category > 0x0d) && proto->category != 0x10) {
						if (gm_PosToStatsGrid(pos + 0x4c, &x, &y) != 0) {
							idx = y + x * 8;
							lit = ((float*) ((char*) gm_CrimeGrid + 0x14))[idx * 6];
							lit += 1.0f;
							((float*) ((char*) gm_CrimeGrid + 0x14))[idx * 6] = lit;
						}
					}
				}
			}
			ent = *(char**) (slot + 4);
			if (ent != 0) {
				type = *(unsigned char*) ent;
				proto = (BUILDING_PROTOTYPE*) lpGebaeudePROT;
				proto += type;
				pos = *(char**) (ent + 0x61);
				slot1_count++;
				if (pos != 0) {
					int x2;
					int y2;
					if ((proto->category < 0x0b || proto->category > 0x0d) && proto->category != 0x10) {
						if (gm_PosToStatsGrid(pos + 0x4c, &x2, &y2) != 0) {
							idx = y2 + x2 * 8;
							lit = ((float*) ((char*) gm_CrimeGrid + 0x14))[idx * 6];
							lit += 1.0f;
							((float*) ((char*) gm_CrimeGrid + 0x14))[idx * 6] = lit;
						}
					}
				}
			}
		}
	}
	sum_d = 0;
	sum_a = 0;
	slot0_e = 0;
	sum_b = 0;
	slot1_e = 0;
	rec = (char*) lpGebaeudeINST;
	for (n = 0x100; n != 0; n--) {
		if (*(unsigned char*) rec != 0 && *(unsigned char*) rec < 0x44 && *(unsigned short*) (rec + 0x27) != 0xffff) {
			proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) rec];
			weight_a = weight_a + plt_PairTable[*(unsigned char*) rec * 4];
			weight_b = weight_b + *((unsigned short*) ((char*) plt_PairTable + 0x4) + *(unsigned char*) rec * 4);
			sum_c = sum_c + *((unsigned short*) ((char*) plt_PairTable + 0x2) + *(unsigned char*) rec * 4);
			if (*((unsigned short*) ((char*) plt_PairTable + 0x2) + *(unsigned char*) rec * 4) > 0) {
				sum_a = sum_a + proto->level;
				sum_b = sum_b + proto->level_limit;
			}
			if (*((unsigned short*) ((char*) plt_PairTable + 0x6) + *(unsigned char*) rec * 4) != 0) {
				sum_d = sum_d + proto->level;
				slot0_e = slot0_e + proto->level_limit;
			}
		}
		rec += 0xa9;
	}
	limit = (*(int*) ((char*) plt_PairTable + 0x8) & 0xffff) * 2;
	if (weight_a <= limit) {
		weight_a = limit;
	}
	f = total;
	out[5] =
		((((double) sum_a / (double) sum_b) * ((double) sum_d / (double) slot0_e) + 0.5) * (f / weight_a) *
		 (double) sum_c);
	oi[7] = weight_b;
	oi[4] = total;
	oi[8] = weight_a;
	out[0] = gm_GetJusticeRating();
	{
		float share1;
		float share0;

		share1 = (double) slot1_count / f;
		out[3] = 1.0f - share1;
		share0 = (double) slot0_count / f;
		out[1] = 1.0f - share0;
	}
	scale = 1.0f / (f + f);
	rec = (char*) ((char*) gm_CrimeGrid + 0x10);
	do {
		for (n = 8; n != 0; n--) {
			if (!(*(float*) (rec - 4) < (double) cell)) {
				cell = *(float*) (rec - 4);
			}
			f = *(float*) rec > 1.0f ? *(float*) rec : 1.0f;
			*(float*) rec = f;
			*(float*) (rec + 4) = scale * *(float*) (rec + 4);
			accum = (*(float*) (rec - 4) / f) * *(float*) (rec + 4) + accum;
			rec += 0x18;
		}
	} while ((int) rec < ADDR_99F590);
	lit = gm_CalcWeightedLawFactor(buf_a);
	out[2] = ((1.0 - (gm_CalcLaw00And01Factor(buf_a) * 0.3 + lit * 0.7f)) * (double) accum);
	{
		float d = 1.0f - out[3];
		float c = 1.0f - out[1];
		float b = out[0];
		float a = 1.0f - out[2];

		out[9] = ((a + b + c + d) * 0.25f + a * b * c * d * 2.0f) * 0.33333334f;
	}
}
