#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD SCENE_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask
#define SCENE_ENTITY_OFFSET 0x200
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL SCENE_OBJECT_VIEW;
#define SCENE_PICK_MASK pick_mask.s32
#define SCENE_ENTITY_OFFSET 0x204
#endif

#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Msx/msx.h"
int cut_StartSceneCutscene(char*);
void d3_UpdateWeatherAndSkyBlend(void);
void d3_ResetSkyDomeNormals(char*, char);
int sb_LoadSampleBank(char*, int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
int cut_GetBuildingCombatType(void*);
int d3_AcquireModel(char*, char*);
int d3sm_CreateMap(int, int, int);
int gm_LookupEntityRecordById(int);
void d3_CollectCombatArenaMarkers(void);
int cm_SendSellObjekt(int, int, short, int, char, int);
void cm_StepCommandQueue(void);
int cut_SpawnCombatActor(int, char*);
void SelectTextureSet(int, int, int, int);
void d3_TraverseSceneObjects(int, int, int, int);
int sprintf(char*, const char*, ...);
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
void d3_SetObjectVisible(int, int);
void gm_ShuffleBytes(unsigned char, unsigned char*);
void d3_SetSubtreeVisible(int, int);
int gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_FindRecordById(int);
int gm_NextEntityQueryMatch(void);
void d3_TransformPoint(int, int, void*);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(int, void*);
void d3sm_Rebuild(int, int);
int gm_GetBuildingTechEffect(int, int, int);
int gm_CheckEntityType(void*);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char d2_CombatUnitCards[192];
extern char d3_ActionTimers[];
extern char d3_Universes[];
extern int cut_ArenaResetBuffer[1024];
#if defined(REBREW_GOLD)
extern char d3_ActiveBombs[];
extern int cut_BombSampleBank;
#endif
#ifdef REBREW_GOLD
extern unsigned short* cut_CombatDefenderEntity;
#endif
extern double dbl_1_1;
extern char cut_CameraUpdateEnabled[];
typedef struct BuildingRow4d1ff0 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow4d1ff0;
typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;
extern int d2_EntityStatusPopupWinIds[];
typedef struct {
	char* obj;
	int handle;
	int a;
	int b;
} Slot4cf450;
extern Slot4cf450 cut_BombThrowSlots[32];
extern int cut_BootMarkerModel;
extern float cut_BattleArenaScale;
extern float d3_CameraPanSpeedScale;
extern float cut_CombatDamageScale;
void cut_ClearBuildingPickMask(void);
#if defined(REBREW_GOLD)
#define SCENE_CTX_STRIDE 0x3e0
#define CUT_SCENE_CONTEXT_SKY_FIELD_BASE ((int) &d3_Universes + 0xb8)
#define CUT_ACTION_TIMER_TICKS_START ((int) &d3_ActionTimers + 0x4)
#define CUT_ACTION_TIMER_TICKS_END ((int) &d3_ActionTimers + 0x144)
#define CUT_ARENA_RESET_BUFFER_BASE ((int) cut_ArenaResetBuffer)
#define CUT_SMALL_ENTITY_TABLE_BASE ((int) gm_SmallEntityTable)
#define CUT_SMALL_ENTITY_TABLE_END ((int) &gm_SmallEntityTable + 0x4380)
#define CUT_COMBAT_CARD_WINDOW_START ((int) &d2_CombatUnitCards + 0x8)
#define CUT_COMBAT_CARD_WINDOW_END ((int) &d2_CombatUnitCards + 0xc8)
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4bf2e0: addresses read from its body (D18) */
#define SCENE_CTX_STRIDE 0x3dc
#define CUT_SCENE_CONTEXT_SKY_FIELD_BASE ((int) &d3_Universes + 0xb8)
#define CUT_ACTION_TIMER_TICKS_START ((int) &d3_ActionTimers + 0x4)
#define CUT_ACTION_TIMER_TICKS_END ((int) &d3_ActionTimers + 0x144)
#define CUT_ARENA_RESET_BUFFER_BASE ((int) cut_ArenaResetBuffer)
#define CUT_SMALL_ENTITY_TABLE_BASE ((int) gm_SmallEntityTable)
#define CUT_SMALL_ENTITY_TABLE_END ((int) &gm_SmallEntityTable + 0x4380)
#define CUT_COMBAT_CARD_WINDOW_START ((int) &d2_CombatUnitCards + 0x8)
#define CUT_COMBAT_CARD_WINDOW_END ((int) &d2_CombatUnitCards + 0xc8)
#else
#define SCENE_CTX_STRIDE 0x3dc
#define CUT_SCENE_CONTEXT_SKY_FIELD_BASE ((int) &d3_Universes + 0xb8)
#define CUT_ACTION_TIMER_TICKS_START ((int) &d3_ActionTimers + 0x4)
#define CUT_ACTION_TIMER_TICKS_END ((int) &d3_ActionTimers + 0x144)
#define CUT_ARENA_RESET_BUFFER_BASE ((int) cut_ArenaResetBuffer)
#define CUT_SMALL_ENTITY_TABLE_BASE ((int) gm_SmallEntityTable)
#define CUT_SMALL_ENTITY_TABLE_END ((int) &gm_SmallEntityTable + 0x4380)
#define CUT_COMBAT_CARD_WINDOW_START ((int) &d2_CombatUnitCards + 0x8)
#define CUT_COMBAT_CARD_WINDOW_END ((int) &d2_CombatUnitCards + 0xc8)
#endif
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004d0fa0 */
/* ADDRESS: GOLDDE 0x004d0fa0 */
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG* arg)
{
	register int cur;
	BUILDING_PROTOTYPE* base;

	int i;

	int k;
	int state_defender, state_count, state_depth, state_next;
	int m;
	int ent;
	int e;
	int t;
	int* p;
	char* cp;

	int h;
	int taunt_sample_bank;
	int cargo_container_id;
	int pain_sample_bank;
	int cargo_container;
	int slots[3];
	char ids[12];
	unsigned char c;
	unsigned short* sp;
	int** pp;
	unsigned char cart_spawn_position[0x10];
	char buf[0x100];
	state_depth = 0xa;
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
					state_depth = 0xf;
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
		*(int*) (*&d3_CurrentContextIndex * SCENE_CTX_STRIDE + CUT_SCENE_CONTEXT_SKY_FIELD_BASE) =
			*(int*) CUT_SCENE_CONTEXT_SKY_FIELD_BASE;
		d3_ActiveSky = *(int*) CUT_SCENE_CONTEXT_SKY_FIELD_BASE;
		d3_UpdateWeatherAndSkyBlend();
		d3_ResetSkyDomeNormals((char*) d3_ActiveSky, 1);
	}
	for (p = (int*) ((int) d2_EntityStatusPopupWinIds), i = 0x20; i != 0; i--) {
		*p++ = -1;
	}
	for (p = (int*) CUT_ACTION_TIMER_TICKS_START; (int) p < (int) CUT_ACTION_TIMER_TICKS_END; p += 5) {
		p[1] = -1;
		p[0] = 0;
		p[2] = 0;
	}
	for (p = (int*) CUT_ARENA_RESET_BUFFER_BASE, i = 0x400; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) &d3_ActiveBombs, i = 0x40; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) ((int) cut_BombThrowSlots), i = 0x80; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) CUT_SMALL_ENTITY_TABLE_BASE, i = 0x10e0; i != 0; i--) {
		*p++ = 0;
	}
	for (sp = (unsigned short*) CUT_SMALL_ENTITY_TABLE_BASE; (int) sp < (int) CUT_SMALL_ENTITY_TABLE_END; sp += 0x10e) {
		*sp = 0xffff;
	}
	for (p = (int*) CUT_COMBAT_CARD_WINDOW_START; (int) p < (int) CUT_COMBAT_CARD_WINDOW_END; p += 8) {
		*p = -1;
	}
	*(int*) ((int) &cut_CombatSampleBank) = sb_LoadSampleBank("kampf.sbf", 1);
	*(int*) ((int) &cut_CrossbowSampleBank) = sb_LoadSampleBank("kampf\\armbrust.sbf", 1);
	*&cut_BombSampleBank = sb_LoadSampleBank("kampf\\bombeundtopf.sbf", 1);
	*(int*) ((int) &cut_DaggerSampleBank) = sb_LoadSampleBank("kampf\\dolche.sbf", 1);
	*(int*) ((int) &cut_PistolSampleBank) = sb_LoadSampleBank("kampf\\pistole.sbf", 1);
	*(int*) ((int) &cut_SwordSampleBank) = sb_LoadSampleBank("kampf\\schwerter.sbf", 1);
	state_defender = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x10c));
	t = state_defender != 0
			? *(int*) ((int) &cut_AttackerCombatType) = cut_GetBuildingCombatType((void*) state_defender)
			: *(int*) ((int) &cut_AttackerCombatType);
	if (t == 2) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
	}
	else if (t == 1) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) =
			sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
	}
	else if (t == 0) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) =
			sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
	}
	state_defender = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x14));
	t = state_defender != 0
			? *(int*) ((int) &cut_DefenderCombatType) = cut_GetBuildingCombatType((void*) state_defender)
			: *(int*) ((int) &cut_DefenderCombatType);
	if (t != *(int*) ((int) &cut_AttackerCombatType)) {
		if (t == 2) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
		}
		else if (t == 1) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
		}
		else if (t == 0) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
		}
	}
	else {
		t = *(int*) ((int) &cut_AttackerClickSampleBank);
		e = *(int*) ((int) &cut_AttackerAttackSampleBank);
		ent = *(int*) ((int) &cut_AttackerOrderSampleBank);
		*(int*) ((int) &cut_DefenderClickSampleBank) = t;
		taunt_sample_bank = *(int*) ((int) &cut_AttackerTauntSampleBank);
		*(int*) ((int) &cut_DefenderAttackSampleBank) = e;
		pain_sample_bank = *(int*) ((int) &cut_AttackerPainSampleBank);
		*(int*) ((int) &cut_DefenderOrderSampleBank) = ent;
		*(int*) ((int) &cut_DefenderTauntSampleBank) = taunt_sample_bank;
		*(int*) ((int) &cut_DefenderPainSampleBank) = pain_sample_bank;
	}
	*(int*) ((int) &cut_BootMarkerModel) = d3_AcquireModel("ub_STIEFEL", "ub_STIEFEL");
	if (cur == 0) {
		t = *&d3_CurrentFloor;
		cur = d3sm_CreateMap(t, *(int*) (*&d3_ActiveScene + 0xb4), 2);
		*(int*) (*&d3_ActiveScene + 0xb0) = cur;
		cur = *(int*) (*&d3_ActiveScene + 0xb0);
	}
	cut_BattleArenaScale = *(float*) (cur + 0x10) * 1.1;
	d3_CameraPanSpeedScale = 0.15f;
	cut_CameraUpdateEnabled[0] = 0;
	*(void**) ((int) &cut_ActiveBattleContext) = arg;
	d3_CollectCombatArenaMarkers();
	*(int*) &cut_CombatDefenderEntity = gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x34));
	*(int*) ((int) &cut_CombatAttackerEntity) = gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x38));
	if (((int*) gm_EntityIdField)[*&gm_LocalPlayerSlot * 135] == cut_CombatActive &&
		(((unsigned char*) arg)[0x7c] & 1) != 0) {
		cm_BeginCommandSync();
		for (i = 0; i < 3; i++) {
			if (((int*) ((unsigned char*) arg + 0x100))[i] != -1) {
				cm_SendSellObjekt(-2, -1, 0x154, 1, gm_ActiveTownIndex, 0);
			}
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (((int*) ((unsigned char*) arg + 0xc0))[i] != -1) {
			e = cut_SpawnCombatActor(((int*) ((unsigned char*) arg + 0xc0))[i], "dummy_OFFENSE_ENTRY");
			*(int*) (e + 0x16c) = (int) cut_CombatDefenderEntity;
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int*) (t + 0x1cc), 5, 1);
			}
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (((int*) ((unsigned char*) arg + 0x80))[i] != -1) {
			e = cut_SpawnCombatActor(((int*) ((unsigned char*) arg + 0x80))[i], "dummy_DEFENSE_ENTRY");
			*(int*) (e + 0x16c) = *(int*) ((int) &cut_CombatAttackerEntity);
			*(float*) (*(int*) (e + 0x184) + 0x1a0) = (*(float*) (*(int*) (e + 0x184) + 0x1a0) * 1.2);
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int*) (t + 0x1cc), 4, 1);
			}
		}
	}
	d3_TraverseSceneObjects(*&d3_ActiveScene, 0, 0xc0, ((int) cut_ClearBuildingPickMask));
	base = (BUILDING_PROTOTYPE*) *&d3_ActiveScene;
	pp = (int**) &ch_ContextCharacters;
	for (i = 0x20; i != 0; i--) {
		*pp++ = 0;
	}
	pp = (int**) &ch_ContextCharacters;
	for (sp = (unsigned short*) CUT_SMALL_ENTITY_TABLE_BASE; (int) sp < (int) CUT_SMALL_ENTITY_TABLE_END; sp += 0x10e) {
		if (*sp != 0xffff && *(int*) (sp + 0xc2) != 0 && *(int*) (*(int*) (sp + 0xc2) + 0x88) == (int) base) {
			*pp++ = (int*) sp;
		}
	}
	i = 0;
	do {
		sprintf(buf, "WARE_0%i", i + 1);
		h = d3_FindSceneObject(0, 0x40, 0, buf);
		if (h != 0) {
			d3_SetObjectVisible(h, 0);
		}
		i++;
	} while (i < 9);
	i = 0;
	p = (int*) ((unsigned char*) arg + 0x100);
	do {
		slots[0] = 0;
		slots[1] = 0;
		slots[2] = 0;
		gm_ShuffleBytes(9, (unsigned char*) ids);
		state_next = i + 1;
		sprintf(buf, "dummy_KARREN_0%i", state_next);
		h = d3_FindSceneObject(0, 0x100, 0, buf);
		if (h != 0) {
			if (*p != -1) {
				ent = gm_QueryEntities(0, 2, 7, 1, *p);
				if (ent == 0) {
					gm_FindRecordById(*p);
					*p = -1;
					i++;
					goto next_cart;
				}
				else {
					cargo_container = gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
					state_count = 0;
					m = gm_QueryEntities(((OBJECT_INSTANCE*) cargo_container)->children, 1, 5);
					do {
						if (m == 0) {
							break;
						}
						slots[state_count] = m;
						state_count++;
						m = gm_NextEntityQueryMatch();
					} while (state_count < 3);
					d3_TransformPoint(h, h + 0x4c, cart_spawn_position);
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
					d3_SetNodePosition(e, cart_spawn_position);
					*(int*) (e + SCENE_ENTITY_OFFSET) = ent;
					k = 0;
					cp = ids;
					for (; k < 3; k++) {
						sprintf(buf, "WARE_0%i", *cp++ + 1);
						h = d3_FindSceneObject(0, 0xc0, 0, buf);
						if (h != 0) {
							if (k > state_count - 1) {
								d3_SetObjectVisible(h, 0);
							}
							else {
								*(int*) (h + SCENE_ENTITY_OFFSET) = slots[k];
								d3_SetObjectVisible(h, 1);
								((SCENE_OBJECT_VIEW*) h)->SCENE_PICK_MASK = 1;
							}
						}
					}
				}
			}
			else {
				d3_SetSubtreeVisible(h, 0);
				i = state_next; /* no cart */
				goto next_cart;
			}
		}
		else {
		}
		i = state_next; /* advance */
	next_cart:
		p++;
	} while (i < 3);
	d3sm_Rebuild(*(int*) (*&d3_ActiveScene + 0xb0), *&d3_CurrentFloor);
	for (k = 0; k < state_depth; k++) {
		m = k;
		while (m < *(int*) (cur + 0x20)) {
			*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) - 1) * k + m) * 0x1c) = 0xd;
			*(int*) (*(int*) (cur + 0x24) + (((*(int*) (cur + 0x20) - k) - 1) * *(int*) (cur + 0x20) + m) * 0x1c) = 0xd;
			*(int*) (*(int*) (cur + 0x24) + (*(int*) (cur + 0x20) * m + k) * 0x1c) = 0xd;
			m++;
			*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) * m - k) - 1) * 0x1c) = 0xd;
		}
	}
	if (state_defender != 0) {
		*(float*) ((int) &cut_CombatDamageScale) = (float) gm_GetBuildingTechEffect(state_defender, 6, 1) + 1.4f;
	}
	else {
		*(float*) ((int) &cut_CombatDamageScale) = 1.0f;
	}
}
#else
/* ADDRESS: GOLDTL 0x004d1ff0 */
/* ADDRESS: GOLDDETL 0x004bf2e0 */
void cut_SetupBattleArena(COMBAT_CUTSCENE_DLG* arg)
{
	register int cur;
	BUILDING_PROTOTYPE* base;

	int i;

	int k;
	int state_defender, state_count, state_depth, state_next;
	int m;
	int ent;
	int e;
	int t;
	int* p;
	char* cp;

	int h;
	int taunt_sample_bank;
	int cargo_container_id;
	int pain_sample_bank;
	int cargo_container;
	int slots[3];
	char ids[12];
	unsigned char c;
	unsigned short* sp;
	int** pp;
	unsigned char cart_spawn_position[0x10];
	char buf[0x100];
	state_depth = 0xa;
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
					state_depth = 0xf;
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
		*(int*) (*&d3_CurrentContextIndex * SCENE_CTX_STRIDE + CUT_SCENE_CONTEXT_SKY_FIELD_BASE) =
			*(int*) CUT_SCENE_CONTEXT_SKY_FIELD_BASE;
		d3_ActiveSky = *(int*) CUT_SCENE_CONTEXT_SKY_FIELD_BASE;
		d3_UpdateWeatherAndSkyBlend();
		d3_ResetSkyDomeNormals((char*) d3_ActiveSky, 1);
	}
	for (p = (int*) ((int) d2_EntityStatusPopupWinIds), i = 0x20; i != 0; i--) {
		*p++ = -1;
	}
	for (p = (int*) CUT_ACTION_TIMER_TICKS_START; (int) p < (int) CUT_ACTION_TIMER_TICKS_END; p += 5) {
		p[1] = -1;
		p[0] = 0;
		p[2] = 0;
	}
	for (p = (int*) CUT_ARENA_RESET_BUFFER_BASE, i = 0x400; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) &d3_ActiveBombs, i = 0x40; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) ((int) cut_BombThrowSlots), i = 0x80; i != 0; i--) {
		*p++ = 0;
	}
	for (p = (int*) CUT_SMALL_ENTITY_TABLE_BASE, i = 0x10e0; i != 0; i--) {
		*p++ = 0;
	}
	for (sp = (unsigned short*) CUT_SMALL_ENTITY_TABLE_BASE; (int) sp < (int) CUT_SMALL_ENTITY_TABLE_END; sp += 0x10e) {
		*sp = 0xffff;
	}
	for (p = (int*) CUT_COMBAT_CARD_WINDOW_START; (int) p < (int) CUT_COMBAT_CARD_WINDOW_END; p += 8) {
		*p = -1;
	}
	*(int*) ((int) &cut_CombatSampleBank) = sb_LoadSampleBank("kampf.sbf", 1);
	*(int*) ((int) &cut_CrossbowSampleBank) = sb_LoadSampleBank("kampf\\armbrust.sbf", 1);
	*&cut_BombSampleBank = sb_LoadSampleBank("kampf\\bombeundtopf.sbf", 1);
	*(int*) ((int) &cut_DaggerSampleBank) = sb_LoadSampleBank("kampf\\dolche.sbf", 1);
	*(int*) ((int) &cut_PistolSampleBank) = sb_LoadSampleBank("kampf\\pistole.sbf", 1);
	*(int*) ((int) &cut_SwordSampleBank) = sb_LoadSampleBank("kampf\\schwerter.sbf", 1);
	state_defender = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x10c));
	t = state_defender != 0
			? *(int*) ((int) &cut_AttackerCombatType) = cut_GetBuildingCombatType((void*) state_defender)
			: *(int*) ((int) &cut_AttackerCombatType);
	if (t == 2) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
	}
	else if (t == 1) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) =
			sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
	}
	else if (t == 0) {
		*(int*) ((int) &cut_AttackerClickSampleBank) =
			sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerOrderSampleBank) =
			sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
		*(int*) ((int) &cut_AttackerPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
	}
	state_defender = (int) gm_StartFilteredEntitySearch(1, 1, *(int*) ((unsigned char*) arg + 0x14));
	t = state_defender != 0
			? *(int*) ((int) &cut_DefenderCombatType) = cut_GetBuildingCombatType((void*) state_defender)
			: *(int*) ((int) &cut_DefenderCombatType);
	if (t != *(int*) ((int) &cut_AttackerCombatType)) {
		if (t == 2) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_DIEBE.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_DIEBE.sbf", 0);
		}
		else if (t == 1) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_RAEUBER.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_RAEUBER.sbf", 0);
		}
		else if (t == 0) {
			*(int*) ((int) &cut_DefenderClickSampleBank) =
				sb_LoadLocalizedSampleBank("ARBEITER_KOMMENTARE_KLICK_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderAttackSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_ANGRIFF_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderOrderSampleBank) =
				sb_LoadLocalizedSampleBank("K_C2C_BEFEHL_ERHALTEN_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderTauntSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_HOHN_SOELDNER.sbf", 0);
			*(int*) ((int) &cut_DefenderPainSampleBank) = sb_LoadLocalizedSampleBank("K_C2C_SCHMERZ_SOELDNER.sbf", 0);
		}
	}
	else {
		t = *(int*) ((int) &cut_AttackerClickSampleBank);
		e = *(int*) ((int) &cut_AttackerAttackSampleBank);
		ent = *(int*) ((int) &cut_AttackerOrderSampleBank);
		*(int*) ((int) &cut_DefenderClickSampleBank) = t;
		taunt_sample_bank = *(int*) ((int) &cut_AttackerTauntSampleBank);
		*(int*) ((int) &cut_DefenderAttackSampleBank) = e;
		pain_sample_bank = *(int*) ((int) &cut_AttackerPainSampleBank);
		*(int*) ((int) &cut_DefenderOrderSampleBank) = ent;
		*(int*) ((int) &cut_DefenderTauntSampleBank) = taunt_sample_bank;
		*(int*) ((int) &cut_DefenderPainSampleBank) = pain_sample_bank;
	}
	*(int*) ((int) &cut_BootMarkerModel) = d3_AcquireModel("ub_STIEFEL", "ub_STIEFEL");
	if (cur == 0) {
		t = *&d3_CurrentFloor;
		cur = d3sm_CreateMap(t, *(int*) (*&d3_ActiveScene + 0xb4), 2);
		*(int*) (*&d3_ActiveScene + 0xb0) = cur;
		cur = *(int*) (*&d3_ActiveScene + 0xb0);
	}
	cut_BattleArenaScale = *(float*) (cur + 0x10) * 1.1;
	d3_CameraPanSpeedScale = 0.15f;
	cut_CameraUpdateEnabled[0] = 0;
	*(void**) ((int) &cut_ActiveBattleContext) = arg;
	d3_CollectCombatArenaMarkers();
	*(int*) &cut_CombatDefenderEntity = gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x34));
	*(int*) ((int) &cut_CombatAttackerEntity) = gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x38));
	if (((int*) gm_EntityIdField)[*&gm_LocalPlayerSlot * 135] == cut_CombatActive &&
		(((unsigned char*) arg)[0x7c] & 1) != 0) {
		cm_BeginCommandSync();
		for (i = 0; i < 3; i++) {
			if (((int*) ((unsigned char*) arg + 0x100))[i] != -1) {
				cm_SendSellObjekt(-2, -1, 0x154, 1, gm_ActiveTownIndex, 0);
			}
		}
		cm_EndCommandSync();
		while (cm_AreQueuedCommandsDone() == 0) {
			cm_StepCommandQueue();
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (((int*) ((unsigned char*) arg + 0xc0))[i] != -1) {
			e = cut_SpawnCombatActor(((int*) ((unsigned char*) arg + 0xc0))[i], "dummy_OFFENSE_ENTRY");
			*(int*) (e + 0x16c) = (int) cut_CombatDefenderEntity;
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int*) (t + 0x1cc), 5, 1);
			}
		}
	}
	for (i = 0; i < 0x10; i++) {
		if (((int*) ((unsigned char*) arg + 0x80))[i] != -1) {
			e = cut_SpawnCombatActor(((int*) ((unsigned char*) arg + 0x80))[i], "dummy_DEFENSE_ENTRY");
			*(int*) (e + 0x16c) = *(int*) ((int) &cut_CombatAttackerEntity);
			*(float*) (*(int*) (e + 0x184) + 0x1a0) = (*(float*) (*(int*) (e + 0x184) + 0x1a0) * 1.2);
			if (*(int*) (e + 0x184) != 0) {
				t = *(int*) (*(int*) (e + 0x184) + 0x34);
				SelectTextureSet(t, *(int*) (t + 0x1cc), 4, 1);
			}
		}
	}
	d3_TraverseSceneObjects(*&d3_ActiveScene, 0, 0xc0, ((int) cut_ClearBuildingPickMask));
	base = (BUILDING_PROTOTYPE*) *&d3_ActiveScene;
	pp = (int**) &ch_ContextCharacters;
	for (i = 0x20; i != 0; i--) {
		*pp++ = 0;
	}
	pp = (int**) &ch_ContextCharacters;
	for (sp = (unsigned short*) CUT_SMALL_ENTITY_TABLE_BASE; (int) sp < (int) CUT_SMALL_ENTITY_TABLE_END; sp += 0x10e) {
		if (*sp != 0xffff && *(int*) (sp + 0xc2) != 0 && *(int*) (*(int*) (sp + 0xc2) + 0x88) == (int) base) {
			*pp++ = (int*) sp;
		}
	}
	i = 0;
	do {
		sprintf(buf, "WARE_0%i", i + 1);
		h = d3_FindSceneObject(0, 0x40, 0, buf);
		if (h != 0) {
			d3_SetObjectVisible(h, 0);
		}
		i++;
	} while (i < 9);
	i = 0;
	p = (int*) ((unsigned char*) arg + 0x100);
	do {
		slots[0] = 0;
		slots[1] = 0;
		slots[2] = 0;
		gm_ShuffleBytes(9, (unsigned char*) ids);
		state_next = i + 1;
		sprintf(buf, "dummy_KARREN_0%i", state_next);
		h = d3_FindSceneObject(0, 0x100, 0, buf);
		if (h != 0) {
			if (*p != -1) {
				ent = gm_QueryEntities(0, 2, 7, 1, *p);
				if (ent == 0) {
					gm_FindRecordById(*p);
					*p = -1;
					i++;
					goto next_cart;
				}
				else {
					cargo_container = gm_QueryEntities(*(int*) (ent + 0x14), 1, 0, 0x1dd);
					state_count = 0;
					m = gm_QueryEntities(((OBJECT_INSTANCE*) cargo_container)->children, 1, 5);
					do {
						if (m == 0) {
							break;
						}
						slots[state_count] = m;
						state_count++;
						m = gm_NextEntityQueryMatch();
					} while (state_count < 3);
					d3_TransformPoint(h, h + 0x4c, cart_spawn_position);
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
					d3_SetNodePosition(e, cart_spawn_position);
					*(int*) (e + SCENE_ENTITY_OFFSET) = ent;
					k = 0;
					cp = ids;
					for (; k < 3; k++) {
						sprintf(buf, "WARE_0%i", *cp++ + 1);
						h = d3_FindSceneObject(0, 0xc0, 0, buf);
						if (h != 0) {
							if (k > state_count - 1) {
								d3_SetObjectVisible(h, 0);
							}
							else {
								*(int*) (h + SCENE_ENTITY_OFFSET) = slots[k];
								d3_SetObjectVisible(h, 1);
								((SCENE_OBJECT_VIEW*) h)->SCENE_PICK_MASK = 1;
							}
						}
					}
				}
			}
			else {
				d3_SetSubtreeVisible(h, 0);
				i = state_next; /* no cart */
				goto next_cart;
			}
		}
		else {
		}
		i = state_next; /* advance */
	next_cart:
		p++;
	} while (i < 3);
	d3sm_Rebuild(*(int*) (*&d3_ActiveScene + 0xb0), *&d3_CurrentFloor);
	for (k = 0; k < state_depth; k++) {
		m = k;
		while (m < *(int*) (cur + 0x20)) {
			*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) - 1) * k + m) * 0x1c) = 0xd;
			*(int*) (*(int*) (cur + 0x24) + (((*(int*) (cur + 0x20) - k) - 1) * *(int*) (cur + 0x20) + m) * 0x1c) = 0xd;
			*(int*) (*(int*) (cur + 0x24) + (*(int*) (cur + 0x20) * m + k) * 0x1c) = 0xd;
			m++;
			*(int*) (*(int*) (cur + 0x24) + ((*(int*) (cur + 0x20) * m - k) - 1) * 0x1c) = 0xd;
		}
	}
	if (state_defender != 0) {
		*(float*) ((int) &cut_CombatDamageScale) = (float) gm_GetBuildingTechEffect(state_defender, 6, 1) + 1.4f;
	}
	else {
		*(float*) ((int) &cut_CombatDamageScale) = 1.0f;
	}
}
#endif
