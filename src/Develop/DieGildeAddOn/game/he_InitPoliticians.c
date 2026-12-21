#include "Develop/DieGildeAddOn/game/he_action_record.h"
int cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

/* SIZE 0x10 */
struct POLITICIANS_SLOT {
	int a;
	int b;
	char c[4];
	int pad;
};

/* ADDRESS: GOLD 0x00551510 */
/* ADDRESS: GOLDTL 0x005595e0 */
/* ADDRESS: GOLDDETL 0x0053f940 */
/* ADDRESS: GOLDDE 0x005512c0 */
void he_InitPoliticians(char* o)
{
	int i;

	((HE_ACTION_RECORD*) o)->action_state = 0;
	if ((o[0x78] & 4) == 0) {
		for (i = 0; i < 10; i++) {
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].a = -1;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].b = -1;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[0] = 0;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[1] = 0;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[2] = 0;
			((struct POLITICIANS_SLOT*) (o + 0xac))[i].c[3] = 0;
		}
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) o)->f_56.s16 = 0xb;
		((HE_ACTION_RECORD*) o)->f_58 = 0;
		((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
	}
}
