/* 'sPgf': tag the effect object with its owner id */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#define FX_MAGIC 0x66675073

#include "Develop/DieGildeAddOn/game/game_data.h"

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
EVT_SCRIPT_RECORD* evt_FindScriptById(int);
EVT_SCRIPT_RECORD* evt_LoadGfxScript(const char* name);
void d3_SelectSceneContext(int, int);
void d3_TransformPoint(char*, char*, float*);
void evt_CallScriptFunction(char* o, int n, ...);
void evt_RequestScriptExit(char*);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00560cb0 */
/* ADDRESS: GOLDDE 0x005726b0 */
void he_UpdateNecromancerFog(char* u)
{
	float pos[4];
	HE_ACTION_RECORD* q;
	BUILDING_RECORD* e;
	EVT_SCRIPT_RECORD* o;
	int saved;

	q = he_StartHandlungSearch(1, 1, ((HE_ACTION_RECORD*) u)->f_ac.s32);
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
	if (e == 0 || e->scene_object.p == 0 || q == 0 || q->action_state == -2 || q->action_state == -1) {
		o = evt_FindScriptById(((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0 && o->f_0 == FX_MAGIC && o->f_4 == ((HE_ACTION_RECORD*) u)->f_10) {
			saved = d3_CurrentContextIndex;
			d3_SelectSceneContext(0, 1);
			evt_RequestScriptExit((char*) o);
			d3_SelectSceneContext(saved, 1);
		}
		he_FreeAction(u);
		return;
	}
	if (((HE_ACTION_RECORD*) u)->f_b0 != -1) {
		o = evt_FindScriptById(((HE_ACTION_RECORD*) u)->f_b0);
		if (o != 0) {
			if (o->f_0 == FX_MAGIC && o->f_4 == ((HE_ACTION_RECORD*) u)->f_10) {
				return;
			}
			((HE_ACTION_RECORD*) u)->f_b0 = -1;
		}
	}
	if (((HE_ACTION_RECORD*) u)->f_b4.s32 == 2) {
		o = evt_LoadGfxScript("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_GROSS.esc");
	}
	else if (((HE_ACTION_RECORD*) u)->f_b4.s32 == 1) {
		o = evt_LoadGfxScript("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_MITTEL.esc");
	}
	else {
		o = evt_LoadGfxScript("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_KLEIN.esc");
	}
	if (o == 0) {
		return;
	}
	o->f_0 = FX_MAGIC;
	o->f_4 = ((HE_ACTION_RECORD*) u)->f_10;
	saved = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	d3_TransformPoint(e->scene_object.p, e->scene_object.p + 0x4c, pos);
	pos[1] += 500.0f;
	evt_CallScriptFunction((char*) o, 3, (int) pos[0], (int) pos[1], (int) pos[2]);
	o->f_104 = 0;
	d3_SelectSceneContext(saved, 1);
	((HE_ACTION_RECORD*) u)->f_b0 = o->f_100;
}
