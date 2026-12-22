typedef struct Time14 {
	char raw[14];
} Time14;
typedef struct EventRec {
	char pad_00[8];
	unsigned short house;
	char pad_0a[0x48];
	Time14 f_52;
	char pad_60[0x10];
	int f_70;
	char pad_74[0x10];
	int f_84;
	char pad_88[0x24];
	int f_ac;
	int f_b0;
	int f_b4;
	char pad_b8[4];
	int f_bc;
} EventRec;
typedef struct EntityRec {
	unsigned short idx;
	char pad_02[0x16a];
	void* home;
	char pad_170[0x14];
	void* f_184;
} EntityRec;
typedef struct BuildingRec {
	unsigned char type;
	char pad_01[0x5b];
	signed char f_5c;
} BuildingRec;
typedef struct CrimeProto {
	char pad_00[0x247];
	unsigned char f_247;
	char pad_248[5];
} CrimeProto;
extern Time14 g_7f4c00;
extern double g_6629c8;
extern float g_6628a0;
extern char* g_868050;
extern char g_7f4ca0[];
int gm_LookupEntityRecordById(int id);
void he_AssignActionSlot(void* activeRec, char* sceneObj, int index, unsigned char* newShown);
char* gm_StartFilteredEntitySearch(int arg1, ...);
void gm_AddTime(void* clock, int arg2, int arg3, int arg4);
float gm_CalcSkillDuelScore(char* attacker, char* defender, int skillId);
double gm_RandomFloat01(void);
int gm_RandomMod(unsigned short n);
void gm_IncreaseEntityStat(char* entity, int steps);
void he_NotifyFriedhof12(char* recipient);
void he_NotifyFriedhof13(char* recipient);
int ch_StartMovement(int who, int key, int target, char* name, int mode, char* text);
float gm_GetEntitySkill(char* entity, int skill_index);
void he_NotifyHauchDesVerfalls(char* recipient, char* entity, char* id, int includeDetails);
void he_ShowFriedhofMessage(char* recipient, char* a2, char* a3);
void he_FreeAction(char* u);
/* ADDRESS: GOLDTL 0x00578a10 */
/* ADDRESS: GOLDDE 0x005702e0 */
/* ADDRESS: GOLD 0x00570570 */
/* ADDRESS: GOLDDETL 0x0055e8e0 */
void he_RunHauchDesVerfalls(char* event)
{
	char* p;
	char* q;
	char* r;
	char* o;
	char* m;
	char* n;
	char* tbl;
	float t;
	int s;
	int inc;
	int who;
	int key;

	p = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b4);
	s = -1;
	if (((EventRec*) event)->f_70 == s || ((EventRec*) event)->f_70 == -2) {
		goto tail1;
	}
	if (p == 0) {
		goto tail2;
	}
	switch (((EventRec*) event)->f_70) {
	case 0:
		he_AssignActionSlot(0, 0, ((EntityRec*) p)->idx, (unsigned char*) event);
		((EventRec*) event)->f_84 = s;
		((EventRec*) event)->f_70 = ((EventRec*) event)->f_70 + 1;
		return;
	case 1:
		q = gm_StartFilteredEntitySearch(1, 1, ((EventRec*) event)->f_ac);
		if (q == 0) {
			((EventRec*) event)->f_70 = s;
			break;
		}
		ch_StartMovement(
			who,
			key,
			s,
			(char*) (key = *(int*) (q + 1), who = ((EventRec*) event)->f_b4, 0),
			1,
			"HAUCH DES VERFALLS"
		);
		((EventRec*) event)->f_70 = ((EventRec*) event)->f_70 + 1;
		return;
	case 2:
		gm_StartFilteredEntitySearch(1, 1, ((EventRec*) event)->f_ac);
		p = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b4);
		if (p == 0) {
			((EventRec*) event)->f_70 = s;
			return;
		}
		r = (char*) ((EntityRec*) p)->f_184;
		if (*(int*) (r + 0x128) != 0) {
			*(Time14*) (event + 0x52) = g_7f4c00;
			gm_AddTime((void*) (event + 0x52), 0, 4, 0);
			return;
		}
		*(Time14*) (event + 0x52) = g_7f4c00;
		gm_AddTime((void*) (event + 0x52), 1, 0, 0);
		n = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b0);
		m = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b4);
		t = gm_CalcSkillDuelScore(m, n, 2);
		if (n != 0) {
			if (t + gm_RandomFloat01() > g_6629c8) {
				o = (char*) ((EntityRec*) m)->home;
				tbl = (char*) &((CrimeProto*) g_868050)[((BuildingRec*) o)->type];
				((EventRec*) event)->f_bc = 1;
				s = (unsigned short) gm_RandomMod(3) + ((CrimeProto*) tbl)->f_247 * 2 + ((BuildingRec*) o)->f_5c / 50;
				gm_IncreaseEntityStat(n, s);
				he_NotifyFriedhof12(n);
				((EventRec*) event)->f_70 = ((EventRec*) event)->f_70 + 1;
				return;
			}
			he_NotifyFriedhof13(n);
			((EventRec*) event)->f_bc = 0;
		}
		((EventRec*) event)->f_70 = ((EventRec*) event)->f_70 + 1;
		return;
	case 3:
		m = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b4);
		if (m != 0 && (q = (char*) ((EntityRec*) m)->home) != 0) {
			ch_StartMovement(
				who,
				key,
				s,
				(char*) (key = *(int*) (q + 1), who = ((EventRec*) event)->f_b4, 0),
				0,
				"HAUCH DES VERFALLS"
			);
			((EventRec*) event)->f_70 = ((EventRec*) event)->f_70 + 1;
			return;
		}
		((EventRec*) event)->f_70 = s;
		return;
	case 4:
		m = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b4);
		if (m == 0 || (q = (char*) ((EntityRec*) m)->home) == 0) {
			((EventRec*) event)->f_70 = s;
			return;
		}
		r = (char*) ((EntityRec*) m)->f_184;
		if (*(int*) (r + 0x128) != 0) {
			*(Time14*) (event + 0x52) = g_7f4c00;
			gm_AddTime((void*) (event + 0x52), 0, 4, 0);
			return;
		}
		gm_StartFilteredEntitySearch(1, 1, ((EventRec*) event)->f_ac);
		n = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b0);
		tbl = (char*) ((int) g_7f4ca0 + ((EventRec*) event)->house * 540);
		m = (char*) gm_LookupEntityRecordById(((EventRec*) event)->f_b4);
		if (n != 0 && tbl != 0 && m != 0) {
			if (((EventRec*) event)->f_bc != 0) {
				t = 1.0f - gm_GetEntitySkill(m, 1);
				if (!(t + gm_RandomFloat01() > g_6629c8)) {
					inc = 1;
				}
				else {
					inc = 0;
				}
				he_NotifyHauchDesVerfalls(tbl, m, n, inc);
			}
			else {
				he_ShowFriedhofMessage(tbl, m, n);
			}
		}
		((EventRec*) event)->f_70 = -1;
		return;
	}
	return;
tail1:
	if (p != 0) {
		he_AssignActionSlot(0, 0, ((EntityRec*) p)->idx, 0);
	}
tail2:
	he_FreeAction(event);
	return;
}
