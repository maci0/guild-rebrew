#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
int __cdecl cut_StartSceneCutscene(char *);
int __cdecl d3_UpdateWeatherAndSkyBlend(void);
void __cdecl d3_ResetSkyDomeNormals(int, int);
int __cdecl sb_LoadSampleBank(char *, int);
void *__cdecl gm_StartFilteredEntitySearch(int, int, int);
int __cdecl cut_GetBuildingCombatType(void *);
int __cdecl sb_LoadLocalizedSampleBank(char *, int);
int __cdecl d3_AcquireModel(char *, char *);
int __cdecl d3sm_CreateMap(int, int, int);
int __cdecl gm_LookupEntityRecordById(int);
void __cdecl d3_CollectCombatArenaMarkers(void);
void __cdecl cm_BeginCommandSync(void);
void __cdecl cm_SendSellObjekt(int, int, int, int, int, int);
void __cdecl cm_EndCommandSync(void);
int __cdecl cm_AreQueuedCommandsDone(void);
void __cdecl cm_StepCommandQueue(void);
int __cdecl cut_SpawnCombatActor(int, char *);
void __cdecl SelectTextureSet(int, int, int, int);
void __cdecl d3_TraverseSceneObjects(int, int, int, int);
int __cdecl sprintf(char *, char *, ...);
int __cdecl d3_FindSceneObject(int, int, int, char *);
void __cdecl d3_SetObjectVisible(int, int);
void __cdecl gm_ShuffleBytes(int, void *);
void __cdecl d3_SetSubtreeVisible(int, int);
int __cdecl gm_QueryEntities(int, int, ...);
void __cdecl gm_FindRecordById(int);
int __cdecl gm_NextEntityQueryMatch(void);
void __cdecl d3_TransformPoint(int, int, void *);
int __cdecl d3_LoadObjectFile(char *, int, int);
void __cdecl d3_SetNodePosition(int, void *);
void __cdecl d3sm_Rebuild(int, int);
int __cdecl gm_GetBuildingTechEffect(int, int, int);
int __cdecl gm_CheckEntityType(void *);
#include "Develop/DieGildeAddOn/game/game_data.h"
#ifdef REBREW_GOLD
extern char d3_ActiveBombs[];
extern int g_68b79c;
extern int cut_BombSampleBank;
extern unsigned short *cut_CombatDefenderEntity;
#endif
extern double g_664ef8;
extern int g_6b89c0; extern char g_6a2574[];
typedef struct BuildingRow4d1ff0 { unsigned char kind; char fields[0x24c]; } BuildingRow4d1ff0;
typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;
#if defined(REBREW_GOLD)
#define SCENE_CTX_STRIDE 0x3e0
#define ADDR_1043378 0xfd7c58
#define ADDR_9BA2E0 0x935d20
#define ADDR_9B4904 0x9304c4
#define ADDR_9B4A44 0x930604
#define ADDR_9B8E40 0x934980
#define ADDR_9B9EC0 0x935a00
#define ADDR_9B4A40 0x930600
#define ADDR_9B8DC0 0x934980
#define ADDR_9B4848 0x930408
#define ADDR_9B4908 0x9304c8
#define ADDR_772EBC 0x6f0d0c
#define ADDR_772EC0 0x6f0d10
#define ADDR_772EC8 0x6f0d18
#define ADDR_772ECC 0x6f0d1c
#define ADDR_772ED0 0x6f0d20
#define ADDR_772ED4 0x6f0d24
#define ADDR_772ED8 0x6f0d28
#define ADDR_772EDC 0x6f0d2c
#define ADDR_772EE0 0x6f0d30
#define ADDR_772EE4 0x6f0d34
#define ADDR_772EE8 0x6f0d38
#define ADDR_772EEC 0x6f0d3c
#define ADDR_772EF0 0x6f0d40
#define ADDR_772EF4 0x6f0d44
#define ADDR_772EF8 0x6f0d48
#define ADDR_772F00 0x6f0d50
#define ADDR_772F04 0x6f0d54
#define ADDR_772F0C 0x6f0d5c
#define ADDR_9BA2C0 0x935d00
#define ADDR_6A2570 0x623820
#define ADDR_772EB4 0x6f0d04
#define ADDR_772E98 0x6f0ce8
#define ADDR_4D1FD0 0x4d0f80
#define ADDR_68B798 0x60cb38
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4bf2e0: addresses read from its body (D18) */
#define SCENE_CTX_STRIDE 0x3dc
#define ADDR_1043378 0x1043378
#define ADDR_9BA2E0 0x9ba2e0
#define ADDR_9B4904 0x9b4904
#define ADDR_9B4A44 0x9b4a44
#define ADDR_9B8E40 0x961bc0
#define ADDR_9B9EC0 0x9b9ec0
#define ADDR_9B4A40 0x9b4a40
#define ADDR_9B8DC0 0x9b8dc0
#define ADDR_9B4848 0x9b4848
#define ADDR_9B4908 0x9b4908
#define ADDR_772EBC 0x772ebc
#define ADDR_772EC0 0x772ec0
#define ADDR_772EC8 0x772ec8
#define ADDR_772ECC 0x772ecc
#define ADDR_772ED0 0x772ed0
#define ADDR_772ED4 0x772ed4
#define ADDR_772ED8 0x772ed8
#define ADDR_772EDC 0x772edc
#define ADDR_772EE0 0x772ee0
#define ADDR_772EE4 0x772ee4
#define ADDR_772EE8 0x6360bc
#define ADDR_772EEC 0x772eec
#define ADDR_772EF0 0x71c208
#define ADDR_772EF4 0x772ef4
#define ADDR_772EF8 0x772ef8
#define ADDR_772F00 0x772f00
#define ADDR_772F04 0x634f34
#define ADDR_772F0C 0x772f0c
#define ADDR_9BA2C0 0x9ba2c0
#define ADDR_6A2570 0x6a2570
#define ADDR_772EB4 0x772eb4
#define ADDR_772E98 0x772e98
#define ADDR_4D1FD0 0x4d1fd0
#define ADDR_68B798 0x68b798
#else
#define SCENE_CTX_STRIDE 0x3dc
#define ADDR_1043378 0x1043378
#define ADDR_9BA2E0 0x9ba2e0
#define ADDR_9B4904 0x9b4904
#define ADDR_9B4A44 0x9b4a44
#define ADDR_9B8E40 0x9b8e40
#define ADDR_9B9EC0 0x9b9ec0
#define ADDR_9B4A40 0x9b4a40
#define ADDR_9B8DC0 0x9b8dc0
#define ADDR_9B4848 0x9b4848
#define ADDR_9B4908 0x9b4908
#define ADDR_772EBC 0x772ebc
#define ADDR_772EC0 0x772ec0
#define ADDR_772EC8 0x772ec8
#define ADDR_772ECC 0x772ecc
#define ADDR_772ED0 0x772ed0
#define ADDR_772ED4 0x772ed4
#define ADDR_772ED8 0x772ed8
#define ADDR_772EDC 0x772edc
#define ADDR_772EE0 0x772ee0
#define ADDR_772EE4 0x772ee4
#define ADDR_772EE8 0x772ee8
#define ADDR_772EEC 0x772eec
#define ADDR_772EF0 0x772ef0
#define ADDR_772EF4 0x772ef4
#define ADDR_772EF8 0x772ef8
#define ADDR_772F00 0x772f00
#define ADDR_772F04 0x772f04
#define ADDR_772F0C 0x772f0c
#define ADDR_9BA2C0 0x9ba2c0
#define ADDR_6A2570 0x6a2570
#define ADDR_772EB4 0x772eb4
#define ADDR_772E98 0x772e98
#define ADDR_4D1FD0 0x4d1fd0
#define ADDR_68B798 0x68b798
#endif
/* ADDRESS: GOLDTL 0x004d1ff0 */
/* ADDRESS: GOLDDE 0x004bf2e0 */
void __cdecl cut_SetupBattleArena(COMBAT_CUTSCENE_DLG *arg)
{
	int first;
	int cur;
	int base;
	int mode;
	int i;
	int j;
	int k;
	int n;
	int m;
	int *p;
	int ent;
	int e;
	int t;
	int r;
	int h;
	int containerId;
	int v10;
	int slots[3];
	char ids[12];
	unsigned char c;
	short *sp;
	int **pp;
	unsigned char pathbuf[0x10];
	char buf[0x100];
	mode = 0xa;
	if ((((unsigned char *) arg)[0x7c] & 1) != 0) {
		if ((((unsigned char *) arg)[0x7c] & 8) != 0)
			cut_StartSceneCutscene("Kampfszenario_STADT.ed3");
		else
			cut_StartSceneCutscene("Kampfszenario_BERGPASS.ed3");
	} else {
		if ((((unsigned char *) arg)[0x7c] & 4) != 0) {
			cut_StartSceneCutscene("Kampfszenario_BERGPASS.ed3");
		} else {
			ent = (int) gm_StartFilteredEntitySearch(1, 1, *(int *) ((unsigned char *) arg + 0x14));
			if (gm_CheckEntityType((void *) ent) != 0) {
				c = ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(unsigned char *) ent].category;
				if (c == 0x10) {
					cut_StartSceneCutscene("Kampfszenario_RAEUBERLAGER.ed3");
					mode = 0xf;
				} else if (c == 0xc)
					cut_StartSceneCutscene("Kampfszenario_STEINBRUCH.ed3");
				else if (c == 0xb)
					cut_StartSceneCutscene("Kampfszenario_WALDSTUECK.ed3");
				else if (c == 0xd)
					cut_StartSceneCutscene("Kampfszenario_MINE.ed3");
			} else {
				base = (int) &((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*(unsigned char *) ent];
				c = ((BUILDING_PROTOTYPE*)base)->category;
				if (c == 4) {
					c = ((BUILDING_PROTOTYPE*)base)->level;
					if (c == 1)
						cut_StartSceneCutscene("Kampfszenario_SCHMUGGLERLOCH.ed3");
					else if (c == 2)
						cut_StartSceneCutscene("Kampfszenario_UNTERSCHLUPF.ed3");
					else if (c == 3)
						cut_StartSceneCutscene("Kampfszenario_DIEBESGILDE.ed3");
				} else if (c == 0x13) {
					c = ((BUILDING_PROTOTYPE*)base)->level;
					if (c == 1)
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_KLEIN.ed3");
					else if (c == 2)
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_MITTEL.ed3");
					else if (c == 3)
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_GROSS.ed3");
				}
			}
		}
	}
	cur = *(int *) (*(int *) &d3_ActiveScene + 0xb0);
	d3_UpdateSeasonTextures();
	if (*(int *) &d3_CurrentFloor != 0) {
		*(int *) (*(int *) &d3_CurrentContextIndex * SCENE_CTX_STRIDE + ADDR_1043378) = *(int *) ADDR_1043378;
		g_6b89c0 = *(int *) ADDR_1043378;
		d3_UpdateWeatherAndSkyBlend();
		d3_ResetSkyDomeNormals(g_6b89c0, 1);
	}
	for (p = (int *) ADDR_9BA2E0, i = 0x20; i != 0; i--)
		*p++ = -1;
	for (p = (int *) ADDR_9B4904; p < (int *) ADDR_9B4A44; p += 5) {
		p[1] = -1;
		p[0] = 0;
		p[2] = 0;
	}
	for (p = (int *) ADDR_9B8E40, i = 0x400; i != 0; i--)
		*p++ = 0;
	for (p = (int *) &d3_ActiveBombs, i = 0x40; i != 0; i--)
		*p++ = 0;
	for (p = (int *) ADDR_9B9EC0, i = 0x80; i != 0; i--)
		*p++ = 0;
	for (p = (int *) ADDR_9B4A40, i = 0x10e0; i != 0; i--)
		*p++ = 0;
	for (sp = (short *) ADDR_9B4A40; sp < (short *) ADDR_9B8DC0; sp += 0x10e)
		*sp = -1;
	for (p = (int *) ADDR_9B4848; p < (int *) ADDR_9B4908; p += 8)
		*p = -1;
	*(int *) ADDR_772EBC = sb_LoadSampleBank("kampf.sbf", 1);
	*(int *) ADDR_772EC0 = sb_LoadSampleBank("kampf\\armbrust.sbf", 1);
	*(int *) &cut_BombSampleBank = sb_LoadSampleBank("kampf\\bombeundtopf.sbf", 1);
	*(int *) ADDR_772EC8 = sb_LoadSampleBank("kampf\\dolche.sbf", 1);
	*(int *) ADDR_772ECC = sb_LoadSampleBank("kampf\\pistole.sbf", 1);
	*(int *) ADDR_772ED0 = sb_LoadSampleBank("kampf\\schwerter.sbf", 1);
	first = (int) gm_StartFilteredEntitySearch(1, 1, *(int *) ((unsigned char *) arg + 0x10c));
	if (first != 0)
		*(int *) ADDR_772F00 = cut_GetBuildingCombatType((void *) first);
	t = *(int *) ADDR_772F00;
	if (t == 2) {
		*(int *) ADDR_772ED4 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
		*(int *) ADDR_772EDC = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
		*(int *) ADDR_772EE4 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
		*(int *) ADDR_772EEC = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
		*(int *) ADDR_772EF4 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
	} else if (t == 1) {
		*(int *) ADDR_772ED4 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
		*(int *) ADDR_772EDC = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
		*(int *) ADDR_772EE4 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
		*(int *) ADDR_772EEC = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
		*(int *) ADDR_772EF4 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
	} else if (t == 0) {
		*(int *) ADDR_772ED4 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
		*(int *) ADDR_772EDC = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
		*(int *) ADDR_772EE4 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
		*(int *) ADDR_772EEC = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
		*(int *) ADDR_772EF4 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
	}
	first = (int) gm_StartFilteredEntitySearch(1, 1, *(int *) ((unsigned char *) arg + 0x14));
	if (first != 0)
		*(int *) ADDR_772F04 = cut_GetBuildingCombatType((void *) first);
	t = *(int *) ADDR_772F04;
	if (t != *(int *) ADDR_772F00) {
		if (t == 2) {
			*(int *) ADDR_772ED8 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
			*(int *) ADDR_772EE0 = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
			*(int *) ADDR_772EE8 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
			*(int *) ADDR_772EF0 = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
			*(int *) ADDR_772EF8 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
		} else if (t == 1) {
			*(int *) ADDR_772ED8 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
			*(int *) ADDR_772EE0 = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
			*(int *) ADDR_772EE8 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
			*(int *) ADDR_772EF0 = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
			*(int *) ADDR_772EF8 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
		} else if (t == 0) {
			*(int *) ADDR_772ED8 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
			*(int *) ADDR_772EE0 = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
			*(int *) ADDR_772EE8 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
			*(int *) ADDR_772EF0 = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
			*(int *) ADDR_772EF8 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
		}
	} else {
		*(int *) ADDR_772ED8 = *(int *) ADDR_772ED4;
		*(int *) ADDR_772EE0 = *(int *) ADDR_772EDC;
		*(int *) ADDR_772EE8 = *(int *) ADDR_772EE4;
		*(int *) ADDR_772EF0 = *(int *) ADDR_772EEC;
		*(int *) ADDR_772EF8 = *(int *) ADDR_772EF4;
	}
	*(int *) ADDR_772F0C = d3_AcquireModel("ub_STIEFEL", "ub_STIEFEL");
	if (cur == 0) {
		cur = d3sm_CreateMap(*(int *) &d3_CurrentFloor, *(int *) (*(int *) &d3_ActiveScene + 0xb4), 2);
		*(int *) (*(int *) &d3_ActiveScene + 0xb0) = cur;
		cur = *(int *) (*(int *) &d3_ActiveScene + 0xb0);
	}
	*(float *) ADDR_9BA2C0 = (float) (*(float *) (cur + 0x10) * g_664ef8);
	*(int *) ADDR_6A2570 = 0x3e19999a;
	g_6a2574[0] = 0;
	*(void **) ADDR_772EB4 = (void *) arg;
	d3_CollectCombatArenaMarkers();
	*(int *) &cut_CombatDefenderEntity = gm_LookupEntityRecordById(*(int *) ((unsigned char *) arg + 0x34));
	*(int *) ADDR_772E98 = gm_LookupEntityRecordById(*(int *) ((unsigned char *) arg + 0x38));
	if (*(int *) (*(unsigned short *) &gm_LocalPlayerSlot * 0x21c + (unsigned long)&gm_EntityIdField) == g_68b79c && (((unsigned char *) arg)[0x7c] & 1) != 0) {
		cm_BeginCommandSync();
		for (p = (int *) ((unsigned char *) arg + 0x100), i = 3; i != 0; i--, p++) {
			if (*p != -1)
				cm_SendSellObjekt(-2, -1, 0x154, 1, *(unsigned char *) &gm_ActiveTownIndex, 0);
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0)
			cm_StepCommandQueue();
	}
	for (p = (int *) ((unsigned char *) arg + 0xc0), i = 0x10; i != 0; i--, p++) {
		if (*p != -1) {
			e = cut_SpawnCombatActor(*p, "dummy_OFFENSE_ENTRY");
			*(int *) (e + 0x16c) = *(int *) &cut_CombatDefenderEntity;
			if (*(int *) (e + 0x184) != 0) {
				t = *(int *) (*(int *) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int *) (t + 0x1cc), 5, 1);
			}
		}
	}
	for (p = (int *) ((unsigned char *) arg + 0x80), i = 0x10; i != 0; i--, p++) {
		if (*p != -1) {
			e = cut_SpawnCombatActor(*p, "dummy_DEFENSE_ENTRY");
			*(int *) (e + 0x16c) = *(int *) ADDR_772E98;
			*(float *) (*(int *) (e + 0x184) + 0x1a0) =
				(float) (*(float *) (*(int *) (e + 0x184) + 0x1a0) * 1.2);
			if (*(int *) (e + 0x184) != 0) {
				t = *(int *) (*(int *) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int *) (t + 0x1cc), 4, 1);
			}
		}
	}
	d3_TraverseSceneObjects(*(int *) &d3_ActiveScene, 0, 0xc0, ADDR_4D1FD0);
	base = *(int *) &d3_ActiveScene;
	pp = (int **) &ch_ContextCharacters;
	for (i = 0x20; i != 0; i--)
		*pp++ = 0;
	pp = (int **) &ch_ContextCharacters;
	for (sp = (short *) ADDR_9B4A40; sp < (short *) ADDR_9B8DC0; sp += 0x10e) {
		if (*sp != -1 && *(int *) (sp + 0xc2) != 0
			&& *(int *) (*(int *) (sp + 0xc2) + 0x88) == base)
			*pp++ = (int *) sp;
	}
	for (i = 1; i < 9; i++) {
		sprintf(buf, "WARE_0%i", i);
		h = d3_FindSceneObject(0, 0x40, 0, buf);
		if (h != 0)
			d3_SetObjectVisible(h, 0);
	}
	i = 0;
	p = (int *) ((unsigned char *) arg + 0x100);
	do {
		slots[0] = 0;
		slots[1] = 0;
		slots[2] = 0;
		gm_ShuffleBytes(9, ids);
		i++;
		sprintf(buf, "dummy_KARREN_0%i", i);
		h = d3_FindSceneObject(0, 0x100, 0, buf);
		if (h != 0) {
			if (*p != -1) {
				ent = (int) gm_QueryEntities(0, 2, 7, 1, *p);
				if (ent == 0) {
					gm_FindRecordById(*p);
					*p = -1;
				} else {
					containerId = *(int *) (ent + 0x14);
					v10 = gm_QueryEntities(containerId, 1, 0, 0x1dd);
					n = 0;
					m = gm_QueryEntities(*(int *) (v10 + 0x14), 1, 5, containerId);
					while (n < 3 && m != 0) {
						slots[n] = m;
						n++;
						m = gm_NextEntityQueryMatch();
					}
					d3_TransformPoint(h, (int) h + 0x4c, pathbuf);
					switch (*(short *) ent) {
					case 0x134:
						sprintf(buf, "%s*ob_KARREN_KLEIN_KAMPF.ogr", g_7e1ae0);
						break;
					case 0x135:
						sprintf(buf, "%s*ob_KARREN_MITTEL_KAMPF.ogr", g_7e1ae0);
						break;
					case 0x136:
						sprintf(buf, "%s*ob_KARREN_GROSS_KAMPF.ogr", g_7e1ae0);
						break;
					default:
						break;
					}
					e = d3_LoadObjectFile(buf, 0, 0);
					d3_SetNodePosition(e, pathbuf);
					*(int *) (e + 0x204) = ent;
					for (j = 0; j < 3; j++) {
						sprintf(buf, "WARE_0%i", ids[j] + 1);
						h = d3_FindSceneObject(0, 0xc0, 0, buf);
						if (h != 0) {
							if (n - 1 < j)
								d3_SetObjectVisible(h, 0);
							else {
								*(int *) (h + 0x204) = slots[j];
								d3_SetObjectVisible(h, 1);
								*(int *) (h + 0x224) = 1;
							}
						}
					}
				}
			} else {
				d3_SetSubtreeVisible(h, 0);
			}
		}
		p++;
	} while (i < 3);
	d3sm_Rebuild(*(int *) (*(int *) &d3_ActiveScene + 0xb0), *(int *) &d3_CurrentFloor);
	if (mode > 0) {
		n = *(int *) (cur + 0x20);
		for (k = 0; k < mode; k++) {
			m = k;
			while (m < n) {
				*(int *) (*(int *) (cur + 0x24) + ((n - 1) * k + m) * 0x1c) = 0xd;
				*(int *) (*(int *) (cur + 0x24) + (((n - k) - 1) * n + m) * 0x1c) = 0xd;
				*(int *) (*(int *) (cur + 0x24) + (n * m + k) * 0x1c) = 0xd;
				m++;
				*(int *) (*(int *) (cur + 0x24) + ((n * m - k) - 1) * 0x1c) = 0xd;
				n = *(int *) (cur + 0x20);
			}
		}
	}
	if (first != 0) {
		*(float *) ADDR_68B798 = (float) gm_GetBuildingTechEffect(first, 6, 1) + 1.4f;
	} else {
		*(float *) ADDR_68B798 = 1.0f;
	}
}
