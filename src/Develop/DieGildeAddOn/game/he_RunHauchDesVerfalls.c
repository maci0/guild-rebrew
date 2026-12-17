#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern double dbl_1_0_alt;
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "game_data.h"
extern char str_HAUCH_DES_VERFALLS[19];
typedef struct CrimeProto {
	char pad0[0x247];
	unsigned char field247;
	char tail[5];
} CrimeProto;
char* gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
int he_FreeAction(char*);
char* gm_StartFilteredEntitySearch(int, int, int);
void ch_StartMovement(int, unsigned int, int, int, int, int);
int gm_AddTime(int*, int, int, int);
double gm_RandomFloat01(void);
int gm_RandomMod(unsigned short);
void gm_IncreaseEntityStat(char*, int, int);
void he_NotifyFriedhof12(char*);
void he_NotifyFriedhof13(char*);
void he_NotifyHauchDesVerfalls(char*, char*, char*, int);
void he_ShowFriedhofMessage(char*, char*, char*);

/* ADDRESS: GOLDTL 0x00578a10 */
/* ADDRESS: GOLDDETL 0x0055e8e0 */
int he_RunHauchDesVerfalls(char* event)
{
	ENTITY_SLOT* p;
	char* q;
	char* r;
	char* o;
	char* m;
	char* n;
	char* tbl;
	unsigned char c;
	float t;
	int s;

	p = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
	s = -1;
	if (((HE_ACTION_RECORD*) event)->action_state == s || ((HE_ACTION_RECORD*) event)->action_state == -2) {
		goto tail1;
	}
	if (p == 0) {
		goto tail2;
	}
	switch (((HE_ACTION_RECORD*) event)->action_state) {
	case 0:
		((void (*)(int, int, unsigned int, int)) he_AssignActionSlot)(0, 0, p->entity_index.u16, (int) event);
		((HE_ACTION_RECORD*) event)->pending_command_id = s;
		return ((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
	case 1:
		q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		if (q == 0) {
			((HE_ACTION_RECORD*) event)->action_state = s;
			return;
		}
		ch_StartMovement(
			((HE_ACTION_RECORD*) event)->f_b4.s32,
			((BUILDING_RECORD*) q)->entity_id.u32,
			s,
			0,
			1,
			(int) str_HAUCH_DES_VERFALLS
		);
		return ((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
	case 2:
		gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		p = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (p == 0) {
			((HE_ACTION_RECORD*) event)->action_state = s;
			return;
		}
		r = p->character_instance.p;
		if (*(int*) (r + 0x128) != 0) {
			*(pos14_7f4c00*) (event + 0x52) = *&gm_GameTime;
			return gm_AddTime((int*) (event + 0x52), 0, 4, 0);
		}
		*(pos14_7f4c00*) (event + 0x52) = *&gm_GameTime;
		gm_AddTime((int*) (event + 0x52), 1, 0, 0);
		n = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b0);
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		t = gm_CalcSkillDuelScore(m, n, 2);
		if (n != 0) {
			if (t + gm_RandomFloat01() > dbl_1_0_alt) {
				o = ((ENTITY_SLOT*) m)->home_building.p;
				tbl = (char*) &((CrimeProto*) lpGebaeudePROT)[((BUILDING_RECORD*) o)->type.u8];
				((HE_ACTION_RECORD*) event)->f_bc = 1;
				s = (unsigned short) gm_RandomMod(3) + ((CrimeProto*) tbl)->field247 * 2 +
					((BUILDING_RECORD*) o)->condition_percent.s8 / 50;
				gm_IncreaseEntityStat(n, s, 3);
				he_NotifyFriedhof12(n);
				return ((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
			}
			he_NotifyFriedhof13(n);
			((HE_ACTION_RECORD*) event)->f_bc = 0;
		}
		return ((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
	case 3:
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (m == 0 || (o = ((ENTITY_SLOT*) m)->home_building.p) == 0) {
			((HE_ACTION_RECORD*) event)->action_state = s;
			return;
		}
		ch_StartMovement(
			((HE_ACTION_RECORD*) event)->f_b4.s32,
			((BUILDING_RECORD*) o)->entity_id.u32,
			s,
			0,
			0,
			(int) str_HAUCH_DES_VERFALLS
		);
		return ((HE_ACTION_RECORD*) event)->action_state = ((HE_ACTION_RECORD*) event)->action_state + 1;
	case 4:
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (m == 0 || (o = ((ENTITY_SLOT*) m)->home_building.p) == 0) {
			((HE_ACTION_RECORD*) event)->action_state = -1;
			return;
		}
		r = ((ENTITY_SLOT*) m)->character_instance.p;
		if (*(int*) (r + 0x128) != 0) {
			*(pos14_7f4c00*) (event + 0x52) = *&gm_GameTime;
			return gm_AddTime((int*) (event + 0x52), 0, 4, 0);
		}
		gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		n = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b0);
		tbl = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house];
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (n == 0 || tbl == 0 || m == 0) {
			((HE_ACTION_RECORD*) event)->action_state = -1;
			return;
		}
		if (((HE_ACTION_RECORD*) event)->f_bc != 0) {
			t = 1.0f - gm_GetEntitySkill(m, 1);
			if (!(t + gm_RandomFloat01() > dbl_1_0_alt)) {
				he_NotifyHauchDesVerfalls(tbl, m, n, 1);
				((HE_ACTION_RECORD*) event)->action_state = -1;
				return;
			}
			he_NotifyHauchDesVerfalls(tbl, m, n, 0);
			((HE_ACTION_RECORD*) event)->action_state = -1;
			return;
		}
		he_ShowFriedhofMessage(tbl, m, n);
		((HE_ACTION_RECORD*) event)->action_state = -1;
		return;
	}
	return;
tail1:
	if (p != 0) {
		((void (*)(int, int, unsigned int, int)) he_AssignActionSlot)(0, 0, p->entity_index.u16, 0);
	}
tail2:
	return he_FreeAction(event);
}
