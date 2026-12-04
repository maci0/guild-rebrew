#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/Msx/msx.h"
extern char g_9b8f44[];
extern char g_1043378[];
extern char cut_CombatMoveMarkerObject[];
extern char cut_CombatSampleBank[];
extern char cut_CrossbowSampleBank[];
extern int cut_BombSampleBank;
extern char cut_DaggerSampleBank[];
extern char cut_PistolSampleBank[];
extern char cut_SwordSampleBank[];
extern int cut_AttackerClickSampleBank;
extern int cut_AttackerAttackSampleBank;
extern int cut_AttackerOrderSampleBank;
extern char cut_AttackerTauntSampleBank[];
extern char cut_AttackerCombatType[];
extern char cut_DefenderCombatType[];
extern int cut_DefenderClickSampleBank;
extern int cut_DefenderAttackSampleBank;
extern int cut_DefenderOrderSampleBank;
extern char cut_DefenderTauntSampleBank[];
extern char g_9b4bc4[];
extern char d3_CameraPanSpeedScale[];
extern char cut_CameraUpdateEnabled[];
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"
/* Release the client path/mode tables and reset the scene clock state. */

void __cdecl d3_DestroyObject(int);
void __cdecl sb_ReleaseSampleBank(int);
void __cdecl gv_SpawnIfPending(int);
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl ch_DestroyCharacter(int);
void __cdecl d2_SetMouseTooltip(char*);

/* ADDRESS: GOLDTL 0x004d2a60 */
/* ADDRESS: GOLDDE 0x004bfd50 */
void __cdecl cut_CleanupCombatScene(int dlg)
{
	int i;
	int v;
	ENTITY_SLOT* p;
	int* q;

	cut_FadeToBlack();
	v = *(int*) &cut_CombatMoveMarkerObject;
	if (v) {
		d3_DestroyObject(v);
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
		d3_DestroyObject(*(int*) (((int) &g_9b8f44 + 0xefc) + i * 4));
	}
	v = *(int*) ((int) &cut_CombatUnitCount + 0x4);
	if (v) {
		gv_SpawnIfPending(v);
		*(int*) ((int) &cut_CombatUnitCount + 0x4) = 0;
	}
	q = (int*) &g_9b4bc4;
	do {
		if (*(unsigned short*) ((char*) q - 0x184) != 0xffff && *q) {
			v = *(int*) (dlg + 0xc);
			if (v ==
			        *(int*) (gm_LocalPlayerSlot *
			                     0x21c +
			                 (int) &gm_EntityIdField) ||
			    nt_ClientSocket == -1) {
				p = gm_LookupEntityRecordById(*(int*) ((char*) q - 0x180));
				if (p->entity_state.c != 11) {
					gm_ApplyEntityHealthDelta(p->entity_index.u16,
					             *(int*) ((char*) q - 0x160) -
					                 p->f_24);
				}
			}
			ch_DestroyCharacter(*q);
			*q = 0;
		}
		q = (int*) ((char*) q + 0x21c);
	} while ((int) q < (int) &g_9b8f44);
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
