#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
float gm_RandomFloat01(void);
void cm_RequestChangeFloat(int, int, float);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_StepCommandQueue(void);
extern unsigned char g_entity_base[];
typedef struct FAITH_SLOT {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int entity_id;
	char pad8[2];
	unsigned short age;
	unsigned char faith;
	char padd[0x170 - 0xd];
	char* house;
	char pad174[0x1d0 - 0x174];
	float piety;
	char pad1d4[0x21c - 0x1d4];
} FAITH_SLOT;
extern FAITH_SLOT g_slot_table[];
#if defined(REBREW_GOLD)
int gm_SubmitCrimeReport(int, int, int, int, int);
#define GM_RECORD_CRIME gm_SubmitCrimeReport
#define FAITH_SCAN_START 0x770b82
#else
int gm_TryRecordCrime(int, int, int, int, int);
#define GM_RECORD_CRIME gm_TryRecordCrime
#if defined(REBREW_GOLDDETL)
#define FAITH_SCAN_START 0x79cd42
#else
#define FAITH_SCAN_START 0x7f4ca2
#endif
#endif

extern int gm_GameTime;
extern int gm_QueuedCommandCount;

/* Per-frame object tick: on every fourth frame, walks the object table and
 * either advances the animation of the visible objects or updates the state of
 * the objects selected by the current filter. */

/* ADDRESS: GOLDTL 0x004fd780 */
/* ADDRESS: GOLDDETL 0x004e92b0 */
void gm_ApplyFaithLaw(void)
{
	GM_LAW_ENTRY info;
	int faith_law_mode;
	unsigned char kind;
	int new_faith_value;
	int arg;
	int i;
	int excluded_faith_state;
	int crime;

	if ((gm_GameTime % 4) != 0) {
		return;
	}
	gm_GetLawEntry(2, &info);
	faith_law_mode = info.value;
	if (faith_law_mode == 2) {
		gm_QueuedCommandCount = 0;
		for (i = 0; i < 768; i++) {
			if (g_slot_table[i].id != 0xffff) {
				if (g_slot_table[i].kind < 10 && g_slot_table[i].kind > 0 && g_slot_table[i].kind != 6 &&
					g_slot_table[i].kind != 7 && g_slot_table[i].kind != 8 && g_slot_table[i].age >= 0xc) {
					if (gm_RandomFloat01() * 0.2f > g_slot_table[i].piety) {
						new_faith_value = (g_slot_table[i].faith == 0);
						cm_RequestChangeFloat(g_slot_table[i].entity_id, 0x1d0, gm_RandomFloat01() * 0.5f + 0.25f);
						gm_QueuedCommandCount++;
						cm_BeginPacketFieldDelta(&g_slot_table[i], g_slot_table[i].entity_id);
						cm_AppendPacketFieldDelta(1, 1, 0xc, &new_faith_value);
						cm_RequestChangeAttribute();
						gm_QueuedCommandCount++;
						if (gm_QueuedCommandCount > 0x40) {
							cm_StepCommandQueue();
							gm_QueuedCommandCount = 0;
						}
					}
				}
			}
		}
		gm_QueuedCommandCount = 0;
		return;
	}
	if (faith_law_mode == 0) {
		excluded_faith_state = 0;
		crime = 1;
	}
	else {
		excluded_faith_state = 1;
		crime = 0;
	}
	gm_QueuedCommandCount = 0;
	for (i = 0; i < 768; i++) {
		if (g_slot_table[i].id != 0xffff) {
			if (g_slot_table[i].kind < 10 && g_slot_table[i].kind > 0 && g_slot_table[i].kind != 6 &&
				g_slot_table[i].kind != 7 && g_slot_table[i].kind != 8 && g_slot_table[i].age >= 0xc &&
				g_slot_table[i].faith != excluded_faith_state) {
				arg = -1;
				if (g_slot_table[i].house != 0) {
					arg = *(int*) (g_slot_table[i].house + 1);
				}
				if (GM_RECORD_CRIME(2, crime, g_slot_table[i].entity_id, -1, arg) != -1) {
					gm_QueuedCommandCount++;
				}
				if (g_slot_table[i].piety > 0.1f) {
					cm_RequestChangeFloat(g_slot_table[i].entity_id, 0x1d0, -0.1f);
				}
				gm_QueuedCommandCount++;
				if (gm_QueuedCommandCount > 0x40) {
					cm_StepCommandQueue();
					gm_QueuedCommandCount = 0;
				}
			}
		}
	}
	gm_QueuedCommandCount = 0;
}
