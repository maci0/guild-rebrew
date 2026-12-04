#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern double dbl_1_0_alt;
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "game_data.h"
extern char str_HAUCH_DES_VERFALLS[19];
typedef struct CrimeProto { char pad0[0x247]; unsigned char field247; char tail[5]; } CrimeProto;
char* __cdecl gm_LookupEntityRecordById(int);
void __cdecl he_AssignActionSlot(int, int, unsigned int, int);
int __cdecl he_FreeAction(char*);
char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
void __cdecl ch_StartMovement(int, unsigned int, int, int, int, int);
int __cdecl gm_AddTime(int*, int, int, int);
double __cdecl gm_RandomFloat01(void);
int __cdecl gm_RandomMod(unsigned short);
void __cdecl gm_IncreaseEntityStat(char*, int, int);
void __cdecl he_NotifyFriedhof12(char*);
void __cdecl he_NotifyFriedhof13(char*);
void __cdecl he_NotifyHauchDesVerfalls(char*, char*, char*, int);
void __cdecl he_ShowFriedhofMessage(char*, char*, char*);

/* ADDRESS: GOLDTL 0x00578a10 */
/* ADDRESS: GOLDDE 0x0055e8e0 */
int __cdecl he_RunHauchDesVerfalls(char* event)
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
	if (((HE_ACTION_RECORD*) event)->f_70 == s || ((HE_ACTION_RECORD*) event)->f_70 == -2) {
		goto tail1;
	}
	if (p == 0) {
		goto tail2;
	}
	switch (((HE_ACTION_RECORD*) event)->f_70) {
	case 0:
		he_AssignActionSlot(0, 0, p->entity_index.u16, (int) event);
		((HE_ACTION_RECORD*) event)->f_84 = s;
		return ((HE_ACTION_RECORD*) event)->f_70 = ((HE_ACTION_RECORD*) event)->f_70 + 1;
	case 1:
		q = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		if (q == 0) {
			((HE_ACTION_RECORD*) event)->f_70 = s;
			return;
		}
		ch_StartMovement(((HE_ACTION_RECORD*) event)->f_b4.s32, ((BUILDING_RECORD*) q)->entity_id.u32, s, 0, 1, (int) str_HAUCH_DES_VERFALLS);
		return ((HE_ACTION_RECORD*) event)->f_70 = ((HE_ACTION_RECORD*) event)->f_70 + 1;
	case 2:
		gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		p = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (p == 0) {
			((HE_ACTION_RECORD*) event)->f_70 = s;
			return;
		}
		r = p->f_184.p;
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
				c = ((BUILDING_RECORD*) o)->type.u8;
				((HE_ACTION_RECORD*) event)->f_bc = 1;
				gm_IncreaseEntityStat(n, ((CrimeProto*)lpGebaeudePROT)[c].field247 * 2 + (unsigned short) gm_RandomMod(3) + ((BUILDING_RECORD*) o)->f_5c.s8 / 50, 3);
				he_NotifyFriedhof12(n);
				return ((HE_ACTION_RECORD*) event)->f_70 = ((HE_ACTION_RECORD*) event)->f_70 + 1;
			}
			he_NotifyFriedhof13(n);
			((HE_ACTION_RECORD*) event)->f_bc = 0;
		}
		return ((HE_ACTION_RECORD*) event)->f_70 = ((HE_ACTION_RECORD*) event)->f_70 + 1;
	case 3:
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (m == 0 || (o = ((ENTITY_SLOT*) m)->home_building.p) == 0) {
			((HE_ACTION_RECORD*) event)->f_70 = s;
			return;
		}
		ch_StartMovement(((HE_ACTION_RECORD*) event)->f_b4.s32, ((BUILDING_RECORD*) o)->entity_id.u32, s, 0, 0, (int) str_HAUCH_DES_VERFALLS);
		return ((HE_ACTION_RECORD*) event)->f_70 = ((HE_ACTION_RECORD*) event)->f_70 + 1;
	case 4:
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (m == 0 || (o = ((ENTITY_SLOT*) m)->home_building.p) == 0) {
			((HE_ACTION_RECORD*) event)->f_70 = -1;
			return;
		}
		r = ((ENTITY_SLOT*) m)->f_184.p;
		if (*(int*) (r + 0x128) != 0) {
			*(pos14_7f4c00*) (event + 0x52) = *&gm_GameTime;
			return gm_AddTime((int*) (event + 0x52), 0, 4, 0);
		}
		gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_ac.s32);
		n = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b0);
		tbl = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) event)->house];
		m = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_b4.s32);
		if (n == 0 || tbl == 0 || m == 0) {
			((HE_ACTION_RECORD*) event)->f_70 = -1;
			return;
		}
		if (((HE_ACTION_RECORD*) event)->f_bc != 0) {
			t = 1.0f - gm_GetEntitySkill(m, 1);
			he_NotifyHauchDesVerfalls(tbl, m, n, t + gm_RandomFloat01() > dbl_1_0_alt ? 0 : 1);
			((HE_ACTION_RECORD*) event)->f_70 = -1;
			return;
		}
		he_ShowFriedhofMessage(tbl, m, n);
		((HE_ACTION_RECORD*) event)->f_70 = -1;
		return;
	}
	return;
tail1:
	if (p != 0) {
		he_AssignActionSlot(0, 0, p->entity_index.u16, 0);
	}
tail2:
	return he_FreeAction(event);
}
