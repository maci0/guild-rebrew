/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
/* clang-format on */

int he_Register(int, void*, void*);
void gm_AddTime(void*, int, int, int);
int cm_SendSetHE(int, char*);
void amt_RetireExpiredRulers(void);
void amt_SpawnHistoricalOfficeHolders(void);
void amt_NominateSpecialOfficeCandidates(void);
void amt_VacateSpecialOffice(void);
void amt_AssignSpecialOffices(void);

/* ADDRESS: GOLDDETL 0x00561890 */
/* ADDRESS: GOLDDE 0x00573260 */
int he_RegisterAction0xa2Handler(void)
{
	return he_Register(0xa2, (void*) he_InitSpecialOffices, (void*) he_RunSpecialOffices) != 0;
}

/* ADDRESS: GOLDTL 0x0057ba50 */
/* ADDRESS: GOLDDETL 0x005618b0 */
/* ADDRESS: GOLDDE 0x00573280 */
/* ADDRESS: GOLD 0x00573540 */
void he_InitSpecialOffices(void* self)
{
	HE_ACTION_RECORD* action;

	action = self;
	if ((action->flags.u8 & 4) == 0 && (unsigned short) gm_ClockTimestampNow.b > 0xa) {
		gm_AddTime(&action->due_year, 0x18, 0, 0);
		action->due_hour.u16 = 0xa;
		action->due_minute = 0;
		*(int*) action->due_time_seconds_high = 0;
		action->action_state = 0;
	}
}

/* ADDRESS: GOLDDETL 0x00561900 */
/* ADDRESS: GOLDDE 0x005732d0 */
void he_RunSpecialOffices(char* o)
{
	if (o[0x78] & 4) {
		return;
	}
	switch (((HE_ACTION_RECORD*) o)->action_state) {
	case 0:
		amt_RetireExpiredRulers();
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 2, 0, 0);
		cm_SendSetHE(1, o);
		break;
	case 1:
		amt_SpawnHistoricalOfficeHolders();
		gm_AddTime((GM_CLOCK_TIMESTAMP*) (o + 0x52), 2, 0, 0);
		cm_SendSetHE(2, o);
		break;
	case 2:
		amt_NominateSpecialOfficeCandidates();
		gm_SetTime((int) (o + 0x52), 0x16, 0, 0);
		cm_SendSetHE(3, o);
		break;
	case 3:
		amt_VacateSpecialOffice();
		gm_SetTime((int) (o + 0x52), 6, 5, 0);
		((GM_CLOCK_TIMESTAMP*) (o + 0x52))->a++;
		cm_SendSetHE(4, o);
		break;
	case 4:
		amt_AssignSpecialOffices();
		gm_SetTime((int) (o + 0x52), 0xa, 0, 0);
		cm_SendSetHE(0, o);
		break;
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0057bb90 */
int he_GetDefaultSpecialOfficeResult(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x0057bba0 */
void he_LeaveZigeunerStateUnchanged(void)
{
}

/* ADDRESS: GOLDTL 0x0057bbb0 */
void he_FinalizeSpecialOfficesNoop(void)
{
}

#endif
