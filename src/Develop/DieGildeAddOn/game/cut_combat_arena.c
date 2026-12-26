#include <stdlib.h>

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

/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/net/nt_connection.h"
#include "Develop/client_types.h"
/* clang-format on */

typedef struct BuildingRow4d1ff0 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow4d1ff0;
typedef struct COMBAT_CUTSCENE_DLG COMBAT_CUTSCENE_DLG;
typedef struct {
	char* obj;
	int handle;
	int a;
	int b;
} Slot4cf450;

extern char* gm_DuelistEquippedItems[];
extern char d2_CombatUnitCards[192];
extern char d3_ActionTimers[];
extern char d3_Universes[];
extern int cut_ArenaResetBuffer[1024];
#if defined(REBREW_GOLD)
extern char d3_ActiveBombs[];
extern unsigned short* cut_CombatDefenderEntity;
#endif
extern int cut_BombSampleBank;
extern char cut_CameraUpdateEnabled[];
extern int d2_EntityStatusPopupWinIds[];
extern Slot4cf450 cut_BombThrowSlots[32];
extern int cut_BootMarkerModel;
extern float cut_BattleArenaScale;
extern float d3_CameraPanSpeedScale;
extern char g_1043378[];
extern char g_9b4bc4[];
extern char str_empty[];
extern float d3_UnitAxisVectors[3];
extern pos14_7f4c00 gm_GameTime;
extern char* ch_ContextCharacters[32];

int cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, unsigned char marketId, int flags);
int cm_AppendPacketFieldDelta(unsigned char size, unsigned char count, unsigned short off, unsigned char* src);
void cm_RequestChangeAttribute(void);
void d3_UpdateWeatherAndSkyBlend(void);
void d3_ResetSkyDomeNormals(char*, char);
int sb_LoadSampleBank(char*, int);
unsigned short* gm_StartFilteredEntitySearch(int, ...);
int cut_GetBuildingCombatType(void*);
int d3_AcquireModel(char*, char*);
int d3sm_CreateMap(int, int, int);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
void d3_CollectCombatArenaMarkers(void);
void cm_StepCommandQueue(void);
int cut_SpawnCombatActor(int, char*);
void SelectTextureSet(int, int, int, int);
void d3_TraverseSceneObjects(int, int, int, int);
int sprintf(char*, const char*, ...);
void d3_SetObjectVisible(int, int);
void gm_ShuffleBytes(unsigned char, unsigned char*);
void d3_SetSubtreeVisible(int, int);
int gm_QueryEntities(int, int, ...);
OBJECT_INSTANCE* gm_FindRecordById(int);
int gm_NextEntityQueryMatch(void);
int d3_TransformPoint(void*, void*, void*);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(int, void*);
void d3sm_Rebuild(int, int);
int gm_GetBuildingTechEffect(int, int, int);
int gm_CheckEntityType(void*);
void sb_ReleaseSampleBank(int);
void d3_ReleaseModelIfUsed(int);
void d2_SetMouseTooltip(char*);
extern int gm_LookupEntityRecordIn32SlotTable(int);
extern char* gm_GetEquippedCombatGear(void*);
extern int ch_FindWalkableCell(void*, float*, float*, int, int, int*, int*, int, int);
extern int d3_GridPointToWorld(void*, int, int, float*);
extern int d3_TransformDirection(void*, float*, float*);
extern void d3_SetObjectRotation(void*, float*);
unsigned short gm_RandomMod(int);
char* evt_LoadGfxScript(char*);
float gm_GetEntityHealthRatio(char*);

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

/* v is a separate local: c2 homes it in the dead slot of mode, and mode
 * stays a register load (an &mode argument would force byte reloads). */
/* ADDRESS: GOLD 0x004d0cf0 */
/* ADDRESS: GOLDDETL 0x004bf030 */
/* ADDRESS: GOLDDE 0x004d0cf0 */
void gm_EquipDuelist(char* obj, unsigned char mode)
{
	int i;
	unsigned char v;

	if (mode != 0) {
		*(int*) (obj + 0x110) = mode;
	}
	if (mode == 1) {
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x156, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xa8;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x156, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xa8;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
	}
	else if (mode == 2 || mode == 3) {
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x158, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xd2;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
		i = gm_FindFirstFreeDuelistSlot((int*) (obj + 0x80));
		*(int*) (obj + 0x80 + i * 4) = *(int*) (gm_DuelistEquippedItems[i] + 4);
		gm_RemoveSpecialTableItems(gm_DuelistEquippedItems[i]);
		cm_SendSellObjekt(*(int*) (gm_DuelistEquippedItems[i] + 4), -1, 0x160, 1, (*(char*) &gm_ActiveTownIndex), 0);
		gm_ApplyEntityHealthDelta(
			*(unsigned short*) gm_DuelistEquippedItems[i],
			-*(int*) (gm_DuelistEquippedItems[i] + 0x24)
		);
		v = 0xd2;
		cm_BeginPacketFieldDelta(gm_DuelistEquippedItems[i], *(int*) (gm_DuelistEquippedItems[i] + 4));
		cm_AppendPacketFieldDelta(1, 1, (gm_DuelistEquippedItems[i] - cm_PacketDeltaBase + 0x83), &v);
		cm_RequestChangeAttribute();
	}
}

/* ADDRESS: GOLD 0x004d0f80 */
/* ADDRESS: GOLDTL 0x004d1fd0 */
/* ADDRESS: GOLDDETL 0x004bf2c0 */
/* ADDRESS: GOLDDE 0x004d0f80 */
char cut_ClearBuildingPickMask(char* scene_object)
{
	if (((D3_OBJECT*) scene_object)->scene_kind == 3) {
		((D3_OBJECT*) scene_object)->pick_mask = 0;
	}
	return 1;
}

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
	*(int*) &cut_CombatDefenderEntity = (int) gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x34));
	*(int*) ((int) &cut_CombatAttackerEntity) = (int) gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x38));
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
		h = (int) d3_FindSceneObject(0, 0x40, 0, buf);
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
		h = (int) d3_FindSceneObject(0, 0x100, 0, buf);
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
					d3_TransformPoint((void*) h, (void*) (h + 0x4c), cart_spawn_position);
					if (*(short*) ent == 0x134) {
						sprintf(buf, "%s*ob_KARREN_KLEIN_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x135) {
						sprintf(buf, "%s*ob_KARREN_MITTEL_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x136) {
						sprintf(buf, "%s*ob_KARREN_GROSS_KAMPF.ogr", d3_GroupsPath);
					}
					e = d3_LoadObjectFile(buf, 0, 0);
					d3_SetNodePosition(e, cart_spawn_position);
					*(int*) (e + SCENE_ENTITY_OFFSET) = ent;
					k = 0;
					cp = ids;
					for (; k < 3; k++) {
						sprintf(buf, "WARE_0%i", *cp++ + 1);
						h = (int) d3_FindSceneObject(0, 0xc0, 0, buf);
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
	*(int*) &cut_CombatDefenderEntity = (int) gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x34));
	*(int*) ((int) &cut_CombatAttackerEntity) = (int) gm_LookupEntityRecordById(*(int*) ((unsigned char*) arg + 0x38));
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
		h = (int) d3_FindSceneObject(0, 0x40, 0, buf);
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
		h = (int) d3_FindSceneObject(0, 0x100, 0, buf);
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
					d3_TransformPoint((void*) h, (void*) (h + 0x4c), cart_spawn_position);
					if (*(short*) ent == 0x134) {
						sprintf(buf, "%s*ob_KARREN_KLEIN_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x135) {
						sprintf(buf, "%s*ob_KARREN_MITTEL_KAMPF.ogr", d3_GroupsPath);
					}
					else if (*(short*) ent == 0x136) {
						sprintf(buf, "%s*ob_KARREN_GROSS_KAMPF.ogr", d3_GroupsPath);
					}
					e = d3_LoadObjectFile(buf, 0, 0);
					d3_SetNodePosition(e, cart_spawn_position);
					*(int*) (e + SCENE_ENTITY_OFFSET) = ent;
					k = 0;
					cp = ids;
					for (; k < 3; k++) {
						sprintf(buf, "WARE_0%i", *cp++ + 1);
						h = (int) d3_FindSceneObject(0, 0xc0, 0, buf);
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

/* Release the client path/mode tables and reset the scene clock state. */
/* ADDRESS: GOLDTL 0x004d2a60 */
/* ADDRESS: GOLDDETL 0x004bfd50 */
/* ADDRESS: GOLDDE 0x004d1a10 */
void cut_CleanupCombatScene(int dlg)
{
	int i;
	int v;
	ENTITY_SLOT* p;
	int* q;

	cut_FadeToBlack();
	v = *(int*) &cut_CombatMoveMarkerObject;
	if (v) {
		d3_DestroyObject((D3_OBJECT*) v);
		*(int*) &cut_CombatMoveMarkerObject = 0;
	}
	sb_ReleaseSampleBank(*(int*) &cut_CombatSampleBank);
	sb_ReleaseSampleBank(*(int*) &cut_CrossbowSampleBank);
	sb_ReleaseSampleBank(*&cut_BombSampleBank);
	sb_ReleaseSampleBank(*(int*) &cut_DaggerSampleBank);
	sb_ReleaseSampleBank(*(int*) &cut_PistolSampleBank);
	sb_ReleaseSampleBank(*(int*) &cut_SwordSampleBank);
	sb_ReleaseSampleBank(*&cut_AttackerClickSampleBank);
	sb_ReleaseSampleBank(*&cut_AttackerAttackSampleBank);
	sb_ReleaseSampleBank(*&cut_AttackerOrderSampleBank);
	sb_ReleaseSampleBank(*(int*) &cut_AttackerTauntSampleBank);
	sb_ReleaseSampleBank(*(int*) &cut_AttackerPainSampleBank);
	if (*(int*) &cut_AttackerCombatType != *(int*) &cut_DefenderCombatType) {
		sb_ReleaseSampleBank(*&cut_DefenderClickSampleBank);
		sb_ReleaseSampleBank(*&cut_DefenderAttackSampleBank);
		sb_ReleaseSampleBank(*&cut_DefenderOrderSampleBank);
		sb_ReleaseSampleBank(*(int*) &cut_DefenderTauntSampleBank);
		sb_ReleaseSampleBank(*(int*) &cut_DefenderPainSampleBank);
	}
	for (i = 0; i < cut_CombatUnitCount; i++) {
		d3_DestroyObject((D3_OBJECT*) d3_CombatFlagObjects[i]);
	}
	v = *(int*) ((int) &cut_CombatUnitCount + 0x4);
	if (v) {
		d3_ReleaseModelIfUsed(v);
		*(int*) ((int) &cut_CombatUnitCount + 0x4) = 0;
	}
	q = (int*) &g_9b4bc4;
	do {
		if (*(unsigned short*) ((char*) q - 0x184) != 0xffff && *q) {
			v = *(int*) (dlg + 0xc);
			if (v == *(int*) (gm_LocalPlayerSlot * 0x21c + (int) &gm_EntityIdField) || nt_ClientSocket == -1) {
				p = gm_LookupEntityRecordById(*(int*) ((char*) q - 0x180));
				if (p->entity_state.c != 11) {
					gm_ApplyEntityHealthDelta(p->entity_index.u16, *(int*) ((char*) q - 0x160) - p->f_24);
				}
			}
			ch_DestroyCharacter((char*) *q);
			*q = 0;
		}
		q = (int*) ((char*) q + 0x21c);
	} while ((int) q < (int) &g_9b4bc4 + 32 * 0x21c);
	v = d3_CurrentFloor;
	*(float*) &d3_CameraPanSpeedScale = 1.0f;
	if (v) {
		i = d3_CurrentContextIndex;
		d3_ActiveSky = 0;
#if defined(REBREW_GOLD)
		*(int*) ((int) &g_1043378 + i * 0x3e0) = 0;
#else
		*(int*) ((int) &g_1043378 + i * 0x3dc) = 0;
#endif
	}
	cut_CleanupCutscene();
	msx_RestoreMusicVolume();
	*(char*) &cut_CameraUpdateEnabled = 1;
	d2_SetMouseTooltip((char*) &str_empty);
}

/* ADDRESS: GOLDTL 0x004d2c80 */
/* ADDRESS: GOLDDETL 0x004bff70 */
/* ADDRESS: GOLD 0x004d1c20 */
/* ADDRESS: GOLDDE 0x004d1c20 */
void cut_PlaceCombatTeamAtDummies(int* arr, int teamTag)
{
	char buf[0x100];
	float direction[3], position[4], height;
	void *floor, *dummy, *p;
	int actor, j, v, ok, col, row, x, y, special = 1, ordinary = 1;
	unsigned long* q;

	floor = *(void**) (d3_ActiveScene + 0xb0);
	for (j = 0; j < 0x10; j++) {
		v = arr[j];
		if (v == -1) {
			continue;
		}
		actor = gm_LookupEntityRecordIn32SlotTable(v);
		if (actor == 0) {
			continue;
		}
		p = gm_GetEquippedCombatGear((void*) actor);
		q = p;
		if (q != 0 && (*q == 0x174 || *q == 0x176 || *q == 0x15e || *q == 0x160)) {

			sprintf(buf, "dummy_%s_FERN_%02i", teamTag, special++);
		}
		else {
			sprintf(buf, "dummy_%s_NAHK_%02i", teamTag, ordinary++);
		}
		dummy = d3_FindSceneObject(0, 0x100, 0, buf);
		if (dummy == 0) {
			continue;
		}
		d3_TransformPoint(dummy, (char*) dummy + 0x4c, position);
		ok = d3sm_3D2SuperMap(floor, position, &col, &row, &height);
		if (!ok) {
			return;
		}
		p = (char*) *(void**) ((char*) ((ENTITY_SLOT*) actor)->character_instance.vp + 0x34) + 0x4c;
		ch_FindWalkableCell(floor, p, p, col, row, &x, &y, 2, 0);
		d3_GridPointToWorld(floor, x, y, position);
		ch_SetPosition(((ENTITY_SLOT*) actor)->character_instance.vp, position, 1);
		{
			float rotation[3];

			rotation[0] = 0.0f;
			rotation[1] = 0.0f;
			rotation[2] = 0.0f;
			d3_TransformDirection(dummy, d3_UnitAxisVectors, direction);
			rotation[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, direction);
			d3_SetObjectRotation(*(void**) ((char*) ((ENTITY_SLOT*) actor)->character_instance.vp + 0x34), rotation);
		}
	}
	return;
}

/* ADDRESS: GOLDDETL 0x004c0150 */
/* ADDRESS: GOLDDE 0x004d1e00 */
void cut_RunGfxCutscene(void)
{
	int r;
	char* p;

	d2_SuppressOverlay = 1;
	if (msx_MusicEnabled != 0) {
		r = gm_RandomMod(100);
		if (r < 20) {
			msx_OverrideMusicTrack("cd2\\Krieg.mp3");
		}
		else if (r < 40) {
			msx_OverrideMusicTrack("cd1\\RuestetEuch.mp3");
		}
		else if (r < 60) {
			msx_OverrideMusicTrack("cd1\\Flucht.mp3");
		}
		else if (r < 80) {
			msx_OverrideMusicTrack("cd2\\DerSeuchenzug.mp3");
		}
		else {
			msx_OverrideMusicTrack("cd2\\AmKuehlenGrabe.mp3");
		}
	}
	main_LoopFlags = 0x7d6c6;
	d3_UpdateWeatherAndSkyBlend();
	d3_UpdateDaylightPhase(((char*) &gm_GameTime));
	p = evt_LoadGfxScript("cutscenes\\kampf\\Kampf_Intro_Fluege.esc");
	if (p != 0) {
		evt_RunScript(p);
		evt_WaitAndCancelScript(*(int*) (p + 0x100));
	}
	d2_SuppressOverlay = 0;
}

/* ADDRESS: GOLDDETL 0x004c0200 */
/* ADDRESS: GOLDDE 0x004d1eb0 */
void cut_RunCombatFlightOutro(void)
{
	char* p;

	if (tp_cut_CombatAmbientTrack != 0) {
		msx_StopAmbientTrack(tp_cut_CombatAmbientTrack);
	}
	main_LoopFlags = 0x7d6c6;
	d2_SuppressOverlay = 1;
	p = evt_LoadGfxScript("cutscenes\\kampf\\Kampf_outro_flug.esc");
	if (p != 0) {
		evt_RunScript(p);
		evt_WaitAndCancelScript(*(int*) (p + 0x100));
	}
	d2_SuppressOverlay = 0;
}

/* ADDRESS: GOLD 0x004d1f10 */
/* ADDRESS: GOLDTL 0x004d2f70 */
/* ADDRESS: GOLDDETL 0x004c0260 */
/* ADDRESS: GOLDDE 0x004d1f10 */
unsigned char* cut_FindCombatTarget(char* actor)
{
	float best;
	float d;
	unsigned char* e;
	unsigned char* result;
	int i;

	best = 1000000.0f;
	result = 0;
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (*(int*) (gm_GetEquippedCombatGear(actor) + 0x58) != 2) {
		for (i = 0; i < 32; i++) {
			e = ((unsigned char**) ch_ContextCharacters)[i];
			if (e != 0 && gm_EntitiesDifferByOwnerPtr(actor, (char*) e) != 0 && e[8] != 0) {
				d = gm_CalcEntityFlatDistance(actor, *(char**) (*(char**) (e + 0x184) + 0x34));
				if (d * gm_GetEntityHealthRatio((char*) e) < best) {
					best = d;
					result = ((unsigned char**) ch_ContextCharacters)[i];
				}
			}
		}
	}
	else {
		for (i = 0; i < 32; i++) {
			e = ((unsigned char**) ch_ContextCharacters)[i];
			if (e != 0 && gm_EntitiesDifferByOwnerPtr(actor, (char*) e) != 0 && e[8] != 0) {
				d = gm_CalcEntityFlatDistance(actor, *(char**) (*(char**) (e + 0x184) + 0x34));
				if (d * gm_GetEntityHealthRatio((char*) e) < best) {
					best = d;
					result = ((unsigned char**) ch_ContextCharacters)[i];
				}
			}
		}
	}
	return result;
}

/* ADDRESS: GOLDTL 0x004d31d0 */
/* ADDRESS: GOLD 0x004d2170 */
/* ADDRESS: GOLDDETL 0x004c04c0 */
/* ADDRESS: GOLDDE 0x004d2170 */
int gm_FindBestBalancedTile(
	char* self,
	int centerColumn,
	int centerRow,
	int searchRadius,
	unsigned int* resultColumn,
	unsigned int* resultRow
)
{
	char* map;
	float best;
	float f;
	int i;
	int k = 0;
	int r;
	int c;
	int n;
	int d;
	int lo;
	int hi;
	int row_hi;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	i = 0;
	best = 1e9f;
	if (searchRadius > 0) {
		k = centerRow;
		do {
			row_hi = *(int*) (map + 0x20) - 1 < i + centerRow ? *(int*) (map + 0x20) - 1 : i + centerRow;
			lo = k < 0 ? 0 : k;
			r = lo;
			if (r <= row_hi) {
				n = centerRow - r;
				do {
					d = i - abs(n);
					hi = *(int*) (map + 0x20) - 1 < centerColumn + d ? *(int*) (map + 0x20) - 1 : centerColumn + d;
					lo = centerColumn - d;
					lo = lo < 0 ? 0 : lo;
					for (c = lo; c <= hi; c++) {
						int cell = *(int*) (*(char**) (map + 0x24) + (*(int*) (map + 0x20) * r + c) * 0x1c);
						if (cell != 0 && cell != 0xd) {
							f = gm_ScorePositionBalance(
								self,
								c,
								r,
								(float) searchRadius * *(float*) (map + 0x10) * 2.0f
							);
							if (f < best) {
								best = f;
								*resultColumn = c;
								*resultRow = r;
							}
						}
					}
					r++;
					n--;
				} while (r <= row_hi);
			}
			i++;
			k--;
		} while (i < searchRadius);
	}
	if (best != 1e9f) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004d3330 */
/* ADDRESS: GOLDDETL 0x004c0620 */
/* ADDRESS: GOLDDE 0x004d22d0 */
int gm_FindBestCombatCell(
	char* self,
	int centerCol,
	int centerRow,
	int searchRadius,
	unsigned int* outCol,
	unsigned int* outRow
)
{
	char* map;
	int* dimension;
	float* cell_scale;
	char** cells;
	float best;
	float f;
	int i;
	int r;
	int c;
	int d;
	int hi;
	int row_hi;
	int cell;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	dimension = (int*) (map + 0x20);
	cell_scale = (float*) (map + 0x10);
	cells = (char**) (map + 0x24);
	i = 0;
	best = 0.0f;
	for (; i < searchRadius; i++) {
		row_hi = __min(*dimension - 1, i + centerRow);
		for (r = __max(0, centerRow - i); r <= row_hi; r++) {
			d = i - abs(centerRow - r);
			hi = __min(*dimension - 1, centerCol + d);
			for (c = __max(0, centerCol - d); c <= hi; c++) {
				cell = *(int*) (*cells + (*dimension * r + c) * 0x1c);
				if (cell != 0 && cell != 0xd) {
					f = gm_ScorePositionBalance(self, c, r, (float) searchRadius * *cell_scale * 2.0f);
					if (f > best) {
						best = f;
						*outCol = c;
						*outRow = r;
					}
				}
			}
		}
	}
	if (best != 0.0f && best > 5.0f) {
		return 1;
	}
	return 0;
}
