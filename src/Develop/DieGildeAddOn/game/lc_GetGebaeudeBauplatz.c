#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

int sprintf(char*, const char*, ...);
#ifdef REBREW_GOLD
void d3_SelectSceneContext(int, int);
void d3_TransformPoint(char*, float*, float*);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
#define lc_RenderState d3_SelectSceneContext
#define lc_ScenePoint d3_TransformPoint
#define lc_WalkScene d3_VisitSceneObjects
#define lc_SavedRender d3_CurrentContextIndex
#else
void d3_SelectSceneContext(int, int);
void d3_TransformPoint(char*, float*, float*);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
#define lc_RenderState d3_SelectSceneContext
#define lc_ScenePoint d3_TransformPoint
#define lc_WalkScene d3_VisitSceneObjects
#define lc_SavedRender d3_CurrentContextIndex
#endif
/* ADDRESS: GOLDDETL 0x0057dda0 */
/* ADDRESS: GOLDDE 0x0058fc40 */
int lc_GetGebaeudeBauplatz(LC_GEBAEUDE_BAUPLATZ* out, unsigned char* obj)
{
	char buf[0x100];
	int old;

	if (((BUILDING_RECORD*) obj)->scene_object.p == 0) {
		return 0;
	}
	old = lc_SavedRender;
	lc_RenderState(0, 1);
	*(int*) out->name = 0;
	if (lc_GetBauplatzPrefix(obj[0], out->name) == 0) {
		lc_RenderState(old, 1);
		return 0;
	}
	lc_ScenePoint(
		((BUILDING_RECORD*) obj)->scene_object.p,
		(float*) (((BUILDING_RECORD*) obj)->scene_object.p + 0x4c),
		out->position
	);
	sprintf(
		buf,
		"lc_GetGebaeudeBauplatz(): FindPos->Pos:%f  %f  %f",
		out->position[0],
		out->position[1],
		out->position[2]
	);
	out->node = 0;
	lc_WalkScene((char*) d3_ActiveScene, 0, 0x180, lc_MatchGebaeudeBauplatzNode, out);
	if (out->node == 0) {
		lc_RenderState(old, 1);
		return 0;
	}
	lc_RenderState(old, 1);
	return 1;
}
