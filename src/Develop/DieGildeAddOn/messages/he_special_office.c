/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "DieGildeAddOn/game/game_storage.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
/* clang-format on */

int he_RegisterHandler(int, void*, void*);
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
	return he_RegisterHandler(0xa2, (void*) he_InitSpecialOffices, (void*) he_RunSpecialOffices) != 0;
}

/* ADDRESS: GOLDTL 0x0057ba50 */
/* ADDRESS: GOLDDETL 0x005618b0 */
/* ADDRESS: GOLDDE 0x00573280 */
/* ADDRESS: GOLD 0x00573540 */
void he_InitSpecialOffices(void* self)
{
	char* rec;

	rec = self;
	if ((*(unsigned char*) (rec + 0x78) & 4) == 0 && *(unsigned short*) ((char*) &gm_ClockTimestampNow + 0x4) > 0xa) {
		gm_AddTime(rec + 0x52, 0x18, 0, 0);
		*(unsigned short*) (rec + 0x56) = 0xa;
		*(int*) (rec + 0x58) = 0;
		*(int*) (rec + 0x5c) = 0;
		*(int*) (rec + 0x70) = 0;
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
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 2, 0, 0);
		cm_SendSetHE(1, o);
		break;
	case 1:
		amt_SpawnHistoricalOfficeHolders();
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 2, 0, 0);
		cm_SendSetHE(2, o);
		break;
	case 2:
		amt_NominateSpecialOfficeCandidates();
		sim_SetSyncParams((int) (o + 0x52), 0x16, 0, 0);
		cm_SendSetHE(3, o);
		break;
	case 3:
		amt_VacateSpecialOffice();
		sim_SetSyncParams((int) (o + 0x52), 6, 5, 0);
		((pos14_7f4c00*) (o + 0x52))->a++;
		cm_SendSetHE(4, o);
		break;
	case 4:
		amt_AssignSpecialOffices();
		sim_SetSyncParams((int) (o + 0x52), 0xa, 0, 0);
		cm_SendSetHE(0, o);
		break;
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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
