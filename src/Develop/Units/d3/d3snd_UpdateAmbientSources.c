#include <math.h>
#include <stdlib.h>

/* Water-flow sound marker ring. Samples world points around the camera,
 * projects them into the grid, and turns the covered water cells into the
 * flowing-water and splash voices of the per-slot target list. */

typedef struct Vec3_419990 {
	float x;
	float y;
	float z;
} Vec3_419990;

typedef struct Voice_419990 {
	char pad[0x34];
	char* handle;
} Voice_419990;

typedef struct Entry_419990 {
	int id;
	int volume;
	int pan;
} Entry_419990;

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
#endif
extern unsigned short d3sndw_SlotCount;
extern int d3_ActiveScene;
extern int d3snd_AmbientLastScene;
extern int d3snd_AmbientVoiceSlotA;
extern int d3snd_AmbientVoiceSlotB;
extern volatile int gm_GameTicks;
extern int d3snd_AmbientLastUpdateTick;
extern float flt_1_0;
extern float flt_0_0005;
extern float flt_63_0;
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
#if defined(REBREW_GOLD)
unsigned int d3snd_AcquireAmbientVoice(int id, int* which);
#else
char* d3snd_AcquireAmbientVoice(int id, int* which);
#endif
char* sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol, int a, int b);
void sb_StopVoice(int* handle, int fade);
void sb_SetVoicePan(int* handle, int value);
int sb_SetVoiceVolume(int* handle, int value);
#if defined(REBREW_GOLD)
void d3snd_SetVoiceFlag0x10(int* handle, int on);
#else
void d3snd_SetVoiceFlag0x10(char* handle, int on);
#endif
void d3snd_PlaySource(char* voice, int a2, int vol, int pan);
void* d3snd_GetObjectVoiceStatus(char* voice);

#if defined(REBREW_GOLD)
/* Gold native loads4183d0 onward and cell lookups418586/4187a5. */
#define d3_CurrentFloor (*(int**) 0x633738)
#define d3_ActiveCamera (*(char**) 0xfc2dec)
#define d3snd_AmbientEnabled (*(unsigned char*) 0x6f0b60)
#define d3snd_ProbeSinTable (*(float**) 0x631134)
#define d3sndw_SlotWaterIds (*(char**) 0x631138)
#define d3sndw_SlotStates (*(char**) 0x63113c)
#define d3sndw_SlotCount (*(unsigned short*) 0x631140)
#define d3_ActiveScene (*(int*) 0x5fb5b0)
#define d3snd_AmbientLastScene (*(int*) 0x6311f4)
#define d3snd_AmbientVoiceSlotA (*(int*) 0x63117c)
#define d3snd_AmbientVoiceSlotB (*(int*) 0x6311d0)
#define d3snd_AmbientLastUpdateTick (*(int*) 0x6311f0)
extern float flt_1;
#define flt_1_0 flt_1
#define flt_0_0005 (*(float*) 0x5eb960)
#define flt_63_0 (*(float*) 0x5eba30)
#define d3_TwoPi (*(float*) 0x5eb7a8)
#define d3_UnitAxisVectors ((float*) 0x5ebb74)
#define flt_677688 (*(float*) 0x5f38a8)
#define flt_677684 ((float*) 0x5f38a4)
#define int_67769c ((int*) 0x5f38bc)
#define str_6776b8 ((char*) 0x5f38d8)
#define D3_AMBIENT_TERRAIN_CELLS_OFFSET 0x19e0
void d3_TransposeMatrix4x4(int* src, int* dst);
#define D3DXMatrixTranspose(dst, src) d3_TransposeMatrix4x4((int*) (src), (int*) (dst))
#define d3snd_SetVoiceFlag0x10(handle, on) d3snd_SetVoiceFlag0x10((int*) (handle), on)
#else
#define D3_AMBIENT_TERRAIN_CELLS_OFFSET 0x7da0
#endif

/* ADDRESS: GOLDTL 0x00419990 */
/* ADDRESS: GOLDDETL 0x004176d0 */
void d3snd_UpdateAmbientSources(void)
{
	int slot_or_entry_index;
	int slot;
	int hint;
	int steps;
	int count;
	int id;
	int run;
	int cell;
	int volume;
	int pan;
	int state;
	unsigned int raw_x;
	unsigned int raw_y;
	unsigned int elapsed;
	float height;
	float radius;
	float angle;
	float center[3];
	float pos[3];
	float dir[3];
	float rotated[3];
	float matrix[4][4];
	double dx;
	double dy;
	double dz;
	double sine;
	double cosine;
	double sum;
	Entry_419990 entries[2];
	Voice_419990* voice;

	if (d3_CurrentFloor == 0 || d3snd_ProbeSinTable == 0 || d3_ActiveCamera == 0 || d3snd_AmbientEnabled == 0) {
		goto stop;
	}
	state = d3_ActiveScene;
	if (d3snd_AmbientLastScene == 0) {
		d3snd_AmbientLastScene = state;
	}
	else if (state != d3snd_AmbientLastScene) {
		d3snd_AmbientLastScene = state;
		goto stop;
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
	count = 0;
	radius = 39.37f;
	entries[0].id = entries[0].volume = entries[0].pan = 0;
	entries[1].id = entries[1].volume = entries[1].pan = 0;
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
	cell = *(int*) ((char*) d3_CurrentFloor + D3_AMBIENT_TERRAIN_CELLS_OFFSET);
	id = *(int*) ((char*) cell + run * 344 + 0x154);
	if (id <= 3 && id != 0) {
		entries[0].id = id;
		entries[0].volume =
			(((double) (unsigned int) int_67769c[id] -
			  (double) (unsigned int) int_67769c[id] * 0.0f / (flt_677684[id] * flt_677684[id])) *
			 ((2000 - hint) * flt_0_0005));
		entries[0].pan = 63;
		count = 1;
		for (slot_or_entry_index = 0; slot_or_entry_index < (int) d3sndw_SlotCount;) {
			((int*) d3sndw_SlotStates)[slot_or_entry_index++] = 3;
		}
	}
	else {
	fill_one:
		for (slot_or_entry_index = 0; slot_or_entry_index < (int) d3sndw_SlotCount;) {
			((int*) d3sndw_SlotStates)[slot_or_entry_index++] = 1;
		}
	}
	for (steps = 1; (float) steps < flt_677688; steps++) {
		if (count >= 2) {
			break;
		}
		pos[0] = dir[0] * radius + center[0];
		pos[1] = dir[1] * radius + center[1];
		pos[2] = dir[2] * radius + center[2];
		for (slot = 0; slot < d3sndw_SlotCount; slot++) {
			if (((int*) d3sndw_SlotStates)[slot] != 0) {
				if (d3_GetFloorHeight(d3_CurrentFloor, pos, 0, &raw_x, &raw_y, &height)) {
					run = d3_GetFloorWaterType(d3_CurrentFloor, raw_x, raw_y);
					if (run >= 0) {
						cell = *(int*) ((char*) d3_CurrentFloor + D3_AMBIENT_TERRAIN_CELLS_OFFSET);
						((int*) d3sndw_SlotWaterIds)[slot] = *(int*) ((char*) cell + run * 344 + 0x154);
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
			dx = (double) pos[0] - center[0];
			dy = (double) pos[1] - center[1];
			dz = (double) pos[2] - center[2];
			angle = d3_TwoPi / (float) d3sndw_SlotCount;
			sine = sin(angle);
			cosine = cos(angle);
			rotated[0] = (dx * cosine + dz * sine);
			rotated[2] = (dz * cosine - dx * sine);
			rotated[1] = dy;
			pos[0] = rotated[0] + center[0];
			pos[1] = rotated[1] + center[1];
			pos[2] = rotated[2] + center[2];
		}
		for (slot = 0; slot < (int) d3sndw_SlotCount; slot++) {
			if (count >= 2) {
				break;
			}
			if (((int*) d3sndw_SlotStates)[slot] != 2 ||
				!((float) steps <= flt_677684[((int*) d3sndw_SlotWaterIds)[slot]])) {
				continue;
			}
			volume = 1;
			sum = d3snd_ProbeSinTable[slot];
			for (slot_or_entry_index = 0; slot_or_entry_index < d3sndw_SlotCount; slot_or_entry_index++) {
				if (slot_or_entry_index != slot &&
					((int*) d3sndw_SlotWaterIds)[slot_or_entry_index] == ((int*) d3sndw_SlotWaterIds)[slot]) {
					((int*) d3sndw_SlotWaterIds)[slot_or_entry_index] = 0;
					volume++;
					sum += d3snd_ProbeSinTable[slot_or_entry_index];
				}
			}
			id = ((int*) d3sndw_SlotWaterIds)[slot];
			if (id < 4) {
				entries[count].id = id;
				entries[count].volume =
					(((double) (unsigned int) int_67769c[id] -
					  (double) ((unsigned int) int_67769c[id] * steps * steps) / (flt_677684[id] * flt_677684[id])) *
					 ((2000 - hint) * flt_0_0005));
				entries[count].pan = ((sum / volume + flt_1_0) * flt_63_0);
				count++;
			}
			else {
				elapsed = (unsigned int) gm_GameTicks * 13 - d3snd_AmbientLastUpdateTick;
				if (elapsed > 60000 && elapsed < 120000) {
					int shot_volume;

					shot_volume =
						(((double) (unsigned int) int_67769c[id] -
						  (double) ((unsigned int) int_67769c[id] * steps * steps) /
							  (flt_677684[id] * flt_677684[id])) *
						 ((2000 - hint) * flt_0_0005));
					pan = ((sum / volume + flt_1_0) * flt_63_0);
					sb_PlayVoice(0, str_6776b8 + id * 25, 1, pan, shot_volume, 0, 0);
					d3snd_AmbientLastUpdateTick = (unsigned int) gm_GameTicks * 13;
				}
				else if (elapsed > 120000) {
					d3snd_AmbientLastUpdateTick = (unsigned int) gm_GameTicks * 13;
				}
			}
		}
		radius = (radius + 39.37);
	}
	if (count == 2 && entries[0].id == entries[1].id && abs(entries[0].pan - entries[1].pan) < 31) {
		count = 1;
	}
	state = -1;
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
		voice = (Voice_419990*) d3snd_AcquireAmbientVoice(entries[0].id, &state);
		if (voice != 0) {
			if (voice->handle != 0) {
				sb_SetVoiceVolume((int*) voice->handle, entries[0].volume);
				sb_SetVoicePan((int*) voice->handle, entries[0].pan);
			}
			if (d3snd_GetObjectVoiceStatus((char*) voice) == 0) {
				d3snd_PlaySource((char*) voice, 0, 0, 0);
			}
		}
		id = ((Slot_419990*) &d3snd_AmbientVoiceSlotA)[state == 0].id;
		if (id != 0) {
			sb_StopVoice((int*) id, 0);
		}
	case 2:
		state = -1;
		for (slot_or_entry_index = 0; slot_or_entry_index < count; slot_or_entry_index++) {
			voice = (Voice_419990*) d3snd_AcquireAmbientVoice(entries[slot_or_entry_index].id, &state);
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
	return;
stop:
	if (d3snd_AmbientVoiceSlotA != 0) {
		sb_StopVoice((int*) d3snd_AmbientVoiceSlotA, 0);
		d3snd_SetVoiceFlag0x10((char*) d3snd_AmbientVoiceSlotA, 0);
		d3snd_AmbientVoiceSlotA = 0;
	}
	if (d3snd_AmbientVoiceSlotB != 0) {
		sb_StopVoice((int*) d3snd_AmbientVoiceSlotB, 0);
		d3snd_SetVoiceFlag0x10((char*) d3snd_AmbientVoiceSlotB, 0);
		d3snd_AmbientVoiceSlotB = 0;
	}
}
