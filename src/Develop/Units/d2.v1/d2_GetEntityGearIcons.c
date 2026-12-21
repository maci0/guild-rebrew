int* gm_GetEquippedCombatGear(char*);

/* SIZE 0x20 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern s_7e2ac0 he_ActionJobNames[48];

/* ADDRESS: GOLD 0x00524940 */
/* ADDRESS: GOLDTL 0x00529800 */
/* ADDRESS: GOLDDETL 0x00512a10 */
/* ADDRESS: GOLDDE 0x00524900 */
int d2_GetEntityGearIcons(char* entity, int* out)
{
	int n;
	int i;
	unsigned char* s;
	int* p;

	n = 0;
	s = *(unsigned char**) (entity + 0x17c);
	if (s != 0 && *s != 0) {
		for (i = 0; i < 48; i++) {
			if (he_ActionJobNames[i].key == *s) {
				out[n++] = he_ActionJobNames[i].v;
				if (he_ActionJobNames[i].w != -1) {
					out[n++] = *(unsigned short*) (s + he_ActionJobNames[i].w) + 0xdf;
					break;
				}
			}
		}
	}
	p = gm_GetEquippedCombatGear(entity);
	if (p != 0 && *p != 0) {
		out[n++] = *p + 0xdf;
	}
	return n;
}
