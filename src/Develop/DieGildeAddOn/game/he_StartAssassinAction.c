/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

extern char str_ASSASSIN[];

char* he_StartHandlungSearch(int, ...);
char* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, int, ...);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int cm_SendSetHE(int, char*);
void he_FreeAction(char*);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendAllocCharacter(int, int, int, int, int, int, char*);

/* ADDRESS: GOLDDETL 0x0055ca70 */
/* ADDRESS: GOLDDE 0x0056e460 */
void he_StartAssassinAction(char* u)
{
	char text[0x400];
	char* o;

	if (u[0x78] & 4) {
		return;
	}
	for (o = he_StartHandlungSearch(1, 0, 0x99); o != 0; o = he_fn_Handlung()) {
		if (o != u && ((HE_ACTION_RECORD*) o)->house == ((HE_ACTION_RECORD*) u)->house) {
			io_FormatTextBuffer(text, 0x3ff7, ((HE_ACTION_RECORD*) u)->house);
			he_PostEntityMessage(
				(&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) u)->house])->entity_id,
				-1,
				text,
				0,
				0x5fa,
				0
			);
			((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(-1, u);
			he_FreeAction(u);
			return;
		}
	}
	*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
	((HE_ACTION_RECORD*) u)->f_cc.s32 =
		cm_SendAllocCharacter(0xd, ((HE_ACTION_RECORD*) u)->f_b0, -1, 0x2d, 0, 0, str_ASSASSIN);
	((HE_ACTION_RECORD*) u)->pending_command_id = cm_SendSetHE(0, u);
}
