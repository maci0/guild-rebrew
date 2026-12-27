/* clang-format off */
#define gm_ApplyCannonImpact gm_ApplyCannonImpact_in_header
#include <string.h>
#include "DieGildeAddOn/game/game_storage.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_projectile_entry.h"

#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/client_types.h"
#include <math.h>
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#undef gm_ApplyCannonImpact
/* clang-format on */

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
	int id;
	int pad4;
	int kind;
	float f;
} Rec16;

/* SIZE 0x10 */
typedef struct {
	int n;
	int pad4;
	Rec16 recs[3];
} Set;

typedef struct {
	char b[0x38];
} Set_ls_LoadRenderSlots;

typedef struct {
	float vec_0[4];
	float vec_10[4];
	float vec_20[4];
	float position[4];
	float vec_40[4];
	float f_50;
	float f_54;
	float f_58;
	int state;
	int ticks;
	int steps;
} RenderSlotEntry;

typedef struct {
	int id;
	int flags;
	float s[3];
	int mode;
	RenderSlotEntry entry[3];
	int active[3];
	int objects[3];
	void* fn;
	void* ctx;
} RenderSlot;

typedef struct {
	int id;
	int flags;
	float s[3];
	char pad[0x15c];
} Slot170;

/* SIZE 0x170 */
typedef struct {
	char b[14];
} Blob14;

typedef Slot170_7731b8 Slot170_d3_DestroySceneSlotObjects;

typedef struct {
	int id;
	int flags;
	char pad[0x168];
} Slot170_d3_ReleaseLightSlot;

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

typedef struct CANNON_HIT_SLOT {
	int id;
	float dist;
	int type;
	float strength;
} CANNON_HIT_SLOT;

typedef struct CANNON_HIT_RESULT {
	int h0;
	int h1;
	CANNON_HIT_SLOT slot[3];
} CANNON_HIT_RESULT;

typedef struct CANNON_FX_COLOR {
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
} CANNON_FX_COLOR;

typedef Slot170_7731b8 Slot170_d3_AcquireSlot170;

typedef struct {
	int id;
	int flags;
	char pad[0x168];
} Slot170_d3_ReleaseSlot170;

/* SIZE 0x68 */
typedef struct {
	int d[0x1a];
} SLOT170_ACTION_BLK;

typedef struct {
	char data[0x5c];
	int active;
	int x60;
	int x64;
} Sub68;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x68 */
typedef struct {
	int id;
	int flags;
	float s[3];
	int x14;
	Sub68 sub[3];
	int used[3];
	int h[3];
	void* fn;
	void* ctx;
} Slot170_gm_PruneInvalidEntitySlots;

#endif
/* SIZE 0x68 */
typedef struct {
	int id;
	int flags;
	float s[3];
	int x14;
	Sub68 sub[3];
	int used[3];
	int h[3];
	void* fn;
	void* ctx;
} Slot170_gm_SetSlotCallback;

/* SIZE 0x170 */
typedef struct {
	char b[0x38];
} Set_gm_SetSlotCallback;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int kind);
unsigned int vfs_fwrite(void* outBuffer, int elementSize, int elementCount, char* streamCtx);
int d2_ActiveCannonUiState[8];
extern Slot170_7731b8 gm_CannonTowers[8];
extern Set_ls_LoadRenderSlots gm_CannonTowerSlotStates[8];
void d3_SelectSceneContext(int, int);
int gm_GetElapsedMinutes(char*, char*);
int d3_StepBallisticProjectile(Sefde0Entry*);
int d3_StepProjectileHeun(D3_PROJECTILE_ENTRY* obj);
char* d3_CreateSceneModelObject(int, float*, float*, char*);
void d3_SetNodePosition(char*, int*);

void d3_TransformPoint(char* obj, float* in, float* out);
int d3_CreateSmokeEmitter(
	int a1,
	float* pos,
	int n,
	float a4,
	float a5,
	float a6,
	float a7,
	float a8,
	float a9,
	float* a10,
	int a11,
	int a12,
	CANNON_FX_COLOR a13
);
int d3_SpawnRockDebrisEffect(
	int a1,
	float* pos,
	int n,
	float a4,
	float a5,
	float a6,
	float a7,
	float a8,
	float a9,
	float a10,
	float a11,
	CANNON_FX_COLOR a12
);
int* d3_CreateExplosionEmitter(int a1, float* pos, int n, float a4, float a5, float a6, float a7, int a8);
char* sb_PrepareVoice(int bank, char* name);
void d3snd_PlayObjectSound(int a1, int a2, int a3, float a4);
void cm_SendCopyEntityData(char* packet);
void cm_BeginPacketFieldDelta(char* src, int id);
int cm_AppendPacketFieldValue(unsigned char type, unsigned char count, short id, void* data);
void cm_RequestChangeAttribute(void);
int cm_RequestSlot170Command(int*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void gm_ModifyHealth(int, int);
int cm_SendCannonVolley(void*);
int gm_SumQueryEntryValues(int, unsigned char);
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
void gm_ApplyCannonImpact(int applyDamage, int impactId, char* projectilePtr, int* resultOut);

char gm_CannonLastUpdateTime[14] = {0};
Set_ls_LoadRenderSlots gm_CannonTowerSlotStates[8] = {0};
Slot170_7731b8 gm_CannonTowers[8] = {0};
int cm_LastCrimeId = 0;
#if !defined(REBREW_SERVER)
const float gm_CannonShotParameters[5][3] = {
	{2000.0f, 3000.0f, 0.06f},
	{2450.0f, 3850.0f, 0.065f},
	{3600.0f, 5950.0f, 0.075f},
	{4200.0f, 7200.0f, 0.08f},
	{4800.0f, 8600.0f, 0.085f},
};
#endif

/* ADDRESS: GOLDDETL 0x004db5c0 */
/* ADDRESS: GOLDDE 0x004ed3f0 */
int gm_NotifyDomizilCallback(Set* p)
{
	int i;
	int mode;
	BUILDING_RECORD* r;
	char* e;

	for (i = 0; i < 3; i++) {
		if (p->n == i) {
			r = gm_StartFilteredEntitySearch(1, 1, p->recs[i].id);
			mode = 0;
			if (r != 0 && r->slot_index.u16 != 0xffff) {
				e = ((char*) &((ENTITY_RECORD_VIEW*) spiel_ActorSlots.gm_EntitySlotTable)[r->slot_index.u16]);
				if (p->recs[i].kind == 1) {
					mode = 2;
					if (!(p->recs[i].f > 25.0f)) {
						mode = 1;
					}
				}
				if ((*(char*) &((ENTITY_RECORD_VIEW*) e)->entity_type) == 6) {
					he_NotifyDomizilStatus(e, r, mode);
				}
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004ed480 */
/* ADDRESS: GOLDTL 0x004ef2e0 */
/* ADDRESS: GOLDDETL 0x004db650 */
/* ADDRESS: GOLDDE 0x004ed480 */
int ls_SaveRenderSlots(int stream_handle)
{
	char* stream;
	int cannon_record_cursor;
	int next_record_cursor;

	stream = (char*) stream_handle;
	if (vfs_fwrite(gm_CannonLastUpdateTime, 4, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0x4), 2, 1, stream) <= 0) {
		return 0;
	}
	if (vfs_fwrite((gm_CannonLastUpdateTime + 0x6), 4, 1, stream) <= 0) {
		return 0;
	}
	{
		if (vfs_fwrite((gm_CannonLastUpdateTime + 0xa), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[0]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[1]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[2]), 0xc, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[5]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[6]), 4, 1, stream) <= 0) {
			return 0;
		}
		if (vfs_fwrite((void*) ((int) &d2_ActiveCannonUiState[7]), 4, 1, stream) <= 0) {
			return 0;
		}
		cannon_record_cursor = (int) gm_CannonTowers + 0x38;
		do {
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x38), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x30), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x2c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x28), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x24), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x20), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor - 0x10), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) cannon_record_cursor, 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x20), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x30), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x34), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x38), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x3c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x44), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x48), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x58), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x68), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x88), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x98), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x9c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xa0), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xa4), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xac), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xb0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xc0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xd0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0xf0), 0x10, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x100), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x104), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x108), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x10c), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x114), 4, 1, stream) <= 0) {
				return 0;
			}
			if (vfs_fwrite((void*) (cannon_record_cursor + 0x118), 0xc, 1, stream) <= 0) {
				return 0;
			}
			next_record_cursor = cannon_record_cursor + 0x170;
			cannon_record_cursor = next_record_cursor;
		} while (next_record_cursor < (int) gm_CannonTowers + 0xbb8);
		return 1;
	}
}

/* ADDRESS: GOLD 0x004ed910 */
/* ADDRESS: GOLDTL 0x004ef770 */
/* ADDRESS: GOLDDETL 0x004dbae0 */
/* ADDRESS: GOLDDE 0x004ed910 */
int ls_LoadRenderSlots(void* saveStream, int saveVersion)
{
	int i;

	if (!ls_ReadVfsDataChecked(gm_CannonLastUpdateTime, 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((gm_CannonLastUpdateTime + 0x4), 2, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((gm_CannonLastUpdateTime + 0x6), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((gm_CannonLastUpdateTime + 0xa), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[0]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[1]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[2]), 0xc, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[5]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[6]), 4, 1, saveStream)) {
		return 0;
	}
	if (!ls_ReadVfsDataChecked((void*) ((int) &d2_ActiveCannonUiState[7]), 4, 1, saveStream)) {
		return 0;
	}
	for (i = 0; i < 8; i++) {
		RenderSlot* slot = &((RenderSlot*) ((char*) gm_CannonTowers))[i];
		RenderSlotEntry* entry = slot->entry;

		if (!ls_ReadVfsDataChecked(&slot->id, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&slot->s[0], 4, 1, saveStream)) {
			return 0;
		}
		if (saveVersion >= 0x10055) {
			if (!ls_ReadVfsDataChecked(&slot->s[1], 4, 1, saveStream)) {
				return 0;
			}
			if (!ls_ReadVfsDataChecked(&slot->s[2], 4, 1, saveStream)) {
				return 0;
			}
		}
		else {
			slot->s[1] = 1.0f;
			slot->s[2] = 1.0f;
		}
		if (!ls_ReadVfsDataChecked(&slot->mode, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_0, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_10, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_20, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry->vec_40, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->f_50, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->f_54, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->f_58, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->state, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry->steps, 4, 1, saveStream)) {
			return 0;
		}
		entry->ticks = gm_GameTicks;
		if (!ls_ReadVfsDataChecked(entry[1].vec_0, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[1].vec_10, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[1].vec_20, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[1].vec_40, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].f_50, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].f_54, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].f_58, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].state, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[1].steps, 4, 1, saveStream)) {
			return 0;
		}
		entry[1].ticks = gm_GameTicks;
		if (!ls_ReadVfsDataChecked(entry[2].vec_0, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[2].vec_10, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[2].vec_20, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(entry[2].vec_40, 0x10, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].f_50, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].f_54, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].f_58, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].state, 4, 1, saveStream)) {
			return 0;
		}
		if (!ls_ReadVfsDataChecked(&entry[2].steps, 4, 1, saveStream)) {
			return 0;
		}
		entry[2].ticks = gm_GameTicks;
		if (!ls_ReadVfsDataChecked(slot->active, 0xc, 1, saveStream)) {
			return 0;
		}
		slot->ctx = &gm_CannonTowerSlotStates[i];
		slot->fn = (void*) gm_NotifyDomizilCallback;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x004dbfc0 */
/* ADDRESS: GOLDDE 0x004eddf0 */
void gm_ResetSlot170Table(void)
{
	int i;

	memset(((Slot170*) gm_CannonTowers), 0, sizeof(Slot170[8]));
	for (i = 0; i < 8; i++) {
		((Slot170*) gm_CannonTowers)[i].id = -1;
		((Slot170*) gm_CannonTowers)[i].s[0] = 1.0f;
		((Slot170*) gm_CannonTowers)[i].s[1] = 1.0f;
		((Slot170*) gm_CannonTowers)[i].s[2] = 1.0f;
	}
	(*(pos14_7f4c00*) gm_CannonLastUpdateTime) = gm_ClockTimestampNow;
	memset(d2_ActiveCannonUiState, 0, sizeof(d2_ActiveCannonUiState));
	d2_ActiveCannonUiState[0] = -1;
}

/* ADDRESS: GOLDDETL 0x004dc040 */
/* ADDRESS: GOLDDE 0x004ede70 */
void d3_DestroySceneSlotObjects(void)
{
	int save;
	int i;
	int j;

	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 3; j++) {
			if (gm_CannonTowers[i].h[j] != 0) {
				d3_DestroyObject((D3_OBJECT*) (gm_CannonTowers[i].h[j]));
				gm_CannonTowers[i].h[j] = 0;
			}
		}
	}
	d3_SelectSceneContext(save, 1);
}

/* ADDRESS: GOLDDETL 0x004dc0a0 */
/* ADDRESS: GOLDDE 0x004eded0 */
int gm_LookupSlot170ByKey(int selectedKey)
{
	int i;
	int a;

	if (selectedKey == -1) {
		return 0;
	}
	i = 0;
	a = (int) gm_CannonTowers;
	do {
		if (*(int*) a == selectedKey) {
			return (int) (((char*) gm_CannonTowers) + i * 368);
		}
		a += 0x170;
		i++;
	} while (a < (int) &cm_LastCrimeId);
	return 0;
}

/* ADDRESS: GOLDDETL 0x004dc0e0 */
/* ADDRESS: GOLDDE 0x004edf10 */
void d3_ReleaseLightSlot(int id)
{
	int i;
	int j;

	if (id == -1) {
		return;
	}
	for (i = 0; i < 8; i++) {
		if (((Slot170_d3_ReleaseLightSlot*) gm_CannonTowers)[i].id == id) {
			((Slot170_d3_ReleaseLightSlot*) gm_CannonTowers)[i].flags |= 4;
			for (j = 0; j < 3; j++) {
				if (((char*) &((Slot170_d3_ReleaseLightSlot*) gm_CannonTowers)[i])[0x74 + j * 0x68] & 2) {
					return;
				}
			}
			((Slot170_d3_ReleaseLightSlot*) gm_CannonTowers)[i].id = -1;
			((Slot170_d3_ReleaseLightSlot*) gm_CannonTowers)[i].flags = 0;
			return;
		}
	}
}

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

	elapsed = gm_GetElapsedMinutes((char*) &gm_CannonLastUpdateTime, (char*) &gm_ClockTimestampNow);
	if (elapsed < 0) {
		elapsed = 0;
	}
	step = (float) elapsed * 0.016666668f;
	*(pos14_7f4c00*) gm_CannonLastUpdateTime = gm_ClockTimestampNow;
	step *= 0.1f;
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 1);
	for (slot = 0; slot < 8; slot++) {
		if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].id != -1) {
			count = 0;
			((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].x += step;
			((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].y += step;
			((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].z += step;
			((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].x =
				MIN(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].x, 1.0f);
			((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].y =
				MIN(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].y, 1.0f);
			((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].z =
				MIN(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].z, 1.0f);
			if (!(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags & 2)) {
				if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags & 4) {
					d3_ReleaseLightSlot(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].id);
				}
			}
			else {
				for (i = 0; i < 3; i++) {
					state = ((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i].state;
					if (state == 0) {
						count++;
						if (count >= 3) {
							((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags &= ~3;
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags & 4) {
								d3_ReleaseLightSlot(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].id);
							}
						}
					}
					else if (state == 1) {
						if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].mode == 0) {
							runs = d3_StepBallisticProjectile(&((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i]);
						}
						else {
							runs = d3_StepProjectileHeun(
								(D3_PROJECTILE_ENTRY*) &((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i]
							);
						}
						if (runs != 0) {
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] == 0) {
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] = d3_CreateSceneModelObject(
									0,
									(float*) &d3_ZeroVec4,
									(float*) &d3_ZeroRotationVec4,
									"kugel"
								);
#if defined(REBREW_GOLD)
								*(unsigned char*) (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] + 0x211) |=
									4;
								*(unsigned char*) (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] + 0x212) |=
									0xc;
								*(unsigned char*) (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] + 0x211) &=
									~8;
#else
								*(unsigned char*) (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] + 0x215) |=
									1;
								*(unsigned char*) (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] + 0x216) |=
									3;
								*(unsigned char*) (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] + 0x215) &=
									~2;
#endif
							}
							d3_SetNodePosition(
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i],
								&((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i].obj
							);
						}
						if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i].state == 3) {
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] != 0) {
								d3_DestroyObject((D3_OBJECT*) ((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i]);
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] = 0;
							}
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data != 0) {
								*((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data = i;
							}
							((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data[i * 4 + 2] = -1;
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].callback != 0) {
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].callback(
									(int) ((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data
								);
							}
							((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i].state = 0;
							((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].active[i] = 0;
						}
						else if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i].state == 2) {
							count++;
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] != 0) {
								d3_DestroyObject((D3_OBJECT*) ((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i]);
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].objects[i] = 0;
							}
							gm_ApplyCannonImpact(
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags & 1,
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].id,
								(char*) &((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i],
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data
							);
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data != 0) {
								*((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data = i;
							}
							if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].callback != 0) {
								((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].callback(
									(int) ((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data
								);
							}
							((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].entry[i].state = 0;
							((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].active[i] = 0;
							*((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].data = -1;
						}
					}
				}
				if (count >= 3) {
					((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags &= ~3;
					if (((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].flags & 4) {
						d3_ReleaseLightSlot(((D3_PROJECTILE_SLOT*) gm_CannonTowers)[slot].id);
					}
				}
			}
		}
	}
	d3_SelectSceneContext(save, 1);
}

/* ADDRESS: GOLD 0x004ee360 */
/* ADDRESS: GOLDTL 0x004f01c0 */
/* ADDRESS: GOLDDETL 0x004dc530 */
/* ADDRESS: GOLDDE 0x004ee360 */
void gm_ApplyCannonImpact(int applyDamage, int impactId, char* projectilePtr, int* resultOut)
{
	char msg[0xf8];
	float va[4];
	CANNON_HIT_RESULT out;
	float lo[4];
	float pv[4];
	float vb[4];
	float hi[4];
	float s2;
	char* best;
	float cp[4];
	float bestdist;
	int off;
	int count;
	char neg;
	float rr;
	float dist;
	float dx;
	float dy;
	float dz;
	float shape;
	float vertical;
	float radial;
	CANNON_FX_COLOR color;
	char* rec;
	int k;
	int type;
	int i;
	float scale;
	char* p;

	out.h1 = impactId;
	count = 0;
	best = 0;
	bestdist = 100000.0f;
	for (i = 0; i < 3; i++) {
		out.slot[i].id = -1;
		out.slot[i].dist = 1000000.0f;
		out.slot[i].type = 0;
		out.slot[i].strength = 0.0f;
	}
	cp[0] = *(float*) (projectilePtr + 0x30);
	cp[1] = *(float*) (projectilePtr + 0x34);
	cp[2] = *(float*) (projectilePtr + 0x38);
	for (off = 0; off < 0x100; off++) {
		type = 0;
		k = -1;
		rr = *(float*) (projectilePtr + 0x58) * 0.1f;
		rec = ((char*) spiel_BuildingStateData.lpGebaeudeINST) + off * 0xa9;
		if (*(int*) (rec + 1) == -1) {
			continue;
		}
		if (*rec == 0) {
			continue;
		}
		if (*(int*) (rec + 0x61) == 0) {
			continue;
		}
		d3_TransformPoint((char*) *(int*) (rec + 0x61), (float*) ((char*) *(int*) (rec + 0x61) + 0x4c), pv);
		dx = cp[0] - pv[0];
		dy = cp[1] - pv[1];
		dz = cp[2] - pv[2];
		dx = sqrt(dz * dz + dy * dy + dx * dx);
		dist = dx;
		if (best == 0 || bestdist > dist) {
			bestdist = dist;
			best = rec;
		}
		scale = 1.0f / (dist * 0.005f + 1.0f);
		s2 = 1.0f / ((dist * 0.0002f + 0.005f) * dist + 1.0f);
		d3_CalcObjectWorldBounds(va, vb, (char*) *(int*) (rec + 0x61));
		vb[0] -= va[0];
		vb[1] -= va[1];
		vb[2] -= va[2];
		vb[0] *= 0.5f;
		vb[1] *= 0.5f;
		vb[2] *= 0.5f;
		lo[0] = pv[0] - vb[0];
		lo[1] = pv[1] - vb[1];
		lo[2] = pv[2] - vb[2];
		hi[0] = pv[0] + vb[0];
		hi[1] = pv[1] + vb[1];
		hi[2] = pv[2] + vb[2];
		if (cp[0] >= lo[0] && cp[0] <= hi[0] && cp[1] >= lo[1] && cp[1] <= hi[1] && cp[2] >= lo[2] && cp[2] <= hi[2]) {
			type = 1;
		}
		else {
			rr += rr;
			if (rr + cp[0] >= lo[0] && cp[0] - rr <= hi[0] && rr + cp[1] >= lo[1] && cp[1] - rr <= hi[1] &&
				rr + cp[2] >= lo[2] && cp[2] - rr <= hi[2]) {
				type = 2;
				scale = s2;
			}
			else {
				continue;
			}
		}
		scale *= *(float*) (projectilePtr + 0x58);
		if (!(scale <= 100.0f)) {
			count++;
			scale *= 0.01f;
			if (!(scale < 100.0f)) {
				scale = 100.0f;
			}
			best = rec;
			for (i = 0; i < 3; i++) {
				if (out.slot[i].id == -1) {
					goto found;
				}
			}
			for (i = 0; i < 3; i++) {
				if (scale > out.slot[i].strength) {
					/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
					if (k == -1) {
						k = i;
					}
					else if (out.slot[i].strength < out.slot[k].strength) {
						k = i;
					}
				}
			}
			if (k != -1) {
				CANNON_HIT_RESULT* r;

				r = &out;
				r->slot[k].id = *(int*) (rec + 1);
				r->slot[k].strength = scale;
				r->slot[k].dist = dist;
				r->slot[k].type = type;
			}
			continue;
		found:
			{
				CANNON_HIT_RESULT* r;

				r = &out;
				r->slot[i].strength = scale;
				r->slot[i].id = *(int*) (rec + 1);
				r->slot[i].dist = dist;
				r->slot[i].type = type;
			}
		}
	}
	dist = *(float*) (projectilePtr + 0x58) * 0.1f;
	hi[0] = *(float*) (projectilePtr + 0x40);
	hi[2] = *(float*) (projectilePtr + 0x48);
	hi[3] = *(float*) (projectilePtr + 0x4c);
	color.b = 0xc0;
	color.g = 0xc0;
	color.r = 0xc0;
	color.a = 0x7f;
	hi[0] *= hi[3];
	hi[2] *= hi[3];
	hi[1] = 0.0f;
	cp[1] += 10.0f;
	d3_CreateSmokeEmitter(0, cp, 200, 25.0f, 70.0f, dist * 0.25f, 900.0f, 100.0f, 70.0f, hi, 1500, 7, color);
	d3_SpawnRockDebrisEffect(0, cp, 100, 5.0f, 2.5f, 1.0f, 3.0f, -3.0f, 4.0f, 7.0f, 8.0f, color);
	if (count != 0) {
		shape = dist * 0.03f;
		vertical = dist * 0.6f;
		radial = dist * 0.2f;
	}
	else {
		shape = dist * 0.01f;
		vertical = dist * 0.3f;
		radial = dist * 0.1f;
	}
	d3_CreateExplosionEmitter(0, cp, 0x96, radial, vertical, shape, 80.0f, 200);
	p = sb_PrepareVoice(0, "Explosion");
	if (p != 0) {
		d3snd_PlayObjectSound((int) p, *(int*) (best + 0x61), 0x6b, 12200.0f);
	}
	if (applyDamage) {
		char* ent;

		for (i = 0; i < 3; i++) {
			if (out.slot[i].id == -1) {
				continue;
			}
			gm_ResolveEntityById((void**) &ent, 0, 0, out.slot[i].id);
			p = ent;
			if (p == 0) {
				continue;
			}
			if (out.slot[i].type == 1) {
				msg[4] = 0x4f;
				if (*(unsigned short*) (p + 0x27) == 0xffff) {
					*(int*) (msg + 8) = *(int*) (gm_CityEntity + 4);
				}
				else {
					*(int*) (msg + 8) = ((int*) ((char*) spiel_ActorSlots.gm_EntitySlotTable +
												 0x4))[(*(unsigned short*) (p + 0x27) & 0xffff) * 0x87];
				}
				*(int*) (msg + 12) = *(int*) (p + 1);
				*(int*) (msg + 40) = *(int*) &gm_ClockTimestampNow;
				*(int*) (msg + 44) = *(int*) ((char*) &gm_ClockTimestampNow + 0x4);
				*(int*) (msg + 48) = (*(int*) ((char*) &gm_ClockTimestampNow + 0x8));
				*(short*) (msg + 52) = (*(short*) ((char*) &gm_ClockTimestampNow + 0xc));
				msg[54] = 2;
				*(int*) (msg + 88) = *(int*) (p + 1);
				*(int*) (msg + 92) = (int) out.slot[i].strength;
				msg[176] = 1;
				cm_SendCopyEntityData(msg);
			}
			else if (out.slot[i].type == 2) {
				neg = (char) (int) -out.slot[i].strength;
				cm_BeginPacketFieldDelta(p, *(int*) (p + 1));
				cm_AppendPacketFieldValue(1, 1, 0x5c, &neg);
				cm_RequestChangeAttribute();
			}
		}
	}
	if (resultOut != 0) {
		*(CANNON_HIT_RESULT*) resultOut = out;
	}
}

/* ADDRESS: GOLDTL 0x004f08d0 */
/* ADDRESS: GOLD 0x004eea70 */
/* ADDRESS: GOLDDETL 0x004dcc40 */
/* ADDRESS: GOLDDE 0x004eea70 */
void cm_SendSlotAddNCta(BUILDING_RECORD* building)
{
	int slot_command[2];
	slot_command[0] = 0x6154436e;
	slot_command[1] = building->entity_id.s32;
	cm_RequestSlot170Command(slot_command);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004f0900 */
void cm_SendSlotRemoveNCtd(char* entity)
{
	int x[2];
	x[0] = 0x6454436e;
	x[1] = *(int*) (entity + 1);
	cm_RequestSlot170Command(x);
}

/* ADDRESS: GOLDTL 0x004f0930 */
int cm_SendSlotReleaseById(int slot_id)
{
	int pair[2];

	pair[0] = 0x6454436e; /* "nCTd" slot-release tag */
	pair[1] = slot_id;
	return cm_RequestSlot170Command(pair);
}

#endif
/* ADDRESS: GOLDDETL 0x004dcc70 */
/* ADDRESS: GOLDDE 0x004eeaa0 */
int d3_AcquireSlot170(int id)
{
	int free;
	int i;
	int v;

	free = -1;
	if (id != -1) {
		for (i = 0; i < 8; i++) {
			v = gm_CannonTowers[i].id;
			if (v == -1) {
				if (free == -1) {
					free = i;
				}
			}
			else if (v == id) {
				return 1;
			}
		}
		if (free >= -1) {
			gm_CannonTowers[free].id = id;
			return 1;
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004dccd0 */
/* ADDRESS: GOLDDE 0x004eeb00 */
int d3_ReleaseSlot170(int id)
{
	int i;
	int j;

	if (id != -1) {
		for (i = 0; i < 8; i++) {
			if (((Slot170_d3_ReleaseSlot170*) gm_CannonTowers)[i].id == id) {
				((Slot170_d3_ReleaseSlot170*) gm_CannonTowers)[i].flags = 4;
				for (j = 0; j < 3; j++) {
					if (*(int*) ((char*) &((Slot170_d3_ReleaseSlot170*) gm_CannonTowers)[i] + 0x74 + j * 0x68) != 0) {
						return 1;
					}
				}
				((Slot170_d3_ReleaseSlot170*) gm_CannonTowers)[i].id = -1;
				((Slot170_d3_ReleaseSlot170*) gm_CannonTowers)[i].flags = 0;
				return 1;
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x004eeb70 */
/* ADDRESS: GOLDTL 0x004f0a30 */
/* ADDRESS: GOLDDETL 0x004dcd40 */
/* ADDRESS: GOLDDE 0x004eeb70 */
int gm_SendCannonVolleys(
	char* building,
	char* payer,
	unsigned int* firstPayload,
	unsigned int* secondPayload,
	unsigned int* thirdPayload,
	float priority,
	int hpDelta,
	unsigned int goldCost
)
{
	float prio;
	unsigned int need_start;
	int ok;
	int ret;
	unsigned int pkt[32];
	char* rec;

	prio = priority;
	ok = 1;
	ret = -1;
	need_start = 0;
	if (building == 0) {
		goto bad;
	}
	if ((rec = (char*) gm_FindSlot170Entry(*(int*) (building + 1))) != 0 && !(*(unsigned char*) (rec + 4) & 2)) {
		if (thirdPayload != 0) {
			need_start = 2;
		}
		else if (secondPayload != 0) {
			need_start = 1;
		}
		memset(pkt, 0, sizeof(pkt));
		if (firstPayload != 0) {
			((void (*)(int, int, int, int, int)) gm_TryRecordCrime)(8, 1, *(int*) (payer + 4), -1, -1);
			gm_ModifyHealth(*(int*) (payer + 4), -hpDelta);
			cm_RequestTransferCurrencyNoKill(-1, *(int*) (payer + 4), gm_ActiveTownIndex, goldCost);
			pkt[0] = *(unsigned int*) (building + 1);
			pkt[1] = *(unsigned int*) &prio;
			pkt[2] = need_start;
			ok = 0;
			memcpy(&pkt[3], firstPayload, 0x1a * 4);
			prio = 0.0f;
			ret = cm_SendCannonVolley(pkt);
		}
		if (secondPayload != 0) {
			if (ok != 0) {
				gm_ModifyHealth(*(int*) (payer + 4), -hpDelta);
				cm_RequestTransferCurrencyNoKill(-1, *(int*) (payer + 4), gm_ActiveTownIndex, goldCost);
				ok = 0;
			}
			pkt[0] = *(unsigned int*) (building + 1);
			pkt[1] = *(unsigned int*) &prio;
			pkt[2] = need_start;
			memcpy(&pkt[3], secondPayload, 0x1a * 4);
			prio = 0.0f;
			ret = cm_SendCannonVolley(pkt);
		}
		if (thirdPayload != 0) {
			if (ok != 0) {
				gm_ModifyHealth(*(int*) (payer + 4), -hpDelta);
				cm_RequestTransferCurrencyNoKill(-1, *(int*) (payer + 4), gm_ActiveTownIndex, goldCost);
			}
			pkt[0] = *(unsigned int*) (building + 1);
			pkt[1] = *(unsigned int*) &prio;
			pkt[2] = need_start;
			memcpy(&pkt[3], thirdPayload, 0x1a * 4);
			ret = cm_SendCannonVolley(pkt);
		}
		return ret;
	}
bad:
	return -1;
}

/* ADDRESS: GOLD 0x004eedd0 */
/* ADDRESS: GOLDTL 0x004f0c90 */
/* ADDRESS: GOLDDETL 0x004dcfa0 */
/* ADDRESS: GOLDDE 0x004eedd0 */
int gm_FindSlot170Entry(int value)
{
	int i;
	int cursor;

	i = 0;
	for (cursor = (int) gm_CannonTowers; cursor < (int) gm_CannonTowers + 0xb80; cursor += 0x170, i++) {
		if (*(int*) cursor == value) {
			return ((int) gm_CannonTowers + i * 368);
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004dcfd0 */
/* ADDRESS: GOLDDE 0x004eee00 */
int gm_ExecCannonFire(int* a, int flag)
{
	SLOT170_ACTION_BLK blk;
	char* p;
	char* e;
	float x;
	float v;
	int k;
	int i;

	x = *(float*) &a[1];
	k = a[2];
	blk = *(SLOT170_ACTION_BLK*) &a[3];
	p = (char*) gm_FindSlot170Entry(a[0]);
	if (p != 0) {
		for (i = 0; i < 3; i++) {
			if (*(int*) (p + 0x150 + i * 4) == 0) {
				*(int*) (p + 0x150 + i * 4) = 1;
				v = *(float*) (p + 8 + k * 4) - x;
				*(float*) (p + 8 + k * 4) = v;
				if (!(v > 0.0f)) {
					v = 0.0f;
				}
				*(float*) (p + 8 + k * 4) = v;
				e = p + i * 0x68;
				*(SLOT170_ACTION_BLK*) (e + 0x18) = blk;
				*(int*) (p + 4) |= 2;
				*(int*) (e + 0x78) = *(int*) ((char*) &gm_GameTicks);
				*(int*) (e + 0x74) = 1;
				*(int*) (e + 0x7c) = 0;
				if (flag != 0) {
					*(int*) (p + 4) |= 1;
				}
				return 1;
			}
		}
	}
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void gm_PruneInvalidEntitySlots(void)
{
	int i;
	unsigned char* r;

	for (i = 0; i < 8; i++) {
		if (((Slot170_gm_PruneInvalidEntitySlots*) gm_CannonTowers)[i].id != -1) {
			gm_ResolveEntityById((void**) (&r), 0, 0, ((Slot170_gm_PruneInvalidEntitySlots*) gm_CannonTowers)[i].id);
			if ((r == 0 && ((Slot170_gm_PruneInvalidEntitySlots*) gm_CannonTowers)[i].flags == 0) ||
				(((BUILDING_PROTOTYPE*) gm_QueryBaseRegistry.lpGebaeudePROT)[*r].category != 0x1e &&
				 ((Slot170_gm_PruneInvalidEntitySlots*) gm_CannonTowers)[i].flags == 0)) {
				cm_SendSlotReleaseById(((Slot170_gm_PruneInvalidEntitySlots*) gm_CannonTowers)[i].id);
			}
		}
	}
}

/* ADDRESS: GOLDTL 0x004f0e10 */
int gm_SetSlot170Flag(int a, int b)
{
	int r;

	r = a;
	if (a != -1) {
		r = gm_FindSlot170Entry(a);
		if (r != 0) {
			if (b == 0 || b == 1) {
				*(int*) (r + 0x14) = b;
			}
		}
	}
	return r;
}

#endif
/* ADDRESS: GOLDDETL 0x004dd0b0 */
/* ADDRESS: GOLDDE 0x004eeee0 */
void gm_SetSlotCallback(int id, void* callback, void* ctx)
{
	Slot170_gm_SetSlotCallback* slot;

	if (id == -1) {
		return;
	}
	slot = (Slot170_gm_SetSlotCallback*) gm_FindSlot170Entry(id);
	if (slot == 0) {
		return;
	}
	if (callback != 0) {
		slot->fn = callback;
		slot->ctx = ctx;
	}
	else {
		slot->fn = (void*) gm_NotifyDomizilCallback;
		slot->ctx = &(
			(Set_gm_SetSlotCallback*) gm_CannonTowerSlotStates
		)[slot - ((Slot170_gm_SetSlotCallback*) gm_CannonTowers)];
	}
}

/* ADDRESS: GOLD 0x004eef50 */
/* ADDRESS: GOLDTL 0x004f0eb0 */
/* ADDRESS: GOLDDETL 0x004dd120 */
/* ADDRESS: GOLDDE 0x004eef50 */
float gm_CalcArtilleryVolleyCost(int level, int percent, int count)
{
	float step;
	float sum;
	int k;
	int pc;
	float percent_term;

	if (level < 4 && level > 0) {
		/* in range */
	}
	else if (level >= 4) {
		level = 4;
	}
	else {
		level = 0;
	}
	k = level + 1;
	if (percent < 100 && percent > 0) {
		pc = percent;
	}
	else if (percent >= 100) {
		pc = 100;
	}
	else {
		pc = 0;
	}
	percent_term = pc * 0.25f + 25.0f;
	if (count < 3 && count > 1) {
		/* in range */
	}
	else if (count >= 3) {
		count = 3;
	}
	else {
		count = 1;
	}
	step = k * percent_term;
	step = step * 0.002f + 0.1f;
	sum = 0.0f;
	while (count-- > 0) {
		sum += step;
		step *= 0.5f;
	}
	return sum;
}

/* ADDRESS: GOLD 0x004ef000 */
/* ADDRESS: GOLDTL 0x004f0f60 */
/* ADDRESS: GOLDDETL 0x004dd1d0 */
/* ADDRESS: GOLDDE 0x004ef000 */
void gm_ComputeCannonShotStats(int value, int* out)
{
	float p;
	int i;
	int v;

	v = MAX(MIN(value, 4), 0);
	out[0] = v;
	out[1] = v + 2;

	for (i = 1; i <= 3; i++) {
		p = (float) v * 0.25f + 1.0f;
		out[i + 1] = ((500.0f * ((float) i * p)) * 32.0f);
		out[i + 4] = ((700.0f * ((float) i * p)) * 32.0f);
	}
}

/* ADDRESS: GOLD 0x004ef090 */
/* ADDRESS: GOLDTL 0x004f0ff0 */
/* ADDRESS: GOLDDETL 0x004dd260 */
/* ADDRESS: GOLDDE 0x004ef090 */
int gm_CanFireCannonShot(char* obj, int level, int percent, int count, int* out1, int* out2)
{
	int c1;
	int c2;
	int c3;

	c1 = __max(__min(level, 4), 0);
	c2 = __max(__min(percent, 0x64), 0);
	c3 = __max(__min(count, 3), 1);
	*out1 = c1 + 2;
	*out2 = (((float) c2 * 2.0f + 500.0f) * ((float) c1 * 0.25f + 1.0f) * c3 * 32.0f);
	if (*(int*) (obj + 0x194) >= *out1 && gm_SumQueryEntryValues(*(int*) (obj + 0x178), gm_ActiveTownIndex) >= *out2) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004dd340 */
/* ADDRESS: GOLDDE 0x004ef170 */
void gm_GetArtilleryLimits(char* p, int* a, int* b)
{
	*b = 0;
	*a = 0;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x265)) {
		*a = 2;
	}
	else {
		*a = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x263) != 0;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x264)) {
		*b = 4;
	}
	else if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x262)) {
		*b = 3;
	}
	else if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25e)) {
		*b = 2;
	}
	else {
		*b = gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25a) != 0;
	}
}

/* ADDRESS: GOLDDETL 0x004dd430 */
/* ADDRESS: GOLDDE 0x004ef260 */
void gm_CalcArtillerySpread(char* p, float* o1, float* o2)
{
	float x;
	float y;

	x = 0.02f;
	y = 0.2f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25c)) {
		x = 0.02f - 0.003f;
		y = 0.17f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25f)) {
		x -= 0.003f;
		y -= 0.03f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x260)) {
		x -= 0.004f;
		y -= 0.04f;
	}
	*o1 = x;
	*o2 = y;
}

/* ADDRESS: GOLDDETL 0x004dd500 */
/* ADDRESS: GOLDDE 0x004ef330 */
float gm_GetCannonPowerScale(char* p)
{
	float v;

	v = 1.0f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x259)) {
		v = 1.05f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25b)) {
		v = v + 0.05f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x261)) {
		return v + 0.05f;
	}
	return v;
}
