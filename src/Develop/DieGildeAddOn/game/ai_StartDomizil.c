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
	int site_or_build_request[6];
	int upgrade_or_site_request[6];
	int required_funds;
	int available_funds;
	int* site_request_source;
	char* entity = actor_or_home;

	if (gm_CheckDomizilActionState(actor_or_home, &actor_or_home) && action_phase == 0 &&
		(action_code == 0x40 || action_code == 0) &&
		he_StartHandlungSearch(2, 0, 0xd, 2, *(unsigned short*) entity) == 0) {
		if (actor_or_home != 0) {
			if (((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) actor_or_home].level < 3 &&
				!(actor_or_home[0x5a] & 0x41)) {
				upgrade_or_site_request[1] = *(unsigned char*) actor_or_home + 1;
				upgrade_or_site_request[2] = 1;
				*(unsigned char*) site_or_build_request = 4;
				site_or_build_request[1] = *(int*) (actor_or_home + 1);
				site_or_build_request[2] = 1;
				required_funds = (gm_GetTypeProductValue(upgrade_or_site_request[1]) * 0.3f);
				if (ai_PrepareBuildSite(action_code, entity, 0, upgrade_or_site_request, site_or_build_request, 0) !=
					0) {
					available_funds = (gm_SumQueryEntryValues(*(int*) (entity + 0x178), gm_ActiveTownIndex) * 0.95f);
					if (available_funds < required_funds) {
						int shortfall;
						shortfall = required_funds - available_funds;
						if ((float) shortfall / required_funds < 0.25f) {
							out_action_request[2] = shortfall;
							*(char*) out_action_request = 0x12;
							return ((int (*)(int, char*, int, int*, int*))
										ai_StartKreditNehmen)(0x40, entity, 0, out_action_request, out_site_request);
						}
					}
					else {
						memcpy(out_action_request, upgrade_or_site_request, sizeof(upgrade_or_site_request));
						site_request_source = site_or_build_request;
						goto do_copy40;
					}
				}
			}
		}
		else {
			*(unsigned char*) site_or_build_request = 5;
			site_or_build_request[1] = 0x4b;
			site_or_build_request[2] = 1;
			if (ai_PrepareBuildSite(action_code, entity, 0, site_or_build_request, upgrade_or_site_request, 1) != 0) {
				required_funds = gm_CalcBuildingCost(entity, site_or_build_request[1]);
				available_funds = (gm_SumQueryEntryValues(*(int*) (entity + 0x178), gm_ActiveTownIndex) * 0.95f);
				if (available_funds < required_funds) {
					int shortfall;
					shortfall = required_funds - available_funds;
					if ((float) shortfall / required_funds < 0.25f) {
						out_action_request[2] = shortfall;
						*(char*) out_action_request = 0x12;
						return ((int (*)(int, char*, int, int*, int*))
									ai_StartKreditNehmen)(0x40, entity, 0, out_action_request, out_site_request);
					}
				}
				else {
					memcpy(out_action_request, site_or_build_request, sizeof(site_or_build_request));
					site_request_source = upgrade_or_site_request;
				do_copy40:
					memcpy(out_site_request, site_request_source, 24);
					return 0x40;
				}
			}
		}
	}
	return 0;
}
