#include <math.h>
#include <stdlib.h>
#include <string.h>
extern char d3snd_AmbientSampleNames[6][25];
extern char d3snd_AmbientVoiceNameA[52];
extern char d3snd_AmbientVoiceNameB[52];
extern float d3snd_AmbientRanges[6];
extern int d3snd_AmbientVolumes[7];

/* Water-flow sound marker ring. Samples world points around the camera,
 * projects them into the grid, and turns the covered water cells into the
 * flowing-water and splash voices of the per-slot target list. */

typedef struct Vec3_419990 {
	float x;
	float y;
	float z;
} Vec3_419990;

typedef struct Vec4_419990 {
	float x;
	float y;
	float z;
	float w;
} Vec4_419990;

typedef struct Voice_419990 {
	char pad[0x34];
	char* handle;
} Voice_419990;

typedef struct Entry_419990 {
	int id;
	int volume;
	int pan;
} Entry_419990;

typedef struct Cell_419990 {
	char pad[0x154];
	int type;
} Cell_419990;

typedef struct Slot_419990 {
	int id;
	char pad[0x50];
} Slot_419990;

extern int* d3_CurrentFloor;
extern char* d3_ActiveCamera;
extern unsigned char d3snd_AmbientEnabled;
extern float* d3snd_ProbeSinTable;
#if !defined(REBREW_GOLD)
char* d3sndw_SlotWaterIds = 0;
char* d3sndw_SlotStates = 0;
#else
extern char* d3sndw_SlotWaterIds;
extern char* d3sndw_SlotStates;
#endif
unsigned short d3sndw_SlotCount = 0;
extern int d3_ActiveScene;
extern int d3snd_AmbientLastScene;
extern int d3snd_AmbientVoiceSlotA;
extern int d3snd_AmbientVoiceSlotB;
extern volatile unsigned int gm_GameTicks;
extern int d3snd_AmbientLastUpdateTick;
static const float flt_0_0005 = 0.0005f;
static const float flt_63_0 = 63.0f;
extern float d3_TwoPi;
extern float d3_UnitAxisVectors[3];
extern float flt_677688;
extern float flt_677684[];
extern int int_67769c[];
extern char str_6776b8[];

float d3_SampleAverageTerrainHeight(float* pos);
unsigned char d3_GetFloorHeight(
	int* world,
	float* pos,
	unsigned int flag,
	unsigned int* grid_x,
	unsigned int* grid_y,
	float* radius
);
int d3_GetFloorWaterType(int* world, int x, int y);
float* __stdcall D3DXMatrixTranspose(float* matrix, const float* camera);
void d3_NormalizeVector(float* v);
char* sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol, int a, int b);
void sb_StopVoice(int* handle, int fade);
void sb_SetVoicePan(int* handle, int value);
int sb_SetVoiceVolume(int* handle, int value);
void d3snd_PlaySource(char* voice, int a2, int vol, int pan);

#if defined(REBREW_GOLD)
/* Gold native loads4183d0 onward and cell lookups418586/4187a5. */
static const float flt_1 = 1.0f;
#define flt_677688 (*(float*) ((char*) d3snd_AmbientRanges + 0x4))
#define flt_677684 ((float*) d3snd_AmbientRanges)
#define int_67769c ((int*) d3snd_AmbientVolumes)
#define str_6776b8 ((char*) d3snd_AmbientSampleNames)
#define D3_AMBIENT_TERRAIN_CELLS_OFFSET 0x19e0
void d3_TransposeMatrix4x4(int* src, int* dst);
#define D3DXMatrixTranspose(dst, src) d3_TransposeMatrix4x4((int*) (src), (int*) (dst))
#else
#define D3_AMBIENT_TERRAIN_CELLS_OFFSET 0x7da0
#endif

int d3snd_GetObjectVoiceStatus(char*);
void d3snd_SetVoiceFlag0x10(int*, int);
int sb_PrepareVoice(int, char*);

#if defined(REBREW_GOLD)
/* Native Gold ambient slots, handles, sample names and direct callees. */
#define D3_AMBIENT_SLOT_A ((int) d3snd_AmbientVoiceNameA)
#define D3_AMBIENT_SLOT_B ((int) d3snd_AmbientVoiceNameB)
#elif defined(REBREW_GOLDDETL)
#define D3_AMBIENT_SLOT_A ((int) d3snd_AmbientVoiceNameA)
#define D3_AMBIENT_SLOT_B ((int) d3snd_AmbientVoiceNameB)
#else
#define D3_AMBIENT_SLOT_A ((int) d3snd_AmbientVoiceNameA)
#define D3_AMBIENT_SLOT_B ((int) d3snd_AmbientVoiceNameB)
#endif

static const float d3snd_PanCenter = 1.0f;

/* ADDRESS: GOLDTL 0x00419640 */
/* ADDRESS: GOLDDETL 0x00417380 */
/* ADDRESS: GOLD 0x00418080 */
/* ADDRESS: GOLDDE 0x00418080 */
unsigned int d3snd_AcquireAmbientVoice(int sampleIndex, int* cacheSlot)
{
	unsigned int selected_slot_address;
	char* sample_name;
	int* voice;

	selected_slot_address = 0;
	switch (*cacheSlot) {
	case 1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
			if (d3snd_AmbientVoiceSlotA != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0);
			}
			voice = (int*) sb_PrepareVoice(0, str_6776b8 + sampleIndex * 0x19);
			d3snd_AmbientVoiceSlotA = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_A, (char*) ((int*) d3snd_AmbientVoiceSlotA)[1] + 4, 0x32);
				*cacheSlot = 0;
				break;
			}
			selected_slot_address = 0;
			*cacheSlot = selected_slot_address;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_A, str_6776b8 + sampleIndex * 0x19) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
		}
		break;
	case -1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
			if (d3snd_AmbientVoiceSlotA != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0);
			}
			voice = (int*) sb_PrepareVoice(0, str_6776b8 + sampleIndex * 0x19);
			d3snd_AmbientVoiceSlotA = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_A, (char*) ((int*) d3snd_AmbientVoiceSlotA)[1] + 4, 0x32);
				*cacheSlot = 0;
				break;
			}
			selected_slot_address = 0;
			break;
		}
		sample_name = str_6776b8 + sampleIndex * 0x19;
		if (strcmp((char*) D3_AMBIENT_SLOT_A, sample_name) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
			*cacheSlot = 0;
			break;
		}
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			if (d3snd_AmbientVoiceSlotB != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotB, 0);
			}
			voice = (int*) sb_PrepareVoice(0, sample_name);
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_B, (char*) ((int*) d3snd_AmbientVoiceSlotB)[1] + 4, 0x32);
				*cacheSlot = 1;
				break;
			}
			selected_slot_address = 0;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, sample_name) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	case 0:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			if (d3snd_AmbientVoiceSlotB != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotB, 0);
			}
			voice = (int*) sb_PrepareVoice(0, str_6776b8 + sampleIndex * 0x19);
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_B, (char*) ((int*) d3snd_AmbientVoiceSlotB)[1] + 4, 0x32);
				*cacheSlot = 1;
				break;
			}
			selected_slot_address = 0;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, str_6776b8 + sampleIndex * 0x19) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	}
	return selected_slot_address;
}

/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#if !defined(REBREW_GOLD)
#pragma data_seg(".text")
#endif

#define AMBIENT_SLOTS ((Slot_419990*) &d3snd_AmbientVoiceSlotA)
#define SLOT_COUNT ((unsigned short) *(int*) &d3sndw_SlotCount)
/* ADDRESS: GOLDTL 0x00419990 */
/* ADDRESS: GOLDDETL 0x004176d0 */
/* ADDRESS: GOLDDE 0x004183d0 */
/* ADDRESS: GOLD 0x004183d0 */
void d3snd_UpdateAmbientSources(void)
{
	int slot_or_entry_index;
	int slot;
	int hint;
	int steps;
	int id;
	int run;
	int volume;
	int state;
	unsigned int raw_x;
	unsigned int raw_y;
	unsigned int cell_x;
	unsigned int cell_y;
	unsigned int elapsed;
	float height;
	float angle;
	float center[4];
	float pos[4];
	float dir[4];
	Vec4_419990 rotated;
	float matrix[4][4];
	Vec4_419990 rel;
	float sum;
	Voice_419990* voice;

	if (d3_CurrentFloor == 0 || d3snd_ProbeSinTable == 0 || d3_ActiveCamera == 0 || d3snd_AmbientEnabled == 0) {
		goto stop;
	}
	if (d3snd_AmbientLastScene == 0) {
		d3snd_AmbientLastScene = d3_ActiveScene;
	}
	else if (d3snd_AmbientLastScene != d3_ActiveScene) {
		d3snd_AmbientLastScene = d3_ActiveScene;
		if (d3snd_AmbientVoiceSlotA != 0) {
			sb_StopVoice((int*) d3snd_AmbientVoiceSlotA, 0);
			d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0);
			d3snd_AmbientVoiceSlotA = 0;
		}
		if (AMBIENT_SLOTS[1].id != 0) {
			sb_StopVoice((int*) AMBIENT_SLOTS[1].id, 0);
			d3snd_SetVoiceFlag0x10((int*) AMBIENT_SLOTS[1].id, 0);
			AMBIENT_SLOTS[1].id = 0;
		}
		return;
	}
	center[0] = *(float*) (d3_ActiveCamera + 0x4c);
	center[1] = *(float*) (d3_ActiveCamera + 0x50);
	center[2] = *(float*) (d3_ActiveCamera + 0x54);
	hint = (*(float*) (d3_ActiveCamera + 0x50) - d3_SampleAverageTerrainHeight((float*) (d3_ActiveCamera + 0x4c)));
	if (hint > 2000) {
		hint = 2000;
	}
	if (!d3_GetFloorHeight(d3_CurrentFloor, center, 1, &raw_x, &raw_y, &height)) {
		return;
	}
	{
		int count;
		float radius;
		Entry_419990 entries[2];

		entries[1].pan = 0;
		count = 0;
		radius = 39.37f;
		entries[0].id = 0;
		memset(&entries[0].volume, 0, sizeof(entries) - sizeof(int));

		D3DXMatrixTranspose((float*) matrix, (float*) (d3_ActiveCamera + 0x18c));
		dir[1] = 0.0f;
		dir[0] = d3_UnitAxisVectors[0] * matrix[0][0] +
				 (d3_UnitAxisVectors[1] * matrix[1][0] + d3_UnitAxisVectors[2] * matrix[2][0]);
		dir[2] = d3_UnitAxisVectors[0] * matrix[0][2] +
				 (d3_UnitAxisVectors[1] * matrix[1][2] + d3_UnitAxisVectors[2] * matrix[2][2]);
		d3_NormalizeVector(dir);
		run = d3_GetFloorWaterType(d3_CurrentFloor, raw_x, raw_y);
		if (run < 0) {
			goto fill_one;
		}
		id = (*(Cell_419990**) ((char*) d3_CurrentFloor + D3_AMBIENT_TERRAIN_CELLS_OFFSET))[run].type;
		if (id <= 3 && id != 0) {
			entries[0].id = id;
			entries[0].volume =
				(((float) (unsigned int) int_67769c[id] -
				  ((float) (unsigned int) int_67769c[id] * 0.0f) / (flt_677684[id] * flt_677684[id])) *
				 (2000 - hint) * 0.0005f);
			entries[0].pan = 63;
			count = 1;
			for (slot_or_entry_index = 0; slot_or_entry_index < SLOT_COUNT;) {
				((int*) d3sndw_SlotStates)[slot_or_entry_index++] = 3;
			}
		}
		else {
		fill_one:
			for (slot_or_entry_index = 0; slot_or_entry_index < SLOT_COUNT;) {
				((int*) d3sndw_SlotStates)[slot_or_entry_index++] = 1;
			}
		}
		for (steps = 1; (float) steps < flt_677688 && count < 2; steps++) {
			pos[0] = dir[0] * radius + center[0];
			pos[1] = dir[1] * radius + center[1];
			pos[2] = dir[2] * radius + center[2];
			for (slot = 0; slot < SLOT_COUNT; slot++) {
				if (((int*) d3sndw_SlotStates)[slot] != 0) {
					if (d3_GetFloorHeight(d3_CurrentFloor, pos, 0, &cell_x, &cell_y, &height)) {
						run = d3_GetFloorWaterType(d3_CurrentFloor, cell_x, cell_y);
						if (run >= 0) {
							((int*) d3sndw_SlotWaterIds)[slot] =
								(*(Cell_419990**) ((char*) d3_CurrentFloor + D3_AMBIENT_TERRAIN_CELLS_OFFSET))[run]
									.type;
						}
						else {
							((int*) d3sndw_SlotWaterIds)[slot] = 0;
						}
						if (((int*) d3sndw_SlotWaterIds)[slot] != 0) {
							state = ((int*) d3sndw_SlotStates)[slot];
							if (state == 1) {
								((int*) d3sndw_SlotStates)[slot] = 2;
							}
							else if (state == 2) {
								((int*) d3sndw_SlotStates)[slot] = 3;
							}
						}
						else {
							((int*) d3sndw_SlotStates)[slot] = 1;
						}
					}
					else {
						((int*) d3sndw_SlotStates)[slot] = 0;
					}
				}
				rel.x = pos[0] - center[0];
				rel.y = pos[1] - center[1];
				rel.z = pos[2] - center[2];
				angle = d3_TwoPi / (float) SLOT_COUNT;
				rotated.x = rel.x * cos(angle) + rel.z * sin(angle);
				rotated.y = rel.y;
				rotated.z = rel.z * cos(angle) - rel.x * sin(angle);
				pos[0] = rotated.x + center[0];
				pos[1] = rotated.y + center[1];
				pos[2] = rotated.z + center[2];
			}
			for (slot = 0; slot < SLOT_COUNT; slot++) {
				if (count >= 2) {
					break;
				}
				if (((int*) d3sndw_SlotStates)[slot] != 2 ||
					!((float) steps <= flt_677684[((int*) d3sndw_SlotWaterIds)[slot]])) {
					continue;
				}
				volume = 1;
				sum = d3snd_ProbeSinTable[slot];
				for (slot_or_entry_index = 0; slot_or_entry_index < SLOT_COUNT; slot_or_entry_index++) {
					if (slot_or_entry_index != slot &&
						((int*) d3sndw_SlotWaterIds)[slot] == ((int*) d3sndw_SlotWaterIds)[slot_or_entry_index]) {
						((int*) d3sndw_SlotWaterIds)[slot_or_entry_index] = 0;
						volume++;
						sum += d3snd_ProbeSinTable[slot_or_entry_index];
					}
				}
				id = ((int*) d3sndw_SlotWaterIds)[slot];
				if (id < 4) {
					entries[count].id = id;
					entries[count].volume =
						(((float) (unsigned int) int_67769c[id] -
						  (float) ((unsigned int) int_67769c[id] * steps * steps) / (flt_677684[id] * flt_677684[id])) *
						 (2000 - hint) / 2000.0f);
					entries[count].pan = ((sum / volume + d3snd_PanCenter) * flt_63_0);
					count++;
				}
				else {
					elapsed = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
					elapsed -= d3snd_AmbientLastUpdateTick;
					if (elapsed > 60000 && elapsed < 120000) {
						sb_PlayVoice(
							0,
							str_6776b8 + id * 25,
							1,
							(int) ((sum / volume + d3snd_PanCenter) * flt_63_0),
							(int) (((float) (unsigned int) int_67769c[id] -
									(float) ((unsigned int) int_67769c[id] * steps * steps) /
										(flt_677684[id] * flt_677684[id])) *
								   (2000 - hint) / 2000.0f),
							0,
							0
						);
						d3snd_AmbientLastUpdateTick = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
					}
					else if (elapsed > 120000) {
						d3snd_AmbientLastUpdateTick = (gm_GameTicks + gm_GameTicks * 2) * 4 + gm_GameTicks;
					}
				}
			}
			radius += 39.37;
		}
		if (count == 2 && entries[0].id == entries[1].id && abs(entries[0].pan - entries[1].pan) < 31) {
			count = 1;
		}
		{
			int which = -1;

			switch (count) {
			case 0:
				if (d3snd_AmbientVoiceSlotA != 0) {
					sb_StopVoice((int*) d3snd_AmbientVoiceSlotA, 0);
				}
				if (d3snd_AmbientVoiceSlotB != 0) {
					sb_StopVoice((int*) d3snd_AmbientVoiceSlotB, 0);
				}
				return;
			case 1:
				voice = (Voice_419990*) d3snd_AcquireAmbientVoice(entries[0].id, &which);
				if (voice != 0) {
					if (voice->handle != 0) {
						sb_SetVoiceVolume((int*) voice->handle, entries[0].volume);
						sb_SetVoicePan((int*) voice->handle, entries[0].pan);
					}
					if (d3snd_GetObjectVoiceStatus((char*) voice) == 0) {
						d3snd_PlaySource((char*) voice, 0, 0, 0);
					}
				}
				id = ((Slot_419990*) &d3snd_AmbientVoiceSlotA)[which == 0].id;
				if (id != 0) {
					sb_StopVoice((int*) id, 0);
				}
			case 2:
				which = -1;
				for (slot_or_entry_index = 0; slot_or_entry_index < count; slot_or_entry_index++) {
					voice = (Voice_419990*) d3snd_AcquireAmbientVoice(entries[slot_or_entry_index].id, &which);
					if (voice != 0) {
						if (voice->handle != 0) {
							sb_SetVoiceVolume((int*) voice->handle, entries[slot_or_entry_index].volume);
							sb_SetVoicePan((int*) voice->handle, entries[slot_or_entry_index].pan);
						}
						if (d3snd_GetObjectVoiceStatus((char*) voice) == 0) {
							d3snd_PlaySource((char*) voice, 0, 0, 0);
						}
					}
				}
				break;
			}
		}
	}
	return;
stop:
	if (d3snd_AmbientVoiceSlotA != 0) {
		sb_StopVoice((int*) d3snd_AmbientVoiceSlotA, 0);
		(d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0), d3snd_AmbientVoiceSlotA = 0);
	}
	if (AMBIENT_SLOTS[1].id != 0) {
		sb_StopVoice((int*) AMBIENT_SLOTS[1].id, 0);
		d3snd_SetVoiceFlag0x10((int*) AMBIENT_SLOTS[1].id, 0);
		AMBIENT_SLOTS[1].id = 0;
	}
}
