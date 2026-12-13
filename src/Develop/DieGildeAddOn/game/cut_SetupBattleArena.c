#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
int cut_StartSceneCutscene(char *);
void d3_UpdateWeatherAndSkyBlend(void);
void d3_ResetSkyDomeNormals(int, int);
int sb_LoadSampleBank(char *, int);
void *gm_StartFilteredEntitySearch(int, int, int);
int cut_GetBuildingCombatType(void *);
int d3_AcquireModel(char *, char *);
int d3sm_CreateMap(int, int, int);
int gm_LookupEntityRecordById(int);
void d3_CollectCombatArenaMarkers(void);
void cm_SendSellObjekt(int, int, int, int, int, int);
void cm_StepCommandQueue(void);
int cut_SpawnCombatActor(int, char *);
void SelectTextureSet(int, int, int, int);
void d3_TraverseSceneObjects(int, int, int, int);
int sprintf(char *, char *, ...);
int d3_FindSceneObject(int, int, int, char *);
void d3_SetObjectVisible(int, int);
void gm_ShuffleBytes(int, void *);
void d3_SetSubtreeVisible(int, int);
int gm_QueryEntities(int, int, ...);
void gm_FindRecordById(int);
int gm_NextEntityQueryMatch(void);
void d3_TransformPoint(int, int, void *);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(int, void *);
void d3sm_Rebuild(int, int);
int gm_GetBuildingTechEffect(int, int, int);
int gm_CheckEntityType(void *);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern char d3_ActiveBombs[];
extern int cut_BombSampleBank;
#endif
#ifdef REBREW_GOLD
extern unsigned short *cut_CombatDefenderEntity;
#endif
extern double dbl_1_1;
extern int d3_ActiveSky; extern char cut_CameraUpdateEnabled[];
typedef struct BuildingRow4d1ff0 { unsigned char kind; char fields[0x24c]; } BuildingRow4d1ff0;
typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;
extern int d2_EntityStatusPopupWinIds[];
extern char cut_BombThrowSlots[];
extern int cut_BootMarkerModel;
extern float cut_BattleArenaScale;
extern float d3_CameraPanSpeedScale;
extern unsigned short* cut_CombatAttackerEntity;
extern float cut_CombatDamageScale;
#define ADDR_9BA2E0 ((int) d2_EntityStatusPopupWinIds)
#define ADDR_9B9EC0 ((int) cut_BombThrowSlots)
#define ADDR_772EBC ((int) &cut_CombatSampleBank)
#define ADDR_772EC0 ((int) &cut_CrossbowSampleBank)
#define ADDR_772EC8 ((int) &cut_DaggerSampleBank)
#define ADDR_772ECC ((int) &cut_PistolSampleBank)
#define ADDR_772ED0 ((int) &cut_SwordSampleBank)
#define ADDR_772ED4 ((int) &cut_AttackerClickSampleBank)
#define ADDR_772ED8 ((int) &cut_DefenderClickSampleBank)
#define ADDR_772EDC ((int) &cut_AttackerAttackSampleBank)
#define ADDR_772EE0 ((int) &cut_DefenderAttackSampleBank)
#define ADDR_772EE4 ((int) &cut_AttackerOrderSampleBank)
#define ADDR_772EE8 ((int) &cut_DefenderOrderSampleBank)
#define ADDR_772EEC ((int) &cut_AttackerTauntSampleBank)
#define ADDR_772EF0 ((int) &cut_DefenderTauntSampleBank)
#define ADDR_772EF4 ((int) &cut_AttackerPainSampleBank)
#define ADDR_772EF8 ((int) &cut_DefenderPainSampleBank)
#define ADDR_772F00 ((int) &cut_AttackerCombatType)
#define ADDR_772F04 ((int) &cut_DefenderCombatType)
#define ADDR_772F0C ((int) &cut_BootMarkerModel)
#define ADDR_9BA2C0 ((int) &cut_BattleArenaScale)
#define ADDR_6A2570 ((int) &d3_CameraPanSpeedScale)
#define ADDR_772EB4 ((int) &cut_ActiveBattleContext)
#define ADDR_772E98 ((int) &cut_CombatAttackerEntity)
#define ADDR_68B798 ((int) &cut_CombatDamageScale)
void cut_ClearBuildingPickMask(void);
#define ADDR_4D1FD0 ((int) cut_ClearBuildingPickMask)
#if defined(REBREW_GOLD)
#define SCENE_CTX_STRIDE 0x3e0
#define ADDR_1043378 0xfd7c58
#define ADDR_9B4904 0x9304c4
#define ADDR_9B4A44 0x930604
#define ADDR_9B8E40 0x934980
#define ADDR_9B4A40 0x930600
#define ADDR_9B8DC0 0x934980
#define ADDR_9B4848 0x930408
#define ADDR_9B4908 0x9304c8
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4bf2e0: addresses read from its body (D18) */
#define SCENE_CTX_STRIDE 0x3dc
#define ADDR_1043378 0xfe8278
#define ADDR_9B4904 0x95c684
#define ADDR_9B4A44 0x95c7c4
#define ADDR_9B8E40 0x960b40
#define ADDR_9B4A40 0x95c7c0
#define ADDR_9B8DC0 0x960b40
#define ADDR_9B4848 0x95c5c8
#define ADDR_9B4908 0x95c688
#else
#define SCENE_CTX_STRIDE 0x3dc
#define ADDR_1043378 0x1043378
#define ADDR_9B4904 0x9b4904
#define ADDR_9B4A44 0x9b4a44
#define ADDR_9B8E40 0x9b8e40
#define ADDR_9B4A40 0x9b4a40
#define ADDR_9B8DC0 0x9b8dc0
#define ADDR_9B4848 0x9b4848
#define ADDR_9B4908 0x9b4908
#endif
/* ADDRESS: GOLDTL 0x004d1ff0 */
/* ADDRESS: GOLDDE 0x004bf2e0 */
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG* arg)
{
	register int cur;
	BUILDING_PROTOTYPE* base;
	int mode;
	int i;
	int j;
	int k;
	int n;
	int m;
	int* p;
	int ent;
	int e;
	int t;
	int first;
	char* cp;

	int h;
	int containerId;
	int v10;
	int slots[3];
	char ids[12];
	unsigned char c;
	unsigned short* sp;
	int** pp;
	unsigned char pathbuf[0x10];
	char buf[0x100];
	mode = 0xa;
	if ((((unsigned char*) arg)[0x7c] & 1) != 0) {
		if ((((unsigned char*) arg)[0x7c] & 8) != 0) {
			cut_StartSceneCutscene("Kampfszenario_STADT.ed3");
		}
		else {
			cut_StartSceneCutscene("Kampfszenario_BERGPASS.ed3");
		}
	}
	else {
		if ((((unsigned char*) arg)[0x7c] & 4) != 0) {
			cut_StartSceneCutscene("Kampfszenario_BERGPASS.ed3");
		}
		else {
			ent = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x14));
			if (gm_CheckEntityType((void*) ent) != 0) {
				base = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) ent];
				if (base->category == 0x10) {
					cut_StartSceneCutscene("Kampfszenario_RAEUBERLAGER.ed3");
					mode = 0xf;
				}
				else if (base->category == 0xc) {
					cut_StartSceneCutscene("Kampfszenario_STEINBRUCH.ed3");
				}
				else if (base->category == 0xb) {
					cut_StartSceneCutscene("Kampfszenario_WALDSTUECK.ed3");
				}
				else if (base->category == 0xd) {
					cut_StartSceneCutscene("Kampfszenario_MINE.ed3");
				}
			}
			else {
				base = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) ent];
				c = base->category;
				if (c == 4) {
					c = ((BUILDING_PROTOTYPE*) base)->level;
					if (c == 1) {
						cut_StartSceneCutscene("Kampfszenario_SCHMUGGLERLOCH.ed3");
					}
					else if (c == 2) {
						cut_StartSceneCutscene("Kampfszenario_UNTERSCHLUPF.ed3");
					}
					else if (c == 3) {
						cut_StartSceneCutscene("Kampfszenario_DIEBESGILDE.ed3");
					}
				}
				else if (c == 0x13) {
					c = ((BUILDING_PROTOTYPE*) base)->level;
					if (c == 1) {
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_KLEIN.ed3");
					}
					else if (c == 2) {
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_MITTEL.ed3");
					}
					else if (c == 3) {
						cut_StartSceneCutscene("Kampfszenario_STADTWACHE_GROSS.ed3");
					}
				}
			}
		}
	}
	cur = *(int*) (*&d3_ActiveScene + 0xb0);
	d3_UpdateSeasonTextures();
	if (*&d3_CurrentFloor != 0) {
		*(int*) (*&d3_CurrentContextIndex * SCENE_CTX_STRIDE + ADDR_1043378) = *(int*) ADDR_1043378;
		d3_ActiveSky = *(int*) ADDR_1043378;
		d3_UpdateWeatherAndSkyBlend();
		d3_ResetSkyDomeNormals(d3_ActiveSky, 1);
	}
	for (p = (int*) ADDR_9BA2E0, i = 0x20; i != 0; i--) {
		*p++ = -1;
	}
	for (p = (int*) ADDR_9B4904; (int) p < (int) ADDR_9B4A44; p += 5) {
		p[1] = -1;
		p[0] = 0;
		p[2] = 0;
	}
	for (p = (int*) ADDR_9B8E40, i = 0x400; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) &d3_ActiveBombs, i = 0x40; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) ADDR_9B9EC0, i = 0x80; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) ADDR_9B4A40, i = 0x10e0; i != 0; i--) {
		*p++ = 0;
	}
	for (sp = (unsigned short*) ADDR_9B4A40; (int) sp < (int) ADDR_9B8DC0; sp += 0x10e) {
		*sp = 0xffff;
	}
	for (p = (int*) ADDR_9B4848; (int) p < (int) ADDR_9B4908; p += 8) {
		*p = -1;
	}
	*(int*) ADDR_772EBC = sb_LoadSampleBank("kampf.sbf", 1);
	*(int*) ADDR_772EC0 = sb_LoadSampleBank("kampf\\armbrust.sbf", 1);
	*&cut_BombSampleBank = sb_LoadSampleBank("kampf\\bombeundtopf.sbf", 1);
	*(int*) ADDR_772EC8 = sb_LoadSampleBank("kampf\\dolche.sbf", 1);
	*(int*) ADDR_772ECC = sb_LoadSampleBank("kampf\\pistole.sbf", 1);
	*(int*) ADDR_772ED0 = sb_LoadSampleBank("kampf\\schwerter.sbf", 1);
	first = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x10c));
	t = first != 0 ? *(int*) ADDR_772F00 = cut_GetBuildingCombatType((void*) first) : *(int*) ADDR_772F00;
	if (t == 2) {
		*(int*) ADDR_772ED4 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
		*(int*) ADDR_772EDC = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
		*(int*) ADDR_772EE4 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
		*(int*) ADDR_772EEC = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
		*(int*) ADDR_772EF4 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
	}
	else if (t == 1) {
		*(int*) ADDR_772ED4 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
		*(int*) ADDR_772EDC = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
		*(int*) ADDR_772EE4 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
		*(int*) ADDR_772EEC = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
		*(int*) ADDR_772EF4 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
	}
	else if (t == 0) {
		*(int*) ADDR_772ED4 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
		*(int*) ADDR_772EDC = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
		*(int*) ADDR_772EE4 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
		*(int*) ADDR_772EEC = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
		*(int*) ADDR_772EF4 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
	}
	first = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x14));
	t = first != 0 ? *(int*) ADDR_772F04 = cut_GetBuildingCombatType((void*) first) : *(int*) ADDR_772F04;
	if (t != *(int*) ADDR_772F00) {
		if (t == 2) {
			*(int*) ADDR_772ED8 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
			*(int*) ADDR_772EE0 = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
			*(int*) ADDR_772EE8 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
			*(int*) ADDR_772EF0 = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
			*(int*) ADDR_772EF8 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
		}
		else if (t == 1) {
			*(int*) ADDR_772ED8 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
			*(int*) ADDR_772EE0 = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
			*(int*) ADDR_772EE8 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
			*(int*) ADDR_772EF0 = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
			*(int*) ADDR_772EF8 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
		}
		else if (t == 0) {
			*(int*) ADDR_772ED8 = sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
			*(int*) ADDR_772EE0 = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
			*(int*) ADDR_772EE8 = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
			*(int*) ADDR_772EF0 = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
			*(int*) ADDR_772EF8 = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
		}
	}
	else {
		t = *(int*) ADDR_772ED4;
		e = *(int*) ADDR_772EDC;
		ent = *(int*) ADDR_772EE4;
		*(int*) ADDR_772ED8 = t;
		containerId = *(int*) ADDR_772EEC;
		*(int*) ADDR_772EE0 = e;
		v10 = *(int*) ADDR_772EF4;
		*(int*) ADDR_772EE8 = ent;
		*(int*) ADDR_772EF0 = containerId;
		*(int*) ADDR_772EF8 = v10;
	}
	*(int*) ADDR_772F0C = d3_AcquireModel("ub_STIEFEL", "ub_STIEFEL");
	if (cur == 0) {
		t = *&d3_CurrentFloor;
		cur = d3sm_CreateMap(t, *(int*) (*&d3_ActiveScene + 0xb4), 2);
		*(int*) (*&d3_ActiveScene + 0xb0) = cur;
		cur = *(int*) (*&d3_ActiveScene + 0xb0);
	}
	*(float*) ADDR_9BA2C0 = (*(float*) (cur + 0x10) * dbl_1_1);
	*(int*) ADDR_6A2570 = 0x3e19999a;
	cut_CameraUpdateEnabled[0] = 0;
	*(void**) ADDR_772EB4 = arg;
	;
	d3_CollectCombatArenaMarkers();
	*(int*) &cut_CombatDefenderEntity = gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x34));
	*(int*) ADDR_772E98 = gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x38));
	if (cut_CombatActive == ((int*) gm_EntityIdField)[*&gm_LocalPlayerSlot * 135] &&
		(((unsigned char*) arg)[0x7c] & 1) != 0) {
		cm_BeginCommandSync();
		for (p = (int*) ((unsigned char*) arg + 0x100), i = 3; i != 0; i--, p++) {
			if (*p != -1) {
				c = *(unsigned char*) &gm_ActiveTownIndex;
				cm_SendSellObjekt(-2, -1, 0x154, 1, c, 0);
			}
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
	for (p = (int*) ((unsigned char*) arg + 0xc0), i = 0x10; i != 0; i--, p++) {
		if (*p != -1) {
			e = cut_SpawnCombatActor(*p, "dummy_OFFENSE_ENTRY");
			*(int*) (e + 0x16c) = (int) cut_CombatDefenderEntity;
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int*) (t + 0x1cc), 5, 1);
			}
		}
	}
	for (p = (int*) ((unsigned char*) arg + 0x80), i = 0x10; i != 0; i--, p++) {
		if (*p != -1) {
			e = cut_SpawnCombatActor(*p, "dummy_DEFENSE_ENTRY");
			*(int*) (e + 0x16c) = *(int*) ADDR_772E98;
			*(float*) (*(int*) (e + 0x184) + 0x1a0) = (*(float*) (*(int*) (e + 0x184) + 0x1a0) * 1.2);
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int*) (t + 0x1cc), 4, 1);
			}
		}
	}
	d3_TraverseSceneObjects(*&d3_ActiveScene, 0, 0xc0, ADDR_4D1FD0);
	base = (BUILDING_PROTOTYPE*) *&d3_ActiveScene;
	pp = (int**) &ch_ContextCharacters;
	for (i = 0x20; i != 0; i--) {
		*pp++ = 0;
	}
	pp = (int**) &ch_ContextCharacters;
	for (sp = (unsigned short*) ADDR_9B4A40; (int) sp < (int) ADDR_9B8DC0; sp += 0x10e) {
		if (*sp != 0xffff && *(int*) (sp + 0xc2) != 0 && *(int*) (*(int*) (sp + 0xc2) + 0x88) == (int) base) {
			*pp++ = (int*) sp;
		}
	}
	i = 0;
	do {
		i++;
		sprintf(buf, "WARE_0%i", i);
		h = d3_FindSceneObject(0, 0x40, 0, buf);
		if (h != 0) {
			d3_SetObjectVisible(h, 0);
		}
	} while (i < 9);
	p = (int*) ((unsigned char*) arg + 0x100);
	i = 0;
	do {
		slots[0] = 0;
		slots[1] = 0;
		slots[2] = 0;
		gm_ShuffleBytes(9, ids);
		j = i + 1;
		sprintf(buf, "dummy_KARREN_0%i", j);
		h = d3_FindSceneObject(0, 0x100, 0, buf);
		if (h != 0) {
			if (*p != -1) {
				ent = gm_QueryEntities(0, 2, 7, 1, *p);
				if (ent == 0) {
					gm_FindRecordById(*p);
					*p = -1;
				}
				else {
					containerId = *(int*) (ent + 0x14);
					v10 = gm_QueryEntities(containerId, 1, 0, 0x1dd);
					n = 0;
					m = gm_QueryEntities(((OBJECT_INSTANCE*) v10)->children, 1, 5, containerId);
					while (n < 3 && m != 0) {
						slots[n] = m;
						n++;
						m = gm_NextEntityQueryMatch();
					}
					d3_TransformPoint(h, h + 0x4c, pathbuf);
					if (*(short*) ent == 0x134) {
						sprintf(buf, "%s*ob_KARREN_KLEIN_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x135) {
						sprintf(buf, "%s*ob_KARREN_MITTEL_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x136) {
						sprintf(buf, "%s*ob_KARREN_GROSS_KAMPF.ogr", d3_GroupsPath);
					}
					e = ((int (*)(char*, int, int)) d3_LoadObjectFile)(buf, 0, 0);
					d3_SetNodePosition(e, pathbuf);
					*(int*) (e + 0x204) = ent;
					cp = ids;
					for (k = 0; k < 3; k++, cp++) {
						sprintf(buf, "WARE_0%i", *cp + 1);
						h = d3_FindSceneObject(0, 0xc0, 0, buf);
						if (h != 0) {
							if (k > n - 1) {
								d3_SetObjectVisible(h, 0);
							}
							else {
								*(int*) (h + 0x204) = slots[k];
								d3_SetObjectVisible(h, 1);
								*(int*) (h + 0x224) = 1;
							}
						}
					}
				}
			}
			else {
				d3_SetSubtreeVisible(h, 0);
			}
		}
		i = j;
		p++;
	} while (i < 3);
	d3sm_Rebuild(*(int*) (*&d3_ActiveScene + 0xb0), *&d3_CurrentFloor);
	n = mode;
	{
		for (k = 0; k < n; k++) {
			m = k;
			while (m < *(int*) (cur + 0x20)) {
				*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) - 1) * k + m) * 0x1c) = 0xd;
				*(int*) (*(int*) (cur + 0x24) + (((*(int*) (cur + 0x20) - k) - 1) * *(int*) (cur + 0x20) + m) * 0x1c) =
					0xd;
				*(int*) (*(int*) (cur + 0x24) + (*(int*) (cur + 0x20) * m + k) * 0x1c) = 0xd;
				m++;
				*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) * m - k) - 1) * 0x1c) = 0xd;
			}
		}
	}
	if (first != 0) {
		*(float*) ADDR_68B798 = (float) gm_GetBuildingTechEffect(first, 6, 1) + 1.4f;
	}
	else {
		*(float*) ADDR_68B798 = 1.0f;
	}
}
