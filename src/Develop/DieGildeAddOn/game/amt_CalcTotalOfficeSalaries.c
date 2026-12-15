typedef struct {
	int id;
	unsigned char kind;
	char pad[0x13];
} Rec18;
/* SIZE 0x18 */

typedef struct {
	char pad[8];
	int x8;
	char pad2[0xc];
} Tab18;
/* SIZE 0x18 */

extern Rec18 g_9a9224[42];
extern Tab18 g_68da6c[];
extern const float amt_OfficePayLawMultipliers[];

#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* ADDRESS: GOLDDE 0x004d8b60 */
int amt_CalcTotalOfficeSalaries(void)
{
	GM_LAW_ENTRY buf;
	int mult;
	int total;
	int i;

	gm_GetLawEntry(0xf, &buf);
	mult = amt_OfficePayLawMultipliers[buf.value];
	total = 0;
	for (i = 0; i < 42; i++) {
		if (g_9a9224[i].id != -1) {
			total += (int) ((float) (g_68da6c[g_9a9224[i].kind].x8 << 5) * mult);
		}
	}
	return total;
}
