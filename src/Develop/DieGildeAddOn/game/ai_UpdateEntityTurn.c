/* Reconstruction of ai_UpdateEntityTurn (Europa 1400 Gold). */
#include "Develop/DieGildeAddOn/game/client_method_registry.h"

typedef struct AI_TURN_ENTITY {
	char bytes[0x21c];
} AI_TURN_ENTITY;

typedef struct AI_TURN_BUILDING {
	char bytes[0xa9];
} AI_TURN_BUILDING;

typedef struct AI_TURN_PROTO {
	char bytes[0x24d];
} AI_TURN_PROTO;

extern char* g_889f74;
extern char* g_7e3f30;
extern const unsigned int gm_ResidenceBuildingMaskLo;
extern const unsigned int gm_ResidenceBuildingMaskHi;
extern char g_770b82[];
extern char g_7d5f82[];
extern int g_770ae4;
extern int g_770ae6;
extern int g_6f0468;
extern AM_METHOD am_Methods[];

int ai_IsEntityTurnActive(AI_TURN_ENTITY* entity);
int gm_GetBuildingTypeCategory(int arg1);
int cm_RequestAssignWorker(int player, char assignment_flag, int role_id, int worker_kind);
int sprintf(char*, const char*, ...);
AI_TURN_ENTITY* ai_UpdateEntityFeud(AI_TURN_ENTITY* entityArg);
void ai_BuildActionCandidates(AI_TURN_ENTITY* subjectArg);
int ai_SelectEntityMethod(int entityId);
int ai_RunSelectedMethod(int entity_idx);
/* ADDRESS: GOLD 0x0047e350 */
/* ADDRESS: GOLDTL 0x0047d810 */
/* ADDRESS: GOLDDETL 0x0046c7d0 */
/* ADDRESS: GOLDDE 0x0047e360 */
void ai_UpdateEntityTurn(AI_TURN_ENTITY* entity)
{
	int remaining;
	char buf[1024];
	int found;
	unsigned int lo;
	unsigned int hi;
	AI_TURN_BUILDING* building;
	AI_TURN_PROTO* proto;
	char* candidate;
	unsigned int state;
	int x223;
	int x230;

	if (!ai_IsEntityTurnActive(entity)) {
		return;
	}
	if (*(unsigned int*) ((char*) entity + 0x1cc) & 0x3000) {
		return;
	}
	remaining = 0x100;
	building = (AI_TURN_BUILDING*) g_889f74;
	do {
		if (*(unsigned char*) building) {
			proto = &((AI_TURN_PROTO*) g_7e3f30)[*(unsigned char*) building];
			lo = 0;
			hi = 0;
			if (*(unsigned char*) proto > 0x1f) {
				hi = 1 << (*(unsigned char*) proto - 0x20);
			}
			else {
				lo = 1 << *(unsigned char*) proto;
			}
			if (*(unsigned short*) ((char*) building + 0x27) == *(unsigned short*) ((char*) entity) &&
				!(*(unsigned char*) ((char*) building + 0x5a) & 1) &&
				((gm_ResidenceBuildingMaskLo & lo) || (gm_ResidenceBuildingMaskHi & hi))) {
				found = 0;
				candidate = g_770b82;
				do {
					if ((int) candidate >= (int) g_7d5f82) {
						break;
					}
					if (*(unsigned short*) (candidate - 2) != 0xffff &&
						*(char**) (candidate + 0x16a) == (char*) building &&
						(*(unsigned char*) candidate == 1 || *(unsigned char*) candidate == 2)) {
						found = 1;
					}
					candidate += 0x21c;
				} while (!found);
				if (gm_GetBuildingTypeCategory(*(unsigned char*) building) != 6 && !found) {
					proto = &((AI_TURN_PROTO*) g_7e3f30)[*(unsigned char*) building];
					x223 = *((unsigned char*) proto + 0x223);
					x230 = *((unsigned char*) proto + 0x230);
					cm_RequestAssignWorker((int) building, 1, x230, x223);
					sprintf(
						buf,
						"%li:%02li - %s stellt Meister f\374r '%s' ein",
						g_770ae4 & 0xffff,
						g_770ae6,
						(char*) entity + 0x30,
						(char*) building + 5
					);
				}
			}
		}
		building++;
		remaining--;
	} while (remaining);
	if (*(unsigned char*) ((char*) entity + 8) <= 0) {
		return;
	}
	g_6f0468 = (int) ai_UpdateEntityFeud(entity);
	ai_BuildActionCandidates(entity);
	state = *(unsigned char*) ((char*) entity + 0x132);
	if (!*(unsigned char*) ((char*) entity + 0x1b1) && ai_SelectEntityMethod(*(unsigned short*) ((char*) entity))) {
		if (*(unsigned char*) ((char*) entity + 0x132) != state ||
			(am_Methods[*(unsigned char*) ((char*) entity + 0x132)].flags & 0x200)) {
			ai_RunSelectedMethod(*(unsigned short*) ((char*) entity));
		}
	}
	g_6f0468 = 0;
}
