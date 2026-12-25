/* clang-format off */
#define d3_UpdateSoundSourcePan d3_UpdateSoundSourcePan_in_header
#define d3snd_StopSourceVoice d3snd_StopSourceVoice_in_header
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <math.h>
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"
#include "zlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef d3_UpdateSoundSourcePan
#undef d3snd_StopSourceVoice
/* clang-format on */

#if defined(REBREW_GOLD)
#define sound_objekt_link_offset 0x20c
#endif

#if !defined(REBREW_GOLD)
#define sound_objekt_link_offset 0x210
#endif

#if defined(REBREW_GOLD)
#define D3_AMBIENT_TERRAIN_CELLS_OFFSET 0x19e0
#endif

#if !defined(REBREW_GOLD)
#define D3_AMBIENT_TERRAIN_CELLS_OFFSET 0x7da0
#endif
/* Native Gold ambient slots, handles, sample names and direct callees. */
#define D3_AMBIENT_SLOT_A ((int) d3snd_AmbientVoiceNameA)
#define D3_AMBIENT_SLOT_B ((int) d3snd_AmbientVoiceNameB)
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#define AMBIENT_SLOTS ((Slot_419990*) &d3snd_AmbientVoiceSlotA)
#define SLOT_COUNT ((unsigned short) *(int*) &d3sndw_SlotCount)

#if defined(REBREW_GOLD)
enum {
	d3snd_OBJEKT_SCENE_OFFSET = 0x208
};

#endif

#if !defined(REBREW_GOLD)
enum {
	d3snd_OBJEKT_SCENE_OFFSET = 0x20c
};

#endif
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void* sb_PrepareVoice(int a, int b);
#endif
void sb_StopVoice(void*, int);
int sb_CheckVoicePlaying(char*);
void d3snd_StopSourceVoice(char*);
extern float d3_UnitAxisVectors[3];

#if !defined(REBREW_GOLD)
float* __stdcall D3DXMatrixTranspose(float*, const float*);
#endif
void d3_TransformPoint(char*, char*, float*);
void sb_SetVoicePan(void*, int);
void sb_SetVoiceVolume(char*, int);

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
char* sb_PrepareVoice(int, char*);
#endif
void d3snd_PlaySource(char*, int, int, int);
int sb_StartVoice(char* o, int a, int b);
int _crt_locked_call4a(void*, int, int, void*);
unsigned int vfs_GetByte(int*);
unsigned int vfs_FlushStream(int, int);
void SetSoundControlValue(int, unsigned int);
int vfs_CloseStream(void*);
int vfs_ReadUint32BE(int);
extern char d3snd_AmbientVoiceNameA[52];
extern char d3snd_AmbientVoiceNameB[52];
unsigned char d3_GetFloorHeight(
	int* world,
	float* pos,
	unsigned int flag,
	unsigned int* grid_x,
	unsigned int* grid_y,
	float* radius
);
float* __stdcall D3DXMatrixTranspose(float* matrix, const float* camera);
char* sb_PlayVoice(char* bank, char* name, int loop, int pan, int vol, int a, int b);
void d3_UpdateSoundSourcePan(char* src);

int d3snd_SourceCount = 10;
float d3snd_AmbientRanges[6] = {0.0f, 30.0f, 25.0f, 20.0f, 15.0f, 10.0f};
int d3snd_AmbientVolumes[7] = {0, 70, 70, 70, 70, 60};
char d3snd_AmbientSampleNames[6][25] =
	{"", "FliesstSchnell_l", "FliesstMittel_l", "FliesstLangsam_l", "Platsch_s", "Platsch_s"};
SOUND_SOURCE* tp_SoundSources = 0;
float* d3snd_ProbeSinTable = 0;

#if !defined(REBREW_GOLD)
char* d3sndw_SlotWaterIds = 0;
#endif

#if defined(REBREW_GOLD)
char* d3sndw_SlotWaterIds = 0;
#endif

#if !defined(REBREW_GOLD)
char* d3sndw_SlotStates = 0;
#endif

#if defined(REBREW_GOLD)
char* d3sndw_SlotStates = 0;
#endif
unsigned short d3sndw_SlotCount = 0;
char d3snd_AmbientVoiceNameA[52] = {0};
int d3snd_AmbientVoiceSlotA = 0;
char d3snd_AmbientVoiceNameB[52] = {0};
int d3snd_AmbientVoiceSlotB = 0;
int d3snd_AmbientLastUpdateTick = 0;
int d3snd_AmbientLastScene = 0;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00417650 */
/* ADDRESS: GOLDDE 0x00417650 */
int d3snd_InitSoundSources(int count)
{
	int rc;

	rc = 0;
	if (tp_SoundSources != 0) {
		goto fail;
	}
	if (count != 0) {
		d3snd_SourceCount = count;
	}
	tp_SoundSources = m_alloc(d3snd_SourceCount * sizeof(SOUND_SOURCE), "d3snd_Init");
	if (tp_SoundSources != 0) {
		count = d3snd_SourceCount * sizeof(SOUND_SOURCE);
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (tp_SoundSources);
			int fill_len_ = (int) (count);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
        __asm {
            mov edi, tp_SoundSources ; edi = destination
            mov ebx, count           ; ebx = byte count
            xor eax, eax             ; fill value 0
            lea ecx, [edi+edi*2]     ; ecx = 3 * destination
            and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx             ; bytes left after the head
            jle short L1             ; too short for the aligned path: do it all bytewise
            rep stosb                ; fill one byte at a time
            mov ecx, ebx             ; ecx = bytes after the head
            and ebx, 3               ; ebx = tail bytes
            shr ecx, 2               ; ecx = whole dwords
            rep stosd                ; fill four bytes at a time
        L1:
            add ecx, ebx             ; ecx = remaining bytes
            rep stosb                ; fill one byte at a time
        }
		/* clang-format on */
#endif
		goto done;
	}
fail:
	rc = -1;
done:
	return rc;
}

#endif

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00418bc0 */
/* ADDRESS: GOLDDETL 0x00416950 */
int d3snd_InitSources(int requestedSourceCount)
{
	int result;
	unsigned int allocationBytes;

	result = 0;
	if (tp_SoundSources == 0) {
		if (requestedSourceCount != 0) {
			d3snd_SourceCount = requestedSourceCount;
		}
		else {
			requestedSourceCount = d3snd_SourceCount;
		}
		allocationBytes = (unsigned int) requestedSourceCount * 0x54;
		tp_SoundSources = m_alloc(allocationBytes, "d3snd_Init");
		if (tp_SoundSources != 0) {
			requestedSourceCount = d3snd_SourceCount * 0x54;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (tp_SoundSources);
				int fill_len_ = (int) (requestedSourceCount);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
		mov edi, tp_SoundSources      ; edi = destination
		mov ebx, requestedSourceCount ; ebx = byte count
		xor eax, eax                  ; fill value 0
		lea ecx, [edi+edi*2]          ; ecx = 3 * destination
		and ecx, 3                    ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx                  ; bytes left after the head
		jle short L418bc0fill         ; too short for the aligned path: do it all bytewise
		rep stosb                     ; fill one byte at a time
		mov ecx, ebx                  ; ecx = bytes after the head
		and ebx, 3                    ; ebx = tail bytes
		shr ecx, 2                    ; ecx = whole dwords
		rep stosd                     ; fill four bytes at a time
	L418bc0fill:
		add ecx, ebx                  ; ecx = remaining bytes
		rep stosb                     ; fill one byte at a time
			}
			/* clang-format on */
#endif
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#pragma optimize("", on)

#endif
/* ADDRESS: GOLD 0x004176f0 */
/* ADDRESS: GOLDTL 0x00418c60 */
/* ADDRESS: GOLDDETL 0x004169f0 */
/* ADDRESS: GOLDDE 0x004176f0 */
void d3snd_FreeSoundSources(void)
{
	if (tp_SoundSources != 0) {
		m_FreeTracked(tp_SoundSources);
	}
	tp_SoundSources = 0;
}

/* ADDRESS: GOLD 0x00417710 */
/* ADDRESS: GOLDDETL 0x00416a10 */
/* ADDRESS: GOLDDE 0x00417710 */
SOUND_SOURCE* d3snd_AttachSoundSource(char* voice, char* objekt, int volume, float range)
{
	SOUND_SOURCE* source = 0;

	if (voice != 0 && objekt != 0 && *(SOUND_SOURCE**) (objekt + sound_objekt_link_offset) == 0) {
		source = d3snd_FindFreeSource();
		if (source != 0 && *(char**) (voice + 4) != 0) {
			d3snd_SetVoiceFlag0x10((int*) voice, 1);
			strncpy(source->name, *(char**) (voice + 4) + 4, 50);
			source->objekt = objekt;
			*(SOUND_SOURCE**) (objekt + sound_objekt_link_offset) = source;
			source->voice = voice;
			source->volume = volume;
			source->range = range * 0.025400050800101603;
			source->keepVoice = 1;
			d3_UpdateSoundSourceVolume(source);
			d3_UpdateSoundSourcePan(source);
			source->keepVoice = 0;
			source->idleCounter = 0;
		}
	}
	return source;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int d3snd_AttachNamedObjectSound(int sample_name, int object_name, int volume, int range_bits)
{
	void* scene_object;
	void* voice;
	int sound_source_handle;

	sound_source_handle = 0;
	scene_object = d3_FindSceneObject(0, 0x140, 0, object_name);
	if (scene_object != 0) {
		voice = sb_PrepareVoice(0, sample_name);
		if (voice != 0) {
			sound_source_handle =
				((int (*)(void*, void*, int, int)) d3snd_AttachSoundSource)(voice, scene_object, volume, range_bits);
		}
	}
	return sound_source_handle;
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004177b0 */
/* ADDRESS: GOLDDE 0x004177b0 */
void d3snd_StopSourceVoice(char* p)
{
	if (*(void**) (p + 0x34) != 0) {
		sb_StopVoice(*(int**) (p + 0x34), 0);
		*(int*) (*(char**) (p + 0x34) + 0x14) |= 8;
		d3snd_SetVoiceFlag0x10(*(int**) (p + 0x34), 0);
		*(int*) (p + 0x34) = 0;
	}
	if (*(void**) (p + 0x38) != 0) {
		*(int*) (*(char**) (p + 0x38) + 0x20c) = 0;
		*(int*) (p + 0x38) = 0;
	}
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00418d70 */
/* ADDRESS: GOLDDETL 0x00416ab0 */
void d3snd_StopSourceVoice(char* p)
{
	if (*(char**) (p + 0x34) != 0) {
		sb_StopVoice(*(char**) (p + 0x34), 0);
		*(int*) (*(char**) (p + 0x34) + 0x14) |= 8;
		d3snd_SetVoiceFlag0x10(*(char**) (p + 0x34), 0);
		*(char**) (p + 0x34) = 0;
	}
	if (*(char**) (p + 0x38) != 0) {
		*(int*) (*(char**) (p + 0x38) + 0x210) = 0;
		*(char**) (p + 0x38) = 0;
	}
}

#endif
/* ADDRESS: GOLDDETL 0x00416b00 */
/* ADDRESS: GOLDDE 0x00417800 */
SOUND_SOURCE* d3snd_FindFreeSource(void)
{
	int source_index = 0;
	SOUND_SOURCE* free_source = 0;
	SOUND_SOURCE* sound_source_table;
	int sound_source_count;

	sound_source_table = (tp_SoundSources);
	if (sound_source_table != 0) {
		sound_source_count = d3snd_SourceCount;
		for (; source_index < sound_source_count; source_index++) {
			if (sound_source_table[source_index].objekt == 0) {
				free_source = &sound_source_table[source_index];
				break;
			}
		}
	}
	return free_source;
}

/* ADDRESS: GOLD 0x00417840 */
/* Updates the positional sound sources: silences the ones outside the
 * current room, pans the others and releases finished voices. */
/* ADDRESS: GOLDDETL 0x00416b40 */
/* ADDRESS: GOLDDE 0x00417840 */
void d3snd_UpdateSoundSources(void)
{
	int i;

	if (tp_SoundSources == 0) {
		return;
	}
	for (i = 0; i < d3snd_SourceCount; i++) {
		if (tp_SoundSources[i].objekt == 0) {
			continue;
		}
		if (*(char**) (tp_SoundSources[i].objekt + d3snd_OBJEKT_SCENE_OFFSET) != ((char*) d3_ActiveScene)) {
			if (tp_SoundSources[i].voice == 0) {
				continue;
			}
			sb_StopVoice(tp_SoundSources[i].voice, 0);
			*(unsigned int*) (tp_SoundSources[i].voice + 0x14) |= 8;
			if (tp_SoundSources[i].keepVoice == 0) {
				d3snd_SetVoiceFlag0x10((int*) tp_SoundSources[i].voice, 0);
				tp_SoundSources[i].voice = 0;
			}
			continue;
		}
		d3_UpdateSoundSourceVolume(&tp_SoundSources[i]);
		d3_UpdateSoundSourcePan(&tp_SoundSources[i]);
		if (tp_SoundSources[i].voice == 0 || sb_CheckVoicePlaying(tp_SoundSources[i].voice) != 0) {
			continue;
		}
		tp_SoundSources[i].idleCounter++;
		if (tp_SoundSources[i].idleCounter > 500 && tp_SoundSources[i].keepVoice == 0) {
			if (tp_SoundSources[i].playbackControl != 0) {
				d3snd_StopSourceVoice(&tp_SoundSources[i]);
			}
			else {
				d3snd_SetVoiceFlag0x10((int*) tp_SoundSources[i].voice, 0);
				*(unsigned int*) (tp_SoundSources[i].voice + 0x14) |= 8;
				tp_SoundSources[i].voice = 0;
			}
		}
	}
}

/* ADDRESS: GOLD 0x00417990 */
/* ADDRESS: GOLDDETL 0x00416c90 */
/* ADDRESS: GOLDDE 0x00417990 */
void d3snd_StopAllObjectSounds(void)
{
	int i;
	char* source;

	for (i = 0; i < d3snd_SourceCount; i++) {
		source = ((char*) tp_SoundSources) + i * 0x54;
		if (*(int*) (source + 0x38) != 0) {
			d3snd_StopSourceVoice(source);
		}
	}
}

/* ADDRESS: GOLD 0x004179d0 */
/* ADDRESS: GOLDTL 0x00418f90 */
/* ADDRESS: GOLDDETL 0x00416cd0 */
/* ADDRESS: GOLDDE 0x004179d0 */
void d3snd_StopSourceVoiceSafe(char* p)
{
	if (p != 0) {
		d3snd_StopSourceVoice(p);
	}
}

/* Pans a sound source by the angle between the camera's forward axis and
 * the direction to the emitting object. */
/* ADDRESS: GOLDTL 0x00418fb0 */
/* ADDRESS: GOLDDETL 0x00416cf0 */
/* ADDRESS: GOLDDE 0x004179f0 */
void d3_UpdateSoundSourcePan(char* src)
{
	float pos[4];
	float fwd[4];
	float dir[4];
	float m[16];

	if (src == 0 || *(char**) (src + 0x38) == 0 || *(void**) (src + 0x34) == 0) {
		return;
	}
#if defined(REBREW_GOLD)
	d3_TransposeMatrix4x4((int*) ((d3_ActiveCamera) + 0x18c), (int*) m);
#else
	D3DXMatrixTranspose(m, (float*) ((d3_ActiveCamera) + 0x18c));
#endif
	fwd[0] = d3_UnitAxisVectors[0] * m[0] + d3_UnitAxisVectors[1] * m[4] + d3_UnitAxisVectors[2] * m[8];
	fwd[1] = d3_UnitAxisVectors[0] * m[1] + d3_UnitAxisVectors[1] * m[5] + d3_UnitAxisVectors[2] * m[9];
	fwd[2] = d3_UnitAxisVectors[0] * m[2] + d3_UnitAxisVectors[1] * m[6] + d3_UnitAxisVectors[2] * m[10];
	d3_TransformPoint(*(char**) (src + 0x38), *(char**) (src + 0x38) + 0x4c, pos);
	dir[0] = pos[0] - *(float*) ((d3_ActiveCamera) + 0x4c);
	dir[1] = pos[1] - *(float*) ((d3_ActiveCamera) + 0x50);
	dir[2] = pos[2] - *(float*) ((d3_ActiveCamera) + 0x54);
	sb_SetVoicePan(*(void**) (src + 0x34), (sin(d3_SignedPlanarAngle(dir, fwd)) * 63.5 + 63.0));
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define sb_PrepareVoice ((char* (*)(int, char*) ) sb_PrepareVoice)
#endif
/* ADDRESS: GOLDDETL 0x00416e10 */
/* ADDRESS: GOLDDE 0x00417b10 */
void d3_UpdateSoundSourceVolume(SOUND_SOURCE* source)
{
	float position[4];
	float x, y, z;
	float distance;
	float remaining;
	int linearVolume, curvedVolume, volume;

	if (source == 0 || source->objekt == 0) {
		return;
	}
	d3_TransformPoint(source->objekt, source->objekt + 0x4c, position);
	x = position[0] - *(float*) (d3_ActiveCamera + 0x4c);
	y = position[1] - *(float*) (d3_ActiveCamera + 0x50);
	z = position[2] - *(float*) (d3_ActiveCamera + 0x54);
	distance = sqrt(z * z + y * y + x * x);
	distance = (distance * 0.025400050800101603);
	remaining = source->range - distance;
	if (remaining > 0.0f) {
		linearVolume = (remaining / source->range * source->volume);
		curvedVolume = (source->volume - distance * distance * source->volume / (source->range * source->range));
		volume = (((linearVolume > 0 ? linearVolume : 0) + curvedVolume) * 0.5f);
	}
	else {
		volume = 0;
	}
	if (volume > 5) {
		if (source->voice != 0) {
			sb_SetVoiceVolume(source->voice, volume);
			if (sb_CheckVoicePlaying(source->voice) == 0 && source->playbackControl == 0) {
				source->idleCounter = 0;
				if (source->replay != 0) {
					*(int*) (source->voice + 0x14) &= ~8;
				}
				else {
					d3snd_PlaySource((char*) source, 0, 0, 0);
				}
			}
		}
		else {
			source->voice = sb_PrepareVoice(0, (char*) source);
			if (source->voice != 0) {
				d3snd_SetVoiceFlag0x10((int*) source->voice, 1);
				*(int*) (source->voice + 0xc) = source->playbackControl;
				*(int*) (source->voice + 0x18) = source->replay;
				sb_SetVoiceVolume(source->voice, volume);
				sb_SetVoiceLoopCount((int*) source->voice, source->playbackControl);
				d3snd_PlaySource((char*) source, 0, source->playbackControl, source->replay);
			}
		}
	}
	else if (source->voice != 0) {
		sb_SetVoiceVolume(source->voice, volume);
		sb_StopVoice(source->voice, 0);
		if (source->keepVoice == 0) {
			d3snd_SetVoiceFlag0x10((int*) source->voice, 0);
			source->voice = 0;
		}
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef sb_PrepareVoice
#endif

/* ADDRESS: GOLDDETL 0x00416ff0 */
/* ADDRESS: GOLDDE 0x00417cf0 */
void d3snd_PlaySource(char* source, int fade_in, int loop_count, int repeat_interval)
{
	char diagnostic_text[0x100];
	SOUND_SOURCE* sound_source = (SOUND_SOURCE*) source;

	if (source == 0 || sound_source->voice == 0) {
		return;
	}
	if (((SOUND_VOICE*) sound_source->voice)->sample == 0) {
		sprintf(diagnostic_text, "Entry-Handle missing for %s", source);
		sprintf(diagnostic_text, "3dSound-Handle is attached to %s", sound_source->objekt);
		return;
	}
	((SOUND_VOICE*) sound_source->voice)->loop_count = loop_count;
	sound_source->playbackControl = loop_count;
	sb_SetVoiceLoopCount((int*) sound_source->voice, loop_count);
	sound_source->replay = repeat_interval;
	if (sound_source->keepVoice == 0) {
		sb_StartVoice(sound_source->voice, fade_in, repeat_interval);
		sound_source->idleCounter = 0;
		return;
	}
	sb_ResumeOrStartVoice((int*) sound_source->voice);
	sound_source->idleCounter = 0;
}

/* ADDRESS: GOLDDETL 0x004170b0 */
/* ADDRESS: GOLDDE 0x00417db0 */
void d3snd_StopObjectVoice(char* sound_obj)
{
	void* voice;

	if (sound_obj == 0) {
		return;
	}
	voice = *(void**) (sound_obj + 0x34);
	if (voice == 0) {
		return;
	}
	((void (*)(void*)) sb_StopVoice)(voice);
}

/* Stores a sound-object control value, resetting the object for a nonzero value. */
/* ADDRESS: GOLDDETL 0x004170d0 */
/* ADDRESS: GOLDDE 0x00417dd0 */
void SetSoundControlValue(int stream, unsigned int value)
{
	if (value != 0) {
		d3snd_PlaySource((char*) stream, 0, 0, 0);
	}
	*(unsigned int*) (stream + 0x50) = value;
}

/* ADDRESS: GOLDTL 0x004193c0 */
/* ADDRESS: GOLDDETL 0x00417100 */
/* ADDRESS: GOLD 0x00417e00 */
/* ADDRESS: GOLDDE 0x00417e00 */
void d3snd_SetSourceVolume(char* p, int v)
{
	*(int*) (p + 0x40) = v;
}

/* ADDRESS: GOLDDETL 0x00417110 */
/* ADDRESS: GOLDDE 0x00417e10 */
void* d3snd_GetObjectVoiceStatus(char* sound_obj)
{
	void* voice;

	if (sound_obj == 0) {
		return 0;
	}
	voice = *(void**) (sound_obj + 0x34);
	if (voice == 0) {
		return 0;
	}
	return sb_CheckVoicePlaying(voice);
}

/* ADDRESS: GOLDDETL 0x00417130 */
/* ADDRESS: GOLDDE 0x00417e30 */
int d3snd_PlayObjectSound(char* voice, void* object, int volume, float range)
{
	SOUND_SOURCE req;

	if (voice == 0 || object == 0) {
		return 0;
	}
	req.objekt = object;
	req.playbackControl = 1;
	req.voice = voice;
	*(int*) (voice + 0xc) = 1;
	*(int*) (voice + 0x14) = 0;
	req.volume = volume;
	req.range = range * 0.025400050800101603;
	d3_UpdateSoundSourcePan(&req);
	d3_UpdateSoundSourceVolume(&req);
	if (*(int*) (voice + 0x24) == 0) {
		return 0;
	}
	sb_StartVoice(voice, 0, 0);
	return 1;
}

/* ADDRESS: GOLD 0x00417ec0 */
/* ADDRESS: GOLDTL 0x00419480 */
/* ADDRESS: GOLDDETL 0x004171c0 */
/* ADDRESS: GOLDDE 0x00417ec0 */
int d3sndw_Init(unsigned short n)
{
	int cnt;
	int len;
	int len2;
	float a;
	float step;
	int size;
	unsigned short i;

	if (n > 4) {
		d3sndw_SlotCount = n;
		cnt = n;
		size = n * 4;
		d3snd_ProbeSinTable = m_alloc(size, "d3sndw_Init");
		if (d3snd_ProbeSinTable != 0) {
			d3sndw_SlotWaterIds = m_alloc(size, "d3sndw_Init");
			if (d3sndw_SlotWaterIds != 0) {
				len = size;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (d3sndw_SlotWaterIds);
					int fill_len_ = (int) (len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
				 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
				 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no MSVC 6 memset spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, d3sndw_SlotWaterIds ; edi = destination
					mov ebx, len                 ; ebx = byte count
					xor eax, eax                 ; fill value 0
					lea ecx, [edi+edi*2]         ; ecx = 3 * destination
					and ecx, 3                   ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx                 ; bytes left after the head
					jle short L1                 ; too short for the aligned path: do it all bytewise
					rep stosb                    ; fill one byte at a time
					mov ecx, ebx                 ; ecx = bytes after the head
					and ebx, 3                   ; ebx = tail bytes
					shr ecx, 2                   ; ecx = whole dwords
					rep stosd                    ; fill four bytes at a time
				L1:
					add ecx, ebx                 ; ecx = remaining bytes
					rep stosb                    ; fill one byte at a time
				}
				/* clang-format on */
#endif
				d3sndw_SlotStates = m_alloc(size, "d3sndw_Init");
				if (d3sndw_SlotStates != 0) {
					a = 0;
					step = 6.2831855f / (float) cnt;
					len2 = size;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (d3sndw_SlotStates);
						int fill_len_ = (int) (len2);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, d3sndw_SlotStates ; edi = destination
						mov ebx, len2              ; ebx = byte count
						xor eax, eax               ; fill value 0
						lea ecx, [edi+edi*2]       ; ecx = 3 * destination
						and ecx, 3                 ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx               ; bytes left after the head
						jle short L2               ; too short for the aligned path: do it all bytewise
						rep stosb                  ; fill one byte at a time
						mov ecx, ebx               ; ecx = bytes after the head
						and ebx, 3                 ; ebx = tail bytes
						shr ecx, 2                 ; ecx = whole dwords
						rep stosd                  ; fill four bytes at a time
					L2:
						add ecx, ebx               ; ecx = remaining bytes
						rep stosb                  ; fill one byte at a time
					}
					/* clang-format on */
#endif
					for (i = 0; i < n; i++) {
						d3snd_ProbeSinTable[i] = sin(a);
						a += step;
					}
					return 1;
				}
				m_FreeTracked(d3sndw_SlotWaterIds);
				d3sndw_SlotWaterIds = 0;
				m_FreeTracked(d3snd_ProbeSinTable);
				d3sndw_SlotWaterIds = 0;
				d3snd_ProbeSinTable = 0;
				return 0;
			}
			m_FreeTracked(d3snd_ProbeSinTable);
			d3snd_ProbeSinTable = 0;
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x00418030 */
/* ADDRESS: GOLDTL 0x004195f0 */
/* ADDRESS: GOLDDETL 0x00417330 */
/* ADDRESS: GOLDDE 0x00418030 */
void d3sndw_Shutdown(void)
{
	if (d3snd_ProbeSinTable != 0) {
		m_FreeTracked(d3snd_ProbeSinTable);
		d3snd_ProbeSinTable = 0;
		m_FreeTracked(d3sndw_SlotWaterIds);
		d3sndw_SlotWaterIds = 0;
		m_FreeTracked(d3sndw_SlotStates);
		d3sndw_SlotStates = 0;
		d3sndw_SlotWaterIds = 0;
		d3snd_ProbeSinTable = 0;
	}
}

static const float flt_0_0005 = 0.0005f;

static const float flt_63_0 = 63.0f;

#if defined(REBREW_GOLD)
/* Gold native loads4183d0 onward and cell lookups418586/4187a5. */
static const float flt_1 = 1.0f;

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
			voice = (int*) sb_PrepareVoice(0, d3snd_AmbientSampleNames[sampleIndex]);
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
		if (strcmp((char*) D3_AMBIENT_SLOT_A, d3snd_AmbientSampleNames[sampleIndex]) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
		}
		break;
	case -1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
			if (d3snd_AmbientVoiceSlotA != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0);
			}
			voice = (int*) sb_PrepareVoice(0, d3snd_AmbientSampleNames[sampleIndex]);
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
		sample_name = d3snd_AmbientSampleNames[sampleIndex];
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
			voice = (int*) sb_PrepareVoice(0, d3snd_AmbientSampleNames[sampleIndex]);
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
		if (strcmp((char*) D3_AMBIENT_SLOT_B, d3snd_AmbientSampleNames[sampleIndex]) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	}
	return selected_slot_address;
}

#if !defined(REBREW_GOLD)
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

#endif
#if defined(REBREW_GOLD)
#define D3DXMatrixTranspose(dst, src) d3_TransposeMatrix4x4((int*) (src), (int*) (dst))
#endif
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

	if (((int*) d3_CurrentFloor) == 0 || d3snd_ProbeSinTable == 0 || d3_ActiveCamera == 0 ||
		d3snd_AmbientEnabled == 0) {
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
	if (!d3_GetFloorHeight(((int*) d3_CurrentFloor), center, 1, &raw_x, &raw_y, &height)) {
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
		run = d3_GetFloorWaterType(((int*) d3_CurrentFloor), raw_x, raw_y);
		if (run < 0) {
			goto fill_one;
		}
		id = (*(Cell_419990**) ((char*) ((int*) d3_CurrentFloor) + D3_AMBIENT_TERRAIN_CELLS_OFFSET))[run].type;
		if (id <= 3 && id != 0) {
			entries[0].id = id;
			entries[0].volume =
				(((float) (unsigned int) d3snd_AmbientVolumes[id] -
				  ((float) (unsigned int) d3snd_AmbientVolumes[id] * 0.0f) /
					  (d3snd_AmbientRanges[id] * d3snd_AmbientRanges[id])) *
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
		for (steps = 1; (float) steps < d3snd_AmbientRanges[1] && count < 2; steps++) {
			pos[0] = dir[0] * radius + center[0];
			pos[1] = dir[1] * radius + center[1];
			pos[2] = dir[2] * radius + center[2];
			for (slot = 0; slot < SLOT_COUNT; slot++) {
				if (((int*) d3sndw_SlotStates)[slot] != 0) {
					if (d3_GetFloorHeight(((int*) d3_CurrentFloor), pos, 0, &cell_x, &cell_y, &height)) {
						run = d3_GetFloorWaterType(((int*) d3_CurrentFloor), cell_x, cell_y);
						if (run >= 0) {
							((int*) d3sndw_SlotWaterIds)[slot] =
								(*(Cell_419990**) ((char*) ((int*) d3_CurrentFloor) +
												   D3_AMBIENT_TERRAIN_CELLS_OFFSET))[run]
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
					!((float) steps <= d3snd_AmbientRanges[((int*) d3sndw_SlotWaterIds)[slot]])) {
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
						(((float) (unsigned int) d3snd_AmbientVolumes[id] -
						  (float) ((unsigned int) d3snd_AmbientVolumes[id] * steps * steps) /
							  (d3snd_AmbientRanges[id] * d3snd_AmbientRanges[id])) *
						 (2000 - hint) / 2000.0f);
					entries[count].pan = ((sum / volume + d3snd_PanCenter) * flt_63_0);
					count++;
				}
				else {
					elapsed = (((unsigned int) gm_GameTicks) + ((unsigned int) gm_GameTicks) * 2) * 4 +
							  ((unsigned int) gm_GameTicks);
					elapsed -= d3snd_AmbientLastUpdateTick;
					if (elapsed > 60000 && elapsed < 120000) {
						sb_PlayVoice(
							0,
							d3snd_AmbientSampleNames[id],
							1,
							(int) ((sum / volume + d3snd_PanCenter) * flt_63_0),
							(int) (((float) (unsigned int) d3snd_AmbientVolumes[id] -
									(float) ((unsigned int) d3snd_AmbientVolumes[id] * steps * steps) /
										(d3snd_AmbientRanges[id] * d3snd_AmbientRanges[id])) *
								   (2000 - hint) / 2000.0f),
							0,
							0
						);
						d3snd_AmbientLastUpdateTick =
							(((unsigned int) gm_GameTicks) + ((unsigned int) gm_GameTicks) * 2) * 4 +
							((unsigned int) gm_GameTicks);
					}
					else if (elapsed > 120000) {
						d3snd_AmbientLastUpdateTick =
							(((unsigned int) gm_GameTicks) + ((unsigned int) gm_GameTicks) * 2) * 4 +
							((unsigned int) gm_GameTicks);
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
#if defined(REBREW_GOLD)
#undef D3DXMatrixTranspose
#endif
