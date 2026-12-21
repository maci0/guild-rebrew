#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

extern char str_MAIN_PLAYER_SPECS[];
extern char str_NUM_OF_PLAYER_PROTOTYPES[];
extern char str_ahm_AllocPlayerPrototypes[];
extern char str_PLR_li[];
extern char str_ATTR0[];
extern char str_ATTR1[];
extern char str_ATTR2[];
extern char str_ATTR3[];
extern char str_ATTR4[];
extern char str_20[];
extern char str_ATTR5[];
extern char str_ob_NULL[];
extern char str_42[];
extern char str_NUM_OF_RECIPES_PROTOTYPES[];
extern char str_MAIN_RECIPES_SPECS[];
extern char str_ahm_AllocRecipePrototypes[];
extern char str_RCP_li[];
extern char str_50[];
extern char str_25[];
extern char str_RCPID[];
extern char s_6b5c60[];

extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

int ahm_FindObjektByObName(char* text);

/* ADDRESS: GOLD 0x004eb4c0 */
/* ADDRESS: GOLDTL 0x004ed240 */
/* ADDRESS: GOLDDETL 0x004d9690 */
/* ADDRESS: GOLDDE 0x004eb4c0 */
int ahm_LoadAlchemyDataIni(void)
{
	char path[0x104];
	char app[0x100];
	char out[0x100];
	char* p;

	int i;
	int v;
	double f;

	GetModuleFileNameA((HMODULE) main_Instance, path, 0x104);
	p = strrchr(path, 0x5c);
	p[1] = 0;
	strcat(path, "alchemy_data.ini");
	GetPrivateProfileStringA(str_MAIN_PLAYER_SPECS, str_NUM_OF_PLAYER_PROTOTYPES, s_6b5c60, out, 0x100, path);
	ahm_PlayerPrototypeCount = atoi(out);
	if (ahm_PlayerPrototypeCount <= 0) {
		goto drop_first;
	}
	if (ahm_PlayerPrototypes) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	ahm_PlayerPrototypes = m_alloc(ahm_PlayerPrototypeCount * 0xc, str_ahm_AllocPlayerPrototypes);
	if (ahm_PlayerPrototypes == 0) {
		goto drop_second;
	}

	for (i = 0; i < ahm_PlayerPrototypeCount; i++) {
		sprintf(app, str_PLR_li, i);
		GetPrivateProfileStringA(app, str_ATTR0, str_42, out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_0 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, str_ATTR1, str_42, out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_1 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, str_ATTR2, str_42, out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_2 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, str_ATTR3, str_42, out, 0x100, path);
		v = atoi(out);
		v = v <= 0 ? 0 : v;
		ahm_PlayerPrototypes[i].essence_3 = (v >= 0xfc ? 0xfc : v);
		GetPrivateProfileStringA(app, str_ATTR4, str_20, out, 0x100, path);
		v = atoi(out);
		v = min(max(v, 0x12), 0x1e);

		ahm_PlayerPrototypes[i].alchemist_kind = v;
		GetPrivateProfileStringA(app, str_ATTR5, str_ob_NULL, out, 0x100, path);
		ahm_PlayerPrototypes[i].recipe_object_id = ahm_FindObjektByObName(out);
	}

	GetPrivateProfileStringA(str_MAIN_RECIPES_SPECS, str_NUM_OF_RECIPES_PROTOTYPES, s_6b5c60, out, 0x100, path);
	ahm_RecipePrototypeCount = atoi(out);
	if (ahm_RecipePrototypeCount <= 0) {
		goto drop_first;
	}
	if (ahm_RecipePrototypes) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypes = m_alloc(ahm_RecipePrototypeCount * 0xc, str_ahm_AllocRecipePrototypes);
	if (ahm_RecipePrototypes == 0) {
		goto drop_first;
	}

	i = 0;
	if (ahm_RecipePrototypeCount > 0) {
		do {
			sprintf(app, str_RCP_li, i);
			GetPrivateProfileStringA(app, str_ATTR0, str_50, out, 0x100, path);
			f = min(max(atof(out) * 0.01, 0.0), 1.0);
			*(float*) &ahm_RecipePrototypes[i].score_bonus_attr0_bits = f;
			GetPrivateProfileStringA(app, str_ATTR1, str_25, out, 0x100, path);
			f = min(max(atof(out) * 0.01, 0.0), 1.0);
			*(float*) &ahm_RecipePrototypes[i].score_bonus_attr1_bits = f;
			GetPrivateProfileStringA(app, str_RCPID, str_ob_NULL, out, 0x100, path);
			ahm_RecipePrototypes[i].recipe_object_id = ahm_FindObjektByObName(out);

		} while (++i < ahm_RecipePrototypeCount);
	}
	return 1;
drop_first:
	if (ahm_PlayerPrototypes) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
drop_second:
	if (ahm_RecipePrototypes) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypeCount = 0;
	ahm_PlayerPrototypeCount = 0;
	return 0;
}
