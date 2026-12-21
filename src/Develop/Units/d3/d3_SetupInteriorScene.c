#include "Develop/DieGildeAddOn/game/game_data.h"
#pragma pack(push, 1)
/* SIZE 0x61 */
typedef struct {
	unsigned char office;
	char pad1[0x26];
	unsigned short slot;
	char pad29[0x34];
	int home;
} Player;

/* SIZE 0x24d */
typedef struct {
	unsigned char kind;
	char pad1[0x24c];
} Office;
#pragma pack(pop)

/* SIZE 0x228 */
typedef struct {
	char pad0[0x224];
	int shown;
} Contact;

#include "Develop/DieGildeAddOn/game/game_player.h"

void* gm_QueryEntities(int, int, int, ...);
Contact* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_SetObjectVisible(Contact*, int);
void evt_StartShopIntroScript(Player*, void*);
void d3_TraverseSceneObjects(int, int, int, void*);
void d3snd_PlayBuildingAmbient(Player*);
int gm_CheckEntityType(Player*);
void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, Player* context);
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_UpdateSceneDetailLevel(int, char);
void d3_UpdateTerrainSeasonTextures(void);
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDETL 0x005016c0 */
/* ADDRESS: GOLDDE 0x00513400 */
void d3_SetupInteriorScene(Player* p, void* unit)
{
	Office* o;
	Contact* c;

	o = &((Office*) lpGebaeudePROT)[p->office];
	if (unit == 0) {
		unit = gm_QueryEntities(p->home, 2, 6, 0, 0xfd);
	}
	c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF");
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_METALL");
	}
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_SKRIPTE");
	}
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_HOLZ");
	}
	if (c == 0) {
		c = (Contact*) d3_FindSceneObject(0, 0xa0, 0, "contact_EINKAUF_STEIN");
	}
	if (c != 0) {
		if (p->slot == gm_LocalPlayerSlot) {
			d3_SetObjectVisible(c, 0);
		}
		else {
			d3_SetObjectVisible(c, 1);
			evt_StartShopIntroScript(p, unit);
		}
		c->shown = 1;
	}
	else if (o->kind == 5 && p->slot != gm_LocalPlayerSlot) {
		evt_StartShopIntroScript(p, unit);
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x20, d3snd_PlayNamedSceneSound);
	d3snd_PlayBuildingAmbient(p);
	if (gm_CheckEntityType(p) == 0) {
		d3_VisitSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ApplyBuildingTextureSet, p);
	}
	d3_UpdateSceneDetailLevel(d3_CurrentFloor, 0);
	d3_UpdateTerrainSeasonTextures();
	d3_PrecacheAllSceneTextures(0);
	d3_ApplySceneLightingPreset();
}
