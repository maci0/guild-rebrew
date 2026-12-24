#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>
int gm_CheckDomizilActionState(char*, char**);
int he_StartHandlungSearch(int, ...);
int gm_CalcBuildingCost(char*, int);
int gm_SumQueryEntryValues(int, unsigned char);
int ai_PrepareBuildSite(int, char*, int, int*, int*, int);
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
typedef struct {
	unsigned char kind;
	char pad1[3];
	int f1;
	int f2;
	int f_c[3];
} DOMIZIL_REQUEST;

/* action_phase and actor_or_home are reused as money values once their first
 * use is over: the native body keeps those values in the argument slots. */
/* ADDRESS: GOLDTL 0x0048d6c0 */
/* ADDRESS: GOLD 0x0048e110 */
/* ADDRESS: GOLDDETL 0x0047c590 */
/* ADDRESS: GOLDDE 0x0048e120 */
int ai_StartDomizil(
	int action_code,
	char* actor_or_home,
	int action_phase,
	int* out_action_request,
	int* out_site_request
)
{
	DOMIZIL_REQUEST build;
	DOMIZIL_REQUEST site;
	int available_funds;
	DOMIZIL_REQUEST* site_request_source;
	char* entity = actor_or_home;

	if (gm_CheckDomizilActionState(actor_or_home, &actor_or_home) && action_phase == 0 &&
		(action_code == 0x40 || action_code == 0) &&
		he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) entity) == 0) {
		if (actor_or_home != 0) {
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) actor_or_home].level < 3 &&
				!(actor_or_home[0x5a] & 0x41)) {
				build.f1 = *(unsigned char*) actor_or_home + 1;
				build.f2 = 1;
				site.kind = 4;
				site.f1 = *(int*) (actor_or_home + 1);
				site.f2 = 1;
				actor_or_home = (char*) gm_GetTypeProductValue(build.f1);
				action_phase = ((int) actor_or_home * 0.3f);
				if (ai_PrepareBuildSite(action_code, entity, 0, (int*) &build, (int*) &site, 0) != 0) {
					actor_or_home = (char*) gm_SumQueryEntryValues(*(int*) (entity + 0x178), gm_ActiveTownIndex);
					available_funds = ((int) actor_or_home * 0.95f);
					if (available_funds < action_phase) {
						actor_or_home = (char*) (action_phase - available_funds);
						if ((float) (int) actor_or_home / action_phase < 0.25f) {
							((DOMIZIL_REQUEST*) out_action_request)->kind = 0x12;
							((DOMIZIL_REQUEST*) out_action_request)->f2 = (int) actor_or_home;
							return ((int (*)(int, char*, int, int*, int*))
										ai_StartKreditNehmen)(0x40, entity, 0, out_action_request, out_site_request);
						}
						return 0;
					}
					else {
						*(DOMIZIL_REQUEST*) out_action_request = build;
						site_request_source = &site;
						goto do_copy40;
					}
				}
			}
		}
		else {
			site.kind = 5;
			site.f1 = 0x4b;
			site.f2 = 1;
			if (ai_PrepareBuildSite(action_code, entity, 0, (int*) &site, (int*) &build, 1) != 0) {
				action_phase = gm_CalcBuildingCost(entity, site.f1);
				actor_or_home = (char*) gm_SumQueryEntryValues(*(int*) (entity + 0x178), gm_ActiveTownIndex);
				available_funds = ((int) actor_or_home * 0.95f);
				if (available_funds < action_phase) {
					actor_or_home = (char*) (action_phase - available_funds);
					if ((float) (int) actor_or_home / action_phase < 0.25f) {
						((DOMIZIL_REQUEST*) out_action_request)->kind = 0x12;
						((DOMIZIL_REQUEST*) out_action_request)->f2 = action_phase - available_funds;
						return ((int (*)(int, char*, int, int*, int*))
									ai_StartKreditNehmen)(0x40, entity, 0, out_action_request, out_site_request);
					}
					return 0;
				}
				else {
					*(DOMIZIL_REQUEST*) out_action_request = site;
					site_request_source = &build;
				do_copy40:
					*(DOMIZIL_REQUEST*) out_site_request = *site_request_source;
					return 0x40;
				}
			}
		}
	}
	return 0;
}
