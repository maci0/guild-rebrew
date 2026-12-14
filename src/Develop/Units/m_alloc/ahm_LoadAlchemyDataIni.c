#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/alchemy_player_prototype.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char s_68dfa8[];
extern char s_68dfbc[];
extern char s_68df8c[];
extern char s_68df84[];
extern char s_68df78[];
extern char s_68df70[];
extern char s_68df68[];
extern char s_68df60[];
extern char s_68df54[];
extern char s_68df5c[];
extern char s_68df44[];
extern char s_68df4c[];
extern char s_68df80[];
extern char s_68df28[];
extern char s_68df14[];
extern char s_68def8[];
extern char s_68def0[];
extern char s_68deec[];
extern char s_68dee8[];
extern char s_68dee0[];
extern char s_6b5c60[];


extern ALCHEMY_PLAYER_PROTOTYPE* ahm_PlayerPrototypes;
extern int ahm_RecipePrototypeCount;
extern ALCHEMY_RECIPE_PROTOTYPE* ahm_RecipePrototypes;

int ahm_FindObjektByObName(char* text);

/* ADDRESS: GOLD 0x004eb4c0 */
/* ADDRESS: GOLDTL 0x004ed240 */
/* ADDRESS: GOLDDE 0x004d9690 */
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
	GetPrivateProfileStringA(s_68dfa8, s_68dfbc, s_6b5c60, out, 0x100, path);
	ahm_PlayerPrototypeCount = atoi(out);
	if (ahm_PlayerPrototypeCount <= 0) {
		goto drop_first;
	}
	if (ahm_PlayerPrototypes) {
		m_FreeTracked(ahm_PlayerPrototypes);
		ahm_PlayerPrototypes = 0;
	}
	ahm_PlayerPrototypes = m_alloc(ahm_PlayerPrototypeCount * 0xc, s_68df8c);
	if (ahm_PlayerPrototypes == 0) {
		goto drop_second;
	}

		for (i = 0; i < ahm_PlayerPrototypeCount; i++) {
			sprintf(app, s_68df84, i);
			GetPrivateProfileStringA(app, s_68df78, s_68df80, out, 0x100, path);
			v = atoi(out);
			v = v <= 0 ? 0 : v;
			ahm_PlayerPrototypes[i].b = (v >= 0xfc ? 0xfc : v);
			GetPrivateProfileStringA(app, s_68df70, s_68df80, out, 0x100, path);
			v = atoi(out);
			v = v <= 0 ? 0 : v;
			ahm_PlayerPrototypes[i].c = (v >= 0xfc ? 0xfc : v);
			GetPrivateProfileStringA(app, s_68df68, s_68df80, out, 0x100, path);
			v = atoi(out);
			v = v <= 0 ? 0 : v;
			ahm_PlayerPrototypes[i].d = (v >= 0xfc ? 0xfc : v);
			GetPrivateProfileStringA(app, s_68df60, s_68df80, out, 0x100, path);
			v = atoi(out);
			v = v <= 0 ? 0 : v;
			ahm_PlayerPrototypes[i].e = (v >= 0xfc ? 0xfc : v);
			GetPrivateProfileStringA(app, s_68df54, s_68df5c, out, 0x100, path);
			v = atoi(out);
			v = min(max(v, 0x12), 0x1e);


			ahm_PlayerPrototypes[i].k = v;
			GetPrivateProfileStringA(app, s_68df44, s_68df4c, out, 0x100, path);
			ahm_PlayerPrototypes[i].f = ahm_FindObjektByObName(out);

		}

	GetPrivateProfileStringA(s_68df14, s_68df28, s_6b5c60, out, 0x100, path);
	ahm_RecipePrototypeCount = atoi(out);
	if (ahm_RecipePrototypeCount <= 0) {
		goto drop_first;
	}
	if (ahm_RecipePrototypes) {
		m_FreeTracked(ahm_RecipePrototypes);
		ahm_RecipePrototypes = 0;
	}
	ahm_RecipePrototypes = m_alloc(ahm_RecipePrototypeCount * 0xc, s_68def8);
	if (ahm_RecipePrototypes == 0) {
		goto drop_first;
	}

	i = 0;
	if (ahm_RecipePrototypeCount > 0) {
	do {
		sprintf(app, s_68def0, i);
		GetPrivateProfileStringA(app, s_68df78, s_68deec, out, 0x100, path);
		f = min(max(atof(out) * 0.01, 0.0), 1.0);
		*(float*) &ahm_RecipePrototypes[i].a = f;
		GetPrivateProfileStringA(app, s_68df70, s_68dee8, out, 0x100, path);
		f = min(max(atof(out) * 0.01, 0.0), 1.0);
		*(float*) &ahm_RecipePrototypes[i].b = f;
		GetPrivateProfileStringA(app, s_68dee0, s_68df4c, out, 0x100, path);
		ahm_RecipePrototypes[i].key = ahm_FindObjektByObName(out);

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
