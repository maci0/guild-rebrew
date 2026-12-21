/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
typedef struct Msg {
	unsigned char type;
	char pad[3];
	int a;
	int b;
	int c;
	int d;
	float f;
} Msg;
/* SIZE 0x18 */

/* ADDRESS: GOLD 0x00490820 */
/* ADDRESS: GOLDTL 0x0048fdd0 */
/* ADDRESS: GOLDDETL 0x0047eca0 */
/* ADDRESS: GOLDDE 0x00490830 */
int ai_RunGraveyardOwner(char* e, Msg* m, Msg* out)
{
	{
		char* home;

		gm_ResolveEntityById((void**) (&home), 0, 0, m->c);
		if (home != 0) {
			switch (m->d) {
			case 0:
				return ai_SendHeimsuchung(e, home, m, out);
			case 1:
				return ai_SendNecromancerFog(e, home, m, out);
			case 2:
				return ai_SendHauchDesVerfalls(e, home, m, out);
			case 3:
				return ai_RunDeathPact(e, home, m, out);
			}
		}
	}
	return 0;
}
