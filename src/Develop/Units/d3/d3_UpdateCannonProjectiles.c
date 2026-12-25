/* clang-format off */
#include "Develop/Units/d3/d3_projectile_entry.h"
/* clang-format on */
extern char d3_ZeroRotationVec4[];
/* Per-frame update of 8 "kugel" projectile slots (gravity, ground clamp, 3 effect states).
 * Slot layout: +0 id, +4 flags, +8 pos, +0x14 selector, +0x18 effects[3] (0x68B), +0x150 obj, +0x168 cb, +0x16c data. */
/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SLOTS ((D3_PROJECTILE_SLOT*) gm_CannonTowers)

typedef struct Sefde0Entry {
	int f00[12];
	int obj;
	int f34[10];
	int state;
	int f60[2];
} Sefde0Entry;

typedef struct D3_PROJECTILE_SLOT {
	int id;
	int flags;
	float x;
	float y;
	float z;
	int mode;
	Sefde0Entry entry[3];
	int active[3];
	char* objects[3];
	int (*callback)(int);
	int* data;
} D3_PROJECTILE_SLOT;

extern Slot170_7731b8 gm_CannonTowers[8];
extern pos14_7f4c00 gm_GameTime;
int gm_GetElapsedMinutes(char*, char*);
void d3_SelectSceneContext(int, int);
int d3_StepBallisticProjectile(Sefde0Entry*);
int d3_StepProjectileHeun(D3_PROJECTILE_ENTRY* obj);
char* d3_CreateSceneModelObject(int, float*, float*, char*);
void d3_DestroyObject(void*);
void d3_SetNodePosition(char*, int*);
void d3_ReleaseLightSlot(int);

/* ADDRESS: GOLDTL 0x004efde0 */
/* ADDRESS: GOLDDETL 0x004dc150 */
/* ADDRESS: GOLDDE 0x004edf80 */
void d3_UpdateCannonProjectiles(void)
{
	int save;
	int elapsed;
	int slot;
	int count;
	int i;
	int state;
	int runs;
	float step;

	elapsed = gm_GetElapsedMinutes((char*) &gm_CannonLastUpdateTime, (char*) &gm_GameTime);
	if (elapsed < 0) {
		elapsed = 0;
	}
	step = (float) elapsed * 0.016666668f;
	*(pos14_7f4c00*) gm_CannonLastUpdateTime = gm_GameTime;
	step *= 0.1f;
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (slot = 0; slot < 8; slot++) {
		if (SLOTS[slot].id != -1) {
			count = 0;
			SLOTS[slot].x += step;
			SLOTS[slot].y += step;
			SLOTS[slot].z += step;
			SLOTS[slot].x = MIN(SLOTS[slot].x, 1.0f);
			SLOTS[slot].y = MIN(SLOTS[slot].y, 1.0f);
			SLOTS[slot].z = MIN(SLOTS[slot].z, 1.0f);
			if (!(SLOTS[slot].flags & 2)) {
				if (SLOTS[slot].flags & 4) {
					d3_ReleaseLightSlot(SLOTS[slot].id);
				}
			}
			else {
				for (i = 0; i < 3; i++) {
					state = SLOTS[slot].entry[i].state;
					if (state == 0) {
						count++;
						if (count >= 3) {
							SLOTS[slot].flags &= ~3;
							if (SLOTS[slot].flags & 4) {
								d3_ReleaseLightSlot(SLOTS[slot].id);
							}
						}
					}
					else if (state == 1) {
						if (SLOTS[slot].mode == 0) {
							runs = d3_StepBallisticProjectile(&SLOTS[slot].entry[i]);
						}
						else {
							runs = d3_StepProjectileHeun((D3_PROJECTILE_ENTRY*) &SLOTS[slot].entry[i]);
						}
						if (runs != 0) {
							if (SLOTS[slot].objects[i] == 0) {
								SLOTS[slot].objects[i] = d3_CreateSceneModelObject(
									0,
									(float*) &d3_ZeroVec4,
									(float*) &d3_ZeroRotationVec4,
									"kugel"
								);
#if defined(REBREW_GOLD)
								*(unsigned char*) (SLOTS[slot].objects[i] + 0x211) |= 4;
								*(unsigned char*) (SLOTS[slot].objects[i] + 0x212) |= 0xc;
								*(unsigned char*) (SLOTS[slot].objects[i] + 0x211) &= ~8;
#else
								*(unsigned char*) (SLOTS[slot].objects[i] + 0x215) |= 1;
								*(unsigned char*) (SLOTS[slot].objects[i] + 0x216) |= 3;
								*(unsigned char*) (SLOTS[slot].objects[i] + 0x215) &= ~2;
#endif
							}
							d3_SetNodePosition(SLOTS[slot].objects[i], &SLOTS[slot].entry[i].obj);
						}
						if (SLOTS[slot].entry[i].state == 3) {
							if (SLOTS[slot].objects[i] != 0) {
								d3_DestroyObject(SLOTS[slot].objects[i]);
								SLOTS[slot].objects[i] = 0;
							}
							if (SLOTS[slot].data != 0) {
								*SLOTS[slot].data = i;
							}
							SLOTS[slot].data[i * 4 + 2] = -1;
							if (SLOTS[slot].callback != 0) {
								SLOTS[slot].callback((int) SLOTS[slot].data);
							}
							SLOTS[slot].entry[i].state = 0;
							SLOTS[slot].active[i] = 0;
						}
						else if (SLOTS[slot].entry[i].state == 2) {
							count++;
							if (SLOTS[slot].objects[i] != 0) {
								d3_DestroyObject(SLOTS[slot].objects[i]);
								SLOTS[slot].objects[i] = 0;
							}
							gm_ApplyCannonImpact(
								SLOTS[slot].flags & 1,
								SLOTS[slot].id,
								(int) &SLOTS[slot].entry[i],
								SLOTS[slot].data
							);
							if (SLOTS[slot].data != 0) {
								*SLOTS[slot].data = i;
							}
							if (SLOTS[slot].callback != 0) {
								SLOTS[slot].callback((int) SLOTS[slot].data);
							}
							SLOTS[slot].entry[i].state = 0;
							SLOTS[slot].active[i] = 0;
							*SLOTS[slot].data = -1;
						}
					}
				}
				if (count >= 3) {
					SLOTS[slot].flags &= ~3;
					if (SLOTS[slot].flags & 4) {
						d3_ReleaseLightSlot(SLOTS[slot].id);
					}
				}
			}
		}
	}
	d3_SelectSceneContext(save, 1);
}
