#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD COMBAT_OBJECT_VIEW;
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL COMBAT_OBJECT_VIEW;
#endif

extern unsigned short* cut_CombatDefenderEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"

#include <string.h>

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004ceb70 */
/* ADDRESS: GOLDDE 0x004ceb70 */
int d3_GetObjectEntity(int param)
{
	int* ptr = (int*) (param + 0x200);
	return *ptr;
}
#define d3_GetObjectEntity cut_GetObjectEntity
#endif
/* ADDRESS: GOLDTL 0x004cf9f0 */
/* ADDRESS: GOLDDETL 0x004bced0 */
int d3_GetObjectEntity(char* p)
{
	return *(int*) (p + 0x204);
}

/* 0x4d4790 lives in this file because it calls d3_GetObjectEntity and keeps a value
 * in edx across that call: msvc6 does that only for a callee compiled earlier in
 * the same translation unit, whose register use it has already seen. */

void* gm_GetEquippedCombatGear(char*);
void d3_SpawnBlutEffect(int, int, float, float, float, float);
#include "Develop/DieGildeAddOn/game/ch_queue.h"

#ifdef REBREW_GOLD
#define VA_4CF9F0 0x4ceb70
#else
#define VA_4CF9F0 0x4cf9f0
#endif

int ch_RunDeathFallAction(void);
char* ch_CreateQueuedAction(char*, int (*)(void), int, int, int);
void sb_PlayVoice(int, char*, int, int, int, int, int);
unsigned int cut_RandMod(int);
void io_FormatTextBuffer(void*, int, ...);
void d3_ApplyWorldTransformToObject(char*, char*, char*);
void d3_SetObjectVisible(char*, int);
void d2_ShowStatusBanner(char*);

/* ADDRESS: GOLD 0x004d3390 */
/* ADDRESS: GOLDTL 0x004d4790 */
/* ADDRESS: GOLDDETL 0x004c16e0 */
/* ADDRESS: GOLDDE 0x004d3390 */
int cut_HandleUnitDefeat(char* e)
{
	char buf[0x100];
	char* p;
	char* q;

	gm_GetEquippedCombatGear(e);
	if (gm_GetEntityHealthRatio(e) < 0.05) {
		d3_SpawnBlutEffect(*(int*) (*(char**) (e + 0x184) + 0x34), 0x40, 0.25f, 0.1f, 0.14f, 55.0f);
		ch_CancelActionQueue(*(char**) (e + 0x184));
		p = ch_CreateQueuedAction(*(char**) (e + 0x184), ch_RunDeathFallAction, 0x14, 0x36, 1);
		strcpy(p + 0xf0, "kampf/todumfallen");
		e[8] = 0;
		(*(COMBAT_OBJECT_VIEW**) (*(char**) (e + 0x184) + 0x34))->scene_kind = 0;
		sb_PlayVoice(0, "Schmerzschrei", 1, 0x3f, 0x7f, 0, 0);
		if (cut_RandMod(100) > 50) {
			*(int*) (e + 0x24) = (-(int) *(float*) (e + 0x1c) - 20.0);
			io_FormatTextBuffer(buf, 0x1181, *(unsigned short*) e);
		}
		else {
			*(int*) (e + 0x24) = (10.0 - (int) *(float*) (e + 0x1c));
			io_FormatTextBuffer(buf, 0x1182, *(unsigned short*) e);
		}
		q = *(char**) (e + 0x1ac);
		if (q != 0) {
			d3_ApplyWorldTransformToObject(
				q,
				*(char**) (*(char**) (e + 0x184) + 0x34) + 0x4c,
				*(char**) (*(char**) (e + 0x184) + 0x34) + 0x18c
			);
			d3_SetObjectVisible(q, 1);
			*(char**) (e + 0x1ac) = 0;
			*(int*) (d3_GetObjectEntity(q) + 0xa) = *cut_CombatAttackerEntity;
		}
		d2_ShowStatusBanner(buf);
		return 1;
	}
	return 0;
}

char d3_SetSubtreeVisible(int, unsigned char);

/* ADDRESS: GOLD 0x004d3ae0 */
/* ADDRESS: GOLDTL 0x004d4ee0 */
/* ADDRESS: GOLDDETL 0x004c1e30 */
/* ADDRESS: GOLDDE 0x004d3ae0 */
void cut_CollectGroundItem(char* e)
{
	char* q;
	char* o;
	char* r;

	q = *(char**) (e + 0x180);
	o = *(char**) (e + 0x17c);
	r = (char*) d3_GetObjectEntity(q);
	if (r != 0) {
		*(int*) (r + 0xa) = *cut_CombatDefenderEntity;
		*(char**) (o + 0x1ac) = q;
	}
	d3_SetSubtreeVisible((int) q, 0);
}
