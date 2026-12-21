#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int id);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_IsEntityAtBuilding(char*, char*);
void he_FreeAction(char* unit);
int gm_ResolveEntityById(void**, void**, void**, int);
unsigned short* gm_SetupEntityQuery(unsigned char*);
void cm_SendCancelCharacterActions(int);
int ch_StartMovement(int, int, int, char*, int, char*);
void cm_RequestPlayAnimation(int, char*, int);
void gm_AddTime(void*, int, int, int);
int gm_RandomMod(int);

/* ADDRESS: GOLDTL 0x0057d0d0 */
/* ADDRESS: GOLDDETL 0x00562f00 */
/* ADDRESS: GOLDDE 0x005748d0 */
void he_UpdateEvent0a1(char* entity)
{
	int found;
	int mode;
	int flag;
	int i;
	int n;
	int k;
	int v;
	char* o;
	char* q;

	int* ids;

	n = 0;
	found = 0;
	mode = 0;
	{
		int objs[4];
		ids = (int*) (entity + 0x8c);
		memset(objs, 0, sizeof(objs));
		i = 4;
		do {
			v = *ids;
			if (v != -1) {
				o = gm_LookupEntityRecordById(v);
				if (o != 0) {
					objs[n] = (int) o;
					n++;
				}
			}
			ids++;
			i--;
		} while (i != 0);
		v = ((HE_ACTION_RECORD*) entity)->action_state;
		if (v == -1 || v == -2 || n == 0) {
			for (i = 0; i < n; i++) {
				((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, *(unsigned short*) objs[i], 0);
			}
			he_FreeAction(entity);
			return;
		}
		if (v == 0) {
			mode = -1;
			if (((HE_ACTION_RECORD*) entity)->f_b0 > 0) {
				found = he_FindNextTargetBuilding0a1(entity);
				flag = 1;
				((HE_ACTION_RECORD*) entity)->f_bc = ((HE_ACTION_RECORD*) entity)->f_bc + 1;
			}
			else {
				gm_ResolveEntityById((void**) &found, 0, 0, ((HE_ACTION_RECORD*) entity)->f_10);
				flag = 0;
				if (found != 0) {
					q = (char*) gm_SetupEntityQuery((unsigned char*) found);
					if (q != 0) {
						mode = *(int*) (q + 2);
					}
				}
			}
			if (found == 0) {
				((HE_ACTION_RECORD*) entity)->action_state = -1;
				*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
				return;
			}
			((HE_ACTION_RECORD*) entity)->f_d0.s32 = *(int*) (found + 1);
			for (i = 0; i < n; i++) {
				o = (char*) objs[i];
				((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, *(unsigned short*) o, entity);
				cm_SendCancelCharacterActions(*(int*) (o + 4));
				ch_StartMovement(*(int*) (o + 4), *(int*) (found + 1), mode, 0, flag, "Bettler");
			}
			((HE_ACTION_RECORD*) entity)->action_state = 1;
			*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
			gm_AddTime(entity + 0x52, 0, 10, 0);
			return;
		}
		gm_ResolveEntityById((void**) &found, 0, 0, ((HE_ACTION_RECORD*) entity)->f_d0.s32);
		if (found == 0) {
			((HE_ACTION_RECORD*) entity)->action_state = -1;
			*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
			return;
		}
		if (((HE_ACTION_RECORD*) entity)->action_state == 1) {
			char anim[10][64] = {
				"zirkus/anfeuern",
				"zirkus/handstand",
				"zirkus/handstand2",
				"zirkus/lachen",
				"zirkus/lang_winken",
				"zirkus/posieren",
				"zirkus/ruecksalto",
				"zirkus/ruecksalto2",
				"zirkus/stehend_beschwoeren",
				"zirkus/tief_verbeugen"
			};

			for (i = 0; i < n; i++) {
				if (gm_IsEntityAtBuilding((char*) objs[i], (char*) found) == 0) {
					((HE_ACTION_RECORD*) entity)->action_state = 1;
					*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
					gm_AddTime(entity + 0x52, 0, 5, 0);
					return;
				}
			}
			if (((HE_ACTION_RECORD*) entity)->f_b0 <= 0) {
				for (i = 0; i < n; i++) {
					((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, *(unsigned short*) objs[i], 0);
				}
				he_AwardEvent0a1Yield(entity);
				((HE_ACTION_RECORD*) entity)->action_state = -1;
				*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
				return;
			}
			*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
			gm_AddTime(entity + 0x52, 2, 0, 0);
			((HE_ACTION_RECORD*) entity)->action_state = 2;
			for (i = 0; i < n; i++) {
				o = (char*) objs[i];
				if (*(int*) (o + 0x184) != 0) {
					k = 8;
					do {
						cm_RequestPlayAnimation(
							*(int*) (o + 4),
							anim[gm_RandomMod(10) & 0xffff],
							(gm_RandomMod(2) & 0xffff) + 1
						);
						k--;
					} while (k != 0);
				}
			}
			return;
		}
		if (((HE_ACTION_RECORD*) entity)->action_state == 2) {
			for (i = 0; i < n; i++) {
				cm_SendCancelCharacterActions(*(int*) (objs[i] + 4));
			}
			he_AccumulateEvent0a1Yield(entity, n);
			((HE_ACTION_RECORD*) entity)->f_b0 = ((HE_ACTION_RECORD*) entity)->f_b0 - 0x78;
			*(pos14_7f4c00*) (entity + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) entity)->action_state = 0;
		}
	}
}
