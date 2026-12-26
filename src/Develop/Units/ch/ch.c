/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include <stdio.h>
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_camera.h"
#include <stdarg.h>
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/d3/d3_building_anim_slot.h"
#include "Develop/Units/d3/d3sm_map_record.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_gold_scene_visit.h"
#include "Develop/Units/d3/d3_object_anim.h"
#include "Develop/DieGildeAddOn/game/ch_walk_path.h"
/* clang-format on */

char ch_AnimationPath[256] = "x:\\gfx\\engine\\animations\\character";
unsigned int ch_ReservedTime = 0xffffffff;
unsigned int ch_LastUpdateTime = 0xffffffff;
unsigned int ch_ReservedFlag = 1;
unsigned char ch_DefaultMirrorFlag = 1;
char ch_StepSampleName[96] = "normal_s";
float ch_GameWalkSpeedScale = 1.0f;
int ch_RenderSceneId = -1;
int ch_RenderSectorId = -1;
int ch_RenderNodeId = -1;
int ch_AttachFrameValue = 2;
int ch_SkipUpdateFlag = 1;
int ch_DirtyGridMinX = 256;
int ch_DirtyGridMinY = 256;

/* --- ch_UpdateFades.c --- */

typedef struct {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Bits8_4027b0;
/* SIZE 0x1 */

typedef struct {
	unsigned char id;
	unsigned char b;
	Bits8_4027b0 f;
	unsigned char d;
} Key4_4027b0;
/* SIZE 0x4 */

typedef struct {
	char* obj;
	char fade_in;
	char pad5[3];
	int start;
} Fade_4027b0;
/* SIZE 0xc */

void d3_ChangeObjectTransparency(char* node, char* m, Key4_4027b0 k);
void ch_SetVisible(char* obj, int shown);

/* Steps every running fade: writes the alpha key and ends the fade at 0 or 255. */
/* ADDRESS: GOLDTL 0x004027b0 */
/* ADDRESS: GOLDDETL 0x00402120 */
/* ADDRESS: GOLDDE 0x004022e0 */
void ch_UpdateFades(void)
{
	char* obj;
	float t;
	float a;
	Key4_4027b0 k;
	int i;

	for (i = 0; i < 16; i++) {
		obj = ((Fade_4027b0*) ch_FadeSlots)[i].obj;
		if (obj != 0) {
			t = ((float) ch_UpdateTime - ((Fade_4027b0*) ch_FadeSlots)[i].start) * 0.02f;
			if (!((Fade_4027b0*) ch_FadeSlots)[i].fade_in) {
				t = 1.0f - t;
			}
			if (!(t > 0.0f)) {
				t = 0.0f;
			}
			else if (!(t < 1.0f)) {
				t = 1.0f;
			}
			a = t * 255.0f;
			memset(&k, 0, sizeof(k));
			k.f.b0 = 0;
			k.id = a;
			if (a != 255.0f && a != 0.0f) {
				d3_ChangeObjectTransparency(*(char**) (obj + 0x34), *(char**) (*(char**) (obj + 0x34) + 0x1cc), k);
				if (*(char***) (obj + 0x124) != 0) {
					d3_ChangeObjectTransparency(
						**(char***) (obj + 0x124),
						*(char**) (*(char**) (obj + 0x34) + 0x1cc),
						k
					);
				}
			}
			if (a == 0.0f || a == 255.0f) {
				*(short*) (obj + 0x8c) &= ~0x40;
				k.id = 0xff;
				d3_ChangeObjectTransparency(*(char**) (obj + 0x34), *(char**) (*(char**) (obj + 0x34) + 0x1cc), k);
				if (*(char***) (obj + 0x124) != 0) {
					d3_ChangeObjectTransparency(
						**(char***) (obj + 0x124),
						*(char**) (**(char***) (obj + 0x124) + 0x1cc),
						k
					);
				}
				if (a == 0.0f) {
					ch_SetVisible(obj, 0);
				}
				else if (a == 255.0f) {
					ch_SetVisible(obj, 1);
				}
				((Fade_4027b0*) ch_FadeSlots)[i].obj = 0;
			}
		}
	}
}

/* --- ch_StartFade.c --- */
#if !defined(REBREW_GOLD)
/* SIZE 0xc */
typedef struct {
	char* e;
	char b;
	int c;
} E402950;

/* SIZE 0x4 */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char f0 : 1;
	unsigned char f1 : 7;
	unsigned char x;
} V402950;

void ch_SetVisible(char* e, int on);

void ch_StartFade(char* e, char b)
{
	int i;
	V402950 v;
	char* o;

	for (i = 0; i < 16; i++) {
		if (((E402950*) ch_FadeSlots)[i].e == 0) {
			break;
		}
	}
	if (i >= 16) {
		return;
	}
	((E402950*) ch_FadeSlots)[i].e = e;
	((E402950*) ch_FadeSlots)[i].b = b;
	((E402950*) ch_FadeSlots)[i].c = ch_UpdateTime - 1;
	ch_SetVisible(e, 1);
	*(int*) &v = 0;
	v.r = 0xff;
	v.f0 = 0;
	o = *(char**) (e + 0x34);
	d3_ChangeObjectTransparency(o, (char*) *(int*) (o + 0x1cc), *(Key4_4027b0*) &v);
	if (*(char***) (e + 0x124) != 0) {
		o = **(char***) (e + 0x124);
		d3_ChangeObjectTransparency(o, (char*) *(int*) (o + 0x1cc), *(Key4_4027b0*) &v);
	}
	*(short*) (e + 0x8c) |= 0x40;
}
#endif

/* --- ch_SetVisible.c --- */

char d3_SetSubtreeVisible(void* model, int visible);
char d3_SetObjectVisible(void* model, int visible);
void d3_UpdateObjectLighting(char* model);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00402480 */
/* ADDRESS: GOLDDE 0x00402480 */
void ch_SetVisible(char* character, int visible)
{
	if (character == 0 || *(int*) (character + 0x34) == 0) {
		ReportMessage("ch_SetVisible(): invalid character");
		return;
	}
	d3_SetSubtreeVisible(*(void**) (character + 0x34), visible);
	if (*(char**) (character + 0x64) != 0) {
		d3_SetObjectVisible(*(char**) (character + 0x64), visible);
	}
	if (visible != 0) {
		d3_UpdateObjectLighting((char*) *(int*) (character + 0x34));
	}
	if (*(int**) (character + 0x124) != 0) {
		d3_SetSubtreeVisible((void*) **(int**) (character + 0x124), visible);
		if (visible != 0) {
			d3_UpdateObjectLighting((char*) **(int**) (character + 0x124));
		}
	}
	if (*(char**) (character + 0x22c) != 0) {
		d3_SetObjectVisible(*(char**) (character + 0x22c), visible);
	}
	if (visible != 0) {
		*(unsigned short*) (character + 0x8c) &= 0xffdf;
	}
	else {
		*(unsigned short*) (character + 0x8c) |= 0x20;
	}
	ch_Updatelowpoly(character);
}
#else
/* ADDRESS: GOLDTL 0x00402a00 */
/* ADDRESS: GOLDDETL 0x004022c0 */
void ch_SetVisible(char* e, int on)
{
	if (e != 0 && *(void**) (e + 0x34) != 0) {
		d3_SetSubtreeVisible(*(void**) (e + 0x34), on);
		if (*(void**) (e + 0x64) != 0) {
			d3_SetObjectVisible(*(void**) (e + 0x64), on);
		}
		if (*(void***) (e + 0x124) != 0) {
			d3_SetSubtreeVisible(**(void***) (e + 0x124), on);
		}
		if (*(void**) (e + 0x22c) != 0) {
			d3_SetObjectVisible(*(void**) (e + 0x22c), on);
		}
		if (on) {
			*(short*) (e + 0x8c) &= ~0x20;
		}
		else {
			*(short*) (e + 0x8c) |= 0x20;
		}
		ch_Updatelowpoly(e);
		return;
	}
	ReportMessage("ch_SetVisible(): invalid character");
}
#endif

/* --- ch_EnsureCharacterMeshes.c --- */
#if defined(REBREW_GOLD)
void d3_InflateObject(char* object);

/* ADDRESS: GOLD 0x00402540 */
/* ADDRESS: GOLDDE 0x00402540 */
void ch_EnsureCharacterMeshes(char* character)
{
	char* object;

	object = *(char**) (character + 0x34);
	if (*(int*) (object + 0x1cc) == 0) {
		d3_InflateObject(object);
	}
	object = *(char**) (character + 0x64);
	if (object != 0 && *(int*) (object + 0x1cc) == 0) {
		d3_InflateObject(object);
	}
	if (*(char***) (character + 0x124) != 0) {
		object = **(char***) (character + 0x124);
		if (object != 0 && *(int*) (object + 0x1cc) == 0) {
			d3_InflateObject(object);
		}
	}
	object = *(char**) (character + 0x22c);
	if (object != 0 && *(int*) (object + 0x1cc) == 0) {
		d3_InflateObject(object);
	}
}
#elif !defined(REBREW_GOLDDETL)
/* Prevent MSVC 6 from eliminating calls to this empty stub in later callers. */
#pragma optimize("g", off)
#ifdef NOASM
void ch_EnsureCharacterMeshes(char* character)
{
}
#else
/* ADDRESS: GOLDTL 0x00402aa0 */
__declspec(naked) void ch_EnsureCharacterMeshes(char* character)
{
	__asm ret
}
#endif
#pragma optimize("", on)
#endif

/* --- ch_SetPosition.c --- */
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif
void d3_SetNodePosition(void* obj, void* pos);
#ifdef REBREW_GOLD
#endif

int d3_GetContextIndex(void* obj);
char* ch_CreateQueuedAction(char*, void (*)(), unsigned char, int, ...);
void evt_LogScriptError(char*, int, const char*);

void d3_SetObjectRotation(void* obj, void* rot);
void d3_GetFloorHeight(char*, float*, int, int*, int*, float*);

D3_OBJECT* d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void d3_InvalidateSubTreeFlags(char*, int);
void ch_PreloadCharacterMotions(char*, int, ...);

#ifdef REBREW_GOLD
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDETL 0x00402360 */
/* ADDRESS: GOLDDE 0x004025c0 */
void ch_SetPosition(char* obj, float* pos, int flag)
{
	d3_SetNodePosition(*(char**) (obj + 0x34), (int*) pos);
#ifdef REBREW_GOLD
	if (flag != 0) {
		d3_UpdateObjectLighting(*(char**) (obj + 0x34));
	}
#endif
	ch_PlaceOnGround(obj, 0);
	if (*(int*) (obj + 0x124) != 0) {
		ch_UpdateAttachedModelPosition(obj, 0);
#ifdef REBREW_GOLD
		if (flag != 0) {
			d3_UpdateObjectLighting(**(char***) (obj + 0x124));
		}
#endif
	}
	if (*(int*) (obj + 0x22c) != 0) {
		ch_Updatelowpoly(obj);
	}
}

/* --- ch_SetToDummy.c --- */

extern float d3_UnitAxisVectors[3];
void d3_TransformPoint(char* src, char* pos, float* out);
void d3_TransformDirection(char* src, float* v, float* out);

/* ADDRESS: GOLDDETL 0x004023b0 */
/* ADDRESS: GOLDDE 0x00402640 */
void ch_SetToDummy(char* obj, char* src)
{
	float v[3];
	float b[3];
	float a[4];

	if (obj != 0) {
		d3_TransformPoint(src, src + 0x4c, a);
		v[0] = 0.0f;
		v[1] = 0.0f;
		v[2] = 0.0f;
		d3_TransformDirection(src, d3_UnitAxisVectors, b);
		v[1] = d3_SignedPlanarAngle(d3_UnitAxisVectors, b);
		d3_SetObjectRotation(*(char**) (obj + 0x34), v);
		ch_SetPosition(obj, a, 1);
	}
}

/* --- ch_CountOccupiedQueueSlots.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00402b80 */
int ch_CountOccupiedQueueSlots(void)
{
	CH_QUEUE_SLOT* base;
	int count;
	int i;

	base = (CH_QUEUE_SLOT*) ch_ActionQueuePool;
	count = 0;
	for (i = 0; i < 2000; i++) {
		if ((base++)->belegt != 0) {
			count++;
		}
	}
	return count;
}
#endif

/* --- ch_CountCharacters.c --- */
extern char d3_Universes[];
#ifdef REBREW_GOLD
#define UNIVERSE_SIZE 0x3e0
#else
#define UNIVERSE_SIZE 0x3dc
#endif

/* ADDRESS: GOLDTL 0x00402ba0 */
/* ADDRESS: GOLDDETL 0x00402430 */
/* ADDRESS: GOLD 0x004026c0 */
/* ADDRESS: GOLDDE 0x004026c0 */
int ch_CountCharacters(int contextIndexArg, int includeTypeOne)
{
	int count;
	void** p;
	void* e;

	count = 0;
	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0) {
			if (contextIndexArg == -1 ||
				*(int*) ((char*) e + 0x88) == (int) (d3_Universes + contextIndexArg * UNIVERSE_SIZE)) {
				if (includeTypeOne != 0 || *(int*) (*(int*) ((char*) e + 0x34) + 0x218) != 1) {
					count++;
				}
			}
		}
		p++;
	} while ((int) p < ((int) &ch_CharacterSlots + 0xc00));
	return count;
}

/* --- ch_CountCharactersNear.c --- */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00402720 */
/* ADDRESS: GOLDDE 0x00402720 */
int ch_CountCharactersNear(int universe_index, int include_stationary, float* position, float tolerance)
{
	int count;
	void** p;
	void* e;

	count = 0;
	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0) {
			if (universe_index == -1 || *(int*) ((char*) e + 0x88) == (int) (d3_Universes + universe_index * 0x3e0)) {
				if (include_stationary != 0 || *(int*) (*(int*) ((char*) e + 0x34) + 0x218) != 1) {
					if (CompareVector3WithinTolerance(
							(float*) (*(char**) ((char*) e + 0x34) + 0x4c),
							position,
							tolerance
						) != 0) {
						count++;
					}
				}
			}
		}
		p++;
	} while ((int) p < ((int) ch_CharacterSlots + 0xc00));
	return count;
}
#else
/* ADDRESS: GOLDTL 0x00402c00 */
/* ADDRESS: GOLDDETL 0x00402490 */
int ch_CountCharactersNear(int universe_index, int include_stationary, float* position, float tolerance)
{
	int count;
	void** cursor;
	void* obj;

	count = 0;
	cursor = ch_CharacterSlots;
	do {
		obj = *cursor;
		if (obj != 0) {
			if (universe_index == -1 || *(int*) ((char*) obj + 0x88) == (int) (d3_Universes + universe_index * 0x3dc)) {
				if (include_stationary != 0 || *(int*) (*(int*) ((char*) obj + 0x34) + 0x218) != 1) {
					if (CompareVector3WithinTolerance(
							(float*) (*(char**) ((char*) obj + 0x34) + 0x4c),
							position,
							tolerance
						) != 0) {
						count++;
					}
				}
			}
		}
		cursor++;
	} while ((int) cursor < ((int) &ch_CharacterSlots + 0xc00));
	return count;
}
#endif

/* --- ch_CountActiveCharacters.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00402c90 */
int ch_CountActiveCharacters(int context, int includeHidden)
{
	int count;
	void** p;
	void* e;

	count = 0;
	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0 && *(int*) ((char*) e + 0x124) != 0) {
			if (context == -1 || context == d3_CurrentContextIndex) {
				if (includeHidden != 0 || *(int*) (*(int*) ((char*) e + 0x34) + 0x218) != 1 ||
					*(int*) ((char*) e + 0x128) != 0) {
					count++;
				}
			}
		}
		p++;
	} while ((int) p < ((int) ch_CharacterSlots + 0xc00));
	return count;
}
#endif

/* --- ch_ApplyCharacterSeparation.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00402d00 */
void ch_ApplyCharacterSeparation(char* character)
{
	int i = 0;
	float t;
	float weight;
	float dx;
	float dz;
	float dist;
	int col;
	int row;
	float out;
	float direction[4];
	float k;
	float pt[4];
	int list[16];
	float limit = 50.0f;
	char* e;
	char* s;
	int type;
	int j;

	if ((*(unsigned short*) (character + 0x8c) & 8) != 0 || (*(unsigned short*) (character + 0x8c) & 0x10) != 0) {
		return;
	}
	if (*(int*) (character + 0x124) != 0) {
		return;
	}
	if (*(char**) (character + 0x128) != 0 && *(*(char**) (character + 0x128) + 9) == '-') {
		return;
	}
	if (*(char**) (character + 0x128) != 0 && *(*(char**) (character + 0x128) + 9) == '-') {
		limit = 100.0f;
	}
	for (j = 0; j < 0x300; j++) {
		if (i >= 0xf) {
			break;
		}
		e = ((char**) ch_CharacterSlots)[j];
		if (e != 0 && character != e && *(int*) (character + 0x2c) == *(int*) (e + 0x2c) &&
			*(int*) (character + 0x30) == *(int*) (e + 0x30) && (*(unsigned short*) (character + 0x8c) & 8) == 0 &&
			(*(unsigned short*) (character + 0x8c) & 0x10) == 0 && *(int*) (character + 0x124) == 0) {
			s = *(char**) (e + 0x34);
			if (*(int*) (s + 0x218) == 1) {
				if (*(char**) (e + 0x22c) == 0) {
					continue;
				}
				if (*(int*) (*(char**) (e + 0x22c) + 0x218) == 1) {
					continue;
				}
			}
			if (CompareVector3WithinTolerance(
					(float*) (*(char**) (character + 0x34) + 0x4c),
					(float*) (s + 0x4c),
					limit
				) != 0) {
				list[i] = (int) ((char**) ch_CharacterSlots)[j];
				i++;
			}
		}
	}
	list[i] = 0;
	for (i = 0; list[i] != 0; i++) {
		if (i >= 0xf) {
			break;
		}
		e = (char*) list[i];
		s = *(char**) (character + 0x34);
		direction[0] = *(float*) (*(char**) (e + 0x34) + 0x4c) - *(float*) (s + 0x4c);
		direction[1] = *(float*) (*(char**) (e + 0x34) + 0x50) - *(float*) (s + 0x50);
		direction[2] = *(float*) (*(char**) (e + 0x34) + 0x54) - *(float*) (s + 0x54);
		dist = sqrt(direction[2] * direction[2] + direction[1] * direction[1] + direction[0] * direction[0]);
		if (dist == flt_0_0) {
			direction[0] = (rand() % 2 - 1);
			direction[1] = (rand() % 2 - 1);
			direction[2] = (rand() % 2 - 1);
			dist = sqrt(direction[2] * direction[2] + direction[1] * direction[1] + direction[0] * direction[0]);
		}
		t = (limit - (dist + dist)) / limit;
		weight = flt_0_0 > t ? 0.0f : t;
		direction[0] = -direction[0];
		direction[1] = -direction[1];
		direction[2] = -direction[2];
		d3_NormalizeVector(direction);
		k = weight * 3.0f;
		dx = k * direction[0];
		dz = k * direction[2];
		s = *(char**) (character + 0x34);
		pt[0] = *(float*) (s + 0x4c) + dx;
		pt[1] = *(float*) (s + 0x50);
		pt[2] = *(float*) (s + 0x54) + dz;
		*(unsigned short*) (character + 0x8c) |= 1;
		*(int*) (character + 0x58) = 0;
		*(float*) (character + 0x54) = dx;
		*(float*) (character + 0x5c) = dz;
		s = *(char**) (character + 0x88);
		e = *(char**) (s + 0xb0);
		if (e != 0 && d3sm_3D2SuperMap((float*) e, pt, &col, &row, &out) != 0) {
			type = *(int*) (*(char**) (e + 0x24) + (*(int*) (e + 0x20) * row + col) * 0x1c);
			if (type == 0 || type == 0xd) {
				*(unsigned short*) (character + 0x8c) &= ~1;
			}
		}
	}
}
#endif

/* --- ch_UpdateCharacterObjectPositions.c --- */

/* ADDRESS: GOLDDETL 0x00402520 */
/* ADDRESS: GOLDDE 0x004027b0 */
void ch_UpdateCharacterObjectPositions(void)
{
	void** p;
	void* e;

	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0 && (*(unsigned char*) ((char*) e + 0x8c) & 1) != 0 && *(int*) ((char*) e + 0x88) == d3_ActiveScene) {
			d3_SetObjectOffset((char*) *(int*) ((char*) e + 0x34), (int*) ((char*) e + 0x54));
		}
		p++;
	} while ((int) p < (int) (ch_CharacterSlots + 0x300));
}

/* --- ch_UpdatePendingPositions.c --- */
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif

void ch_EnsureCharacterMeshes(char*);

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDETL 0x00402570 */
/* ADDRESS: GOLDDE 0x00402800 */
void ch_UpdatePendingPositions(void)
{
	char** p;
	char* obj;
	char* task;
	float position[4];
	float value;

	p = (char**) ch_CharacterSlots;
	do {
		obj = *p;
		if (obj != 0 && (obj[0x8c] & 1) != 0 && *(int*) (obj + 0x88) == d3_ActiveScene) {
			value = *(float*) (*(char**) (obj + 0x34) + 0x4c);
			position[0] = value + *(float*) (obj + 0x54);
			value = *(float*) (*(char**) (obj + 0x34) + 0x50);
			position[1] = value + *(float*) (obj + 0x58);
			value = *(float*) (*(char**) (obj + 0x34) + 0x54);
			position[2] = value + *(float*) (obj + 0x5c);
			task = *(char**) (obj + 0x128);
			if (task != 0) {
				if (task[9] != '-') {
					ch_SetPosition(obj, position, 0);
				}
			}
			else {
				ch_SetPosition(obj, position, 0);
			}
			obj[0x8c] &= ~1;
		}
		p++;
	} while ((int) p < (int) ((char**) ch_CharacterSlots + 0x300));
}

/* --- ch_DestroyCharacter.c --- */

void d3_SelectSceneContext(int, int);

void ch_FreeAuxData(char*);

/* Removes an object from the live-object table and releases its scene
 * nodes. */
/* ADDRESS: GOLDTL 0x004030e0 */
/* ADDRESS: GOLDDETL 0x00402610 */
/* ADDRESS: GOLDDE 0x004028a0 */
int ch_DestroyCharacter(char* obj)
{
	int i = 0;
	int saved;

	if (obj != 0) {
		while (((char**) ch_CharacterSlots)[i] != obj && i < 0x300) {
			i++;
		}
		if (i < 0x300) {
			((char**) ch_CharacterSlots)[i] = 0;
			*(int*) obj = -1;
			ch_ClearActionQueue(obj);
			if (*(int*) (obj + 0x34) != 0) {
				saved = -1;
				ch_ReleaseMorphAnimation(obj);
				if (d3_ActiveScene != *(int*) (obj + 0x88)) {
					saved = d3_CurrentContextIndex;
					d3_SelectSceneContext(d3_GetContextIndex((void*) *(int*) (obj + 0x88)), 1);
				}
				if (*(void (**)(char*))(obj + 0x228) != 0) {
					(*(void (**)(char*))(obj + 0x228))(obj);
				}
				d3_DestroyObject((*(void**) (obj + 0x34)));
				*(int*) (obj + 0x34) = 0;
				if (*(void***) (obj + 0x124) != 0 && **(void***) (obj + 0x124) != 0) {
					d3_DestroyObject((**(void***) (obj + 0x124)));
				}
				if (*(void**) (obj + 0x22c) != 0) {
					d3_DestroyObject((*(void**) (obj + 0x22c)));
				}
				if (saved != -1) {
					d3_SelectSceneContext(saved, 1);
				}
			}
			if (*(int*) (obj + 0x124) != 0) {
				ch_FreeAuxData(obj);
			}
			m_FreeTracked(obj);
			return 1;
		}
	}
	return 0;
}

/* --- ch_Create.c --- */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004029c0 */
/* ADDRESS: GOLDDE 0x004029c0 */
void* ch_Create(void)
{
	int i = 0;
	void* p;

	p = m_alloc(0x244, "ch:Create:Character");
	memset(p, 0, 0x244);
	if (ch_CharacterSlots[i] != 0) {
		while (i < 0x300 && ch_CharacterSlots[++i] != 0) {
		}
	}
	if (i < 0x300) {
		ch_CharacterSlots[i] = p;
		((CH_CHARACTER_RECORD*) p)->f_0 = i;
		return p;
	}
	m_FreeTracked(p);
	ReportMessage("ch_Create:Too many characters!");
	return 0;
}
#else
/* ADDRESS: GOLDTL 0x00403200 */
/* ADDRESS: GOLDDETL 0x00402730 */
void* ch_Create(void)
{
	int i = 0;
	void* p;

	p = m_alloc(0x244, "ch:Create:Character");
	memset(p, 0, 0x244);
	if (ch_CharacterSlots[i] != 0) {
		while (i < 0x300 && ch_CharacterSlots[++i] != 0) {
		}
	}
	if (i < 0x300) {
		ch_CharacterSlots[i] = p;
		((CH_CHARACTER_RECORD*) p)->f_0 = i;
		return p;
	}
	m_FreeTracked(p);
	ReportMessage("ch_Create:Too many characters!");
	return 0;
}
#endif

/* --- ch_AllocateCharacterSlot.c --- */

/* ADDRESS: GOLD 0x00402a30 */
/* ADDRESS: GOLDTL 0x00403270 */
/* ADDRESS: GOLDDETL 0x004027a0 */
/* ADDRESS: GOLDDE 0x00402a30 */
void* ch_AllocateCharacterSlot(int index)
{
	void* p;

	p = (void*) m_alloc(0x244, "ch:Create:Character");
	memset(p, 0, 0x244);
	if (ch_CharacterSlots[index] != 0) {
		return 0;
	}
	ch_CharacterSlots[index] = p;
	*(int*) p = index;
	return p;
}

/* --- ch_character_lookup.c --- */

int strcmpi(const char*, const char*);

/* ADDRESS: GOLD 0x00402a70 */
/* ADDRESS: GOLDTL 0x004032b0 */
/* ADDRESS: GOLDDETL 0x004027e0 */
/* ADDRESS: GOLDDE 0x00402a70 */
void* ch_FindCharacterByName(int name)
{
	int i;
	void* e;

	i = 0;
	do {
		e = ch_CharacterSlots[i];
		if (e != 0) {
			if (strcmpi((char*) *(int*) ((char*) e + 0x34), (char*) name) == 0) {
				break;
			}
		}
		i++;
	} while (i < 0x300);
	if (i < 0x300) {
		return ch_CharacterSlots[i];
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00403300 */
/* ADDRESS: GOLD 0x00402ac0 */
/* ADDRESS: GOLDDETL 0x00402830 */
/* ADDRESS: GOLDDE 0x00402ac0 */
void* ch_FindCharacterByKey(int key)
{
	int i;
	void* p;

	for (i = 0; i < 0x300; i++) {
		p = ch_CharacterSlots[i];
		if (p != 0 && *(int*) ((char*) p + 0x34) == key) {
			return ch_CharacterSlots[i];
		}
	}
	return 0;
}

/* --- ch_SetLowPolyMode.c --- */

void d3_SelectSceneContext(int a, int b);

int ch_LeaveLowPolyUnchanged();

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define ch_LeaveLowPolyUnchanged ((void (*)(char*)) am_RunBuergermeisterUpgrade)
#endif

/* ADDRESS: GOLDDETL 0x00402860 */
/* ADDRESS: GOLDDE 0x00402af0 */
void ch_SetLowPolyMode(unsigned char mode)
{
	int saved;
	char** p;
	char* e;

	saved = d3_CurrentContextIndex;
	p = ((char**) ch_CharacterSlots);
	do {
		e = *p;
		if (e != 0) {
			d3_SelectSceneContext(d3_GetContextIndex((void*) *(int*) (e + 0x88)), 1);
			if (mode == 2) {
				if (*(int*) (e + 0x22c) != 0) {
					d3_RemoveObjectAnim(*(int*) (e + 0x22c));
					d3_DestroyObject((D3_OBJECT*) (*(int*) (e + 0x22c)));
					*(int*) (e + 0x22c) = 0;
				}
			}
			else if ((mode == 0 || mode == 1) && *(int*) (e + 0x22c) == 0) {
				ch_LeaveLowPolyUnchanged(e);
				ch_Updatelowpoly(e);
			}
		}
		p++;
	} while ((int) p < (int) (((char**) ch_CharacterSlots) + 0x300));
	ch_LowPolyMode = 2 - mode;
	d3_SelectSceneContext(saved, 1);
}

/* --- ch_Updatelowpoly.c --- */
extern int ch_LowPolyMode;
extern int ch_RenderSceneId;
extern int ch_RenderSectorId;

#if defined(REBREW_GOLD)
/* d3_animation.h declares d3_FindAnimByName/d3_LoadAnimStream with different
 * signatures than the GOLD-branch prototypes below; include only the type. */
#include "Develop/Units/d3/d3_animation_options.h"
int CompareVector3WithinTolerance(float*, float*, float);
char* d3_AttachAnimationToContext(char*, char*, D3_ANIMATION_OPTIONS);
#define I32(p) (*(int*) (p))
#define F32(p) (*(float*) (p))
/* ADDRESS: GOLD 0x00402ba0 */
/* ADDRESS: GOLDDE 0x00402ba0 */
void ch_Updatelowpoly(char* character)
{
	D3_ANIMATION_OPTIONS opt;
	char name[256];
	char path[256];
	char error[512];
	char* low;
	char* high;
	char* animation;
	char* attached;
	float dx;
	float dy;
	float dz;
	unsigned short flags;
	low = *(char**) (character + 0x22c);
	if (!low) {
		return;
	}
	if (I32(((int) &ch_LowPolyMode))) {
		I32(low + 0x200) = I32(*(char**) (character + 0x34) + 0x200);
		I32(*(char**) (character + 0x22c) + 0x48) = I32(*(char**) (character + 0x34) + 0x48);
		flags = *(unsigned short*) (character + 0x8c);
		if (flags & 0x200) {
			if (I32(*(char**) (character + 0x34) + 0x218) != 1) {
				d3_SetObjectVisible(*(char**) (character + 0x34), 0);
			}
			low = *(char**) (character + 0x22c);
			if (I32(low + 0x218) == 1) {
				d3_SetObjectVisible(low, 1);
				d3_UpdateObjectLighting(*(char**) (character + 0x22c));
			}
			return;
		}
		if (I32(character + 0x88) == (int) d3_Universes) {
			if (I32(((int) &ch_LowPolyMode)) != 1 || !I32(((int) &d3_ActiveCamera))) {
				goto lowpoly_model;
			}
			high = *(char**) (character + 0x34);
			dx = F32(I32(((int) &d3_ActiveCamera)) + 0x4c) - F32(high + 0x4c);
			dy = F32(I32(((int) &d3_ActiveCamera)) + 0x50) - F32(high + 0x50);
			dz = F32(I32(((int) &d3_ActiveCamera)) + 0x54) - F32(high + 0x54);
			dz = sqrt(dz * dz + dy * dy + dx * dx);
			if (dz < 1500.0f) {
				goto highpoly_model;
			}
		lowpoly_model:
			if (I32(*(char**) (character + 0x34) + 0x218) != 1) {
				d3_SetObjectVisible(*(char**) (character + 0x34), 0);
			}
			if ((I32(character + 0x2c) == I32(((int) &ch_RenderSceneId)) &&
				 I32(character + 0x30) == I32(((int) &ch_RenderSectorId))) ||
				!I32(character + 0x30)) {
				if (I32(*(char**) (character + 0x22c) + 0x218) == 1 && !(character[0x8c] & 0x20)) {
					d3_SetObjectVisible(*(char**) (character + 0x22c), 1);
					d3_UpdateObjectLighting(*(char**) (character + 0x22c));
				}
			}
			else if (I32(*(char**) (character + 0x22c) + 0x218) != 1) {
				d3_SetObjectVisible(*(char**) (character + 0x22c), 0);
			}
			if (I32(*(char**) (character + 0x22c) + 0x218) != 1 && I32(*(char**) (character + 0x22c) + 0x1cc) &&
				!CompareVector3WithinTolerance(
					(float*) (*(char**) (character + 0x22c) + 0x4c),
					(float*) (*(char**) (character + 0x34) + 0x4c),
					2.0f
				)) {
				d3_SetNodePosition(*(char**) (character + 0x22c), (float*) (*(char**) (character + 0x34) + 0x4c));
			}
			if (I32(*(char**) (character + 0x34) + 0x1cc) && !CompareVector3WithinTolerance(
																 (float*) (*(char**) (character + 0x22c) + 0x84),
																 (float*) (*(char**) (character + 0x34) + 0x84),
																 0.05f
															 )) {
				d3_SetObjectRotation(*(char**) (character + 0x22c), (float*) (*(char**) (character + 0x34) + 0x84));
			}
			if (0) {
			highpoly_model:
				if (I32(high + 0x218) == 1 && !(flags & 0x20)) {
					d3_SetObjectVisible(high, 1);
					d3_UpdateObjectLighting(*(char**) (character + 0x34));
				}
				if (I32(*(char**) (character + 0x22c) + 0x218) != 1) {
					d3_SetObjectVisible(*(char**) (character + 0x22c), 0);
				}
			}
			animation = *(char**) (*(char**) (character + 0x22c) + 0x1cc);
			if (!animation || (*(signed char*) (character + 0x8c) & 0x80)) {
				return;
			}
			high = *(char**) (character + 0x70);
			if (high && !I32(animation + 0x84)) {
				if (!strstr(*(char**) (high + 0x68), "gehen") &&
					!strstr(*(char**) (*(char**) (character + 0x70) + 0x68), "karren_ziehen")) {
					return;
				}
				sprintf(path, "lowpolycharacter/%s/%s_%s_LOW.baf", character + 0x230, "gehen", character + 0x230);
				sprintf(name, "%s_%s_LOW.baf", "gehen", character + 0x230);
				vfs_ToSlashes(name);
				memset(&opt, 0, sizeof(opt));
				opt.queue = 1;
				*(int*) &opt = 0;
				opt.layer = 8;
				opt.mode = 0;
				opt.reverse = 0;
				opt.loop = 0;
				if (!d3_FindAnimByName(name)) {
					d3_LoadAnimStream(path, name, 1);
				}
				attached =
					d3_AttachAnimationToContext(*(char**) (*(char**) (character + 0x22c) + 0x1ec) + 0xf4, name, opt);
				if (!attached) {
					sprintf(error, "ch_Updatelowpoly(): Could not attach ani: %s", path);
					*(unsigned short*) (character + 0x8c) |= 0x80;
					return;
				}
				I32(*(char**) (*(char**) (character + 0x22c) + 0x1cc) + 0x1c) = I32(*(char**) (character + 0x70));
				I32(attached + 0x3c) = -1;
				return;
			}
			if (*(char**) (character + 0x70) == 0 && I32(*(char**) (*(char**) (character + 0x22c) + 0x1cc) + 0x84)) {
				d3_RemoveObjectAnim(*(char**) (character + 0x22c));
				return;
			}
			if (*(char**) (character + 0x70) != 0 && I32(*(char**) (*(char**) (character + 0x22c) + 0x1cc) + 0x84)) {
				I32(*(char**) (*(char**) (character + 0x22c) + 0x1cc) + 0x7c) =
					I32(*(char**) (character + 0x70) + 0x60);
			}
			return;
		}
		if ((I32(character + 0x2c) == I32(((int) &ch_RenderSceneId)) &&
			 I32(character + 0x30) == I32(((int) &ch_RenderSectorId))) ||
			!I32(character + 0x30)) {
			if (I32(*(char**) (character + 0x34) + 0x218) == 1 && !(flags & 0x20)) {
				d3_SetObjectVisible(*(char**) (character + 0x34), 1);
				d3_UpdateObjectLighting(*(char**) (character + 0x34));
			}
		}
		else if (I32(*(char**) (character + 0x34) + 0x218) != 1) {
			d3_SetObjectVisible(*(char**) (character + 0x34), 0);
		}
	}
	else {
		high = *(char**) (character + 0x34);
		if (I32(high + 0x218) == 1 && !(character[0x8c] & 0x20)) {
			d3_SetObjectVisible(high, 1);
			d3_UpdateObjectLighting(*(char**) (character + 0x34));
		}
	}
	low = *(char**) (character + 0x22c);
	if (I32(low + 0x218) != 1) {
		d3_SetObjectVisible(low, 0);
	}
}
#else
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/Units/d3/d3_object.h"

void ch_EnsureCharacterMeshes(char*);
char* ch_CreateQueuedAction(char*, void (*)(), unsigned char, int, ...);
void evt_LogScriptError(char*, int, const char*);

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_transform.h"
void d3_GetFloorHeight(char*, float*, int, int*, int*, float*);
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_camera.h"

void vfs_ToSlashes(char*);

D3_OBJECT* d3_CreateSceneModelObject(D3_OBJECT*, float*, float*, char*);
void d3_InvalidateSubTreeFlags(char*, int);
void ch_PreloadCharacterMotions(char*, int, ...);

#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_scene_loader.h"

#include <stdarg.h>

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDTL 0x004033e0 */
/* ADDRESS: GOLDDETL 0x00402910 */
void ch_Updatelowpoly(char* obj)
{
	D3_ANIMATION_OPTIONS opt;
	char ani[0x100];
	char path[0x100];
	char msg[0x200];
	float dx, dy, dz;
	char* anim;
	unsigned short flags;

	if (*(char**) (obj + 0x22c) == 0) {
		return;
	}
	if (ch_LowPolyMode != 0) {
		*(int*) (*(char**) (obj + 0x22c) + 0x204) = *(int*) (*(char**) (obj + 0x34) + 0x204);
		*(int*) (*(char**) (obj + 0x22c) + 0x48) = *(int*) (*(char**) (obj + 0x34) + 0x48);
		flags = *(unsigned short*) (obj + 0x8c);
		if ((flags & 0x200) != 0) {
			if (*(int*) (*(char**) (obj + 0x34) + 0x218) != 1) {
				d3_SetObjectVisible(*(char**) (obj + 0x34), 0);
			}
			if (*(int*) (*(char**) (obj + 0x22c) + 0x218) == 1) {
				d3_SetObjectVisible(*(char**) (obj + 0x22c), 1);
			}
			return;
		}
		if (*(char**) (obj + 0x88) == d3_Universes) {
			if (ch_LowPolyMode != 1) {
				goto lowpoly_model;
			}
			if (d3_ActiveCamera == 0) {
				goto lowpoly_model;
			}
			dx = *(float*) (d3_ActiveCamera + 0x4c) - *(float*) (*(char**) (obj + 0x34) + 0x4c);
			dy = *(float*) (d3_ActiveCamera + 0x50) - *(float*) (*(char**) (obj + 0x34) + 0x50);
			dz = *(float*) (d3_ActiveCamera + 0x54) - *(float*) (*(char**) (obj + 0x34) + 0x54);
			dz = sqrt(dz * dz + dy * dy + dx * dx);
			if (!(dz < 1500.0f)) {
			lowpoly_model:
				if (*(int*) (*(char**) (obj + 0x34) + 0x218) != 1) {
					d3_SetObjectVisible(*(char**) (obj + 0x34), 0);
				}
				if ((*(int*) (obj + 0x2c) == ch_RenderSceneId && *(int*) (obj + 0x30) == ch_RenderSectorId) ||
					*(int*) (obj + 0x30) == 0) {
					if (*(int*) (*(char**) (obj + 0x22c) + 0x218) == 1 && (obj[0x8c] & 0x20) == 0) {
						d3_SetObjectVisible(*(char**) (obj + 0x22c), 1);
					}
				}
				else {
					if (*(int*) (*(char**) (obj + 0x22c) + 0x218) != 1) {
						d3_SetObjectVisible(*(char**) (obj + 0x22c), 0);
					}
				}
				if (*(int*) (*(char**) (obj + 0x22c) + 0x218) != 1 &&
					*(char**) (*(char**) (obj + 0x22c) + 0x1cc) != 0 &&
					!CompareVector3WithinTolerance(
						(float*) (*(char**) (obj + 0x22c) + 0x4c),
						(float*) (*(char**) (obj + 0x34) + 0x4c),
						2.0f
					)) {
					d3_SetNodePosition(*(char**) (obj + 0x22c), (int*) (*(char**) (obj + 0x34) + 0x4c));
				}
				if (*(char**) (*(char**) (obj + 0x34) + 0x1cc) != 0 && !CompareVector3WithinTolerance(
																		   (float*) (*(char**) (obj + 0x22c) + 0x84),
																		   (float*) (*(char**) (obj + 0x34) + 0x84),
																		   0.05f
																	   )) {
					d3_SetObjectRotation(*(char**) (obj + 0x22c), (float*) (*(char**) (obj + 0x34) + 0x84));
				}
			}
			else {
				if (*(int*) (*(char**) (obj + 0x34) + 0x218) == 1 && (flags & 0x20) == 0) {
					d3_SetObjectVisible(*(char**) (obj + 0x34), 1);
				}
				if (*(int*) (*(char**) (obj + 0x22c) + 0x218) != 1) {
					d3_SetObjectVisible(*(char**) (obj + 0x22c), 0);
				}
			}
			if (*(char**) (*(char**) (obj + 0x22c) + 0x1cc) == 0 || (obj[0x8c] & 0x80) != 0) {
				return;
			}
			if (*(char**) (obj + 0x70) != 0 && *(char**) (*(char**) (*(char**) (obj + 0x22c) + 0x1cc) + 0x390) == 0) {
				if (!strstr(*(char**) (*(char**) (obj + 0x70) + 0x68), "gehen") &&
					!strstr(*(char**) (*(char**) (obj + 0x70) + 0x68), "karren_ziehen")) {
					return;
				}
				sprintf(path, "lowpolycharacter/%s/%s_%s_LOW.baf", obj + 0x230, "gehen", obj + 0x230);
				sprintf(ani, "%s_%s_LOW.baf", "gehen", obj + 0x230);
				vfs_ToSlashes(ani);
				memset(&opt, 0, sizeof(opt));
				opt.queue = 1;
				*(int*) &opt = 0;
				opt.layer = 8;
				opt.mode = 0;
				opt.reverse = 0;
				opt.loop = 0;
				if (d3_FindAnimByName(ani) == 0) {
					d3_LoadAnimStream(path, ani, 1);
				}
				anim = d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, ani, opt);
				if (anim == 0) {
					sprintf(msg, "ch_Updatelowpoly(): Could not attach ani: %s", path);
					*(unsigned short*) (obj + 0x8c) |= 0x80;
					return;
				}
				*(int*) (*(char**) (*(char**) (obj + 0x22c) + 0x1cc) + 0x328) = **(int**) (obj + 0x70);
				((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = -1;
				return;
			}
			if (*(char**) (obj + 0x70) == 0 && *(char**) (*(char**) (*(char**) (obj + 0x22c) + 0x1cc) + 0x390) != 0) {
				d3_RemoveObjectAnim(*(char**) (obj + 0x22c));
				return;
			}
			if (*(char**) (obj + 0x70) != 0 && *(char**) (*(char**) (*(char**) (obj + 0x22c) + 0x1cc) + 0x390) != 0) {
				*(int*) (*(char**) (*(char**) (obj + 0x22c) + 0x1cc) + 0x388) = *(int*) (*(char**) (obj + 0x70) + 0x60);
			}
			return;
		}
		if ((*(int*) (obj + 0x2c) == ch_RenderSceneId && *(int*) (obj + 0x30) == ch_RenderSectorId) ||
			*(int*) (obj + 0x30) == 0) {
			if (*(int*) (*(char**) (obj + 0x34) + 0x218) == 1 && (flags & 0x20) == 0) {
				d3_SetObjectVisible(*(char**) (obj + 0x34), 1);
			}
		}
		else {
			if (*(int*) (*(char**) (obj + 0x34) + 0x218) != 1) {
				d3_SetObjectVisible(*(char**) (obj + 0x34), 0);
			}
		}
	}
	else {
		if (*(int*) (*(char**) (obj + 0x34) + 0x218) == 1 && (obj[0x8c] & 0x20) == 0) {
			d3_SetObjectVisible(*(char**) (obj + 0x34), 1);
		}
	}
	if (*(int*) (*(char**) (obj + 0x22c) + 0x218) != 1) {
		d3_SetObjectVisible(*(char**) (obj + 0x22c), 0);
	}
}
#endif

/* --- ch_LeaveLowPolyUnchanged.c --- */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00403870 */
int ch_LeaveLowPolyUnchanged(void)
{
	return 0;
}
#endif

/* --- ch_CreateMesh.c --- */
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif

extern char str_empty[];

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLD 0x00403070 */
/* ADDRESS: GOLDTL 0x00403880 */
/* ADDRESS: GOLDDETL 0x00402db0 */
/* ADDRESS: GOLDDE 0x00403070 */
int ch_CreateMesh(char* model, char* resource, float* position)
{
	float rotation[4];
	char name[0x100];
	char buffer[0x200];
	char* part;
	char* end;

	rotation[0] = 0.0f;
	rotation[1] = 0.0f;
	rotation[2] = 0.0f;
	rotation[3] = 0.0f;
	if (model == NULL) {
		return 0;
	}
	*(D3_OBJECT**) (model + 0x34) = d3_CreateSceneModelObject(NULL, position, rotation, resource);
	*(int*) (model + 0x28) = -1;
	if (*(D3_OBJECT**) (model + 0x34) == NULL) {
		sprintf(buffer, "ch_CreateMesh(): Could not load 3D-Character: %s", resource);
		return 0;
	}
	strcpy(name, resource);
	part = strrchr(name, '_');
	if (part != NULL) {
		part++;
		end = strrchr(part, '_');
		if (end != NULL) {
			*end = 0;
		}
		strcpy(model + 0x130, part);
		*(part - 1) = 0;
		strcpy(model + 0x170, name);
	}
	else {
		model[0x130] = str_empty[0];
	}
	*(int*) (model + 0x88) = d3_ActiveScene;
#ifdef REBREW_GOLD
	(*(D3_OBJECT**) (model + 0x34))->flags2 |= 0x0c;
	(*(D3_OBJECT**) (model + 0x34))->rest &= ~2;
#else
	(*(D3_OBJECT**) (model + 0x34))->flags2 |= 3;
	(*(D3_OBJECT**) (model + 0x34))->flags0 &= ~0x80;
#endif
	(*(D3_OBJECT**) (model + 0x34))->scene_kind = 2;
	(*(D3_OBJECT**) (model + 0x34))->pick_mask = 1;
#ifdef REBREW_GOLD
	(*(D3_OBJECT**) (model + 0x34))->flags3 &= ~4;
	*(float*) ((char*) (*(D3_OBJECT**) (model + 0x34))->zeichendaten + 0x958) = 1.8f;
#else
	(*(D3_OBJECT**) (model + 0x34))->flags3 &= ~1;
	*(float*) ((char*) (*(D3_OBJECT**) (model + 0x34))->zeichendaten + 0x15f8) = 1.8f;
#endif
	*(float*) (model + 0x1a0) = 1.0f;
	*(int*) (model + 0x2c) = -1;
	*(int*) (model + 0x30) = -1;
	strcpy(model + 8, resource);
	(*(D3_OBJECT**) (model + 0x34))->zusatz_flag = 1;
	if (d3_GetContextIndex(*(void**) (model + 0x88)) == 0) {
		(*(D3_OBJECT**) (model + 0x34))->darstellungsflag = ch_DefaultMirrorFlag;
	}
	else {
		(*(D3_OBJECT**) (model + 0x34))->darstellungsflag = 0;
	}
	*(int*) ((char*) *(D3_OBJECT**) (model + 0x34) + 0x48) = 0x3000000;
	ch_PlaceOnGround(model, 0);
#ifdef REBREW_GOLD
	d3_UpdateObjectLighting(*(char**) (model + 0x34));
#endif
	d3_InvalidateSubTreeFlags(*(char**) (model + 0x34), 1);
	*(int*) (model + 4) = 1;
	if (strstr(model + 8, "RATTE") || strstr(model + 8, "HUND") || strstr(model + 8, "KATZE") ||
		strstr(model + 8, "PFERD")) {
		*(int*) (model + 4) = 2;
		if (strstr(model + 8, "RATTE")) {
			(*(D3_OBJECT**) (model + 0x34))->darstellungsflag = 0;
			(*(D3_OBJECT**) (model + 0x34))->zusatz_flag = 0;
		}
		if (strstr(model + 8, "PFERD")) {
			*(int*) (model + 4) |= 8;
			(*(D3_OBJECT**) (model + 0x34))->darstellungsflag = 0;
		}
	}
	ch_PreloadCharacterMotions(model, 2, "bewegung/gehen", "stehen/stehen_newnoise");
	if (ch_LowPolyMode != 0 && *(int*) (model + 0x22c) != 0) {
		d3_PreloadLowPolyAnims(model, 1, "gehen");
		ch_Updatelowpoly(model);
	}
	*(unsigned short*) (model + 0x8c) |= 0x1000;
	return 1;
}

/* --- ch_CreateAtPosition.c --- */

/* ADDRESS: GOLDDETL 0x004030c0 */
/* ADDRESS: GOLDDE 0x00403390 */
char* ch_CreateAtPosition(char* resource, float* position)
{
	char* p;

	p = ch_Create();
	if (ch_CreateMesh(p, resource, position) == 0) {
		ch_DestroyCharacter(p);
		return 0;
	}
	return p;
}

/* --- ch_MoveCharacter2Universe.c --- */
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDETL 0x004030f0 */
/* ADDRESS: GOLDDE 0x004033c0 */
int ch_MoveCharacter2Universe(char* obj, void* universe)
{
	char buf[0x100];
	D3_OBJECT* n;

	if (obj != 0 && *(void**) (obj + 0x88) != 0 && universe != 0 &&
		d3_MoveObjectToScene(*(void**) (obj + 0x34), *(void**) (obj + 0x88), universe)) {
		d3_SetObjectOffset(*(void**) (obj + 0x34), (int*) d3_ZeroVec4);
		if (*(void***) (obj + 0x124) != 0) {
			d3_MoveObjectToScene(**(void***) (obj + 0x124), *(void**) (obj + 0x88), universe);
		}
		if (*(void**) (obj + 0x22c) != 0) {
			d3_MoveObjectToScene(*(void**) (obj + 0x22c), *(void**) (obj + 0x88), universe);
		}
		*(void**) (obj + 0x88) = universe;
		if (d3_GetContextIndex(universe) == 0) {
			n = *(D3_OBJECT**) (obj + 0x34);
			n->darstellungsflag = ch_DefaultMirrorFlag;
		}
		else {
			n = *(D3_OBJECT**) (obj + 0x34);
			n->darstellungsflag = 0;
		}
		if (universe == (void*) d3_ActiveScene && (*(D3_OBJECT**) (obj + 0x34))->kontext == 0) {
			sprintf(buf, "ch_MoveCharacter2Universe(): character deflated, will be inflated:%s", obj + 0x170);
			ch_EnsureCharacterMeshes(obj);
		}
		return 1;
	}
	return 0;
}

/* --- ch_AttachTransport.c --- */
#if defined(REBREW_GOLD)
/* SIZE 0x214 */
struct node_403ce0 {
	char pad0[0x211];
	unsigned char pad211_0 : 1;
	unsigned char shown : 1;
	unsigned char pad211_2 : 6;
	unsigned char pad212_0 : 2;
	unsigned char attached : 1;
	unsigned char detached : 1;
	unsigned char pad212_4 : 4;
	unsigned char pad213_0 : 2;
	unsigned char moving : 1;
};
#else
/* SIZE 0x218 */
struct node_403ce0 {
	char pad0[0x214];
	unsigned char pad214 : 7;
	unsigned char shown : 1;
	unsigned char pad215;
	unsigned char attached : 1;
	unsigned char detached : 1;
	unsigned char pad216 : 6;
	unsigned char moving : 1;
};
#endif

/* SIZE 0x18 */
struct link_403ce0 {
	struct node_403ce0* node;
	char pad[0x10];
	int next;
};

typedef struct D3_OBJECT D3_OBJECT;

/* Attaches a transport node to an object at the object's anchor point. */
/* ADDRESS: GOLD 0x004034e0 */
/* ADDRESS: GOLDTL 0x00403ce0 */
/* ADDRESS: GOLDDETL 0x00403210 */
/* ADDRESS: GOLDDE 0x004034e0 */
void* ch_AttachTransport(char* obj, D3_OBJECT* node_arg)
{
	struct node_403ce0* node = (struct node_403ce0*) node_arg;
	struct link_403ce0* link;
	char* n;
	float pos[4];

	link = (struct link_403ce0*) m_alloc(0x18, "ch:ch_AttachTransport");
	n = *(char**) (obj + 0x34);
	pos[0] = (*(float*) (n + 0x19c) + *(float*) (n + 0x18c)) * flt_0_0 - *(float*) (n + 0x1ac) * 70.0f +
			 *(float*) (n + 0x1bc);
	pos[1] = (*(float*) (n + 0x1a0) + *(float*) (n + 0x190)) * flt_0_0 - *(float*) (n + 0x1b0) * 70.0f +
			 *(float*) (n + 0x1c0);
	pos[2] = (*(float*) (n + 0x1a4) + *(float*) (n + 0x194)) * flt_0_0 - *(float*) (n + 0x1b4) * 70.0f +
			 *(float*) (n + 0x1c4);
	d3_SetNodePosition(node, pos);
	d3_SetObjectRotation(node, *(char**) (obj + 0x34) + 0x84);
	node->moving = 0;
	node->attached = 1;
	node->detached = 0;
	node->shown = 0;
	*(struct link_403ce0**) (obj + 0x124) = link;
	link->next = 0;
	link->node = node;
	return link;
}

/* --- ch_FreeAuxData.c --- */

/* ADDRESS: GOLDTL 0x00403df0 */
/* ADDRESS: GOLD 0x004035f0 */
/* ADDRESS: GOLDDETL 0x00403320 */
/* ADDRESS: GOLDDE 0x004035f0 */
void ch_FreeAuxData(char* p)
{
	if (*(void**) (p + 0x124) != 0) {
		m_FreeTracked(*(void**) (p + 0x124));
		*(void**) (p + 0x124) = 0;
	}
}

/* --- ch_UpdateAttachedModelPosition.c --- */
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

#undef ch_UNIVERSE_STRIDE
/* ADDRESS: GOLDDETL 0x00403350 */
/* ADDRESS: GOLDDE 0x00403620 */
void ch_UpdateAttachedModelPosition(char* obj, unsigned char force)
{
	char* model;
	char* attachment;
	char* map;
	float position[4];
	float relative[4];
	float rotation[3];
	float dx, dy, dz;
	float distance;
	float scale;
	float angle;
	float height;
	float overlay_height;
	int col, row;
	int cell;

	model = *(char**) (obj + 0x34);
	map = (char*) d3sm_GetObjectSuperMap(obj);
	if (*(char**) (obj + 0x124) == 0) {
		return;
	}
	attachment = **(char***) (obj + 0x124);
	if (CompareVector3WithinTolerance((float*) (model + 0x4c), (float*) (*(char**) (obj + 0x124) + 4), 0.01f) &&
		!force) {
		return;
	}
	position[0] = *(float*) (*(char**) (obj + 0x34) + 0x78) + *(float*) (*(char**) (obj + 0x34) + 0x4c);
	position[1] = *(float*) (*(char**) (obj + 0x34) + 0x7c) + *(float*) (*(char**) (obj + 0x34) + 0x50);
	position[2] = *(float*) (*(char**) (obj + 0x34) + 0x80) + *(float*) (*(char**) (obj + 0x34) + 0x54);
	dx = position[0] - *(float*) (*(char**) (obj + 0x124) + 4);
	dy = position[1] - *(float*) (*(char**) (obj + 0x124) + 8);
	dz = position[2] - *(float*) (*(char**) (obj + 0x124) + 12);
	distance = sqrt(dz * dz + dy * dy + dx * dx);
	position[0] = (*(float*) (attachment + 0x19c) + *(float*) (attachment + 0x18c)) * flt_0_0 +
				  distance * *(float*) (attachment + 0x1ac);
	position[1] = (*(float*) (attachment + 0x1a0) + *(float*) (attachment + 0x190)) * flt_0_0 +
				  distance * *(float*) (attachment + 0x1b0);
	position[2] = (*(float*) (attachment + 0x1a4) + *(float*) (attachment + 0x194)) * flt_0_0 +
				  distance * *(float*) (attachment + 0x1b4);
	relative[0] = position[0] + *(float*) (attachment + 0x4c);
	relative[1] = position[1] + *(float*) (attachment + 0x50);
	relative[2] = position[2] + *(float*) (attachment + 0x54);
	position[0] = *(float*) (model + 0x4c) - relative[0];
	position[1] = *(float*) (model + 0x50) - relative[1];
	position[2] = *(float*) (model + 0x54) - relative[2];
	scale = 70.0f / (float) sqrt(position[2] * position[2] + position[1] * position[1] + position[0] * position[0]);
	relative[0] = position[0] * scale;
	relative[1] = position[1] * scale;
	relative[2] = position[2] * scale;
	position[0] = *(float*) (model + 0x4c) - relative[0];
	position[1] = *(float*) (model + 0x50) - relative[1];
	position[2] = *(float*) (model + 0x54) - relative[2];
	d3_SetNodePosition(attachment, (int*) position);
	angle = -(6.2831855f - d3_ComputeYawToTarget(attachment, (float*) (model + 0x4c)));
	*(int*) &rotation[0] = *(int*) (attachment + 0x84);
	*(int*) &rotation[1] = *(int*) (attachment + 0x88);
	*(int*) &rotation[2] = *(int*) (attachment + 0x8c);
	rotation[1] += angle;
	d3_SetObjectRotation(attachment, rotation);
	if (d3sm_3D2SuperMap((float*) map, (float*) (attachment + 0x4c), &col, &row, &height)) {
		cell = *(int*) (((D3SM_MAP_RECORD*) map)->f_24.p + (((D3SM_MAP_RECORD*) map)->f_20 * row + col) * 0x1c);
		if ((cell == 0 || cell == 13) && *(char**) (*(char**) (obj + 0x88) + 0xac) == 0) {
			goto cache_position;
		}
		if (*(char**) (*(char**) (obj + 0x88) + 0xac) != 0) {
			d3_GetFloorHeight(
				*(char**) (*(char**) (obj + 0x88) + 0xac),
				(float*) (attachment + 0x4c),
				1,
				&col,
				&row,
				&overlay_height
			);
		}
		if (cell == 0 || cell == 13 || !(overlay_height - height < -5.0)) {
			height = overlay_height;
		}
		if (!d3_GetContextIndex(*(char**) (obj + 0x88))) {
			height += 3.0f;
		}
		if (force) {
			*(float*) (attachment + 0x50) = height;
		}
		else {
			*(float*) (attachment + 0x50) += (height - *(float*) (attachment + 0x50)) * 0.25f;
		}
	}
	d3_SetNodePosition(attachment, (int*) (attachment + 0x4c));
cache_position:
	*(int*) (*(char**) (obj + 0x124) + 4) = *(int*) (model + 0x4c);
	*(int*) (*(char**) (obj + 0x124) + 8) = *(int*) (model + 0x50);
	*(int*) (*(char**) (obj + 0x124) + 12) = *(int*) (model + 0x54);
}

/* --- ch_AttachMotion.c --- */

/* SIZE 0x4c */
struct kind_404150 {
	char pad[5];
	char name[0x47];
};

extern int ch_AttachFrameValue;

/* Attaches the named motion of a character kind to an object. */
/* ADDRESS: GOLD 0x00403950 */
/* ADDRESS: GOLDTL 0x00404150 */
/* ADDRESS: GOLDDETL 0x00403680 */
/* ADDRESS: GOLDDE 0x00403950 */
char* ch_AttachMotion(char* obj, int kind)
{
	D3_ANIMATION_OPTIONS opt;
	char* anim;
	char ani[0x110];
	char path[0x110];
	char msg[0x200];

	sprintf(
		path,
		"character/%s/%s_%s.baf",
		obj + 0x130,
		((struct kind_404150*) ch_ActionDefinitions)[kind].name,
		obj + 0x130
	);
	sprintf(ani, "%s_%s", ((struct kind_404150*) ch_ActionDefinitions)[kind].name, obj + 0x130);
	vfs_ToSlashes(ani);
	if (path[0] != 0) {
		memset(&opt, 0, sizeof(opt));
		opt.queue = 1;
		opt.reverse = 0;
		opt.loop = 1;
		*(int*) &opt = 0;
		opt.layer = 0x18;
		opt.mode = 0;
		if (d3_FindAnimByName(ani) == 0) {
			d3_LoadAnimStream(path, ani, 1);
		}
		anim = d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, ani, opt);
		if (anim == 0) {
			sprintf(msg, "ch_AttachMotion(): Could not attach ani: %s", path);
			return 0;
		}
	}
	if (d3_GetContextIndex((void*) *(int*) (obj + 0x88)) == 0) {
		((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = -1;
	}
	else {
		((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = ch_AttachFrameValue;
	}
	return anim;
}

/* --- ch_IsAnimationFinished.c --- */
/* ADDRESS: GOLD 0x00403ab0 */
/* ADDRESS: GOLDTL 0x004042b0 */
/* ADDRESS: GOLDDETL 0x004037e0 */
/* ADDRESS: GOLDDE 0x00403ab0 */
int ch_IsAnimationFinished(void* self)
{
	void* p;
	void* v;
	int lim;

	if (*(int*) ((char*) self + 0x70) == 0 && *(void**) ((char*) self + 0x80) == 0) {
		return 1;
	}
	p = *(void**) ((char*) self + 0x70);
	if (p == 0) {
		return 0;
	}
	v = *(void**) ((char*) p + 0x68);
	if (*(int*) ((char*) v + 0x154) != -1) {
		lim = *(int*) ((char*) v + 0x154);
	}
	else {
		lim = *(int*) ((char*) v + 0x148);
	}
	if (*(int*) p >= lim) {
		return 1;
	}
	if ((*(unsigned char*) ((char*) p + 0x6d) & 0x20) != 0) {
		return 1;
	}
	return 0;
}

/* --- ch_LoadCharacterMotion.c --- */

/* Loads a character's motion into its motion slot and takes a reference. */
/* ADDRESS: GOLD 0x00403b00 */
/* ADDRESS: GOLDTL 0x00404300 */
/* ADDRESS: GOLDDETL 0x00403830 */
/* ADDRESS: GOLDDE 0x00403b00 */
char* ch_LoadCharacterMotion(char* obj, char* name, char slot)
{
	int looped;
	char* ani_obj;
	char ani[0x110];
	char path[0x110];

	looped = 0;
	if (*(char**) (obj + 0x80) != 0) {
		return 0;
	}
	vfs_ToSlashes(name);
	sprintf(path, "character/%s/%s_%s.baf", obj + 0x130, name, obj + 0x130);
	sprintf(ani, "%s_%s", name, obj + 0x130);
	vfs_ToSlashes(ani);
	ani_obj = d3_FindAnimByName(ani);
	if (strcmpi(name, "bewegung/gehen") == 0 || strcmpi(name, "bewegung/karren_ziehen") == 0) {
		looped = 1;
	}
	if (ani_obj == 0) {
		*(char**) (obj + 0x80) = d3_LoadAnimStream(path, ani, looped);
	}
	else {
		*(char**) (obj + 0x80) = ani_obj;
	}
	if (*(char**) (obj + 0x80) == 0) {
		return 0;
	}
	obj[0x84] = slot;
	(*(int*) (*(char**) (obj + 0x80) + 0x14c))++;
	return *(char**) (obj + 0x80);
}

/* --- ch_character_motions.c --- */

char* d3_CreateMorphAnimation(char*, char*, char*, int, int, char*, char*, int);

/* The option padding is left as in the native partially initialized view. */
/* ADDRESS: GOLDDETL 0x00403940 */
/* ADDRESS: GOLDDE 0x00403c10 */
void ch_FinishAni(char* obj)
{
	char* node;
	char* ani;
	char* stream;
	D3_ANIMATION_OPTIONS opt;
	char name[0x60];

	node = *(char**) (obj + 0x34);
	if (*(char**) (obj + 0x70) == 0) {
		return;
	}
	sprintf(name, "morph_%i", (int) obj);
	if (d3_FindAnimByName(name) != 0) {
		return;
	}
	if (*(char**) (node + 0x1cc) != 0) {
#ifdef REBREW_GOLD
		stream = *(char**) (*(char**) (node + 0x1cc) + 0x10);
#else
		stream = *(char**) (*(char**) (node + 0x1cc) + 0x318);
#endif
		ani = *(char**) (obj + 0x70);
		if (d3_CreateMorphAnimation(
				stream,
				*(char**) (ani + 0x68),
				*(char**) (*(char**) (ani + 0x68) + 0x15c) + 0xc0 * *(int*) ani,
				0,
				0,
				stream,
				name,
				4
			) != 0) {
			*(int*) &opt = 0;
			opt.queue = 1;
			opt.reverse = 0;
			opt.loop = 0;
			opt.layer = 0x18;
			*(char**) (obj + 0x7c) = d3_AttachAnimationToContext(*(char**) (node + 0x1ec) + 0xf4, name, opt);
			if (*(char**) (obj + 0x7c) != 0) {
				if (d3_GetContextIndex(*(char**) (obj + 0x88)) == 0) {
					*(int*) (*(char**) (obj + 0x7c) + 0x3c) = -1;
				}
				else {
					*(int*) (*(char**) (obj + 0x7c) + 0x3c) = ch_MorphFrameValue;
				}
			}
		}
	}
	ani = *(char**) (obj + 0x70);
	if ((*(char**) (ani + 0x68))[0x169] == 0 && (ani[0x70] & 3) != 0) {
		d3_ApplyAnimDelta(node, ani, 0, *(int*) ani, 3);
	}
	d3_RemoveObjectAnimation(*(char**) (node + 0x1ec) + 0xf4, *(char**) (ani + 0x68));
	*(char**) (obj + 0x70) = 0;
}

/* --- ch_ReleaseMorphAnimation.c --- */

/* ADDRESS: GOLDDETL 0x00403a90 */
/* ADDRESS: GOLDDE 0x00403d60 */
void ch_ReleaseMorphAnimation(char* p)
{
	char buf[0x60];
	char* x;

	if (*(int*) (p + 0x7c) != 0) {
		sprintf(buf, "morph_%i", p);
		d3_RemoveObjectAnimation(*(char**) (*(char**) (p + 0x34) + 0x1ec) + 0xf4, buf);
		x = d3_FindAnimByName(buf);
		d3_ReleaseAnim(x, 1);
		*(int*) (p + 0x7c) = 0;
	}
}

/* --- ch_CheckAniMorph.c --- */

void ReportMessage(const char*);

#if defined(REBREW_GOLD)
/* Model views differ at native Gold403f60/404058/404062. */
#define MORPH_MODEL_STREAM 0x10
#define MORPH_MODEL_FIELD1 0x84
#define MORPH_MODEL_FIELD2 0x100
#else
#define MORPH_MODEL_STREAM 0x318
#define MORPH_MODEL_FIELD1 0x390
#define MORPH_MODEL_FIELD2 0x40c
#endif

/* Completes a pending animation morph on the character. A finished morph is reported and released,
 * a pending morph stream is created against the current animation, and a plain pending animation
 * stream is attached after its name is resolved. Each completed path clears the entity's animation
 * slot. */
/* ADDRESS: GOLD 0x00403dc0 */
/* ADDRESS: GOLDTL 0x004045c0 */
/* ADDRESS: GOLDDETL 0x00403af0 */
/* ADDRESS: GOLDDE 0x00403dc0 */
void ch_CheckAniMorph(char* obj)
{
	char* entity;
	int cleared;
	D3_ANIMATION_OPTIONS opt;
	char* src;
	char buf[0x60];
	char path[0x200];
	char* anim;
	char* frames;
	char* name;
	int frame;
	int step;
	int d;
	int interp;
	char c;

	cleared = 0;
	src = *(char**) (obj + 0x70);
	entity = *(char**) (obj + 0x34);
	if (src != 0 && (src[0x6d] & 0x20) != 0 && (src[0x74] & 8) == 0 && (obj[0x8c] & 2) == 0) {
		frames = *(char**) (src + 0x68);
		if (frames[0x169] == 0 && (src[0x70] & 3) != 0) {
			d3_ApplyAnimDelta(entity, src, 0, *(int*) src, 3);
		}
		frames = *(char**) (src + 0x68);
		d3_RemoveObjectAnimation(*(char**) (entity + 0x1ec) + 0xf4, frames);
		*(char**) (obj + 0x70) = 0;
	}
	if (*(char**) (obj + 0x7c) != 0) {
		if ((*(char**) (obj + 0x7c))[0x6d] & 0x20) {
			sprintf(buf, "morph_%i", obj);
			d3_RemoveObjectAnimation(*(char**) (entity + 0x1ec) + 0xf4, buf);
			anim = d3_FindAnimByName(buf);
			d3_ReleaseAnim(anim, 1);
			*(char**) (obj + 0x7c) = 0;
			cleared = 1;
		}
		else {
			return;
		}
	}
	anim = *(char**) (obj + 0x80);
	if (anim != 0 && *(char**) (obj + 0x7c) == 0 && *(char**) (obj + 0x70) != 0) {
		src = *(char**) (obj + 0x70);
		frame = *(int*) (anim + 0x150);
		step = frame != -1 ? frame : 0;
		sprintf(buf, "morph_%i", obj);
		frames = *(char**) (*(char**) (obj + 0x70) + 0x68);
		d = *(int*) (*(char**) (*(char**) (obj + 0x80) + 0x15c) + step * 0xc0) -
			*(int*) (*(char**) (frames + 0x15c) + *(int*) *(char**) (obj + 0x70) * 0xc0);
		d = (*(int*) (*(char**) (frames + 0x15c) + (*(int*) (frames + 0x148) - 1) * 0xc0) + d) / 2;
		interp = (float) d + 0.5f;
		if (*(char**) (entity + 0x1cc) != 0) {
			if (d3_CreateMorphAnimation(
					*(char**) (*(char**) (entity + 0x1cc) + MORPH_MODEL_STREAM),
					frames,
					(*(char**) (frames + 0x15c) + *(int*) *(char**) (obj + 0x70) * 0xc0),
					(int) *(char**) (obj + 0x80),
					(int) (*(char**) (*(char**) (obj + 0x80) + 0x15c) + step * 0xc0),
					0,
					buf,
					interp
				)) {
				opt.queue = 1;
				opt.loop = 0;
				opt.reverse = 0;
				opt.mode = 0;
				*(int*) &opt = 0;
				opt.layer = 0x18;
				anim = d3_AttachAnimationToContext(*(char**) (entity + 0x1ec) + 0xf4, buf, opt);
				*(char**) (obj + 0x7c) = anim;
				if (anim != 0) {
					if (d3_GetContextIndex(*(char**) (obj + 0x88)) == 0) {
						*(int*) (*(char**) (obj + 0x7c) + 0x3c) = -1;
					}
					else {
						*(int*) (*(char**) (obj + 0x7c) + 0x3c) = ch_MorphFrameValue;
					}
				}
			}
			else {
				*(char**) (obj + 0x7c) = 0;
			}
		}
		frames = *(char**) (src + 0x68);
		if (frames[0x169] == 0 && (src[0x70] & 3) != 0) {
			d3_ApplyAnimDelta(entity, src, 0, *(int*) src, 3);
		}
		frames = *(char**) (src + 0x68);
		d3_RemoveObjectAnimation(*(char**) (entity + 0x1ec) + 0xf4, frames);
		name = *(char**) (entity + 0x1cc);
		if (name != 0 && *(int*) (name + MORPH_MODEL_FIELD1) != 0 && *(int*) (name + MORPH_MODEL_FIELD2) != 0) {
			ReportMessage("ch_CheckAniMorph(): huston we got a problem...");
		}
		*(char**) (obj + 0x70) = 0;
		return;
	}
	if (anim != 0 && *(char**) (obj + 0x7c) == 0 && *(char**) (obj + 0x70) == 0) {
		/* attach the pending animation stream by name */
		memset(&opt, 0, sizeof(opt));
		*(int*) &opt = 0;
		opt.mode = 1;
		opt.queue = 1;
		c = obj[0x84];
		if (c >= 1) {
			opt.mode = c;
		}
		opt.layer = c == 1 ? 0x18 : 0x08;
		opt.loop = 0;
		opt.reverse = 0;
		*(int*) (anim + 0x14c) = *(int*) (anim + 0x14c) - 1;
		if (d3_FindAnimByName(*(char**) (obj + 0x80)) == 0) {
			sprintf(path, "character/%s/%s.baf", obj + 0x130, *(char**) (obj + 0x80), obj + 0x130);
			d3_LoadAnimStream(path, *(char**) (obj + 0x80), 0);
		}
		anim = d3_AttachAnimationToContext(*(char**) (entity + 0x1ec) + 0xf4, *(char**) (obj + 0x80), opt);
		*(char**) (obj + 0x70) = anim;
		obj[0x85] = -1;
		if (anim != 0) {
			if (d3_GetContextIndex(*(char**) (obj + 0x88)) == 0) {
				*(int*) (*(char**) (obj + 0x70) + 0x3c) = -1;
			}
			else {
				*(int*) (*(char**) (obj + 0x70) + 0x3c) = ch_AttachFrameValue;
			}
			frame = *(int*) ((char*) *(char**) (obj + 0x80) + 0x150);
			if (frame != -1 && cleared != 0) {
				*(int*) *(char**) (obj + 0x70) = frame;
				*(int*) (*(char**) (obj + 0x70) + 4) = frame + 1;
				d3_UpdateObjectAnimPose(*(int*) (obj + 0x34));
			}
		}
		else {
			sprintf(path, "ch_CheckAniMorph(): Could not attach CurrentAnimStream: %s", *(char**) (obj + 0x80));
		}
		*(char**) (obj + 0x80) = 0;
	}
}

/* Loads each named motion of a character that is not loaded yet; walking
 * and cart pulling are loaded looping. */
/* ADDRESS: GOLDDETL 0x00403f30 */
/* ADDRESS: GOLDDE 0x00404200 */
void ch_PreloadCharacterMotions(char* obj, int n, ...)
{
	int i;
	va_list ap;
	char* name;
	char looped;
	D3_ANIMATION_OPTIONS opt;
	char ani[0x100];
	char path[0x100];

	va_start(ap, n);
	for (i = n; i > 0; i--) {
		name = va_arg(ap, char*);
		if (*name == 0) {
			continue;
		}
		looped = 0;
		if (strcmpi(name, "bewegung/gehen") == 0 || strcmpi(name, "bewegung/karren_ziehen") == 0) {
			looped = 1;
		}
		sprintf(path, "character/%s/%s_%s.baf", obj + 0x130, name, obj + 0x130);
		sprintf(ani, "%s_%s", name, obj + 0x130);
		vfs_ToSlashes(ani);
		if (d3_FindAnimByName(ani) != 0) {
			continue;
		}
		d3_LoadAnimStream(path, ani, looped);
		memset(&opt, 0, sizeof(opt));
		opt.queue = 1;
		opt.reverse = 0;
		opt.loop = 1;
		*(int*) &opt = 0;
		opt.layer = 0x18;
		opt.mode = 0;
		d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, ani, opt);
		d3_RemoveObjectAnimation(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, ani);
	}
	va_end(ap);
}

/* --- d3_PreloadLowPolyAnims.c --- */
/* ADDRESS: GOLDTL 0x00404b60 */
/* ADDRESS: GOLDDETL 0x00404090 */
/* ADDRESS: GOLDDE 0x00404360 */
void d3_PreloadLowPolyAnims(char* obj, int n, ...)
{
	D3_ANIMATION_OPTIONS opt;
	int i;
	va_list ap;
	char low[0x100];
	char path[0x100];

	va_start(ap, n);
	for (i = n; i > 0; i--) {
		char* name;
		char* animation;
		name = va_arg(ap, char*);
		if (*name == 0) {
			continue;
		}
		sprintf(path, "lowpolycharacter/%s/%s_%s_LOW.baf", obj + 0x230, name, obj + 0x230);
		sprintf(low, "%s_%s_LOW.baf", name, obj + 0x230);
		vfs_ToSlashes(low);
		animation = d3_FindAnimByName(low);
		memset(&opt, 0, sizeof(opt));
		opt.queue = 1;
		opt.reverse = 0;
		opt.loop = 0;
		*(int*) &opt = 0;
		opt.layer = 8;
		opt.mode = 0;
		if (animation == 0) {
			animation = d3_LoadAnimStream(path, low, 1);
		}
		if (animation != 0) {
			d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, low, opt);
			d3_RemoveObjectAnimation(*(char**) (*(char**) (obj + 0x22c) + 0x1ec) + 0xf4, low);
		}
	}
	va_end(ap);
}

/* Inferred name. The unused native helper reads address 0x34 literally. */
void ch_PreloadModelMotions(char* model, int n, ...)
{
	int i;
	va_list ap;
	char* name;
	D3_ANIMATION_OPTIONS opt;
	char ani[0x100];
	char path[0x100];

	va_start(ap, n);
	for (i = n; i > 0; i--) {
		name = va_arg(ap, char*);
		if (*name == 0) {
			continue;
		}
		sprintf(path, "character/%s/%s_%s.baf", model, name, model);
		sprintf(ani, "%s_%s", name, model);
		vfs_ToSlashes(ani);
		if (d3_FindAnimByName(ani) != 0) {
			continue;
		}
		d3_LoadAnimStream(path, ani, 0);
		memset(&opt, 0, sizeof(opt));
		opt.queue = 1;
		opt.reverse = 0;
		opt.loop = 1;
		*(int*) &opt = 0;
		opt.layer = 0x18;
		opt.mode = 0;
		d3_AttachAnimationToContext(*(char**) (*(char**) 0x34 + 0x1ec) + 0xf4, ani, opt);
		d3_RemoveObjectAnimation(*(char**) (*(char**) 0x34 + 0x1ec) + 0xf4, ani);
	}
	va_end(ap);
}

/* --- ch_AttachAni.c --- */

#if !defined(REBREW_GOLD)
#endif

#if defined(REBREW_GOLD)
/* Gold4045f9 calls the scene-context helper;40460e loads this frame. */
#define d3_GetContextIndex(object) d3_GetContextIndex((char*) (object))
#endif

/* ADDRESS: GOLDTL 0x00404dc0 */
/* ADDRESS: GOLDDETL 0x004041d0 */
/* ADDRESS: GOLDDE 0x004044a0 */
char* ch_AttachAni(char* obj, char* name, unsigned char force)
{
	D3_ANIMATION_OPTIONS opt;
	char* anim;
	char ani[0x110];
	char path[0x110];
	char msg[0x200];

	vfs_ToSlashes(name);
	sprintf(path, "character/%s/%s_%s.baf", obj + 0x130, name, obj + 0x130);
	sprintf(ani, "%s_%s", name, obj + 0x130);
	vfs_ToSlashes(ani);
	if (*name) {
		memset(&opt, 0, sizeof(opt));
		*(int*) &opt = 0;
		opt.layer = (unsigned char) ((force & 1) << 3);
		opt.mode = 0;
		opt.queue = 1;
		opt.layer |= 0x10;
		opt.loop = 1;
		opt.reverse = 1;
		if (!d3_FindAnimByName(ani)) {
			if (strcmp(name, "bewegung/gehen") == 0 || strcmp(name, "bewegung/karren_ziehen") == 0) {
				d3_LoadAnimStream(path, ani, 1);
			}
			else {
				d3_LoadAnimStream(path, ani, 0);
			}
		}
		anim = d3_AttachAnimationToContext(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, ani, opt);
		if (!anim) {
			sprintf(msg, "ch_AttachAni(): Could not attach ani: %s", name);
			return 0;
		}
		if (d3_GetContextIndex((void*) *(int*) (obj + 0x88)) == 0) {
			((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = -1;
		}
		else {
#if defined(REBREW_GOLDDETL)
			int frame = ch_AttachFrameValue;
#else
			int frame = ch_AttachFrameValue;
#endif
			((D3_BUILDING_ANIM_SLOT*) anim)->f_3c.s32 = frame;
		}
	}
	*(char**) (obj + 0x70) = anim;
	obj[0x85] = -1;
	return anim;
}
#undef d3_GetContextIndex

/* --- ch_FinishAnimation.c --- */

/* Finish the animation parked on the object. A fresh clip is started when none is running and the
 * event has no follow-up; otherwise the clip is closed and the call returns -1. The flag-clear path
 * reloads the clip into its own local and branches to the byte return on the nonzero side: that
 * keeps the null test, the far jne back to the byte return, and a separate copy of the -1 epilogue. */

/* ADDRESS: GOLDTL 0x00404f60 */
/* ADDRESS: GOLDDETL 0x00404370 */
/* ADDRESS: GOLDDE 0x00404640 */
int ch_FinishAnimation(char* ev)
{
	char* obj;
	char* an;
	char* an2;
	char* frames;

	obj = *(char**) (ev + 0x14);
	an = *(char**) (obj + 0x70);
	if (an == 0) {
		if (*(int*) (ev + 0xc) == 0) {
			*(char**) (obj + 0x70) = ch_AttachMotion(obj, (unsigned char) ev[9]);
		byte_ret:
			return (unsigned char) ev[0x10];
		}
		an = *(char**) (obj + 0x70);
		if (an == 0) {
			goto fail;
		}
	}
	if ((an[0x6d] & 0x20) != 0) {
		frames = *(char**) (an + 0x68);
		if (frames[0x169] == 0 && (an[0x70] & 3) != 0) {
			d3_ApplyAnimDelta(*(char**) (obj + 0x34), an, 0, *(int*) an, 3);
		}
		if ((obj[0x8c] & 2) != 0) {
			goto clear_anim;
		}
		d3_RemoveObjectAnimation(
			*(char**) (*(char**) (*(char**) (ev + 0x14) + 0x34) + 0x1ec) + 0xf4,
			*(char**) (*(char**) (obj + 0x70) + 0x68)
		);
		*(char**) (obj + 0x70) = 0;
		return -1;
	}
	an = *(char**) (obj + 0x70);
	if (an == 0) {
		goto fail;
	}
	if (ev[0x190] != 0) {
		frames = *(char**) (an + 0x68);
		if (frames[0x169] == 0 && (an[0x70] & 3) != 0) {
			d3_ApplyAnimDelta(*(char**) (obj + 0x34), an, 0, *(int*) an, 3);
		}
		if ((obj[0x8c] & 2) != 0) {
			goto clear_anim;
		}
		d3_RemoveObjectAnimation(
			*(char**) (*(char**) (*(char**) (ev + 0x14) + 0x34) + 0x1ec) + 0xf4,
			*(char**) (*(char**) (obj + 0x70) + 0x68)
		);
	clear_anim:
		*(char**) (obj + 0x70) = 0;
		return -1;
	}
	an2 = *(char**) (obj + 0x70);
	if (an2 == 0) {
		goto fail;
	}
	goto byte_ret;
fail:
	return -1;
}

/* --- character.c --- */
#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_script.h"
#endif

#ifndef REBREW_SERVER
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif

/* ADDRESS: GOLDDETL 0x00404490 */
/* ADDRESS: GOLDDE 0x00404760 */
CH_QUEUE_SLOT* ch_GetFreeQueueEntry(void)
{
	int i;

	for (i = 0; i < 2000;) {
		if (((CH_QUEUE_SLOT*) ch_ActionQueuePool)[i++].belegt == 0) {
			break;
		}
	}
	if (i >= 2000) {
		return 0;
	}
	return &((CH_QUEUE_SLOT*) ch_ActionQueuePool)[i - 1];
}

/* ADDRESS: GOLDDETL 0x004044d0 */
/* ADDRESS: GOLDDE 0x004047a0 */
int ch_RemoveQueueEntry(char* task)
{
	char* next;
	char* previous;
	char* owner;

	if (task == 0) {
		return 0;
	}
	next = *(char**) (task + 0x28);
	if (next == 0) {
		owner = *(char**) (task + 0x14);
		if (owner != 0 && task == *(char**) (owner + 0x128)) {
			*(char**) (owner + 0x128) = next;
			goto clear;
		}
	}
	previous = *(char**) (task + 0x24);
	if (previous != 0) {
		*(char**) (previous + 0x28) = next;
	}
	next = *(char**) (task + 0x28);
	if (next != 0) {
		*(char**) (next + 0x24) = previous;
	}
	if (previous == 0) {
		owner = *(char**) (task + 0x14);
		if (owner != 0) {
			*(char**) (owner + 0x128) = next;
		}
	}
clear:
	memset(task, 0, 0x194);
	return 1;
}

#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDETL 0x00404540 */
/* ADDRESS: GOLDDE 0x00404810 */
int ch_ClearActionQueue(void* character)
{
	void* e;

	e = *(void**) ((char*) character + 0x128);
	while (e != 0) {
		if (*((char*) e + 9) == 0x2d && *(int*) ((char*) e + 0xf4) != 0) {
			m_FreeTracked((void*) *(int*) ((char*) e + 0xf4));
			*(int*) ((char*) e + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(e);
		e = *(void**) ((char*) character + 0x128);
	}
	return 1;
}

/* --- ch_ValidateActionLinks.c --- */

/* ADDRESS: GOLDTL 0x00405180 */
/* ADDRESS: GOLDDETL 0x00404590 */
/* ADDRESS: GOLDDE 0x00404860 */
void ch_ValidateActionLinks(void* owner, void* action)
{
	void* action_cursor;
	void* neighbor_action;

	if (action != *(void**) ((char*) owner + 0x128)) {
		if (*(int*) ((char*) action + 0x24) == 0) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			__asm {
				int 3 ; breakpoint trap
			}
#endif
		}
		neighbor_action = *(void**) ((char*) action + 0x28);
		if (neighbor_action != 0 && *(void**) ((char*) neighbor_action + 0x24) != action) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			__asm {
				int 3 ; breakpoint trap
			}
#endif
		}
	}
	action_cursor = *(void**) ((char*) owner + 0x128);
	while (action_cursor != 0) {
		neighbor_action = *(void**) ((char*) action_cursor + 0x28);
		if (neighbor_action != 0 && *(void**) ((char*) neighbor_action + 0x14) != owner) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			__asm {
				int 3 ; breakpoint trap
			}
#endif
		}
		action_cursor = *(void**) ((char*) action_cursor + 0x28);
	}
}

/* Original character.c placement is inferred from the ch_ subsystem. */

/* ADDRESS: GOLDDETL 0x004045e0 */
/* ADDRESS: GOLDDE 0x004048b0 */
char* ch_InsertAction(char* object, char* position, int kind, ...)
{
	/* Native initializes this fallback value only for an unregistered kind. */
	int original_kind;
	CH_ACTION_RECORD* action;
	char* previous;
	int i;
	va_list arguments;

	if (position == 0) {
		return 0;
	}
	if (ch_ActionDefinitions[kind].handler == 0) {
		original_kind = kind;
		kind = 0;
	}
	action = (CH_ACTION_RECORD*) ch_GetFreeQueueEntry();
	if (action == 0) {
		ReportMessage("ch_InsertAction(): Could not ch_GetFreeQueueEntry()");
		return 0;
	}
	previous = *(char**) (position + 0x24);
	*(char**) (position + 0x24) = (char*) action;
	action->vorherige = previous;
	action->naechste = position;
	if (previous != 0) {
		*(char**) (previous + 0x28) = (char*) action;
	}
	else {
		*(char**) (*(char**) (position + 0x14) + 0x128) = (char*) action;
	}
	action->ausfuehren.s32 = ch_ActionDefinitions[kind].handler;
	action->besitzer = object;
	action->art.c = kind;
	action->zustand = 0;
	va_start(arguments, kind);
	for (i = 0; i < ch_ActionDefinitions[(unsigned char) action->art.c].param; i++) {
		((int*) (((char*) action) + 0x30))[i] = va_arg(arguments, int);
	}
	va_end(arguments);
	if (kind == 0x33) {
		i = -1;
		if ((action->parameter == 0 && action->unbekannt_034 != i) ||
			(action->parameter != 0 && action->unbekannt_034 == i)) {
			ReportMessage("ch_InsertAction(): move2universe: invalid combination of ids and universeindex");
			ch_RemoveQueueEntry((char*) action);
			return 0;
		}
	}
	else if (kind == 0x2d) {
		int x;
		int y;
		int universe;

		if ((x = action->parameter) < 0 || x > 256 || (y = action->unbekannt_034) < 0 || y > 256 ||
			(universe = action->unbekannt_038) < 0 || universe > 64 ||
			d3_Universes[universe * ch_UNIVERSE_STRIDE + 0x3d5] != 0) {
			ch_RemoveQueueEntry((char*) action);
			return 0;
		}
		if (*(int*) (*(char**) (object + 0x88) + 0xb0) != 0 &&
			(x > *(int*) (d3_Universes + universe * ch_UNIVERSE_STRIDE + 0xb4) ||
			 y > *(int*) (d3_Universes + universe * ch_UNIVERSE_STRIDE + 0xb4))) {
			ch_RemoveQueueEntry(position);
			return 0;
		}
	}
	else if (kind == 0) {
		action->parameter = original_kind;
	}
	action->merkmale.c = 0;
	ch_ValidateActionLinks(object, action);
	return (char*) action;
}

#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/d3/client_scene_loader.h"

/* Drops an object onto the ground of its map cell; returns the cell type. */
/* ADDRESS: GOLDDETL 0x004047b0 */
/* ADDRESS: GOLDDE 0x00404a80 */
int ch_PlaceOnGround(void* object, int force)
{
	char* obj;
	char* map;
	char* node;
	int cell;
	int result;
	int row;
	int col;
	float height;
	float pos[4];

	obj = object;
	map = (char*) d3sm_GetObjectSuperMap(obj);
	node = *(char**) (obj + 0x34);
	result = 0;
	if (map != 0) {
		*(int*) &pos[0] = *(int*) (node + 0x4c);
		*(int*) &pos[1] = *(int*) (node + 0x50);
		*(int*) &pos[2] = *(int*) (node + 0x54);
		if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height)) {
			cell = *(int*) (((D3SM_MAP_RECORD*) map)->f_24.p + (((D3SM_MAP_RECORD*) map)->f_20 * row + col) * 0x1c);
			if (force != 0 || (cell != 0 && cell != 0xd)) {
				if (*(int*) (*(char**) (obj + 0x88) + 0xac) != 0) {
					d3_GetFloorHeight(*(char**) (*(char**) (obj + 0x88) + 0xac), pos, 1, &col, &row, &height);
				}
				if (d3_GetContextIndex(*(void**) (obj + 0x88)) == 0) {
					pos[1] = height + 3.0f;
				}
				else {
					pos[1] = height;
				}
				d3_SetNodePosition(node, (int*) pos);
			}
			result = cell;
		}
		else {
			result = 0;
		}
	}
	return result;
}

/* ADDRESS: GOLDDETL 0x004048c0 */
/* ADDRESS: GOLDDE 0x00404b90 */
int ch_ExecuteAction(char* e)
{
	CH_ACTION* t;
	char* s;

	if (*(CH_ACTION**) (e + 0x128) == 0) {
		return 0;
	}
	t = *(CH_ACTION**) (e + 0x128);
	if (t != 0 && t->besitzer != 0 && t->ausfuehren != 0) {
		t->ausfuehren(t);
		t->zustand++;
		if (t->abschluss != 0) {
			s = *(char**) (e + 0x70);
			if (s != 0 && *(int*) (e + 0x80) == 0 && (int) e[0x85] != *(unsigned char*) (s + 0x6c) &&
				*(int*) s >= (int) t->stufe) {
				t->abschluss(t);
				e[0x85] = *(*(char**) (e + 0x70) + 0x6c);
			}
		}
	}
	return 1;
}

#undef ch_UNIVERSE_STRIDE
#endif

/* --- ch_animation_camera.c --- */
void d3_DeactivateObjectAnimation(char*, const char*);
void d3_SetObjectAnimationActive(char*, char*, char);

/* ADDRESS: GOLDTL 0x00405540 */
/* ADDRESS: GOLDDETL 0x00404950 */
/* ADDRESS: GOLD 0x00404c20 */
/* ADDRESS: GOLDDE 0x00404c20 */
void ch_SetAnimationPaused(unsigned char* object, int paused)
{
	unsigned char* animation;

	if (*(void**) (object + 0x128) == 0) {
		return;
	}
	animation = *(unsigned char**) (object + 0x70);
	if (animation == 0) {
		return;
	}
	if (paused) {
		d3_DeactivateObjectAnimation(
			*(char**) (*(char**) (object + 0x34) + 0x1ec) + 0xf4,
			*(const char**) (animation + 0x68)
		);
		*(unsigned short*) (object + 0x8c) |= 4;
	}
	else {
		d3_SetObjectAnimationActive(
			*(char**) (*(char**) (object + 0x34) + 0x1ec) + 0xf4,
			*(char**) (animation + 0x68),
			1
		);
		*(unsigned short*) (object + 0x8c) &= ~4;
	}
}

/* Returns the camera offset and rotation for one of the four character
 * views, relative to the character's node. */
/* ADDRESS: GOLDDETL 0x004049b0 */
/* ADDRESS: GOLDDE 0x00404c80 */
void ch_GetCameraView(char* obj, int view, float* pos, float* rot)
{
	if (obj == 0) {
		return;
	}
	switch (view) {
	case 0:
		pos[0] = -3.0f;
		pos[1] = 63.0f;
		pos[2] = 36.0f;
		rot[1] = 3.14159274f;
		rot[0] = 0.0f;
		rot[2] = 0.0f;
		break;
	case 1:
		pos[0] = -10.0f;
		pos[1] = 63.0f;
		pos[2] = -14.0f;
		rot[0] = 0.0872664675f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		break;
	case 2:
		pos[0] = 10.0f;
		pos[1] = 63.0f;
		pos[2] = -14.0f;
		rot[0] = 0.0872664675f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		break;
	case 3:
		pos[0] = 0.0f;
		pos[1] = 65.0f;
		pos[2] = 0.0f;
		rot[1] = 0.0f;
		rot[0] = 0.0f;
		rot[2] = 0.0f;
		break;
	}
	if (obj[0x8c] & 0x10) {
		pos[1] = (pos[1] - 15.0);
	}
	d3_TransformToWorldSpace(*(char**) (obj + 0x34), pos, pos);
	rot[0] = *(float*) (*(char**) (obj + 0x34) + 0x84) + rot[0];
	rot[1] = *(float*) (*(char**) (obj + 0x34) + 0x88) + rot[1];
	rot[2] = *(float*) (*(char**) (obj + 0x34) + 0x8c) + rot[2];
}

/* --- ch_SetCameraView.c --- */

/* ADDRESS: GOLDDETL 0x00404ab0 */
/* ADDRESS: GOLDDE 0x00404d80 */
void ch_SetCameraView(char* object, int view)
{
	float a[3];
	float b[4];

	ch_GetCameraView(object, view, b, a);
	d3_SetObjectRotation(d3_ActiveCamera, a);
	d3_SetNodePosition(d3_ActiveCamera, b);
}

/* --- ch_AnimateCameraView.c --- */
void d3_FreeObjectAnimation(void*);
void d3_AnimateObjectTransform(char*, float*, float*, int, int);

/* ADDRESS: GOLDDETL 0x00404b00 */
/* ADDRESS: GOLDDE 0x00404dd0 */
void ch_AnimateCameraView(char* object, int view, int mode)
{
	float rotation[3];
	float position[4];

	if (object != 0) {
		ch_GetCameraView(object, view, position, rotation);
		d3_FreeObjectAnimation(d3_ActiveCamera);
		d3_CameraAnimating = 0;
		d3_ActiveCameraAnimation = 0;
		d3_AnimateObjectTransform(d3_ActiveCamera, position, rotation, mode, 0x28);
	}
}

/* --- ch_StepToTargetPosition.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00405760 */
void ch_StepToTargetPosition(unsigned char* e)
{
	float v[4];
	float x;
	float y;
	float sy;
	float sz;
	char* p;

	if (e[0x110] == 0) {
		return;
	}
	p = *(char**) (e + 0x34);
	x = *(float*) (p + 0x4c);
	y = *(float*) (p + 0x50);
	*(int*) &v[2] = *(int*) (p + 0x54);
	v[0] = x + *(float*) (p + 0x78);
	sy = y + *(float*) (p + 0x7c);
	sz = v[2] + *(float*) (p + 0x80);
	v[0] = *(float*) (e + 0x114) - v[0];
	v[1] = *(float*) (e + 0x118) - sy;
	v[2] = *(float*) (e + 0x11c) - sz;
	d3_NormalizeVector(v);
	p = *(char**) (e + 0x34);
	v[0] *= 0.4f;
	v[1] *= 0.4f;
	v[2] *= 0.4f;
	v[0] += *(float*) (p + 0x78);
	v[1] += *(float*) (p + 0x7c);
	v[2] += *(float*) (p + 0x80);
	d3_SetObjectOffset(p, (int*) v);
	p = *(char**) (e + 0x34);
	v[0] += *(float*) (p + 0x4c);
	v[1] += *(float*) (p + 0x50);
	v[2] += *(float*) (p + 0x54);
	if (e[0x110] > 0) {
		e[0x110]--;
	}
	if (CompareVector3WithinTolerance(v, (float*) (e + 0x114), 0.4f) == 0) {
		return;
	}
	e[0x110] = 0;
	*(float*) (e + 0x114) = d3_ZeroVec4[0];
	*(float*) (e + 0x118) = d3_ZeroVec4[1];
	*(float*) (e + 0x11c) = d3_ZeroVec4[2];
	d3_SetObjectOffset(*(char**) (e + 0x34), (int*) d3_ZeroVec4);
	d3_SetNodePosition(*(char**) (e + 0x34), v);
}
#endif

/* --- ch_RandomIndex.c --- */

/* ADDRESS: GOLDDETL 0x00404b70 */
/* ADDRESS: GOLDDE 0x00404e40 */
int ch_RandomIndex(unsigned short si)
{
	int r;
	r = 0;
	if (si != 0) {
		r = rand() % (si & 0xffff);
	}
	return r;
}

/* --- ch_BackupGrid.c --- */
/* SIZE 0x1c */
typedef struct {
	int cell_type;
	int pad[6];
} Cell;

typedef struct {
	char pad0[0x20];
	int side_length;
	Cell* cells;
} Grid;

extern char tp_ch_PathGrid[];

/* ADDRESS: GOLDDETL 0x00404b90 */
/* ADDRESS: GOLDDE 0x00404e60 */
void ch_BackupGrid(Grid* grid_view)
{
	int* backup_layer;
	int column;
	int row;

	if ((*(Grid**) tp_ch_PathGrid) == grid_view) {
		backup_layer = ch_GridBackupLayerA;
	}
	else if (*(Grid**) (((char*) d3_ActiveScene) + 0xb0) == grid_view) {
		backup_layer = ch_GridBackupLayerB;
	}
	else {
		return;
	}
	for (column = 0; column < grid_view->side_length; column++) {
		for (row = 0; row < grid_view->side_length; row++) {
			backup_layer[grid_view->side_length * row + column] =
				grid_view->cells[grid_view->side_length * row + column].cell_type;
		}
	}
}

/* --- ch_RestoreGridRegion.c --- */

/* ADDRESS: GOLDDETL 0x00404c00 */
/* ADDRESS: GOLDDE 0x00404ed0 */
void ch_RestoreGridRegion(Grid* grid_view)
{
	int* backup_layer;
	int column;
	int row;

	if ((*(Grid**) tp_ch_PathGrid) == grid_view) {
		backup_layer = ch_GridBackupLayerA;
	}
	else if (*(Grid**) (((char*) d3_ActiveScene) + 0xb0) == grid_view) {
		backup_layer = ch_GridBackupLayerB;
	}
	else {
		return;
	}
	ch_DirtyGridMinX = ch_DirtyGridMinX < 0 ? 0 : ch_DirtyGridMinX;
	if (grid_view->side_length < ch_DirtyGridMaxX) {
		ch_DirtyGridMaxX = grid_view->side_length;
	}
	ch_DirtyGridMinY = ch_DirtyGridMinY < 0 ? 0 : ch_DirtyGridMinY;
	if (grid_view->side_length < ch_DirtyGridMaxY) {
		ch_DirtyGridMaxY = grid_view->side_length;
	}
	for (column = ch_DirtyGridMinX; column < ch_DirtyGridMaxX; column++) {
		for (row = ch_DirtyGridMinY; row < ch_DirtyGridMaxY; row++) {
			grid_view->cells[grid_view->side_length * row + column].cell_type =
				backup_layer[grid_view->side_length * row + column];
		}
	}
	ch_DirtyGridMinX = grid_view->side_length;
	ch_DirtyGridMaxX = 0;
	ch_DirtyGridMinY = grid_view->side_length;
	ch_DirtyGridMaxY = 0;
}

/* --- ch_MarkGridDiamond.c --- */

#if defined(REBREW_GOLD)
/* Gold404fd2..404fe3 select a 992-byte scene record, TL uses988. */
#define GRID_CONTEXT_POINTER_STRIDE 248
#else
#define GRID_CONTEXT_POINTER_STRIDE 247
#endif

/* ADDRESS: GOLDTL 0x00405a50 */
/* ADDRESS: GOLDDETL 0x00404cf0 */
/* ADDRESS: GOLDDE 0x00404fc0 */
int ch_MarkGridDiamond(int center_x, int center_y, int scene_index, int cell_type, int radius)
{
	Grid* grid_view;
	int radius_offset = 0;
	int row;
	int row_end;
	int column;
	int column_end;
	int row_distance;
	int column_half_span;

	grid_view = ((Grid**) tp_ch_PathGrid)[(scene_index & 0xff) * GRID_CONTEXT_POINTER_STRIDE];
	if (((Grid**) tp_ch_PathGrid)[0] != grid_view && *(Grid**) (d3_ActiveScene + 0xb0) != grid_view) {
		return 0;
	}
	if (grid_view == 0) {
		return 0;
	}
	for (; radius_offset < grid_view->side_length; radius_offset++) {
		if (radius_offset >= radius) {
			break;
		}
		row_end = grid_view->side_length - 2 < center_y + radius_offset ? grid_view->side_length - 2
																		: center_y + radius_offset;
		row = center_y - radius_offset < 1 ? 1 : center_y - radius_offset;
		for (; row <= row_end; row++) {
			row_distance = abs(center_y - row);
			column_half_span = radius_offset - row_distance;
			column_end = grid_view->side_length - 2 < center_x + column_half_span ? grid_view->side_length - 2
																				  : center_x + column_half_span;
			column = center_x - column_half_span;
			if (column < 1) {
				column = 1;
			}
			for (; column <= column_end; column++) {
				if (row >= 1 && row < grid_view->side_length - 1 && column >= 1 &&
					column < grid_view->side_length - 1) {
					grid_view->cells[grid_view->side_length * row + column].cell_type = cell_type;
				}
			}
		}
	}
	if (center_x - radius < ch_DirtyGridMinX) {
		ch_DirtyGridMinX = center_x - radius;
	}
	if (center_x + radius > ch_DirtyGridMaxX) {
		ch_DirtyGridMaxX = center_x + radius + 1;
	}
	if (center_y - radius < ch_DirtyGridMinY) {
		ch_DirtyGridMinY = center_y - radius;
	}
	if (center_y + radius > ch_DirtyGridMaxY) {
		ch_DirtyGridMaxY = center_y + radius + 1;
	}
	return 1;
}

/* --- ch_MarkGridDiamondAtPos.c --- */
#if !defined(REBREW_GOLD)

int ch_MarkGridDiamondAtPos(int key, unsigned char id, int x, int y)
{
	int a;
	int b;
	int c;
	int rec;

	rec = ((int*) tp_ch_PathGrid)[id * 247];
	if (rec != 0 && d3sm_3D2SuperMap((void*) rec, (void*) key, &a, &b, (float*) &c)) {
		return ch_MarkGridDiamond(a, b, (unsigned char) id, x, y);
	}
	return -1;
}
#endif

/* --- ch_SelectNearbyPosition.c --- */

unsigned short gm_RandomMod(int);
char d3_GridPointToWorld(char*, int, int, float*);

/* Places a marker on a free cell near a position of the current room map. */
/* ADDRESS: GOLD 0x00405160 */
/* ADDRESS: GOLDTL 0x00405c70 */
/* ADDRESS: GOLDDETL 0x00404ea0 */
/* ADDRESS: GOLDDE 0x00405160 */
int ch_SelectNearbyPosition(float* pos, int marker)
{
	char* map;
	int col;
	int row;
	float height;
	int x;
	int y;

	map = *(char**) (((char*) d3_ActiveScene) + 0xb0);
	if (map == 0) {
		return 0;
	}
	d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height);
	x = gm_RandomMod(10) + col - 4;
	y = gm_RandomMod(10) + row - 4;
	if (*(int*) (map + 0x20) - 2 < x) {
		x = *(int*) (map + 0x20) - 2;
	}
	if (x < 2) {
		x = 2;
	}
	if (*(int*) (map + 0x20) - 2 < y) {
		y = *(int*) (map + 0x20) - 2;
	}
	if (y < 2) {
		y = 2;
	}
	if (ch_FindWalkableCell(map, pos, pos, x, y, &x, &y, 600, 0)) {
		d3_GridPointToWorld(map, x, y, (float*) marker);
	}
	else {
		d3_GridPointToWorld(map, col, row, (float*) marker);
	}
	return 1;
}

/* --- ch_FindNearbyCharacters.c --- */

/* ADDRESS: GOLDDETL 0x00404fa0 */
/* ADDRESS: GOLDDE 0x00405260 */
int ch_FindNearbyCharacters(char* self, char** out, float range)
{
	int count;
	char** p;
	char* e;
	char* t;
	char* n;

	count = 0;
	p = ((char**) ch_CharacterSlots);
	do {
		if (count >= 16) {
			break;
		}
		e = *p;
		if (e != 0 && self != e && *(int*) (self + 0x88) == *(int*) (e + 0x88) &&
			*(int*) (self + 0x2c) == *(int*) (e + 0x2c)) {
			t = *(char**) (e + 0x128);
			if (t == 0 || t[9] != 0x2d) {
				n = *(char**) (e + 0x34);
				if (*(int*) (n + 0x218) != 1 ||
					(*(char**) (e + 0x22c) != 0 && *(int*) (*(char**) (e + 0x22c) + 0x218) != 1)) {
					if (CompareVector3WithinTolerance(
							(float*) (*(char**) (self + 0x34) + 0x4c),
							(float*) (n + 0x4c),
							range
						)) {
						out[count] = *p;
						count++;
					}
				}
			}
		}
		p++;
	} while ((int) p < (int) (((char**) ch_CharacterSlots) + 0x300));
	return count;
}

/* --- ch_Update.c --- */
char* ch_CreateAction(char* e, int kind, ...);

#if defined(REBREW_GOLD)
#define CH_UPDATE_FLAG_OFF 0x96d
#define CH_UPDATE_SCENE_OFF 0x208
#else
#define CH_UPDATE_FLAG_OFF 0x163d
#define CH_UPDATE_SCENE_OFF 0x20c
#endif

/* ADDRESS: GOLDDETL 0x00405050 */
/* ADDRESS: GOLDDE 0x00405310 */
int ch_Update(void)
{
	char** p;
	char* t;
	char* map;
	unsigned short f;
	int row;
	int col;
	float height;
	float pos[4];
	char* list[32];

	ch_UpdateTime = gm_GameTicks;
	ch_FootstepVoicesThisFrame = 0;
	if (ch_SkipUpdateFlag == 0) {
		return 0;
	}
	if (ch_PathGridSceneCache != (char*) d3_ActiveScene || ch_RenderContextSceneCache != (char*) d3_ActiveScene) {
		if (*(char**) tp_ch_PathGrid != 0 && ch_PathGridSceneCache != (char*) d3_ActiveScene) {
			ch_BackupGrid(*(Grid**) tp_ch_PathGrid);
			ch_PathGridSceneCache = (char*) d3_ActiveScene;
		}
		if (d3_ActiveScene != 0 && d3_CurrentContextIndex != 0 && *(char**) ((char*) d3_ActiveScene + 0xb0) != 0 &&
			ch_RenderContextSceneCache != (char*) d3_ActiveScene) {
			ch_BackupGrid(*(Grid**) ((char*) d3_ActiveScene + 0xb0));
			ch_RenderContextSceneCache = (char*) d3_ActiveScene;
		}
	}
	for (p = (char**) ch_CharacterSlots; (int) p < (int) (ch_CharacterSlots + 0x300); p++) {
		if (*p == 0 || (*(*p + 0x8c) & 4) != 0) {
			continue;
		}
		t = *(char**) (*p + 0x128);
		ch_CheckAniMorph(*p);
		if (t != 0) {
			if ((*(*p + 0x8d) & 0x20) != 0 && *(char**) (*p + 0x70) != 0) {
				d3_RemoveObjectAnimation(
					*(char**) (*(char**) (*p + 0x34) + 0x1ec) + 0xf4,
					*(char**) (*(char**) (*p + 0x70) + 0x68)
				);
				*(char**) (*p + 0x70) = 0;
				*(*p + 0x8d) &= 0xdf;
			}
			ch_ExecuteAction(*p);
		}
		else if (
			*(char**) (*p + 0x88) == (char*) d3_ActiveScene && (f = *(unsigned short*) (*p + 0x8c), (f & 0x32) == 0) &&
			(f & 0x8000) == 0 && *(int*) (*p + 0x124) == 0
		) {
			if (ch_FindNearbyCharacters(*p, list, 20.0f) != 0) {
				map = (char*) d3sm_GetObjectSuperMap(*p);
				ch_SelectNearbyPosition((float*) (*(char**) (*p + 0x34) + 0x4c), (int) pos);
				if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height)) {
					ch_CreateAction(*p, 0x2d, col, row, d3_CurrentContextIndex);
				}
			}
		}
		else {
			*(*p + 0x8c) &= 0xf7;
		}
		if (*(int*) (*p + 0x124) != 0) {
			ch_UpdateAttachedModelPosition(*p, 0);
		}
		if (*(int*) (*p + 0x22c) != 0) {
			ch_Updatelowpoly(*p);
		}
		if (t == 0 && (char*) d3_ActiveScene == *(char**) (*p + 0x88) && d3_CurrentContextIndex != 0 &&
			*(int*) (*p + 0x70) == 0) {
			f = *(unsigned short*) (*p + 0x8c);
			if ((f & 0x1000) != 0 && (f & 2) == 0 &&
				(*(*(char**) (*(char**) (*p + 0x34) + 0x1ec) + CH_UPDATE_FLAG_OFF) & 0x40) == 0) {
				if ((f & 0x10) != 0) {
					ch_AttachAni(*p, "sitzend/sitz_newnoise", 0);
					if (*(char**) (*p + 0x70) != 0) {
						*(*(char**) (*p + 0x70) + 0x6c) = 0;
						*(*(char**) (*p + 0x70) + 0x6d) &= 0xef;
						*(*p + 0x8d) |= 0x20;
					}
					else {
						*(*p + 0x8d) &= 0xef;
					}
				}
				else {
					ch_AttachAni(*p, "stehen/stehen_newnoise", 0);
					if (*(char**) (*p + 0x70) != 0) {
						*(*(char**) (*p + 0x70) + 0x6c) = 0;
						*(*(char**) (*p + 0x70) + 0x6d) &= 0xef;
						*(*p + 0x8d) |= 0x20;
					}
					else {
						*(*p + 0x8d) &= 0xef;
					}
				}
			}
		}
		if (*p != 0 && *(int*) (*p + 0x88) != *(int*) (*(char**) (*p + 0x34) + CH_UPDATE_SCENE_OFF)) {
			ReportMessage("ch_Update(): invalid c->universe!");
		}
	}
	ch_UpdateFades();
	ch_LastUpdateTime = gm_GameTicks;
	return 1;
}

#ifndef REBREW_SERVER
/* ADDRESS: GOLDDETL 0x00405350 */
/* ADDRESS: GOLDDE 0x00405610 */
int ch_CancelActionQueue(char* e)
{
	CH_ACTION* t;

	if (e == 0) {
		return 0;
	}
	t = *(CH_ACTION**) (e + 0x128);
	if (t == 0) {
		return 0;
	}
	t->cancel_requested = 1;
	while (t->naechste != 0) {
		ch_RemoveQueueEntry((char*) t->naechste);
	}
	if ((*(unsigned char*) (e + 0x8c) & 0x10) != 0) {
		ch_QueueStandUpAnimation(e, "sitzend/aufstehen");
	}
	return 1;
}

#endif

/* --- ch_CancelActionQueueWithMotion.c --- */
#if !defined(REBREW_GOLD)

int ch_CancelActionQueueWithMotion(char* e)
{
	CH_ACTION* t;

	if (e == 0) {
		return 0;
	}
	t = *(CH_ACTION**) (e + 0x128);
	if (t == 0) {
		return 0;
	}
	t->cancel_requested = 1;
	while (t->naechste != 0) {
		ch_RemoveQueueEntry((char*) (t->naechste));
	}
	if (t->art == 0x2e) {
		if (*(int*) (e + 0x70) != 0) {
			d3_RemoveObjectAnimation(
				*(char**) (*(char**) (e + 0x34) + 0x1ec) + 0xf4,
				*(char**) (*(char**) (e + 0x70) + 0x68)
			);
			*(int*) (e + 0x70) = 0;
		}
		ch_RemoveQueueEntry((char*) (t));
	}
	if ((*(unsigned char*) (e + 0x8c) & 0x10) != 0) {
		ch_ClearSitting((unsigned char*) e);
	}
	return 1;
}
#endif

/* --- ch_DeclareAction.c --- */

/* SIZE 0x4c */
typedef CH_ACTION_DECLARATION Entry;

/* ADDRESS: GOLDDETL 0x004053b0 */
/* ADDRESS: GOLDDE 0x00405670 */
int ch_DeclareAction(int idx, void* handler, unsigned char kind, const char* name, int param)
{
	if (idx > 0x3f) {
		return 0;
	}
	if (ch_ActionDefinitions[idx].handler != 0) {
		ReportMessage("ch_DeclareAction:Function already declared!");
		return 0;
	}
	ch_ActionDefinitions[idx].handler = (int) handler;
	ch_ActionDefinitions[idx].kind = kind;
	ch_ActionDefinitions[idx].param = param;
	strcpy(ch_ActionDefinitions[idx].name, name);
	return 1;
}

/* --- ch_ExecPlayAnimation.c --- */

/* ADDRESS: GOLDDETL 0x00405420 */
/* ADDRESS: GOLDDE 0x004056e0 */
void ch_ExecPlayAnimation(CH_ACTION* t)
{
	char* e;
	char* s;

	e = t->besitzer;
	if (t->cancel_requested != 0 && *(char**) (e + 0x70) != 0 && *(unsigned char*) (*(char**) (e + 0x70) + 0x6c) > 2) {
		*(unsigned char*) (*(char**) (e + 0x70) + 0x6c) = 2;
	}
	if (t->zustand == 0) {
		if (t->parameter == -1) {
			*(unsigned short*) (e + 0x8c) |= 2;
		}
		ch_LoadCharacterMotion(e, t->name, t->parameter < 1 ? 1 : t->parameter);
	}
	else if (t->cancel_requested != 0 || t->parameter != -1) {
		if (t->parameter == -1) {
			*(unsigned short*) (e + 0x8c) &= ~2;
		}
		if (ch_IsAnimationFinished(e)) {
			ch_RemoveQueueEntry((char*) (t));
			ch_CheckAniMorph(e);
		}
	}
	s = *(char**) (e + 0x70);
	if (s != 0 && t->unbekannt_178 != flt_0_0) {
		*(float*) (s + 0x60) = t->unbekannt_178;
	}
}

/* --- ch_QueuePlayAnimation.c --- */

void ch_ExecPlayAnimation(CH_ACTION* t);

/* ADDRESS: GOLDDETL 0x004054e0 */
/* ADDRESS: GOLDDE 0x004057a0 */
int ch_QueuePlayAnimation(char* e, const char* name, int param)
{
	CH_ACTION* t;

	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->parameter = param;
	t->besitzer = e;
	t->zustand = 0;
	t->ausfuehren = ch_ExecPlayAnimation;
	t->art = 0x2e;
	t->unbekannt_178 = 1.0f;
	t->naechste = 0;
	t->merkmale = 0;
	strcpy(t->name, name);
	return 1;
}

/* --- ch_NewAnimationAction.c --- */

/* ADDRESS: GOLDDETL 0x00405550 */
/* ADDRESS: GOLDDE 0x00405810 */
char* ch_NewAnimationAction(int actor, char* s, int param, float speed)
{
	CH_ACTION_RECORD* e;

	e = (CH_ACTION_RECORD*) ch_NewAction((char*) actor);
	if (e == 0) {
		return (char*) e;
	}
	e->parameter = param;
	e->ausfuehren.vp = (void*) ch_ExecPlayAnimation;
	e->art.c = 0x2e;
	e->unbekannt_178 = 1.0f;
	e->naechste = 0;
	e->merkmale.c = 0;
	strcpy(((char*) e) + 0xf0, s);
	e->unbekannt_178 = speed;
	return (char*) e;
}

/* --- ch_RunAnimationEvent.c --- */
/* Inferred version selector; original animation-block offsets differ. */
#if defined(REBREW_GOLD)
#define ANIMATION_BLOCK_OFFSET 0x84
#else
#define ANIMATION_BLOCK_OFFSET 0x390
#endif

/* SIZE 0x76 */
struct anim_406410 {
	char pad0[0x6c];
	char started;
	unsigned char pad6d0 : 4;
	unsigned char looping : 1;
	unsigned char paused : 1;
	char pad6e[2];
	unsigned int flags;
};

void d3_SetAnimFrame(int object, char* animState, int index);

/* ADDRESS: GOLDDETL 0x004055b0 */
/* ADDRESS: GOLDDE 0x00405870 */
void ch_RunAnimationEvent(char* ev)
{
	char* obj;
	struct anim_406410* a;
	int saved;

	obj = *(char**) (ev + 0x14);
	if (*(int*) (ev + 0xc) == 0) {
		if (ev[0xf0] != 0 && *(int*) (*(char**) (*(char**) (obj + 0x34) + 0x1cc) + ANIMATION_BLOCK_OFFSET) == 0) {
			*(short*) (obj + 0x8c) |= 2;
			if (ev[0x18c] & 1) {
				a = (struct anim_406410*) ch_AttachAni(*(char**) (ev + 0x14), ev + 0xf0, 1);
				*(struct anim_406410**) (obj + 0x70) = a;
				*(struct anim_406410**) (obj + 0x74) = a;
				((void (*)(int h, struct anim_406410* a, int n)) d3_SetAnimFrame)(*(int*) (obj + 0x34), a, -1);
			}
			else {
				a = (struct anim_406410*) ch_AttachAni(*(char**) (ev + 0x14), ev + 0xf0, 1);
				*(struct anim_406410**) (obj + 0x70) = a;
				*(struct anim_406410**) (obj + 0x74) = a;
			}
		}
		if (*(struct anim_406410**) (obj + 0x70) != 0) {
			(*(struct anim_406410**) (obj + 0x70))->started = 1;
			(*(struct anim_406410**) (obj + 0x70))->flags &= ~3;
			(*(struct anim_406410**) (obj + 0x70))->looping = 1;
		}
	}
	else if (ch_FinishAnimation(ev) == -1) {
		saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(d3_GetContextIndex(*(char**) (obj + 0x88)), 1);
		*(short*) (*(char**) (ev + 0x14) + 0x8c) |= 0x10;
		*(short*) (*(char**) (ev + 0x14) + 0x8c) &= ~2;
		d3_SelectSceneContext(saved, 1);
		ch_RemoveQueueEntry(ev);
	}
}

/* --- CreateAnimationEvent.c --- */

/* Name inferred from the task allocation and animation callback. */

/* ADDRESS: GOLDDETL 0x004056b0 */
/* ADDRESS: GOLDDE 0x00405970 */
char* CreateAnimationEvent(char* owner, char* name)
{
	CH_ACTION_RECORD* obj;
	char* d;
	char* s;

	obj = (CH_ACTION_RECORD*) ch_NewAction(owner);
	if (obj == 0) {
		return 0;
	}
	{
		s = name;
		obj->besitzer = owner;
		d = (char*) obj + 0xf0;
		obj->zustand = 0;
		*(void (**)(char*)) obj = ch_RunAnimationEvent;
		obj->art.u8 = 0x2f;
		obj->naechste = 0;
		obj->merkmale.u8 = 0;
		while ((*d++ = *s++) != 0) {
		}
	}
	return (char*) obj;
}

/* --- ch_ClearSitting.c --- */

/* Character helper, not a command handler. Clears the sitting flag
 * (bit 0x10 of the byte at +0x8c, the bit CharacterSitting returns) and
 * releases the seat object held at +0x74. The name is inferred; no string
 * names this function. */
/* ADDRESS: GOLDTL 0x00406560 */
/* ADDRESS: GOLDDETL 0x00405700 */
/* ADDRESS: GOLD 0x004059c0 */
/* ADDRESS: GOLDDE 0x004059c0 */
void ch_ClearSitting(unsigned char* ch)
{
	char* animation;

	if ((ch[0x8c] & 0x10) != 0) {
		if (*(char**) (ch + 0x74) != 0) {
			if (*(int*) (*(char**) (ch + 0x34) + 0x1cc) == 0) {
				ch_EnsureCharacterMeshes((char*) ch);
#ifndef REBREW_GOLD
				__assume(0);
#endif
			}
			animation = *(char**) (*(char**) (ch + 0x74) + 0x68);
			if (animation != 0) {
				d3_RemoveObjectAnimation(*(char**) (*(char**) (ch + 0x34) + 0x1ec) + 0xf4, animation);
			}
			*(void**) (ch + 0x74) = 0;
		}
		ch[0x8c] &= 0xef;
	}
}

/* --- ch_RunStandUpAnimation.c --- */

/* ADDRESS: GOLDDETL 0x00405760 */
/* ADDRESS: GOLDDE 0x00405a20 */
void ch_RunStandUpAnimation(CH_ACTION* t)
{
	char* e;
	char* s;

	e = t->besitzer;
	if ((*(int*) (e + 0x70) != 0 || *(int*) (e + 0x7c) != 0) && (t->merkmale & 1) == 0) {
		t->zustand = -1;
		return;
	}
	t->merkmale |= 1;
	if (t->zustand == 0) {
		if ((*(unsigned char*) (e + 0x8c) & 0x10) == 0) {
			ch_RemoveQueueEntry((char*) (t));
			return;
		}
		s = ch_AttachAni(e, t->name, 1);
		*(char**) (e + 0x70) = s;
		if (s == 0) {
			ch_RemoveQueueEntry((char*) (t));
			return;
		}
		*(unsigned char*) (s + 0x6c) = 1;
		*(int*) (*(char**) (e + 0x70) + 0x70) &= ~3;
		*(unsigned char*) (*(char**) (e + 0x70) + 0x6d) |= 0x10;
		return;
	}
	if (ch_FinishAnimation((char*) t) == -1) {
		ch_ClearSitting((unsigned char*) e);
		ch_RemoveQueueEntry((char*) (t));
	}
}

/* --- ch_QueueStandUpAnimation.c --- */

/* ADDRESS: GOLDDETL 0x00405810 */
/* ADDRESS: GOLDDE 0x00405ad0 */
int ch_QueueStandUpAnimation(char* p, char* s)
{
	CH_ACTION_RECORD* e;

	if (!(p[0x8c] & 0x10)) {
		return 0;
	}
	e = (CH_ACTION_RECORD*) ch_NewAction(p);
	if (e == 0) {
		return 0;
	}
	e->besitzer = p;
	e->zustand = 0;
	e->ausfuehren.vp = (void*) ch_RunStandUpAnimation;
	e->art.c = 0x30;
	e->naechste = 0;
	e->merkmale.c = 0;
	strcpy(((char*) e) + 0xf0, s);
	return 1;
}

/* --- UsingGate.c --- */

/* SIZE 0x3dc */
struct room_4066d0 {
	char* map;
	char pad[0x3d8];
};

#if !defined(REBREW_GOLD)
#endif
#if !defined(REBREW_GOLD)
#endif
void d3_TransformPoint(char*, char*, float*);
#if !defined(REBREW_GOLD)

#endif

#if defined(REBREW_GOLD)
/* Native405bb0..405bbd select the 992-byte Gold scene record. */
#define GATE_SCENE_MAP(room) (((char**) tp_ch_PathGrid)[(room) * 248])
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
#undef d3_GetContextIndex
#define d3_GetContextIndex(object) d3_GetContextIndex((char*) (object))
#else
#define GATE_SCENE_MAP(room) (((struct room_4066d0*) tp_ch_PathGrid)[room].map)
#endif

/* Steps a change-room event: puts the character's exit object into the new
 * room and queues the walk-in events. */
/* ADDRESS: GOLDTL 0x004066d0 */
/* ADDRESS: GOLDDETL 0x00405870 */
/* ADDRESS: GOLDDE 0x00405b30 */
void UsingGate(char* ev)
{
	char* obj;
	char* map;
	char* door;
	char* next;
	int room;
	int saved;
	int col;
	int row;
	float height;
	float pos[4];
	char msg[0x200];

	obj = *(char**) (ev + 0x14);
	if (*(int*) (ev + 0xc) != 0) {
		return;
	}
	saved = d3_CurrentContextIndex;
	room = d3_GetContextIndex((void*) *(int*) (obj + 0x88));
	if (room == *(int*) (ev + 0x170)) {
		ch_RemoveQueueEntry(ev);
		return;
	}
	d3_SelectSceneContext(room, 1);
	door = d3_FindSceneObject(0, 0x120, 0, ev + 0x130);
	if (door != 0) {
		map = GATE_SCENE_MAP(room);
		d3_TransformPoint(door, door + 0x4c, pos);
		if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height)) {
			ch_InsertAction(obj, ev, 0x2d, col, row, room);
		}
		else {
			sprintf(msg, "UsingGate: d3sm_3D2SuperMap() failed... scene:%s   object:%s", *(int*) (obj + 0x88), door);
		}
	}
	d3_SelectSceneContext(saved, 1);
	if (*(int*) (*(char**) (obj + 0x34) + 0x218) != 1) {
		ch_InsertAction(obj, ev, 0x38, 0);
	}
	next = ch_InsertAction(obj, ev, 0x33, *(int*) (ev + 0x170), *(int*) (ev + 0x174), *(int*) (ev + 0x178));
	strcpy(next + 0xf0, ev + 0xf0);
	ch_InsertAction(obj, next, 0x38, 1);
	ch_RemoveQueueEntry(ev);
}
#undef d3_GetContextIndex

/* --- ch_UseGate.c --- */

/* ADDRESS: GOLDDETL 0x004059f0 */
/* ADDRESS: GOLDDE 0x00405cb0 */
CH_ACTION* ch_UseGate(char* e, const char* name, const char* name2, int a, int b, int c)
{
	CH_ACTION* t;

	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->ausfuehren = (void (*)(CH_ACTION*)) UsingGate;
	t->art = 0x34;
	strcpy(t->name, name);
	strcpy(t->name_2, name2);
	t->unbekannt_170 = a;
	t->unbekannt_174 = b;
	if (*(int*) &t->unbekannt_178 == -1) {
		ReportMessage("ch_UseGate: room_id == ID_NONE");
	}
	*(int*) &t->unbekannt_178 = c;
	return t;
}

/* --- character_object.c --- */

/* Steps a play-motion event: loads the motion on the first step, fires the
 * follow-up command at its trigger frame and finishes once it has run out. */
/* ADDRESS: GOLD 0x00405d40 */
/* ADDRESS: GOLDTL 0x004068e0 */
/* ADDRESS: GOLDDETL 0x00405a80 */
/* ADDRESS: GOLDDE 0x00405d40 */
void ch_TakingObject(char* ev)
{
	char* obj;
	char msg[0x100];

	obj = *(char**) (ev + 0x14);
	if (*(int*) (ev + 0xc) == 0) {
		if (ev[0xf0] != 0) {
			*(char**) (ev + 0x170) = ch_LoadCharacterMotion(obj, ev + 0xf0, 1);
		}
		else {
			ch_SetBodyAttachment(obj, *(int*) (ev + 0x38), ev + 0x130);
			ch_RemoveQueueEntry(ev);
			return;
		}
	}
	if (*(int*) (ev + 0x30) != 99999999) {
		if (*(int*) (obj + 0x80) != 0) {
			return;
		}
		if (*(int**) (obj + 0x70) != 0 && **(int**) (obj + 0x70) >= *(int*) (ev + 0x30)) {
			ch_SetBodyAttachment(*(char**) (ev + 0x14), *(int*) (ev + 0x38), ev + 0x130);
			*(int*) (ev + 0x30) = 99999999;
		}
	}
	if (*(int*) (obj + 0x80) == 0 && ch_IsAnimationFinished(obj)) {
		if (*(int*) (ev + 0x30) != 99999999) {
			sprintf(msg, "ch_TakingObject(): object not taken yet (should be in frame:%i)!", *(int*) (ev + 0x30));
			ch_SetBodyAttachment(*(char**) (ev + 0x14), *(int*) (ev + 0x38), ev + 0x130);
		}
		if (*(int*) (obj + 0x80) != 0) {
			sprintf(msg, "ch_TakingObject(): c->NextAnim still valid %s!\n", *(int*) (obj + 0x80));
		}
		ch_CheckAniMorph(obj);
		ch_RemoveQueueEntry(ev);
	}
}

/* --- ch_QueueTakeObject.c --- */

#if defined(REBREW_GOLD)
/* Native Gold loads the source model name at104; TL uses40c. */
#define TAKE_SOURCE_MODEL_NAME 0x104
#else
#undef TAKE_SOURCE_MODEL_NAME
#define TAKE_SOURCE_MODEL_NAME 0x40c
#endif

/* ADDRESS: GOLDDETL 0x00405bb0 */
/* ADDRESS: GOLDDE 0x00405e70 */
int ch_QueueTakeObject(char* e, const char* name, char* src, int param)
{
	CH_ACTION* t;
	char* s;
	char* d;
	char c;

	t = ch_NewAction(e);
	if (t != 0) {
		t->besitzer = e;
		t->parameter = param;
		t->zustand = 0;
		t->ausfuehren = (void (*)(CH_ACTION*)) ch_TakingObject;
		t->art = 0x31;
		t->naechste = 0;
		t->merkmale = 0;
		t->unbekannt_034 = 0;
		t->unbekannt_038 = 2;
		strcpy(t->name, name);
		if (src != 0 && *(char**) (src + 0x1ec) != 0) {
			s = *(char**) (*(char**) (src + 0x1ec) + TAKE_SOURCE_MODEL_NAME);
			if (s != 0) {
				d = t->name_2;
				do {
					c = *s;
					s++;
					*d = c;
					d++;
				} while (c != 0);
				return 1;
			}
		}
		ch_RemoveQueueEntry((char*) (t));
	}
	return 0;
}

/* --- ch_QueueTakeObjectLeft.c --- */

#if defined(REBREW_GOLD)
/* Native Gold loads the source model name at104; TL uses40c. */
#undef TAKE_SOURCE_MODEL_NAME
#define TAKE_SOURCE_MODEL_NAME 0x104
#else
#undef TAKE_SOURCE_MODEL_NAME
#define TAKE_SOURCE_MODEL_NAME 0x40c
#endif

/* ADDRESS: GOLDDETL 0x00405c50 */
/* ADDRESS: GOLDDE 0x00405f10 */
int ch_QueueTakeObjectLeft(char* e, const char* name, char* src, int param)
{
	CH_ACTION* t;
	char* s;
	char* d;
	char c;

	t = ch_NewAction(e);
	if (t != 0) {
		t->besitzer = e;
		t->parameter = param;
		t->zustand = 0;
		t->ausfuehren = (void (*)(CH_ACTION*)) ch_TakingObject;
		t->art = 0x31;
		t->naechste = 0;
		t->merkmale = 0;
		t->unbekannt_034 = 0;
		t->unbekannt_038 = 1;
		strcpy(t->name, name);
		if (src != 0 && *(char**) (src + 0x1ec) != 0) {
			s = *(char**) (*(char**) (src + 0x1ec) + TAKE_SOURCE_MODEL_NAME);
			if (s != 0) {
				d = t->name_2;
				do {
					c = *s;
					s++;
					*d = c;
					d++;
				} while (c != 0);
				return 1;
			}
		}
		ch_RemoveQueueEntry((char*) (t));
	}
	return 0;
}

/* Steps a drop-object event: plays the drop motion and releases the object
 * at the motion's trigger frame. */
/* ADDRESS: GOLD 0x00405fb0 */
/* ADDRESS: GOLDTL 0x00406b50 */
/* ADDRESS: GOLDDETL 0x00405cf0 */
/* ADDRESS: GOLDDE 0x00405fb0 */
void ch_DroppingObject(char* ev)
{
	char* obj;
	char msg[0x100];

	obj = *(char**) (ev + 0x14);
	if (*(int*) (ev + 0xc) == 0) {
		if (*(int*) (obj + 0x64) == 0) {
			ch_RemoveQueueEntry(ev);
			return;
		}
		if (ev[0xf0] != 0) {
			*(char**) (ev + 0x174) = ch_LoadCharacterMotion(obj, ev + 0xf0, 1);
		}
		if (*(int*) (obj + 0x80) == 0) {
			ch_SetBodyAttachment(*(char**) (ev + 0x14), *(int*) (ev + 0x38), 0);
			ch_RemoveQueueEntry(ev);
			return;
		}
	}
	if (*(int*) (obj + 0x80) == 0) {
		if (*(int**) (obj + 0x70) != 0 && **(int**) (obj + 0x70) >= *(int*) (ev + 0x30)) {
			ch_SetBodyAttachment(*(char**) (ev + 0x14), *(int*) (ev + 0x38), 0);
			*(int*) (ev + 0x30) = 99999999;
		}
		if (*(int*) (obj + 0x80) == 0 && ch_IsAnimationFinished(obj)) {
			if (*(int*) (ev + 0x30) != 99999999) {
				ch_SetBodyAttachment(*(char**) (ev + 0x14), *(int*) (ev + 0x38), 0);
				sprintf(
					msg,
					"ch_DroppingObject(): object not dropped yet (should be in frame:%i)!",
					*(int*) (ev + 0x30)
				);
			}
			ch_CheckAniMorph(obj);
			ch_RemoveQueueEntry(ev);
		}
	}
}

/* --- ch_QueueDropObject.c --- */

void ch_DroppingObject(char* ev);

/* ADDRESS: GOLDDETL 0x00405e10 */
/* ADDRESS: GOLD 0x004060d0 */
/* ADDRESS: GOLDDE 0x004060d0 */
int ch_QueueDropObject(char* e, const char* name, const char* name2, int param)
{
	CH_ACTION* t;

	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->besitzer = e;
	t->parameter = param;
	t->zustand = 0;
	t->ausfuehren = (void (*)(CH_ACTION*)) ch_DroppingObject;
	t->art = 0x32;
	t->naechste = 0;
	t->merkmale = 0;
	t->unbekannt_034 = 0;
	t->unbekannt_038 = 2;
	if (name != 0) {
		strcpy(t->name, name);
	}
	else {
		t->name[0] = 0;
	}
	if (name2 != 0) {
		strcpy(t->name_2, name2);
	}
	else {
		t->name_2[0] = 0;
	}
	return 1;
}

/* --- ch_QueueDropObjectLeft.c --- */

#if defined(REBREW_GOLD)
#define CH_DROP_LEFT_CALLBACK ((void (*)(CH_ACTION*)) ch_DroppingObject)
#else
#define CH_DROP_LEFT_CALLBACK ch_DroppingObject
#endif

/* ADDRESS: GOLDDETL 0x00405eb0 */
/* ADDRESS: GOLD 0x00406170 */
/* ADDRESS: GOLDDE 0x00406170 */
int ch_QueueDropObjectLeft(char* e, const char* name, const char* name2, int param)
{
	CH_ACTION* t;

	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->besitzer = e;
	t->parameter = param;
	t->zustand = 0;
	t->ausfuehren = (void (*)(CH_ACTION*)) CH_DROP_LEFT_CALLBACK;
	t->art = 0x32;
	t->naechste = 0;
	t->merkmale = 0;
	t->unbekannt_034 = 0;
	t->unbekannt_038 = 1;
	if (name != 0) {
		strcpy(t->name, name);
	}
	else {
		t->name[0] = 0;
	}
	if (name2 != 0) {
		strcpy(t->name_2, name2);
	}
	else {
		t->name_2[0] = 0;
	}
	return 1;
}

/* --- ch_ExecTurnTowards.c --- */
void d3_WrapEulerAnglesPi(float*, float*, float*, float*);

/* Starts a turn-towards event: queues a turn by the angle between the
 * character and the event's target object. */
/* ADDRESS: GOLD 0x00406210 */
/* ADDRESS: GOLDTL 0x00406db0 */
/* ADDRESS: GOLDDETL 0x00405f50 */
/* ADDRESS: GOLDDE 0x00406210 */
void ch_ExecTurnTowards(char* ev)
{
	char* actor;
	char* target;
	float yaw_radians;
	float turn_angles[3];
	float wrapped_rotation[3];
	float wrapped_turn[3];
	float target_position[4];

	target = *(char**) (ev + 0x30);
	actor = *(char**) (ev + 0x14);
	d3_TransformPoint(target, target + 0x4c, target_position);
	yaw_radians = d3_ComputeYawToTarget(*(void**) (actor + 0x34), target_position);
	turn_angles[1] = yaw_radians;
	turn_angles[0] = 0.0f;
	turn_angles[2] = 0.0f;
	d3_WrapEulerAnglesPi(turn_angles, (float*) (*(char**) (actor + 0x34) + 0x84), wrapped_turn, wrapped_rotation);
	turn_angles[0] += *(float*) (*(char**) (actor + 0x34) + 0x84);
	turn_angles[1] += *(float*) (*(char**) (actor + 0x34) + 0x88);
	turn_angles[2] += *(float*) (*(char**) (actor + 0x34) + 0x8c);
	ch_InsertAction(actor, ev, 7, (int) (yaw_radians * 57.2957763671875f), 0);
	ch_RemoveQueueEntry(ev);
}

/* --- ch_ExecuteAttachAnimation.c --- */
typedef struct OWNER_406e70 OWNER_406e70;
struct OWNER_406e70 {
	unsigned char pad_000[0x6c];
	unsigned char f6c;
	unsigned char f6d;
	unsigned char pad_06e[2];
	OWNER_406e70* f70;
	unsigned char pad_074[0x18];
	unsigned char f8c;
};

/* ADDRESS: GOLD 0x004062d0 */
/* ADDRESS: GOLDTL 0x00406e70 */
/* ADDRESS: GOLDDETL 0x00406010 */
/* ADDRESS: GOLDDE 0x004062d0 */
void ch_ExecuteAttachAnimation(char* task)
{
	OWNER_406e70* owner;
	OWNER_406e70* ani;

	owner = *(OWNER_406e70**) (task + 0x14);
	if (*(int*) (task + 0xc) == 0) {
		ani = (OWNER_406e70*) ch_AttachAni((char*) owner, task + 0xf0, 1);
		owner->f70 = ani;
		if (ani != 0) {
			*(unsigned short*) ((char*) owner + 0x8c) |= 2;
			ani->f6c = 1;
			owner->f70->f70 = (OWNER_406e70*) ((unsigned int) owner->f70->f70 & 0xfffffffc);
			owner->f70->f6d |= 0x10;
			return;
		}
	}
	else {
		ani = owner->f70;
		if (ani == 0 || (ani->f6d & 0x20) == 0) {
			return;
		}
	}
	ch_RemoveQueueEntry(task);
}

/* --- ch_dummy_nodes.c --- */

typedef struct CH_DUMMY_PICKS {
	char* item[0x20];
	int count;
} CH_DUMMY_PICKS;
/* Inferred 32-pointer result view; native stack allocation is 0x84 bytes. */

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, CH_DUMMY_PICKS* context);
#endif
int ch_CollectMatchingDummyNodes(char*, CH_DUMMY_PICKS*);

/* Original source-unit home is unproved; retained beside its selection caller. */
/* ADDRESS: GOLD 0x00406340 */
/* ADDRESS: GOLDTL 0x00406ee0 */
/* ADDRESS: GOLDDETL 0x00406080 */
/* ADDRESS: GOLDDE 0x00406340 */
int ch_CollectMatchingDummyNodes(char* object, CH_DUMMY_PICKS* picks)
{
	char names[15][64] = {
		"dummy_WAIT",
		"dummy_FEGEN1",
		"dummy_FEGEN2",
		"dummy_FEGEN3",
		"dummy_FEGEN4",
		"dummy_PAUSE",
		"dummy_PAUSE2",
		"dummy_AUSGANGdummy_LAUFEN1",
		"dummy_LAUFEN2",
		"dummy_LAUFEN3",
		"dummy_LAUFEN4",
		"dummy_STEHPLATZ_01",
		"dummy_STEHPLATZ_02",
		"dummy_STEHPLATZ_03"
	};
	int i;

	for (i = 0; i < 15; i++) {
		if (names[i][0] != 0 && strstr(object, names[i]) != 0) {
			picks->item[picks->count] = object;
			picks->count++;
			break;
		}
	}
	return picks->count < 32;
}

/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax), bytewise
 * up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi; the compiler
 * saves the ebx and edi it sees used. Asm because the original likely used an inline asm fill
 * macro, and no MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
/* ADDRESS: GOLD 0x00406790 */
/* ADDRESS: GOLDTL 0x00407330 */
/* ADDRESS: GOLDDETL 0x004064d0 */
/* ADDRESS: GOLDDE 0x00406790 */
char* ch_SelectRandomDummy(void)
{
	CH_DUMMY_PICKS p;

	memset(&p, 0, sizeof(p));
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x100, (void*) ch_CollectMatchingDummyNodes, &p);
	if (p.count == 0) {
		return 0;
	}
	return p.item[(unsigned short) ch_RandomIndex(p.count)];
}

/* --- ch_Move2Universe.c --- */

void ReportMessage(const char* msg);
char* d3_FindSceneObject(char* rootObj, int flags, char* matchPtr, char* matchName);
char SelectTextureSet(void* obj, void* ctx, unsigned char a, char b);

#define MOVE_DEFAULT_NAME ((void*) "dummy_EINGANG")

#ifdef REBREW_GOLD
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3e0
#else
#undef ch_UNIVERSE_STRIDE
#define ch_UNIVERSE_STRIDE 0x3dc
#endif
/* ADDRESS: GOLDTL 0x00407390 */
/* ADDRESS: GOLDDETL 0x00406530 */
/* ADDRESS: GOLDDE 0x004067f0 */
/* ADDRESS: GOLD 0x004067f0 */
void ch_Move2Universe(char* handlung_rec)
{
	char* action;
	char* character;
	char* entrance_object;
	int contextIndex;
	int move_result;
	char entrance_position[16];
	char entrance_name[0x80];

	action = handlung_rec;
	character = *(char**) (handlung_rec + 0x14);
	if (*(int*) (action + 0x30) < 0) {
		ReportMessage("ch_Move2Universe(): Invalid universe (<0)!");
		ch_RemoveQueueEntry(action);
		return;
	}
	if ((*(int*) (action + 0x30) == 0 && (contextIndex = *(int*) (action + 0x34)) != -1) ||
		(*(int*) (action + 0x30) != 0 && (contextIndex = *(int*) (action + 0x34)) == -1)) {
		if (*(int*) (action + 0x30) != 0 || contextIndex == -1) {
			ReportMessage(
				"ch_Move2Universe(): invalid combination of ids and universeindex (Action->Data[0]!=0 && "
				"Action->Data[1]==CH_ID_NONE)"
			);
		}
		else {
			ReportMessage(
				"ch_Move2Universe(): invalid combination of ids and universeindex (Action->Data[0]==0 && "
				"Action->Data[1]!=CH_ID_NONE)"
			);
		}
		ch_RemoveQueueEntry(action);
		return;
	}
	move_result = ch_MoveCharacter2Universe(character, &d3_Universes[*(int*) (action + 0x30) * ch_UNIVERSE_STRIDE]);
	if (move_result == 0) {
		ReportMessage("ch_Move2Universe(): Could not change universe...");
		ch_RemoveQueueEntry(action);
		return;
	}
	{
		int saved;
		int renderSceneId;
		int characterSceneId;

		saved = d3_CurrentContextIndex;
		d3_SelectSceneContext(*(int*) (action + 0x30), 1);
		contextIndex = *(int*) (action + 0x30);
		characterSceneId = *(int*) (character + 0x2c);
		if (contextIndex == 0) {
			if (ch_RenderSceneId == characterSceneId) {
				SelectTextureSet(
					*(void**) (character + 0x34),
					(char*) *(int*) (*(int*) (character + 0x34) + 0x1ec) + 0xf4,
					0,
					0
				);
			}
		}
		else if (contextIndex != 0) {
			if (ch_RenderSceneId == characterSceneId) {
				SelectTextureSet(
					*(void**) (character + 0x34),
					(char*) *(int*) (*(int*) (character + 0x34) + 0x1ec) + 0xf4,
					*(unsigned char*) (character + 0x23a),
					1
				);
			}
		}
		ch_ClearSitting((unsigned char*) character);
		if (action[0x17c]) {
			ch_SetPosition(character, (float*) (action + 0x180), 0);
		}
		else {
			if (action[0xf0]) {
				strcpy(entrance_name, action + 0xf0);
			}
			else {
				*(int*) entrance_name = *(int*) "dummy_EINGANG";
				*(int*) (entrance_name + 4) = *(int*) ((char*) MOVE_DEFAULT_NAME + 4);
				*(int*) (entrance_name + 8) = *(int*) ((char*) MOVE_DEFAULT_NAME + 8);
				*(short*) (entrance_name + 12) = *(short*) ((char*) MOVE_DEFAULT_NAME + 12);
			}
			entrance_object = d3_FindSceneObject(0, 0x100, 0, entrance_name);
			if (entrance_object != 0 || (entrance_object = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) != 0 ||
				(entrance_object = d3_FindSceneObject(0, 0x100, 0, "dummy_EINGANG")) != 0) {
				d3_TransformPoint(entrance_object, entrance_object + 0x4c, (float*) entrance_position);
				ch_SetPosition(character, (float*) entrance_position, 0);
			}
		}
		*(int*) (character + 0x2c) = *(int*) (action + 0x34);
		*(int*) (character + 0x30) = *(int*) (action + 0x38);
		*(int*) (character + 0x38) = 0;
		*(int*) (character + 0x3c) = 0;
		*(int*) (character + 0x40) = 0;
		ch_SetVisible(character, 1);
		if (saved == *(int*) (action + 0x30)) {
			if ((*(int*) (character + 0x2c) != -1 && ch_RenderSceneId != *(int*) (character + 0x2c)) ||
				(ch_RenderSectorId != -1 && ch_RenderSectorId != *(int*) (character + 0x30))) {
				ch_SetVisible(character, 0);
			}
		}
		if (*(int*) (action + 0x28) != 0 && *(char*) (*(int*) (action + 0x28) + 9) == 0x38) {
			ch_SetVisible(character, 0);
		}
		d3_SelectSceneContext(saved, 1);
		ch_RemoveQueueEntry(action);
	}
}

/* --- ch_walk_ground.c --- */

/* Eases a character's height towards the ground of its map cell; returns
 * the cell type. */
/* ADDRESS: GOLDTL 0x00407610 */
/* ADDRESS: GOLDDETL 0x004067b0 */
/* ADDRESS: GOLDDE 0x00406a70 */
int ch_AdjustHeightToGround(char* ev)
{
	char* map;
	char* obj;
	char* node;
	int cell;
	int row;
	int col;
	float ground;
	float height;
	float pos[4];

	map = (char*) d3sm_GetObjectSuperMap(*(char**) (ev + 0x14));
	obj = *(char**) (ev + 0x14);
	cell = 0;
	node = *(char**) (obj + 0x34);
	if (map != 0) {
		pos[0] = *(float*) (node + 0x4c);
		pos[1] = *(float*) (node + 0x50);
		pos[2] = *(float*) (node + 0x54);
		if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height)) {
			cell = *(int*) (((D3SM_MAP_RECORD*) map)->f_24.p + (((D3SM_MAP_RECORD*) map)->f_20 * row + col) * 0x1c);
			if ((cell != 0 && cell != 0xd) || *(int*) (*(char**) (obj + 0x88) + 0xac) != 0) {
				node = *(char**) (obj + 0x34);
				if (*(int*) (*(char**) (obj + 0x88) + 0xac) != 0) {
					d3_GetFloorHeight(
						(char*) *(int*) (*(char**) (obj + 0x88) + 0xac),
						(float*) (node + 0x4c),
						1,
						&col,
						&row,
						&ground
					);
					if (cell == 0 || cell == 0xd || !(ground - height < -5.0)) {
						height = ground;
					}
				}
				if (d3_GetContextIndex((void*) *(int*) (obj + 0x88)) == 0) {
					height += 3.0f;
				}
				*(float*) (node + 0x50) = (height - *(float*) (node + 0x50)) * 0.25f + *(float*) (node + 0x50);
				d3_SetNodePosition(node, (float*) (node + 0x4c));
			}
		}
	}
	return cell;
}

/* Pair list walked by ch_DownsamplePath. count at +0, bytes at +8. */
/* SIZE 0xc */
typedef struct PathPt {
	unsigned char x;
	unsigned char y;
} PathPt;

typedef struct PairRun {
	int count;
	int pad4;
	PathPt* pts;
} PairRun;

/* ADDRESS: GOLD 0x00406bc0 */
/* ADDRESS: GOLDTL 0x00407760 */
/* ADDRESS: GOLDDETL 0x00406900 */
/* ADDRESS: GOLDDE 0x00406bc0 */
int ch_DownsamplePath(char* flags, PairRun* src, PathPt* dst, char* scale)
{
	int n;
	int i;
	int step;
	PathPt* p;
	int y;

	n = 0;
	i = 1;
	if (flags != 0 && (flags[4] & 0x10) != 0) {
		step = 2;
	}
	else {
		step = (12.0f / *(float*) (scale + 0x10) + 0.5f);
		if (step < i) {
			step = i;
		}
	}
	while (i < src->count) {
		p = &src->pts[i];
		y = p->y;
		dst[n].x = p->x;
		dst[n].y = y;
		n++;
		i += step;
	}
	if (i != src->count - 1) {
		n++;
		dst[n - 1].x = src->pts[src->count - 1].x;
		dst[n - 1].y = src->pts[src->count - 1].y;
	}
	return n;
}

/* --- ch_SetBodyAttachment.c --- */
void d3_AttachChildToParentPoint(char*, char*);
/* ADDRESS: GOLDTL 0x00407800 */
/* ADDRESS: GOLDDETL 0x004069a0 */
/* ADDRESS: GOLD 0x00406c60 */
/* ADDRESS: GOLDDE 0x00406c60 */
void ch_SetBodyAttachment(char* e, int mode, char* name)
{
	char** slot = 0;
	float position[4] = {0, 0, 0, 0};
	float rotation[3] = {0, 0, 0};
	int previous;

	if (mode == 1) {
		slot = (char**) (e + 0x68);
	}
	else if (mode == 2) {
		slot = (char**) (e + 0x64);
	}
	else if (mode == 3) {
		slot = (char**) (e + 0x6c);
	}
	if (name) {
		previous = d3_CurrentContextIndex;
		d3_SelectSceneContext(d3_GetContextIndex(*(char**) (e + 0x88)), 1);
		if (*slot) {
			d3_DestroyObject((D3_OBJECT*) *slot);
			*slot = 0;
		}
		*slot = (char*) d3_CreateSceneModelObject((D3_OBJECT*) *(int*) (e + 0x34), position, rotation, name);
		if (!*slot) {
			d3_SelectSceneContext(previous, 1);
			return;
		}
#ifdef REBREW_GOLD
		(*slot)[0x212] |= 0xc;
		(*slot)[0x211] &= ~2;
		(*slot)[0x213] &= ~4;
#else
		(*slot)[0x216] |= 3;
		(*slot)[0x214] &= ~0x80;
		(*slot)[0x217] &= ~1;
#endif
		((D3_OBJECT*) *slot)->scene_kind = 5;
#ifdef REBREW_GOLD
		d3_UpdateObjectLighting(*slot);
#endif
		if (mode == 1) {
			d3_AttachChildToParentPoint(*slot, "d3_LeftHand");
		}
		else if (mode == 2) {
			d3_AttachChildToParentPoint(*slot, "d3_RightHand");
		}
		else if (mode == 3) {
			d3_AttachChildToParentPoint(*slot, "d3_Head");
		}
		d3_SelectSceneContext(previous, 1);
		return;
	}
	previous = d3_CurrentContextIndex;
	d3_SelectSceneContext(d3_GetContextIndex(*(char**) (e + 0x88)), 1);
	if (*slot) {
		d3_DestroyObject((D3_OBJECT*) *slot);
		*slot = 0;
	}
	d3_SelectSceneContext(previous, 1);
}

/* --- ch_ExecFinishAnimation.c --- */

/* ADDRESS: GOLD 0x00406e40 */
/* ADDRESS: GOLDTL 0x004079d0 */
/* ADDRESS: GOLDDETL 0x00406b70 */
/* ADDRESS: GOLDDE 0x00406e40 */
void ch_ExecFinishAnimation(struct CH_ACTION* task)
{
	if (ch_FinishAnimation((char*) task) == -1) {
		ch_RemoveQueueEntry((char*) task);
	}
}

/* --- ch_ExecuteTurn90.c --- */
/* Action "bewegung/dreh_90_rechts" (idx 7; 0x004079f0, 915B): turns owner onto heading
 * and starts 90-deg turn anim (12B opts + 2x0x58B frames for d3_CreateObjectAnimation).
 * Keep x87 unordered NaN skip, option byte +1 RMW, and explicit frame/option copies. */

typedef struct {
	float v[4];
} VEC4_4079f0;

typedef struct {
	float v[3];
} TURN_VEC3;

/* One 0xc0 byte frame record of an animation stream. */
typedef struct {
	int time;
	char unbekannt_004[0x2c - 0x4];
	float rot[3];
	char unbekannt_038[0xc0 - 0x38];
} TURN_ANIM_FRAME;

void d3_TransformDirection(char*, float*, float*);

/* ADDRESS: GOLDTL 0x004079f0 */
/* ADDRESS: GOLDDETL 0x00406b90 */
/* ADDRESS: GOLDDE 0x00406e60 */
/* ADDRESS: GOLD 0x00406e60 */
void ch_ExecuteTurn90(char* task)
{
	D3_OBJ_ANIM_FRAME frames[2];
	int type;
	D3_OBJ_ANIM_FLAGS flags;
	float angle;
	char* owner;
	char* stream;

	owner = *(char**) (task + 0x14);
	if ((*(char**) (owner + 0x70) != 0 || *(int*) (owner + 0x7c) != 0) && *(unsigned char*) (task + 0xf0) == 0) {
		*(int*) (task + 0xc) = -1;
		return;
	}
	if (*(int*) (task + 0xc) == 0) {
		angle = (float) *(int*) (task + 0x30) * 0.017453292f;
		if (*(int*) (task + 0x34) != 0) {
			VEC4_4079f0 dir;

			d3_TransformDirection(*(char**) (owner + 0x34), d3_UnitAxisVectors, dir.v);
			angle = -d3_SignedPlanarAngle(d3_UnitAxisVectors, dir.v) - angle;
			if (angle > 3.1415927f) {
				angle -= 6.2831855f;
			}
			else if (angle < -3.1415927f) {
				angle += 6.2831855f;
			}
		}
		else {
			*(float*) (task + 0x18) = 0.0f;
			*(float*) (task + 0x1c) = angle;
			*(float*) (task + 0x20) = 0.0f;
			*(float*) (task + 0x18) = *(float*) (*(char**) (owner + 0x34) + 0x84);
			*(float*) (task + 0x1c) = angle + *(float*) (*(char**) (owner + 0x34) + 0x88);
			*(float*) (task + 0x20) = *(float*) (*(char**) (owner + 0x34) + 0x8c);
		}
		if (!(angle >= 0.2)) {
			if (angle < -0.2) {
				*(char**) (owner + 0x70) = ch_AttachAni(*(char**) (task + 0x14), "bewegung/dreh_90_rechts", 1);
			}
		}
		else {
			*(char**) (owner + 0x70) = ch_AttachAni(*(char**) (task + 0x14), "bewegung/dreh_90_links", 1);
		}
		*(unsigned char*) (task + 0xf0) = 1;
		if (*(char**) (owner + 0x70) != 0) {
			TURN_VEC3 rot;

			stream = *(char**) (*(char**) (owner + 0x70) + 0x68);
			rot.v[0] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[0];
			rot.v[1] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[1];
			rot.v[2] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[2];
			type = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].time - 0x1e;
			rot.v[0] = -rot.v[0];
			rot.v[1] = angle - rot.v[1];
			rot.v[2] = -rot.v[2];
			memset(&flags, 0, sizeof(flags));
			flags.bit_1_2 = 1;
			flags.bit_1_4 = 1;
			flags.bit_8_1 = 1;
			flags.bit_1_3 = 1;
			frames[0].unbekannt_000 = type;
			frames[0].drehung[0] = 0.0f;
			frames[0].drehung[1] = 0.0f;
			frames[0].drehung[2] = 0.0f;
			frames[0].position[0] = 0.0f;
			frames[0].position[1] = 0.0f;
			frames[0].position[2] = 0.0f;
			frames[1].drehung[0] = rot.v[0];
			frames[1].drehung[1] = rot.v[1];
			frames[1].drehung[2] = rot.v[2];
			frames[1].position[0] = 0.0f;
			frames[1].position[1] = 0.0f;
			frames[1].position[2] = 0.0f;
			*(int*) (owner + 0x78) =
				d3_CreateObjectAnimation(*(char**) (*(char**) (task + 0x14) + 0x34), flags, 2, frames);
			return;
		}
		frames[0].unbekannt_000 = 8;
		memset(&flags, 0, sizeof(flags));
		flags.bit_1_2 = 1;
		flags.bit_1_4 = 1;
		flags.bit_8_1 = 1;
		flags.bit_1_3 = 1;
		frames[1].drehung[1] = angle;
		frames[0].drehung[0] = 0.0f;
		frames[0].drehung[1] = 0.0f;
		frames[0].drehung[2] = 0.0f;
		frames[0].position[0] = 0.0f;
		frames[0].position[1] = 0.0f;
		frames[0].position[2] = 0.0f;
		frames[1].drehung[0] = 0.0f;
		frames[1].drehung[2] = 0.0f;
		frames[1].position[0] = 0.0f;
		frames[1].position[1] = 0.0f;
		frames[1].position[2] = 0.0f;
		*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (*(char**) (task + 0x14) + 0x34), flags, 2, frames);
		return;
	}
	if (*(int*) (owner + 0x78) != 0 && (*(unsigned char*) (*(char**) (owner + 0x78) + 0x2d) & 0x20) != 0) {
		d3_FreeObjectAnimation(*(char**) (owner + 0x34));
		*(int*) (owner + 0x78) = 0;
		if (*(char**) (owner + 0x70) == 0) {
			ch_RemoveQueueEntry(task);
			task = 0;
		}
	}
	if (*(char**) (owner + 0x70) != 0 && (*(unsigned char*) (*(char**) (owner + 0x70) + 0x6d) & 0x20) != 0) {
		d3_RemoveObjectAnimation(
			*(char**) (*(char**) (*(char**) (task + 0x14) + 0x34) + 0x1ec) + 0xf4,
			*(char**) (*(char**) (owner + 0x70) + 0x68)
		);
		d3_SetObjectRotation(*(char**) (*(char**) (task + 0x14) + 0x34), (float*) (task + 0x18));
		d3_FreeObjectAnimation(*(char**) (*(char**) (task + 0x14) + 0x34));
		*(int*) (owner + 0x78) = 0;
		ch_RemoveQueueEntry(task);
		return;
	}
	if (*(char**) (owner + 0x70) == 0 && *(int*) (owner + 0x78) == 0 && task != 0) {
		ch_RemoveQueueEntry(task);
	}
}

/* --- ch_FindNearbyWalkers.c --- */

/* ADDRESS: GOLDDETL 0x00406f30 */
/* ADDRESS: GOLDDE 0x00407200 */
int ch_FindNearbyWalkers(char* self, char** out)
{
	int count;
	char** p;
	char* e;
	char* n;

	count = 0;
	p = ((char**) ch_CharacterSlots);
	do {
		if (count >= 16) {
			break;
		}
		e = *p;
		if (e != 0 && self != e && *(int*) (self + 0x88) == *(int*) (e + 0x88) &&
			*(int*) (self + 0x2c) == *(int*) (e + 0x2c)) {
			n = *(char**) (e + 0x34);
			if (*(int*) (n + 0x218) != 1 ||
				(*(char**) (e + 0x22c) != 0 && *(int*) (*(char**) (e + 0x22c) + 0x218) != 1)) {
				if (CompareVector3WithinTolerance(
						(float*) (*(char**) (self + 0x34) + 0x4c),
						(float*) (n + 0x4c),
						300.0f
					)) {
					out[count] = *p;
					count++;
				}
			}
		}
		p++;
	} while ((int) p < (int) (((char**) ch_CharacterSlots) + 0x300));
	return count;
}

/* --- ch_FindWalkableCell.c --- */

/* Nearest walkable cell search on square grid (map+0x20=size, +0x24=0x1cB cells; types 0/0x0d blocked).
 * flags&0x10 uses target_position directly; flags&1 picks nearest world distance (else first diamond hit,
 * rows max(1,y-r)..min(size-1,y+r)). Returns 1 if stored via out_grid_x/out_grid_y. */

/* ADDRESS: GOLDTL 0x00407e30 */
/* ADDRESS: GOLDDETL 0x00406fd0 */
/* ADDRESS: GOLDDE 0x004072a0 */
char ch_FindWalkableCell(
	char* supermap,
	float* source_position,
	float* target_position,
	int center_x,
	int center_y,
	int* out_grid_x,
	int* out_grid_y,
	int max_radius,
	int search_flags
)
{
	int radius = 0;
	float best_distance = 1e11f;
	float pts[12];
#define source_world_point (pts)
#define target_world_point (pts + 4)
#define candidate_world_point (pts + 8)
	int row;
	int col;
	int column_end;
	int column_half_span;
	int cell_type;
	int use_target_world_point;
	float candidate_distance;
	float delta_x;
	float delta_y;
	float delta_z;

	if (supermap == 0 || *(int**) (supermap + 0x24) == 0 || out_grid_x == 0 || out_grid_y == 0) {
		return 0;
	}

	use_target_world_point = search_flags & 0x10;
	if (use_target_world_point) {
		cell_type = (*(int**) (supermap + 0x24))[(*(int*) (supermap + 0x20) * center_y + center_x) * 7];
		if (cell_type != 0 && cell_type != 0x0d) {
			*out_grid_x = center_x;
			*out_grid_y = center_y;
			return 1;
		}
		target_world_point[0] = target_position[0];
		target_world_point[1] = target_position[1];
		target_world_point[2] = target_position[2];
		source_world_point[0] = source_position[0];
		source_world_point[1] = source_position[1];
		source_world_point[2] = source_position[2];
	}
	else {
		d3_GridPointToWorld(supermap, center_x, center_y, target_world_point);
		source_world_point[0] = source_position[0];
		source_world_point[1] = source_position[1];
		source_world_point[2] = source_position[2];
	}
	*out_grid_x = -1;
	*out_grid_y = -1;

	if ((search_flags & 1) || use_target_world_point) {
		int row_end;

		for (; radius < *(int*) (supermap + 0x20) && radius < max_radius; radius++) {
			row_end =
				(*(int*) (supermap + 0x20) - 1 < center_y + radius) ? *(int*) (supermap + 0x20) - 1 : center_y + radius;
			for (row = (center_y - radius < 1) ? 1 : center_y - radius; row <= row_end; row++) {
				column_half_span = radius - abs(center_y - row);
				column_end = (*(int*) (supermap + 0x20) - 1 < center_x + column_half_span)
								 ? *(int*) (supermap + 0x20) - 1
								 : center_x + column_half_span;
				for (col = (center_x - column_half_span < 0) ? 0 : center_x - column_half_span; col <= column_end;
					 col++) {
					if (row >= 0 && row < *(int*) (supermap + 0x20) && col >= 0 && col < *(int*) (supermap + 0x20)) {
						cell_type = (*(int**) (supermap + 0x24))[(*(int*) (supermap + 0x20) * row + col) * 7];
						if (cell_type != 0 && cell_type != 0x0d) {
							if (d3_GridPointToWorld(supermap, col, row, candidate_world_point)) {
								delta_x = source_world_point[0] - candidate_world_point[0];
								delta_y = source_world_point[1] - candidate_world_point[1];
								delta_z = source_world_point[2] - candidate_world_point[2];
								candidate_distance = sqrt(delta_z * delta_z + delta_y * delta_y + delta_x * delta_x);
								delta_x = target_world_point[0] - candidate_world_point[0];
								delta_y = target_world_point[1] - candidate_world_point[1];
								delta_z = target_world_point[2] - candidate_world_point[2];
								candidate_distance +=
									(float) sqrt(delta_z * delta_z + delta_y * delta_y + delta_x * delta_x);
								if (candidate_distance < best_distance) {
									*out_grid_x = col;
									*out_grid_y = row;
									best_distance = candidate_distance;
								}
							}
						}
					}
				}
			}
		}
	}
	else {
		int row_end;

		for (; radius < *(int*) (supermap + 0x20) && radius < max_radius; radius++) {
			row_end =
				(*(int*) (supermap + 0x20) - 1 < center_y + radius) ? *(int*) (supermap + 0x20) - 1 : center_y + radius;
			for (row = (center_y - radius < 1) ? 1 : center_y - radius; row <= row_end; row++) {
				column_half_span = radius - abs(center_y - row);
				column_end = (*(int*) (supermap + 0x20) - 1 < center_x + column_half_span)
								 ? *(int*) (supermap + 0x20) - 1
								 : center_x + column_half_span;
				for (col = (center_x - column_half_span < 0) ? 0 : center_x - column_half_span; col <= column_end;
					 col++) {
					if (row >= 0 && row < *(int*) (supermap + 0x20) && col >= 0 && col < *(int*) (supermap + 0x20)) {
						cell_type = (*(int**) (supermap + 0x24))[(*(int*) (supermap + 0x20) * row + col) * 7];
						if (cell_type != 0 && cell_type != 0x0d) {
							*out_grid_x = col;
							*out_grid_y = row;
							return 1;
						}
					}
				}
			}
		}
	}
	if (*out_grid_x != -1 || *out_grid_y != -1) {
		return 1;
	}
	*out_grid_x = center_x;
	*out_grid_y = center_y;
	return 0;
}

/* --- ch_AllocMap.c --- */
/* ch_AllocMap: e=m_alloc(0x14, 0x5f1a48); *(int*)(e+0x10)=a; return e. */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00407690 */
/* ADDRESS: GOLDDE 0x00407690 */
int ch_AllocMap(int mapValue)
{
	char* e;
	e = m_alloc(0x14, (void*) "ch_map");
	*(int*) (e + 0x10) = mapValue;
	return (int) e;
}
#else
/* ADDRESS: GOLDTL 0x00408220 */
/* ADDRESS: GOLDDETL 0x004073c0 */
int ch_AllocMap(int mapValue)
{
	void* p;

	p = m_alloc(0x14, "ch_map");
	*(int*) ((char*) p + 0x10) = mapValue;
	return (int) p;
}
#endif

/* --- ch_FreeMap.c --- */

/* ADDRESS: GOLDTL 0x00408240 */
/* ADDRESS: GOLDDETL 0x004073e0 */
/* ADDRESS: GOLD 0x004076b0 */
/* ADDRESS: GOLDDE 0x004076b0 */
void ch_FreeMap(int allocation)
{
	m_FreeTracked((void*) allocation);
}

/* --- ch_CopyMapBounds.c --- */
typedef struct Vec3i {
	int x;
	int y;
	int z;
} Vec3i;

/* ADDRESS: GOLD 0x004076c0 */
/* ADDRESS: GOLDTL 0x00408250 */
/* ADDRESS: GOLDDETL 0x004073f0 */
/* ADDRESS: GOLDDE 0x004076c0 */
void ch_CopyMapBounds(Vec3i* dst, Vec3i* src)
{
	*dst = *src;
}

/* --- ch_ReplanBlockedPath.c --- */

#if defined(REBREW_GOLD)
#define SCENE_STRIDE 0x3e0
#else
#define SCENE_STRIDE 0x3dc
#endif

#define BLOCKED_CELL 0xd
#define TAIL_POINTS 1024

typedef struct {
	unsigned char x;
	unsigned char y;
} PATH_POINT;

/* Square grid; ch_PathGridMap uses the same head with a cell size of its own. */
typedef struct {
	char pad0[0x10];
	float cell_size;
	char pad14[0xc];
	int size;
	struct {
		int type;
		int pad4[6];
	}* cells;
} GRID;

typedef struct {
	char pad0[0x4c];
	float position[3];
} SCENE_OBJECT;

typedef struct WALKER WALKER;

/* Walk task of a character. */
typedef struct {
	char pad0[9];
	char kind;
	char pada[0xa];
	WALKER* owner;
	char pad18[0xd8];
	int count;
	PATH_POINT* points;
	int position;
	int segment;
	char pad100[0x24];
	float segment_end[3];
	char pad130[0x14];
	float target[3];
	char pad150[4];
	int state;
	char pad158[8];
	int search_flags;
} WALK;

typedef struct {
	WALKER* walker;
	int flags;
} BLOCKER;

struct WALKER {
	char pad0[0x34];
	SCENE_OBJECT* object;
	char pad38[0x50];
	char* universe;
	char pad8c[2];
	char wait_steps;
	char pad8f;
	BLOCKER blockers[16];
	char pad110[0x14];
	SCENE_OBJECT** linked;
	WALK* walk;
	char pad12c[0x78];
	float distance;
	char pad1a8[0x98];
	unsigned char path_flags;
};

typedef struct {
	int x;
	int y;
	int flags;
} OCCUPIED_CELL;

extern float ch_WalkPathWorldOffset[3];
extern void* ch_PathGridMap;

unsigned short FindPath();

#define IS_WALKING(walk) ((walk) && (walk)->kind == '-' && (walk)->state == -1)

/* Sets the walk distance factor from the way between two objects. */
#define SET_DISTANCE(who, from, to)                                                                                    \
	{                                                                                                                  \
		float dx = (from)->position[0] - (to)->position[0];                                                            \
		float dy = (from)->position[1] - (to)->position[1];                                                            \
		float dz = (from)->position[2] - (to)->position[2];                                                            \
		float distance = sqrt(dx * dx + dy * dy + dz * dz);                                                            \
		distance *= 0.01f;                                                                                             \
		distance *= 0.5f;                                                                                              \
		(who)->distance = distance;                                                                                    \
		if (1.0f < distance) {                                                                                         \
			distance = 1.0f;                                                                                           \
		}                                                                                                              \
		(who)->distance = distance;                                                                                    \
	}

/* The next three functions stand above ch_ReplanBlockedPath as in the native address order. MSVC 6 reads their
 * bodies: the grid cells ch_ReplanBlockedPath passes to them by address do not count as escaped. */
/* ADDRESS: GOLDTL 0x00408270 */
/* ADDRESS: GOLDDETL 0x00407410 */
/* ADDRESS: GOLDDE 0x004076e0 */
int ch_WorldToGridCoordinates(float* grid_origin, float* world_position, int* out_grid_x, int* out_grid_z)
{
	float position_delta[4];
	float inverse_cell_size;

	position_delta[0] = world_position[0] - grid_origin[0];
	position_delta[2] = world_position[2] - grid_origin[2];
	inverse_cell_size = 1.0f / grid_origin[4];
	position_delta[0] = inverse_cell_size * position_delta[0];
	position_delta[2] = inverse_cell_size * position_delta[2];
	*out_grid_x = (position_delta[0] + 0.5);
	*out_grid_z = (position_delta[2] + 0.5);
	return 1;
}

/* ADDRESS: GOLDDETL 0x00407470 */
/* ADDRESS: GOLDDE 0x00407740 */
int ch_ConvertGridPointToCharacterGrid(
	int grid_x,
	int grid_y,
	int grid_z,
	int grid_context,
	int* out_grid_x,
	int* out_grid_y
)
{
	float vector[4];

	if (d3_GridPointToWorld((char*) grid_x, grid_y, grid_z, vector)) {
		ch_WorldToGridCoordinates((float*) grid_context, vector, out_grid_x, out_grid_y);
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00408320 */
/* ADDRESS: GOLDDETL 0x004074c0 */
/* ADDRESS: GOLD 0x00407790 */
/* ADDRESS: GOLDDE 0x00407790 */
int ch_CollectCharacterOccupiedCells(int scene_supermap, char* character, int* cell_write_cursor)
{
	int* cell_y_cursor;
	int* first_cell;
	int* linked_object_slot;
	char* movement_task;
	unsigned char* path_point;
	int path_point_index;
	int path_point_end_index;
	int cell_flags;
	int character_grid_x;
	int character_grid_y;

	first_cell = cell_write_cursor;
	linked_object_slot = *(int**) (character + 0x124);
	movement_task = *(char**) (character + 0x128);
	if (linked_object_slot != 0) {
		ch_WorldToGridCoordinates(
			(float*) ch_PathGridMap,
			(float*) ((char*) (*linked_object_slot) + 0x4c),
			cell_write_cursor,
			cell_write_cursor + 1
		);
		cell_write_cursor[2] = 8;
		cell_write_cursor += 3;
	}
	ch_WorldToGridCoordinates(
		(float*) ch_PathGridMap,
		(float*) (*(char**) (character + 0x34) + 0x4c),
		&character_grid_x,
		&character_grid_y
	);
	cell_write_cursor[0] = character_grid_x;
	cell_write_cursor[1] = character_grid_y;
	cell_write_cursor[2] = 1;
	cell_write_cursor += 3;
	if (movement_task != 0 && movement_task[9] == '-' && *(int*) (movement_task + 0xf4) != 0 &&
		*(int*) (movement_task + 0x154) == -1) {
		path_point_index = *(int*) (movement_task + 0xf8);
		if (*(int**) (character + 0x124) != 0) {
			path_point_end_index = 2;
		}
		else {
			path_point_end_index = 1;
		}
		path_point_end_index = path_point_index + path_point_end_index;
		while (path_point_index < path_point_end_index && path_point_index < *(int*) (movement_task + 0xf0)) {
			path_point = (unsigned char*) (*(int*) (movement_task + 0xf4) + path_point_index * 2);
			ch_ConvertGridPointToCharacterGrid(
				scene_supermap,
				path_point[0],
				path_point[1],
				(int) ch_PathGridMap,
				cell_write_cursor,
				cell_write_cursor + 1
			);
			cell_write_cursor[2] = 2;
			cell_write_cursor += 3;
			path_point_index++;
		}
	}
	cell_write_cursor[2] = 0;
	if (first_cell[2] != 0) {
		cell_y_cursor = first_cell + 1;
		do {
			cell_flags = cell_y_cursor[1];
			if (cell_flags & 4) {
				break;
			}
			if (cell_y_cursor[4] == 0) {
				break;
			}
			if (cell_y_cursor[4] & 4) {
				break;
			}
			if (cell_y_cursor[2] > cell_y_cursor[-1] && cell_y_cursor[3] < cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] + 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] - 1;
				cell_write_cursor += 3;
			}
			else if (cell_y_cursor[2] > cell_y_cursor[-1] && cell_y_cursor[3] > cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] + 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] + 1;
				cell_write_cursor += 3;
			}
			else if (cell_y_cursor[2] < cell_y_cursor[-1] && cell_y_cursor[3] > cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] - 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] + 1;
				cell_write_cursor += 3;
			}
			else if (cell_y_cursor[2] < cell_y_cursor[-1] && cell_y_cursor[3] < cell_y_cursor[0]) {
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1] - 1;
				cell_write_cursor[1] = cell_y_cursor[0];
				cell_write_cursor += 3;
				cell_write_cursor[2] = cell_y_cursor[1] | 4;
				cell_write_cursor[0] = cell_y_cursor[-1];
				cell_write_cursor[1] = cell_y_cursor[0] - 1;
				cell_write_cursor += 3;
			}
			cell_y_cursor += 3;
		} while (cell_y_cursor[1] != 0);
	}
	cell_write_cursor[2] = 0;
	return 1;
}

/* Checks a walking character against the characters in its way and plans a new
 * path around them when it is blocked. Returns the number of new points, 0
 * without a new path, -1 on failure and -2 when the target is the start. */
/* ADDRESS: GOLDTL 0x00408540 */
/* ADDRESS: GOLDDETL 0x004076e0 */
/* ADDRESS: GOLDDE 0x004079b0 */
int ch_ReplanBlockedPath(int character, int blocker_count, int* blockers)
{
	WALKER* self = (WALKER*) character;
	int blocked = 0;
	WALK* walk;
	WALK* other_walk;
	WALKER* other;
	GRID* map;
	void* grid;
	PATH_POINT* point;
	int scene;
	int radius;
	int position;
	int x, y;
	float height;
	int i, j, k;
	int reach;
	int last;
	int tail_count;
	int count;
	OCCUPIED_CELL cells[32];
	PATH_POINT tail[TAIL_POINTS];

	walk = self->walk;
	scene = d3_GetContextIndex(self->universe);
	if (walk->kind != '-') {
		return -1;
	}
	map = (GRID*) d3sm_GetObjectSuperMap(self);
	ch_CopyMapBounds(ch_PathGridMap, (struct Vec3i*) map);
	radius = 50.0f / map->cell_size + 0.5;
	radius = min(10, radius);
	position = walk->position;
	/* NOLINTNEXTLINE(bugprone-branch-clone): both arms are in the native code. */
	if (*(int*) (d3_ActiveScene + scene * SCENE_STRIDE + 0xac)) {
		((GRID*) ch_PathGridMap)->cell_size = 60.0f;
	}
	else {
		((GRID*) ch_PathGridMap)->cell_size = 60.0f;
	}
	{
		int next_x, next_y;
		int linked_x, linked_y;
		int self_x, self_y;

		point = &walk->points[position];
		ch_ConvertGridPointToCharacterGrid((int) map, point->x, point->y, (int) ch_PathGridMap, &next_x, &next_y);
		grid = ch_PathGridMap;
		if (self->linked) {
			ch_WorldToGridCoordinates(grid, (*self->linked)->position, &linked_x, &linked_y);
		}
		ch_WorldToGridCoordinates(grid, self->object->position, &self_x, &self_y);

		for (i = 0; i < blocker_count; i++) {
			if (blocked & 1) {
				break;
			}
			other = ((WALKER*) blockers[i]);
			other_walk = other->walk;
			for (j = 0; j < 16; j++) {
				if (self->blockers[j].walker == other && (self->blockers[j].flags & 1)) {
					break;
				}
			}
			ch_CollectCharacterOccupiedCells((int) map, (char*) other, (int*) cells);
			for (j = 0; j < 32; j++) {
				if (cells[j].flags == 0) {
					break;
				}
				if (cells[j].flags & 2) {
					if (cells[j].x == next_x && cells[j].y == next_y) {
						blocked = 1;
						break;
					}
					continue;
				}
				if (cells[j].flags & 1) {
					if (cells[j].x == self_x && cells[j].y == self_y) {
						blocked = 5;
						goto next_blocker;
					}
					if (cells[j].x == next_x && cells[j].y == next_y) {
						if (IS_WALKING(other_walk)) {
							for (k = 0; k < 16; k++) {
								if (self->blockers[k].walker == 0) {
									break;
								}
								if (((WALKER*) blockers[i])->blockers[k].walker == self &&
									(((WALKER*) blockers[i])->blockers[k].flags & 2)) {
									blocked = 1;
									goto next_blocker;
								}
							}
							SET_DISTANCE(self, self->object, ((WALKER*) blockers[i])->object);
							blocked = 2;
						}
						else {
							blocked = 5;
						}
						break;
					}
					if (IS_WALKING(other_walk)) {
						continue;
					}
					if (cells[j].x == linked_x && cells[j].y == linked_y) {
						blocked = 1;
						break;
					}
				}
				else if (cells[j].flags & 8) {
					if (cells[j].x == next_x && cells[j].y == next_y) {
						if (IS_WALKING(other_walk)) {
							for (k = 0; k < 16; k++) {
								if (self->blockers[k].walker == 0) {
									break;
								}
								if (((WALKER*) blockers[i])->blockers[k].walker == self &&
									(((WALKER*) blockers[i])->blockers[k].flags & 2)) {
									blocked = 1;
									goto next_cell;
								}
							}
							SET_DISTANCE(self, self->object, *((WALKER*) blockers[i])->linked);
							blocked = 2;
						}
						else {
							blocked = 5;
							break;
						}
					}
					else if (cells[j].x == linked_x && cells[j].y == linked_y) {
						blocked = 1;
						break;
					}
				}
			next_cell:;
			}
		next_blocker:;
		}
	}
	if (blocked) {
		memset(self->blockers, 0, sizeof(self->blockers));
		for (i = 0; i < blocker_count; i++) {
			self->blockers[i].walker = ((WALKER*) blockers[i]);
			self->blockers[i].flags = blocked;
		}
		if (blocked & 1) {
			int goal_x, goal_y;
			if (self->distance < 0.5) {
				self->distance = 0.5f;
			}

			/* Block the next steps of the walking characters. */
			for (i = 0; i < blocker_count; i++) {
				other_walk = ((WALKER*) blockers[i])->walk;
				if (other_walk && other_walk->kind == '-' && other_walk->points && other_walk->state == -1) {
					reach = min(3, radius);
					if (((WALKER*) blockers[i])->linked) {
						j = max(1, other_walk->position - 2);
					}
					else {
						j = max(1, other_walk->position);
					}
					for (k = j; k < j + 2 && k < other_walk->count; k++) {
						x = other_walk->points[k].x;
						y = other_walk->points[k].y;
						if (k == other_walk->count - 1) {
							ch_MarkGridDiamond(x, y, scene, BLOCKED_CELL, reach);
						}
						else {
							ch_MarkGridDiamond(x, y, scene, 1, reach);
						}
					}
				}
			}
			/* Clear the place of the walking characters, block that of the others. */
			for (i = 0; i < blocker_count; i++) {
				other_walk = ((WALKER*) blockers[i])->walk;
				if (other_walk && other_walk->kind == '-' && other_walk->points && other_walk->state == -1) {
					if (d3sm_3D2SuperMap((float*) map, ((WALKER*) blockers[i])->object->position, &x, &y, &height)) {
						ch_MarkGridDiamond(x, y, scene, 0, radius);
					}
					if (((WALKER*) blockers[i])->linked &&
						d3sm_3D2SuperMap((float*) map, (*((WALKER*) blockers[i])->linked)->position, &x, &y, &height)) {
						ch_MarkGridDiamond(x, y, scene, 0, radius * 2);
					}
				}
				else {
					if (d3sm_3D2SuperMap((float*) map, ((WALKER*) blockers[i])->object->position, &x, &y, &height)) {
						reach = min(9, radius);
						if (other_walk && other_walk->state != -1) {
							ch_MarkGridDiamond(x, y, scene, 0, reach);
						}
						else {
							ch_MarkGridDiamond(x, y, scene, BLOCKED_CELL, reach);
						}
					}
					if (((WALKER*) blockers[i])->linked &&
						d3sm_3D2SuperMap((float*) map, (*((WALKER*) blockers[i])->linked)->position, &x, &y, &height)) {
						ch_MarkGridDiamond(x, y, scene, BLOCKED_CELL, radius * 2);
					}
				}
			}

			walk = self->walk;
			if (d3sm_3D2SuperMap((float*) map, walk->owner->object->position, &goal_x, &goal_y, &height)) {
				int free_x, free_y;

				last = min(walk->position + 16, walk->count - 1);
				tail_count = 0;
				for (j = last + 1; j < walk->count; j++) {
					tail[j - last - 1].x = walk->points[j].x;
					tail[j - last - 1].y = walk->points[j].y;
					tail_count++;
				}
				x = walk->points[last].x;
				y = walk->points[last].y;
				/* From here on blocked holds the factor of the search range, as in the native code. */
				if (self->universe == d3_Universes || d3_CurrentFloor) {
					blocked = 5;
				}
				else {
					blocked = 2;
				}
				if (!ch_FindWalkableCell(
						(char*) map,
						self->object->position,
						walk->target,
						x,
						y,
						&free_x,
						&free_y,
						radius * blocked,
						walk->search_flags | 1
					)) {
					ch_RestoreGridRegion((Grid*) map);
					return -1;
				}
				x = free_x;
				y = free_y;
				ch_WalkPathState.cells = (unsigned char*) ch_WalkPathCells;
				ch_WalkPathState.max = 0x200;
				if (map->cells[map->size * goal_y + goal_x].type == BLOCKED_CELL) {
					if (self->universe == d3_Universes || d3_CurrentFloor) {
						blocked = 5;
					}
					else {
						blocked = 2;
					}
					if (ch_FindWalkableCell(
							(char*) map,
							self->object->position,
							walk->target,
							goal_x,
							goal_y,
							&free_x,
							&free_y,
							radius * blocked,
							walk->search_flags | 1
						)) {
						goal_x = free_x;
						goal_y = free_y;
					}
				}
				if (FindPath(&ch_WalkPathState, (char*) map, goal_x, goal_y, x, y, self->path_flags) == 0xffff) {
					ch_RestoreGridRegion((Grid*) map);
					return -1;
				}
				k = ch_WalkPathState.n;
				if (walk->points) {
					m_FreeTracked(walk->points);
					walk->points = 0;
				}
				walk->points = m_alloc((k + tail_count) * sizeof(PATH_POINT), "ch:GetNewPath");
				count =
					ch_DownsamplePath((char*) self, (PairRun*) &ch_WalkPathState, (PathPt*) walk->points, (char*) map);
				for (j = 0; j < tail_count; j++) {
					walk->points[count + j].x = tail[j].x;
					walk->points[count + j].y = tail[j].y;
				}
				walk->count = count + tail_count;
				walk->position = 0;
				walk->segment = -1;
				x = walk->points[walk->count - 1].x;
				y = walk->points[walk->count - 1].y;
				d3_GridPointToWorld((char*) map, x, y, walk->segment_end);
				walk->segment_end[0] = ch_WalkPathWorldOffset[0] + walk->segment_end[0];
				walk->segment_end[1] = ch_WalkPathWorldOffset[1] + walk->segment_end[1];
				walk->segment_end[2] = ch_WalkPathWorldOffset[2] + walk->segment_end[2];
				if (walk->count >= 2 && walk->points[walk->count - 1].x == walk->points[walk->count - 2].x &&
					walk->points[walk->count - 1].y == walk->points[walk->count - 2].y) {
					walk->count--;
				}
				ch_RestoreGridRegion((Grid*) map);
				self->wait_steps = 4;
				if (goal_x == x && goal_y == y) {
					return -2;
				}
				return count;
			}
		}
	}
	return 0;
}

/* --- ch_IsNextPathSegmentClear.c --- */
#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x00409020 */

int ch_IsNextPathSegmentClear(char* walk_object)
{
	char* walk_action;
	char* supermap;
	unsigned char* waypoint;
	int waypoint_count;
	int first;
	int segment;
	int last;
	int cell_type;
	int is_clear;

	walk_action = *(char**) (walk_object + 0x128);
	supermap = (char*) d3sm_GetObjectSuperMap(walk_object);
	waypoint_count = *(int*) (walk_action + 0xf0);
	is_clear = 1;
	if (waypoint_count < 2) {
		return is_clear;
	}
	first = *(int*) (walk_action + 0xf8);
	last = first + 2 < waypoint_count - 2 ? first + 2 : waypoint_count - 2;
	for (segment = first < 1 ? 1 : first; segment < last; segment++) {
		waypoint = *(unsigned char**) (walk_action + 0xf4) + segment * 2;
		cell_type =
			*(int*) (*(char**) (supermap + 0x24) + (waypoint[1] * *(int*) (supermap + 0x20) + waypoint[0]) * 0x1c);
		if (cell_type == 0 || cell_type == 0xd) {
			is_clear = 0;
			break;
		}
	}
	return is_clear;
}
#endif

/* --- ch_BuildWalkPathBuffer.c --- */
/* Project a walk order to screen cells and build the path buffer. */

typedef struct PairRun PairRun;
typedef struct PathPt PathPt;
int ch_DownsamplePath(char* flags, PairRun* src, PathPt* dst, char* scale);

/* ADDRESS: GOLDTL 0x004090d0 */
/* ADDRESS: GOLDDETL 0x004081c0 */
/* ADDRESS: GOLD 0x00408490 */
/* ADDRESS: GOLDDE 0x00408490 */
unsigned int ch_BuildWalkPathBuffer(int walk_action)
{
	char* obj;
	char* tex;
	int startY;
	int tempX;
	int tempY;
	int destX;
	int destY;
	float floatTemp;
	int startX;

	obj = *(char**) (walk_action + 0x14);
	tex = (char*) d3sm_GetObjectSuperMap((int) obj);
	if (!d3sm_3D2SuperMap(
			(float*) tex,
			(float*) (*(int*) (*(int*) (walk_action + 0x14) + 0x34) + 0x4c),
			&startX,
			&startY,
			&floatTemp
		)) {
		return 0;
	}
	if (!d3sm_3D2SuperMap(
			(float*) tex,
			(float*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x4c),
			&destX,
			&destY,
			&floatTemp
		)) {
		return 0;
	}
	if (startX < 1) {
		startX = 1;
	}
	else if (startX > *(int*) (tex + 0x20) + -2) {
		startX = *(int*) (tex + 0x20) + -2;
	}
	if (startY < 1) {
		startY = 1;
	}
	else if (startY > *(int*) (tex + 0x20) + -2) {
		startY = *(int*) (tex + 0x20) + -2;
	}
	d3sm_FindNearestValidCell((int) tex, startX, startY, &tempX, &tempY);
	startX = tempX;
	startY = tempY;
	ch_FindWalkableCell(
		tex,
		(float*) (*(int*) (obj + 0x34) + 0x4c),
		(float*) (walk_action + 0x144),
		destX,
		destY,
		&tempX,
		&tempY,
		4,
		0
	);
	destX = tempX;
	destY = tempY;
	ch_WalkPathState.cells = (unsigned char*) ch_WalkPathCells;
	ch_WalkPathState.max = 0x200;
	if (FindPath(&ch_WalkPathState, tex, startX, startY, destX, destY, *(unsigned char*) (obj + 0x240)) == 0xffff) {
		return 0;
	}
	if (*(int*) (walk_action + 0xf4)) {
		m_FreeTracked((void*) *(int*) (walk_action + 0xf4));
		*(int*) (walk_action + 0xf4) = 0;
	}
	if ((*(int*) (walk_action + 0xf4) = (int) m_alloc(ch_WalkPathState.n * 2, "ch_t:waypoints")) == 0) {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		__asm {
			int 3 ; breakpoint trap
		}
#endif
	}
	*(int*) (walk_action + 0xf0) =
		ch_DownsamplePath(obj, (PairRun*) &ch_WalkPathState, (PathPt*) *(int*) (walk_action + 0xf4), tex);
	*(int*) (walk_action + 0xf8) = 0;
	*(int*) (walk_action + 0xfc) = -1;
	*(int*) (walk_action + 0x134) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x4c);
	*(int*) (walk_action + 0x138) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x50);
	*(int*) (walk_action + 0x13c) = *(int*) (*(int*) (*(int*) (walk_action + 0x110) + 0x34) + 0x54);
	return 1;
}

/* --- ch_StartTurn90Animation.c --- */
#if !defined(REBREW_GOLD)
/* Starts the 90 degree turn animation toward a heading, as the sibling handler
 * ch_ExecuteTurn90 does for queued tasks. Inferred from the native body at 0x004092d0
 * (485 bytes); the option block and the 2 x 0x58 current_frame pair are the same aggregates
 * StartObjectTransformAnimation hands to d3_CreateObjectAnimation. */

/* ADDRESS: GOLDTL 0x004092d0 */
int ch_StartTurn90Animation(char* owner, float angle)
{
	D3_OBJ_ANIM_FRAME frames[2];
	D3_OBJ_ANIM_FLAGS flags;
	char* stream;
	int type;

	if (!(angle >= 0.2)) {
		if (angle < (-0.2)) {
			*(char**) (owner + 0x70) = ch_AttachAni(owner, "bewegung/dreh_90_rechts", 1);
		}
	}
	else {
		*(char**) (owner + 0x70) = ch_AttachAni(owner, "bewegung/dreh_90_links", 1);
	}
	if (*(char**) (owner + 0x70) != 0) {
		TURN_VEC3 rot;

		stream = *(char**) (*(char**) (owner + 0x70) + 0x68);
		rot.v[0] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[0];
		rot.v[1] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[1];
		rot.v[2] = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].rot[2];
		type = (*(TURN_ANIM_FRAME**) (stream + 0x15c))[*(int*) (stream + 0x148) - 1].time - 0x1e;
		rot.v[0] = -rot.v[0];
		rot.v[1] = angle - rot.v[1];
		rot.v[2] = -rot.v[2];
		memset(&flags, 0, sizeof(flags));
		flags.bit_1_2 = 1;
		flags.bit_1_4 = 1;
		flags.bit_8_1 = 1;
		flags.bit_1_3 = 1;
		frames[0].unbekannt_000 = type;
		frames[0].drehung[0] = 0.0f;
		frames[0].drehung[1] = 0.0f;
		frames[0].drehung[2] = 0.0f;
		frames[0].position[0] = 0.0f;
		frames[0].position[1] = 0.0f;
		frames[0].position[2] = 0.0f;
		frames[1].drehung[0] = rot.v[0];
		frames[1].drehung[1] = rot.v[1];
		frames[1].drehung[2] = rot.v[2];
		frames[1].position[0] = 0.0f;
		frames[1].position[1] = 0.0f;
		frames[1].position[2] = 0.0f;
		*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
		return 1;
	}
	frames[0].unbekannt_000 = 8;
	memset(&flags, 0, sizeof(flags));
	flags.bit_1_2 = 1;
	flags.bit_1_4 = 1;
	flags.bit_8_1 = 1;
	flags.bit_1_3 = 1;
	frames[1].drehung[1] = angle;
	frames[0].drehung[0] = 0.0f;
	frames[0].drehung[1] = 0.0f;
	frames[0].drehung[2] = 0.0f;
	frames[0].position[0] = 0.0f;
	frames[0].position[1] = 0.0f;
	frames[0].position[2] = 0.0f;
	frames[1].drehung[0] = 0.0f;
	frames[1].drehung[2] = 0.0f;
	frames[1].position[0] = 0.0f;
	frames[1].position[1] = 0.0f;
	frames[1].position[2] = 0.0f;
	*(int*) (owner + 0x78) = d3_CreateObjectAnimation(*(char**) (owner + 0x34), flags, 2, frames);
	return 1;
}
#endif

/* --- ch_BuildWalkPath.c --- */

#define VA_6B5C38 ((int) ch_WalkPathWorldOffset)

/* Path start offset vector, VA_6B5C38..0x6b5c44. */
float ch_WalkPathWorldOffset[3];
extern char ch_SceneDebugSwitch;
/* Scratch path of the walk orders. */
struct path_421350 ch_WalkPathState;

typedef struct {
	unsigned int x;
	unsigned int z;
	int flags;
} GRID_CELL;

/* Rebuilds one object's render state from its definition record. Native
 * extent 1056 bytes. */
/* ADDRESS: GOLD 0x00408690 */
/* ADDRESS: GOLDTL 0x004094c0 */
/* ADDRESS: GOLDDETL 0x004083c0 */
/* ADDRESS: GOLDDE 0x00408690 */
unsigned int ch_BuildWalkPath(int rec, int gridContext)
{
	char buf[0x60];
	int start_row;
	int start_column;
	int obj;
	int r;
	void (*callback)(int);

	obj = *(int*) (rec + 0x14);
	if (*(int*) (obj + 0x7c) != 0) {
		sprintf(buf, "morph_%i", obj);
		d3_RemoveObjectAnimation((char*) (*(int*) (*(int*) (obj + 0x34) + 0x1ec) + 0xf4), buf);
		r = (int) d3_FindAnimByName(buf);
		d3_ReleaseAnim((char*) r, 1);
		*(int*) (obj + 0x7c) = 0;
	}
	d3_RemoveObjectAnim(*(int*) (obj + 0x34));
	*(int*) (obj + 0x80) = 0;
	*(int*) (obj + 0x7c) = 0;
	*(int*) (obj + 0x70) = 0;
	*(float*) (obj + 0x1a4) = 1.0f;
	*(unsigned short*) (*(int*) (rec + 0x14) + 0x8c) &= 0xfff7;
	*(int*) (rec + 0xf4) = 0;
	*(int*) (rec + 0x104) = 0;
	*(int*) (rec + 0x154) = -1;
	memset((void*) (obj + 0x90), 0, 0x80);
	{
		GRID_CELL cell;
		cell.x = *(unsigned int*) (rec + 0x30);
		cell.z = *(unsigned int*) (rec + 0x34);
		if (d3_GetContextIndex((void*) *(int*) (obj + 0x88)) != *(int*) (rec + 0x38)) {
			ch_RemoveQueueEntry((char*) rec);
			return 0;
		}
		if (*(unsigned char*) (rec + 0x160) & 8) {
			*(int*) (rec + 0x110) = (int) ch_FindCharacterByName(rec + 0x114);
		}
		r = d3sm_3D2SuperMap(
			(float*) gridContext,
			(float*) (*(int*) (*(int*) (rec + 0x14) + 0x34) + 0x4c),
			&start_column,
			&start_row,
			(float*) &cell.flags
		);
		if (r == 0) {
			if (ch_SceneDebugSwitch != 0) {
				*(unsigned char*) (*(int*) (rec + 0x14) + 0x8c) |= 8;
			}
			if (*(int*) (rec + 0xf4) != 0) {
				m_FreeTracked((void*) *(int*) (rec + 0xf4));
				*(int*) (rec + 0xf4) = 0;
			}
			ch_RemoveQueueEntry((char*) rec);
			return 0;
		}
		if (start_column < 1) {
			start_column = 1;
		}
		else {
			if (start_column > ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2) {
				start_column = ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2;
			}
		}
		if (start_row < 1) {
			start_row = 1;
		}
		else {
			if (start_row > ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2) {
				start_row = ((D3SM_MAP_RECORD*) gridContext)->f_20 - 2;
			}
		}
		if (*(unsigned char*) (obj + 4) & 4) {
			*(unsigned int*) (rec + 0x160) &= 0xffffffef;
		}
		if (*(unsigned int*) (rec + 0x160) & 0x10) {
			ch_FindWalkableCell(
				(char*) gridContext,
				(float*) (*(int*) (obj + 0x34) + 0x4c),
				(float*) (rec + 0x144),
				cell.x,
				cell.z,
				&cell.z,
				&cell.x,
				8,
				*(unsigned int*) (rec + 0x160)
			);
		}
		else {
			ch_FindWalkableCell(
				(char*) gridContext,
				(float*) (*(int*) (obj + 0x34) + 0x4c),
				(float*) (*(int*) (obj + 0x34) + 0x4c),
				cell.x,
				cell.z,
				&cell.z,
				&cell.x,
				8,
				*(unsigned int*) (rec + 0x160)
			);
		}
		ch_WalkPathState.cells = (unsigned char*) &ch_WalkPathCells;
		ch_WalkPathState.max = 0x200;
		if ((short) FindPath(
				(void*) &ch_WalkPathState,
				(char*) gridContext,
				start_column,
				start_row,
				cell.z,
				cell.x,
				*(unsigned char*) (obj + 0x240)
			) == -1) {
			*(char*) (*(int*) (rec + 0x14) + 0x110) = 0;
			if (ch_SceneDebugSwitch != 0) {
				*(unsigned char*) (*(int*) (rec + 0x14) + 0x8c) |= 8;
			}
			if (*(int*) (rec + 0xf4) != 0) {
				m_FreeTracked((void*) *(int*) (rec + 0xf4));
				*(int*) (rec + 0xf4) = 0;
			}
			callback = (void (*)(int)) * (int*) (rec + 0x15c);
			if (callback != 0) {
				callback(rec);
			}
			ch_RemoveQueueEntry((char*) rec);
			return 0;
		}
		*(int*) (rec + 0xf4) = (int) m_alloc(ch_WalkPathState.n * 2, "ch_t:waypoints");
		*(int*) (rec + 0xf0) = ch_DownsamplePath(
			(char*) obj,
			(void*) &ch_WalkPathState,
			(void*) *(int*) (rec + 0xf4),
			(char*) gridContext
		);
		*(int*) (rec + 0xf8) = 0;
		*(int*) (rec + 0xfc) = -1;
		d3_GridPointToWorld(
			(char*) gridContext,
			*(unsigned char*) *(int*) (rec + 0xf4),
			((unsigned char*) *(int*) (rec + 0xf4))[1],
			(float*) (rec + 0x124)
		);
		*(float*) (rec + 0x124) = ch_WalkPathWorldOffset[0] + *(float*) (rec + 0x124);
		*(float*) (rec + 0x128) = ch_WalkPathWorldOffset[1] + *(float*) (rec + 0x128);
		*(float*) (rec + 0x12c) = ch_WalkPathWorldOffset[2] + *(float*) (rec + 0x12c);
		if (*(unsigned char*) (rec + 0x160) & 8) {
			obj = *(int*) (rec + 0x110);
			*(int*) (rec + 0x134) = *(int*) (obj + 0x38);
			*(int*) (rec + 0x138) = *(int*) (obj + 0x3c);
			*(int*) (rec + 0x13c) = *(int*) (obj + 0x40);
		}
		else {
			d3_GridPointToWorld((char*) gridContext, cell.z, cell.x, (float*) (rec + 0x134));
			*(float*) (rec + 0x124) = ch_WalkPathWorldOffset[0] + *(float*) (rec + 0x124);
			*(float*) (rec + 0x128) = ch_WalkPathWorldOffset[1] + *(float*) (rec + 0x128);
			*(float*) (rec + 0x12c) = ch_WalkPathWorldOffset[2] + *(float*) (rec + 0x12c);
			if (*(unsigned char*) (rec + 0x160) & 0x10) {
				if (CompareVector3WithinTolerance((void*) (rec + 0x134), (void*) (rec + 0x144), 30.0f) == 0) {
					*(int*) (rec + 0x144) = *(int*) (rec + 0x134);
					*(int*) (rec + 0x148) = *(int*) (rec + 0x138);
					*(int*) (rec + 0x14c) = *(int*) (rec + 0x13c);
				}
			}
		}
		*(int*) (rec + 0x104) = 0;
		return 1;
	}
}

/* --- ch_PlayFootstepSound.c --- */
/* Plays the surface walking sound for the current path step: picks the
 * material name from the step type and remembers the step type on the object. */

extern int d3snd_FootstepSampleBank;
extern char ch_StepSampleName[];
extern int ch_FootstepVoicesThisFrame;

/* Surface name pools referenced by the reference body. */

char* sb_PrepareVoice(int, int);
void d3snd_PlayObjectSound(char*, void*, unsigned char, float);

/* ADDRESS: GOLD 0x00408ab0 */
/* ADDRESS: GOLDTL 0x004098e0 */
/* ADDRESS: GOLDDETL 0x004087e0 */
/* ADDRESS: GOLDDE 0x00408ab0 */
void ch_PlayFootstepSound(char* obj, int surface)
{
	char name[0x80];
	char* e;
	int stepType;
	char* r;

	e = *(char**) (obj + 0x14);
	if (*(int*) (e + 0x70) == 0) {
		return;
	}
	if (d3snd_FootstepSampleBank == 0) {
		return;
	}
	if (*(int*) &d3_ActiveScene != *(int*) (e + 0x88)) {
		return;
	}
	if (ch_RenderSceneId != *(int*) (e + 0x2c)) {
		return;
	}
	stepType = **(int**) (e + 0x70);
	if (stepType == *(unsigned char*) (obj + 0x100)) {
		return;
	}
	if (stepType != 4 && stepType != 0xc && stepType != 0x12 && stepType != 0x18) {
		return;
	}
	if ((*(unsigned char*) (e + 4) & 1) && ch_FootstepVoicesThisFrame < 3 &&
		d3_GetContextIndex((void*) *(int*) (e + 0x88)) != 0) {
		if (*(int*) (*(int*) (e + 0x88) + 0xac) != 0) {
			memcpy(name, "Normal_s", 9);
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (surface == 6 || surface == 0xb) {
				memcpy(name, "Stein_s", 8);
			}
			else if (surface == 3) {
				memcpy(name, "Erde_s", 7);
			}
			else if (surface == 4) {
				memcpy(name, "Wiese_s", 8);
			}
			else if (surface == 8) {
				memcpy(name, "Stein_s", 8);
			}
			else if (surface == 0xa) {
				memcpy(name, "Pfuetze_s", 10);
			}
			r = sb_PrepareVoice(d3snd_FootstepSampleBank, (int) name);
		}
		else {
			r = sb_PrepareVoice(d3snd_FootstepSampleBank, (int) ch_StepSampleName);
		}
		if (r != 0) {
			d3snd_PlayObjectSound(r, *(void**) (e + 0x34), 0x28, 500.0f);
			ch_FootstepVoicesThisFrame++;
		}
	}
	*(unsigned char*) (obj + 0x100) = *(unsigned char*) *(int**) (e + 0x70);
}

/* --- ch_StartWalkAnimation.c --- */

/* SIZE 0x75 */
struct anim_409ae0 {
	char pad0[0x5c];
	float speed;
	char pad60[0xd];
	unsigned char pad6d0 : 4;
	unsigned char looping : 1;
	unsigned char paused : 1;
	char pad6e[2];
	unsigned int flags;
	unsigned char pad740 : 1;
	unsigned char walk : 1;
	unsigned char turn : 1;
	unsigned char stop : 1;
};

/* Starts a walk event: removes a pending morph, attaches the walk (or cart
 * pulling) motion and scales its speed to the event's step time. */
/* ADDRESS: GOLDTL 0x00409ae0 */
/* ADDRESS: GOLDDETL 0x004089e0 */
/* ADDRESS: GOLDDE 0x00408cb0 */
int ch_StartWalkAnimation(char* ev, char* step)
{
	char* obj;
	float scale;
	char* morph;
	char name[0x60];

	obj = *(char**) (ev + 0x14);
	*(int*) (obj + 0x80) = 0;
	if (*(int*) (obj + 0x7c) != 0) {
		sprintf(name, "morph_%i", (int) obj);
		d3_RemoveObjectAnimation(*(char**) (*(char**) (obj + 0x34) + 0x1ec) + 0xf4, name);
		morph = d3_FindAnimByName(name);
		d3_ReleaseAnim(morph, 1);
		*(int*) (obj + 0x7c) = 0;
	}
	d3_RemoveObjectAnim(*(void**) (obj + 0x34));
	if (*(int*) (*(char**) (obj + 0x34) + 0x1cc) == 0) {
		ch_EnsureCharacterMeshes(obj);
	}
	if (*(int*) (obj + 0x124) != 0) {
		*(struct anim_409ae0**) (obj + 0x70) = (struct anim_409ae0*) ch_AttachAni(obj, "bewegung/karren_ziehen", 1);
	}
	else {
		*(struct anim_409ae0**) (obj + 0x70) = (struct anim_409ae0*) ch_AttachAni(obj, "bewegung/gehen", 1);
	}
	if (*(struct anim_409ae0**) (obj + 0x70) == 0) {
		if (ch_SceneDebugSwitch != 0) {
			(*(char**) (ev + 0x14))[0x8c] |= 8;
		}
		if (*(void**) (ev + 0xf4) != 0) {
			m_FreeTracked(*(void**) (ev + 0xf4));
			*(void**) (ev + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(ev);
		return 0;
	}
	(*(struct anim_409ae0**) (obj + 0x70))->looping = 0;
	(*(struct anim_409ae0**) (obj + 0x70))->flags = (*(struct anim_409ae0**) (obj + 0x70))->flags & ~2 | 1;
	if (*(int*) (obj + 4) & 8) {
		(*(struct anim_409ae0**) (obj + 0x70))->speed = 30.0f;
	}
	else if (*(int*) (obj + 4) & 0x10) {
		(*(struct anim_409ae0**) (obj + 0x70))->speed = 60.0f;
	}
	else {
		(*(struct anim_409ae0**) (obj + 0x70))->speed = 15.0f;
	}
	scale = 50.0f / ((D3SM_MAP_RECORD*) step)->f_10;
	if (2.0f < scale) {
		scale = 2.0f;
	}
	(*(struct anim_409ae0**) (obj + 0x70))->speed *= scale;
	(*(struct anim_409ae0**) (obj + 0x70))->walk = 1;
	(*(struct anim_409ae0**) (obj + 0x70))->stop = 0;
	(*(struct anim_409ae0**) (obj + 0x70))->turn = 1;
	(*(struct anim_409ae0**) (obj + 0x70))->paused = 0;
	*(int*) (ev + 0x104) = 1;
	return 1;
}

/* --- ch_UpdateWalkOnPath.c --- */
extern int ch_UpdateTime;

/* Keep the native declaration order. */
int CompareVector3WithinTolerance(float* a, float* b, float eps);

/* ADDRESS: GOLDTL 0x00409c90 */
/* ADDRESS: GOLDDETL 0x00408b90 */
/* ADDRESS: GOLDDE 0x00408e60 */
unsigned int ch_UpdateWalkOnPath(int walk_action, int supermap)
{
	char* eventEntry;
	char* supermap_or_scene_object;
	char* character;
	char buffer[64];
	int nearby_count_or_replan_result_or_scene_object;
	int path_point_index;
	float delay_or_x_delta_or_distance;
	float ct;
	float delay_or_y_delta_or_world_offset;
	float z_delta;
	float* waypoint_world_position;

	eventEntry = (char*) walk_action;
	supermap_or_scene_object = (char*) supermap;
	character = *(char**) (eventEntry + 0x14);
	if (*(unsigned char*) (character + 0x8e) >= 1) {
		goto Lafter;
	}
	if (!(*(unsigned char*) (character + 4) & 1)) {
		goto Lafter;
	}
	if (*(int*) (character + 0x70) != 0 && (*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 8)) {
		goto Lafter;
	}
	if (*(int*) &d3_ActiveScene != *(int*) (character + 0x88) && *(int*) (character + 0x88) != (int) &d3_Universes) {
		goto Lafter;
	}
	nearby_count_or_replan_result_or_scene_object = ch_FindNearbyWalkers(character, (char**) buffer);
	if (!nearby_count_or_replan_result_or_scene_object) {
		goto Lafter;
	}
	nearby_count_or_replan_result_or_scene_object =
		ch_ReplanBlockedPath((int) character, nearby_count_or_replan_result_or_scene_object, (int*) buffer);
	if (nearby_count_or_replan_result_or_scene_object > 0) {
		if (!*(int*) (character + 0x70)) {
			goto Lafter;
		}
		if (*(int*) (character + 4) & 8) { /* NOLINT(bugprone-branch-clone): preserve the measured two-branch layout. */
			delay_or_x_delta_or_distance = 30.0f;
		}
		else if (*(int*) (character + 4) & 0x10) {
			delay_or_x_delta_or_distance = 30.0f;
		}
		else {
			delay_or_x_delta_or_distance = 15.0f;
		}
		if (*(int*) (*(int*) (character + 0x88) + 0xac)) {
			delay_or_x_delta_or_distance = (delay_or_x_delta_or_distance * 3.0);
		}
		delay_or_y_delta_or_world_offset = 50.0f / *(float*) (supermap_or_scene_object + 0x10);
		ct = 2.0f;
		if (ct < delay_or_y_delta_or_world_offset) {
			delay_or_y_delta_or_world_offset = delay_or_x_delta_or_distance;
		}
		*(float*) (*(int*) (character + 0x70) + 0x5c) = delay_or_y_delta_or_world_offset + delay_or_x_delta_or_distance;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 2;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 0xf7;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 4;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) & 0xdf;
		nearby_count_or_replan_result_or_scene_object = *(int*) (*(int*) (eventEntry + 0x14) + 0x34);
		delay_or_x_delta_or_distance =
			*(float*) (nearby_count_or_replan_result_or_scene_object + 0x4c) - *(float*) (eventEntry + 0x124);
		delay_or_y_delta_or_world_offset =
			*(float*) (nearby_count_or_replan_result_or_scene_object + 0x50) - *(float*) (eventEntry + 0x128);
		z_delta = *(float*) (nearby_count_or_replan_result_or_scene_object + 0x54) - *(float*) (eventEntry + 0x12c);
		delay_or_x_delta_or_distance = sqrt(
			delay_or_x_delta_or_distance * delay_or_x_delta_or_distance +
			delay_or_y_delta_or_world_offset * delay_or_y_delta_or_world_offset + z_delta * z_delta
		);
		*(float*) (eventEntry + 0x10c) = delay_or_x_delta_or_distance;
	}
	else if (nearby_count_or_replan_result_or_scene_object == -1) {
		if (*(int*) (character + 0x70)) {
			*(int*) (*(int*) (character + 0x70) + 0x60) = 0x3c23d70a;
		}
		*(int*) (eventEntry + 0x154) = *(int*) &ch_UpdateTime;
		return 0;
	}
	else if (nearby_count_or_replan_result_or_scene_object == -2) {
		ch_FinishAni(character);
		if (ch_SceneDebugSwitch) {
			*(unsigned char*) (*(int*) (eventEntry + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (eventEntry + 0xf4)) {
			m_FreeTracked(*(void**) (eventEntry + 0xf4));
			*(int*) (eventEntry + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(eventEntry);
		return 0;
	}
Lafter:
	if (*(int*) (eventEntry + 0xf8) &&
		(!*(int*) (character + 0x70) || !(*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 8))) {
		return 1;
	}
	if (*(unsigned char*) (eventEntry + 0x160) & 8) {
		if (*(int*) (eventEntry + 0xf8) % 4 == 0) {
			if (!CompareVector3WithinTolerance(
					(void*) (eventEntry + 0x134),
					(void*) (*(int*) (*(int*) (eventEntry + 0x110) + 0x34) + 0x4c),
					70.0f
				)) {
				ch_BuildWalkPathBuffer((int) eventEntry);
			}
		}
	}
	++*(int*) (eventEntry + 0xf8);
	if (*(unsigned char*) (character + 0x8e) > 0) {
		if (--*(unsigned char*) (character + 0x8e) == 0) {
			memset((character + 0x90), 0, 0x80);
		}
	}
	path_point_index = *(int*) (eventEntry + 0xf8);
	if (path_point_index >= *(int*) (eventEntry + 0xf0)) {
		if (*(int*) (eventEntry + 0xf4)) {
			m_FreeTracked(*(void**) (eventEntry + 0xf4));
			*(int*) (eventEntry + 0xf4) = 0;
		}
		if (*(unsigned int*) (eventEntry + 0x160) & 0x10) {
			if (*(int*) (character + 0x88) == (int) &d3_Universes && *(unsigned char*) (eventEntry + 0x158) > 4) {
				*(unsigned int*) (eventEntry + 0x160) = *(unsigned int*) (eventEntry + 0x160) & 0xffffffef;
			}
			if (!CompareVector3WithinTolerance(
					(void*) (*(int*) (character + 0x34) + 0x4c),
					(void*) (eventEntry + 0x144),
					5.0f
				)) {
				delay_or_x_delta_or_distance = *(float*) (eventEntry + 0x144);
				*(float*) (eventEntry + 0x124) = delay_or_x_delta_or_distance;
				*(int*) (eventEntry + 0x128) = *(int*) (eventEntry + 0x148);
				*(int*) (eventEntry + 0x12c) = *(int*) (eventEntry + 0x14c);
				*(float*) (*(int*) (character + 0x70) + 0x4c) = delay_or_x_delta_or_distance;
				*(int*) (*(int*) (character + 0x70) + 0x50) = *(int*) (eventEntry + 0x128);
				*(int*) (*(int*) (character + 0x70) + 0x54) = *(int*) (eventEntry + 0x12c);
				supermap_or_scene_object = *(char**) (*(int*) (eventEntry + 0x14) + 0x34);
				delay_or_x_delta_or_distance =
					*(float*) (supermap_or_scene_object + 0x4c) - *(float*) (eventEntry + 0x124);
				delay_or_y_delta_or_world_offset =
					*(float*) (supermap_or_scene_object + 0x50) - *(float*) (eventEntry + 0x128);
				z_delta = *(float*) (supermap_or_scene_object + 0x54) - *(float*) (eventEntry + 0x12c);
				*(int*) (eventEntry + 0x108) = 0xbf800000;
				delay_or_x_delta_or_distance = sqrt(
					delay_or_x_delta_or_distance * delay_or_x_delta_or_distance +
					delay_or_y_delta_or_world_offset * delay_or_y_delta_or_world_offset + z_delta * z_delta
				);
				*(float*) (eventEntry + 0x10c) = delay_or_x_delta_or_distance;
				*(int*) (*(int*) (character + 0x70) + 0x5c) = 0x40a00000;
				*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
					*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 2;
				*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
					*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 0xf7;
				*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) =
					*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) & 0xdf;
				++*(unsigned char*) (eventEntry + 0x158);
				return 0;
			}
			d3_SetNodePosition((void*) *(int*) (character + 0x34), (eventEntry + 0x144));
			ch_PlaceOnGround(character, 1);
		}
		ch_FinishAni(character);
		if (ch_SceneDebugSwitch) {
			*(unsigned char*) (*(int*) (eventEntry + 0x14) + 0x8c) |= 8;
		}
		ch_RemoveQueueEntry(eventEntry);
		return 0;
	}
	waypoint_world_position = (float*) (eventEntry + 0x124);
	d3_GridPointToWorld(
		supermap_or_scene_object,
		*(unsigned char*) (*(int*) (eventEntry + 0xf4) + path_point_index * 2),
		*(unsigned char*) (*(int*) (eventEntry + 0xf4) + 1 + path_point_index * 2),
		waypoint_world_position
	);
	delay_or_y_delta_or_world_offset = *(float*) &ch_WalkPathWorldOffset;
	*waypoint_world_position = delay_or_y_delta_or_world_offset + *waypoint_world_position;
	delay_or_y_delta_or_world_offset = *(float*) ((int) &ch_WalkPathWorldOffset + 0x4);
	*(float*) (eventEntry + 0x128) = delay_or_y_delta_or_world_offset + *(float*) (eventEntry + 0x128);
	delay_or_y_delta_or_world_offset = *(float*) ((int) &ch_WalkPathWorldOffset + 0x8);
	*(float*) (eventEntry + 0x12c) = delay_or_y_delta_or_world_offset + *(float*) (eventEntry + 0x12c);
	*(float*) (eventEntry + 0x108) = d3_ComputeYawToTarget((char*) *(int*) (character + 0x34), waypoint_world_position);
	nearby_count_or_replan_result_or_scene_object = *(int*) (*(int*) (eventEntry + 0x14) + 0x34);
	delay_or_x_delta_or_distance =
		*(float*) (nearby_count_or_replan_result_or_scene_object + 0x4c) - *waypoint_world_position;
	delay_or_y_delta_or_world_offset =
		*(float*) (nearby_count_or_replan_result_or_scene_object + 0x50) - *(float*) (eventEntry + 0x128);
	z_delta = *(float*) (nearby_count_or_replan_result_or_scene_object + 0x54) - *(float*) (eventEntry + 0x12c);
	delay_or_x_delta_or_distance = sqrt(
		delay_or_x_delta_or_distance * delay_or_x_delta_or_distance +
		delay_or_y_delta_or_world_offset * delay_or_y_delta_or_world_offset + z_delta * z_delta
	);
	*(float*) (eventEntry + 0x10c) = delay_or_x_delta_or_distance;
	if (*(int*) (character + 0x70)) {
		if (*(int*) (eventEntry + 0xf8) >= *(int*) (eventEntry + 0xf0) - 1 && *(int*) (eventEntry + 0xf0) > 1) {
			if (*(int*) (character + 4) & 8) {
				delay_or_x_delta_or_distance = 24.0f;
			}
			else if (*(int*) (character + 4) & 0x10) {
				delay_or_x_delta_or_distance = 64.0f;
			}
			else {
				delay_or_x_delta_or_distance = 8.0f;
			}
		}
		else if (*(int*) (character + 4) & 8) {
			delay_or_x_delta_or_distance = 45.0f;
		}
		else if (*(int*) (character + 4) & 0x10) {
			delay_or_x_delta_or_distance = 75.0f;
		}
		else {
			delay_or_x_delta_or_distance = 15.0f;
		}
		if (*(int*) (*(int*) (character + 0x88) + 0xac)) {
			delay_or_x_delta_or_distance = (delay_or_x_delta_or_distance * 3.0);
		}
		*(int*) (*(int*) (character + 0x70) + 0x4c) = *(int*) waypoint_world_position;
		*(int*) (*(int*) (character + 0x70) + 0x50) = *(int*) (eventEntry + 0x128);
		*(int*) (*(int*) (character + 0x70) + 0x54) = *(int*) (eventEntry + 0x12c);
		*(float*) (*(int*) (character + 0x70) + 0x5c) = delay_or_x_delta_or_distance;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) | 2;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x74) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x74) & 0xf7;
		*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) =
			*(unsigned char*) (*(int*) (character + 0x70) + 0x6d) & 0xdf;
	}
	return 1;
}

/* --- ch_WalkOnPathRotation.c --- */

extern int sprintf(char* buf, const char* fmt, ...);

void d3_SetObjectEulerRotation(int object, int x, int y, int z);

/* ADDRESS: GOLDTL 0x0040a200 */
/* ADDRESS: GOLDDETL 0x00409100 */
/* ADDRESS: GOLDDE 0x004093d0 */
void ch_WalkOnPathRotation(char* obj)
{
	char buf[256];
	float position[4];
	float relative[4];
	char* inst;
	char* o;
	float turnDelta;
	float turnStep;
	float angle;
	double base;
	int ticks;

	inst = *(char**) (obj + 0x14);
	if (*(float*) (obj + 0x108) < 0.0f) {
		o = *(char**) (inst + 0x34);
		turnDelta = d3_ComputeYawToTarget(o, (float*) (obj + 0x124));
		base = *(float*) (o + 0x88);
		*(float*) (obj + 0x108) = turnDelta;
		if (turnDelta <= 0.04 && turnDelta >= -0.04) {
			angle = turnDelta + *(float*) (o + 0x88);
			*(int*) (obj + 0x108) = 0;
		}
		else {
			ticks = ch_UpdateTime - ch_LastUpdateTime;
			turnStep = ticks * 0.9090909f;
			if (*(int*) (inst + 4) & 8) {
				turnStep *= 0.4f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				turnStep *= 1.4f;
			}
			if (fabs(turnDelta) > 2.0943951f && !(*(int*) (inst + 4) & 8)) {
				*(float*) (inst + 0x1a4) = 0.4f;
			}
			if (fabs(turnDelta) > 1.5707964f) {
				turnStep *= 0.19999998807907104f;
			}
			else if (fabs(turnDelta) > 1.0471976f) {
				turnStep *= 0.14f;
			}
			else if (fabs(turnDelta) > 0.52359879f) {
				turnStep *= 0.06f;
			}
			else {
				turnStep *= 0.04f;
			}
			angle = (base - turnStep);
			angle = fmod(angle, 6.2831855f);
			if (angle < 0.0) {
				angle += 6.2831855f;
			}
			if (angle < turnDelta + *(float*) (o + 0x88)) {
				angle = turnDelta + *(float*) (o + 0x88);
				*(int*) (obj + 0x108) = 0;
			}
		}
		d3_SetObjectEulerRotation((int) o, *(int*) (o + 0x84), *(int*) &angle, *(int*) (o + 0x8c));
		return;
	}
	if (*(float*) (obj + 0x108) > 0.0f) {
		o = *(char**) (inst + 0x34);
		turnDelta = d3_ComputeYawToTarget(o, (float*) (obj + 0x124));
		base = *(float*) (o + 0x88);
		*(float*) (obj + 0x108) = turnDelta;
		if (turnDelta <= 0.04 && turnDelta >= -0.04) {
			angle = turnDelta + *(float*) (o + 0x88);
			*(int*) (obj + 0x108) = 0;
		}
		else {
			ticks = ch_UpdateTime - ch_LastUpdateTime;
			turnStep = ticks * 0.9090909f;
			if (*(int*) (inst + 4) & 8) {
				turnStep *= 0.4f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				turnStep *= 0.8f;
			}
			if (fabs(turnDelta) > 2.0943951f && !(*(int*) (inst + 4) & 8)) {
				*(float*) (inst + 0x1a4) = 0.4f;
			}
			if (fabs(turnDelta) > 1.5707964f) {
				turnStep *= 0.19999998807907104f;
			}
			else if (fabs(turnDelta) > 1.0471976f) {
				turnStep *= 0.14f;
			}
			else if (fabs(turnDelta) > 0.52359879f) {
				turnStep *= 0.06f;
			}
			else {
				turnStep *= 0.04f;
			}
			angle = (base + turnStep);
			angle = fmod(angle, 6.2831855f);
			if (angle < 0.0) {
				angle += 6.2831855f;
			}
			if (angle > turnDelta + *(float*) (o + 0x88)) {
				angle = turnDelta + *(float*) (o + 0x88);
				*(int*) (obj + 0x108) = 0;
			}
		}
		d3_SetObjectEulerRotation((int) o, *(int*) (o + 0x84), *(int*) &angle, *(int*) (o + 0x8c));
		return;
	}
	o = *(char**) (inst + 0x34);
	position[0] = *(float*) (o + 0x4c);
	position[1] = *(float*) (o + 0x50);
	position[2] = *(float*) (o + 0x54);
	relative[0] = position[0] - *(float*) (obj + 0x124);
	relative[1] = position[1] - *(float*) (obj + 0x128);
	relative[2] = position[2] - *(float*) (obj + 0x12c);
	if ((float) sqrt(relative[2] * relative[2] + relative[1] * relative[1] + relative[0] * relative[0]) >
		*(float*) (obj + 0x10c) * 1.4) {
		if (*(int*) (obj + 0xf8) >= *(int*) (obj + 0xf0) - 1) {
			ch_SetPosition(inst, (float*) (obj + 0x124), 0);
		}
		inst = *(char**) (inst + 0x70);
		if (inst) {
			*((unsigned char*) inst + 0x74) |= 8;
		}
		sprintf(
			buf,
			"ch_WalkOnPathRotation(): Have missed my treshhold... %s "
			"[%f %f]",
			*(char**) (*(char**) (obj + 0x14) + 0x34),
			*(float*) (obj + 0x124),
			*(float*) (obj + 0x12c)
		);
	}
}

/* --- ch_WalkOnPath.c --- */

/* Character task fields used by this body. */

/* Shared float pool reached through raw .rdata addresses. */

/* ADDRESS: GOLDTL 0x0040a600 */
/* ADDRESS: GOLDDETL 0x00409500 */
/* ADDRESS: GOLD 0x004097d0 */
/* ADDRESS: GOLDDE 0x004097d0 */
void ch_WalkOnPath(char* obj)
{
#if defined(REBREW_GOLD)
#define CH_WALK_MODEL_FIELD 0x200
#else
#undef CH_WALK_MODEL_FIELD
#define CH_WALK_MODEL_FIELD 0x204
#endif
	char buf[256];
	char* inst;
	char* anim;
	int res;
	int cell;
	float speed;

	res = d3sm_GetObjectSuperMap(*(char**) (obj + 0x14));
	inst = *(char**) (obj + 0x14);
	if ((*(unsigned char*) (obj + 0x160) & 0x80) != 0) {
		anim = *(char**) (inst + 0x7c);
		if (anim != 0) {
			if ((anim[0x6d] & 0x20) == 0) {
				return;
			}
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	if (obj[0x190] != 0) {
		sprintf(buf, "%s_%s", "bewegung/gehen", inst + 0x130);
		vfs_ToSlashes(buf);
		anim = *(char**) (inst + 0x70);
		if (anim != 0) {
			d3_RemoveObjectAnimation(
				*(char**) (*(char**) (*(char**) (obj + 0x14) + 0x34) + 0x1ec) + 0xf4,
				*(char**) (anim + 0x68)
			);
		}
		*(char**) (inst + 0x70) = 0;
		ch_AdjustHeightToGround(obj);
		if (ch_SceneDebugSwitch != 0) {
			*(*(char**) (obj + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (obj + 0xf4) != 0) {
			m_FreeTracked(*(void**) (obj + 0xf4));
			*(int*) (obj + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	else {
		if (*(int*) (obj + 0x154) != -1) {
			if (ch_UpdateTime < *(int*) (obj + 0x154) + 225) {
				return;
			}
			anim = *(char**) (inst + 0x70);
			if (anim != 0) {
				*(float*) (anim + 0x60) = 1.0f;
			}
			*(int*) (obj + 0x154) = -1;
		}
		if (*(unsigned int*) (obj + 0x160) & 0x20) {
			*(int*) (obj + 0xc) = 0;
			*(unsigned int*) (obj + 0x160) &= ~0x20;
		}
		if (*(int*) (obj + 0xc) == 0) {
			if (*(*(char**) (inst + 0x88) + 0x3d5) != 0) {
				ch_RemoveQueueEntry(obj);
				return;
			}
			if (!ch_BuildWalkPath((int) obj, res)) {
				return;
			}
		}
		if (*(unsigned int*) (obj + 0x160) & 0x40) {
			anim = *(char**) (inst + 0x70);
			if (anim != 0 && (anim[0x6d] & 0x20) != 0) {
				d3_RemoveObjectAnimation(*(char**) (*(char**) (inst + 0x34) + 0x1ec) + 0xf4, *(char**) (anim + 0x68));
				d3_FreeObjectAnimation(*(char**) (inst + 0x34));
				*(int*) (inst + 0x78) = 0;
				*(unsigned int*) (obj + 0x160) &= ~0x40;
			}
			else {
				if (*(char**) (inst + 0x70) != 0) {
					return;
				}
				*(unsigned int*) (obj + 0x160) &= ~0x40;
			}
		}
		if (*(int*) (obj + 0x104) == 0) {
			/* native re-tests anim after the bit test; the chain reproduces that block */
			anim = *(char**) (inst + 0x70);
			if (anim == 0) {
				goto _Lc9;
			}
			if ((anim[0x6d] & 0x20) != 0) {
				goto _Lc9;
			}
			if (*(char**) (inst + 0x70) != 0) {
				goto _Lj9;
			}
		_Lc9:
			if (!ch_StartWalkAnimation((char*) obj, (char*) res)) {
				return;
			}
		_Lj9:;
		}
		if (*(int*) (obj + 0x104) == 0) {
			if (*(char**) (inst + 0x70) == 0) {
				if (ch_SceneDebugSwitch != 0) {
					*(*(char**) (obj + 0x14) + 0x8c) |= 8;
				}
				if (*(int*) (obj + 0xf4) != 0) {
					m_FreeTracked(*(void**) (obj + 0xf4));
					*(int*) (obj + 0xf4) = 0;
				}
				ch_RemoveQueueEntry(obj);
				return;
			}
		}
		if (*(int*) (obj + 0x104) == 0) {
			if (*(char**) (inst + 0x70) != 0) {
				return;
			}
		}
		cell = ch_AdjustHeightToGround(obj);
		ch_PlayFootstepSound(obj, cell);
		if (*(float*) (inst + 0x1a4) < 1.0) {
			speed = *(float*) (inst + 0x1a4);
			*(float*) (inst + 0x1a4) = speed + 0.01f;
		}
		if (*(int*) (obj + 0xf4) != 0 && !ch_UpdateWalkOnPath((int) obj, res)) {
			return;
		}
		if (*(int*) (obj + 0xf4) == 0 && (*(unsigned int*) (obj + 0x160) & 0x10) != 0) {
			anim = *(char**) (inst + 0x70);
			if (anim != 0 && (anim[0x74] & 8) != 0) {
				ch_FinishAni(inst);
				if (ch_SceneDebugSwitch != 0) {
					*(unsigned short*) (*(char**) (obj + 0x14) + 0x8c) |= 8;
				}
				*(unsigned int*) (obj + 0x160) |= 0x80;
				d3_SetNodePosition(*(char**) (inst + 0x34), (int*) (obj + 0x144));
				ch_PlaceOnGround(inst, d3_CurrentContextIndex != 0);
				return;
			}
		}
		ch_WalkOnPathRotation(obj);
		if (cell == 0 || cell == 0xd) {
			return;
		}
		anim = *(char**) (inst + 0x70);
		if (anim == 0) {
			return;
		}
		speed = 0.7f;
		if (*(int*) (inst + 0x2c) == -1 && *(int*) (*(char**) (inst + 0x34) + CH_WALK_MODEL_FIELD) != 0) {
			speed = ch_GameWalkSpeedScale;
		}
		if (*(unsigned int*) (inst + 4) & 8) {
			if (cell != 0xb && cell != 6) {
				*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) * *(float*) (inst + 0x1a4)) * speed) * 1.7f;
				return;
			}
			*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) * *(float*) (inst + 0x1a4)) * speed) * 1.9f;
			return;
		}
		if (cell != 0xb && cell != 6) {
			*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) * *(float*) (inst + 0x1a4)) * speed) * 2.2f;
			return;
		}
		*(float*) (anim + 0x60) = ((*(float*) (inst + 0x1a0) * *(float*) (inst + 0x1a4)) * speed) * 2.5f;
	}
#undef CH_WALK_MODEL_FIELD
#if defined(REBREW_GOLD)
#undef ch_UpdateTime
#undef d3_CurrentContextIndex
#undef ch_GameWalkSpeedScale
#endif
}
char ch_SceneDebugSwitch;

/* --- ch_WalkOnPath58.c --- */

extern float d3_ComputeYawToTarget(char*, float*);

#if defined(REBREW_GOLD)
#undef CH_WALK_MODEL_FIELD
#define CH_WALK_MODEL_FIELD 0x200
#else
#undef CH_WALK_MODEL_FIELD
#define CH_WALK_MODEL_FIELD 0x204
#endif

/* ADDRESS: GOLDTL 0x0040aa00 */
/* ADDRESS: GOLD 0x00409bd0 */
/* ADDRESS: GOLDDETL 0x00409900 */
/* ADDRESS: GOLDDE 0x00409bd0 */
void ch_WalkOnPath58(char* obj)
{
	char* inst;
	char* o;
	char* p;
	char* table;
	char* q;
	int v;
	int state;
	int r;
	int i;
	int j;
	int t;
	float d;
	float f;
	float a;
	double base;
	float position[4];
	float relative[4];
	char buf[0x100];
	char name[0x80];

	v = d3sm_GetObjectSuperMap(*(char**) (obj + 0x14));
	inst = *(char**) (obj + 0x14);
	if (*(int*) (obj + 0x154) != -1) {
		if (ch_UpdateTime < *(int*) (obj + 0x154) + 200) {
			return;
		}
		if (*(int*) (inst + 0x70) != 0) {
			*(float*) (*(int*) (inst + 0x70) + 0x60) = 1.0f;
		}
		*(int*) (obj + 0x154) = -1;
	}
	if (*(int*) (obj + 0xc) == 0) {
		if (*(int*) (inst + 0x7c) != 0) {
			sprintf(buf, "morph_%i", (int) inst);
			d3_RemoveObjectAnimation((char*) (*(int*) (*(int*) (inst + 0x34) + 0x1ec) + 0xf4), buf);
			r = (int) d3_FindAnimByName(buf);
			d3_ReleaseAnim((char*) r, 1);
			*(int*) (inst + 0x7c) = 0;
		}
		d3_RemoveObjectAnim(*(char**) (inst + 0x34));
		*(float*) (inst + 0x1a4) = 1.0f;
		*(int*) (inst + 0x80) = 0;
		*(int*) (inst + 0x7c) = 0;
		*(int*) (inst + 0x70) = 0;
		*(unsigned short*) (*(char**) (obj + 0x14) + 0x8c) &= 0xfff7;
		*(int*) (obj + 0xf4) = 0;
		memset((inst + 0x90), 0, 0x80);
		i = *(int*) (obj + 0x30);
		j = *(int*) (obj + 0x34);
		r = d3_GetContextIndex((void*) *(int*) (inst + 0x88));
		if (r != *(int*) (obj + 0x38)) {
			ch_RemoveQueueEntry(obj);
			return;
		}
		r = (int) m_alloc(0x200, "ch_t:waypoints");
		*(int*) (obj + 0xf4) = r;
		if (r == 0) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			__asm {
				int 3 ; breakpoint trap
			}
#endif
		}
		*(int*) (obj + 0xf0) = 0x100;
		*(int*) (obj + 0xf8) = 0;
		*(int*) (obj + 0xfc) = -1;
		for (t = 0; t < 0x100; t++) {
			(*(unsigned char**) (obj + 0xf4))[t * 2] = 0;
			(*(unsigned char**) (obj + 0xf4))[t * 2 + 1] = 0;
		}
		d3_GridPointToWorld(
			(char*) v,
			*(unsigned char*) (*(int*) (obj + 0xf4)),
			*(unsigned char*) (*(int*) (obj + 0xf4) + 1),
			(float*) (obj + 0x124)
		);
		d3_GridPointToWorld((char*) v, i, j, (float*) (obj + 0x124));
		*(int*) (obj + 0x104) = 0;
		return;
	}
	if (*(int*) (obj + 0x104) == 0) {
		p = *(char**) (inst + 0x70);
		if (p == 0) {
			goto start_walk;
		}
		if ((*(unsigned char*) (p + 0x6d) & 0x20) != 0) {
			goto start_walk;
		}
		if (*(char**) (inst + 0x70) == 0) {
		start_walk:
			*(int*) (inst + 0x80) = 0;
			if (*(int*) (inst + 0x7c) != 0) {
				sprintf(buf, "morph_%i", (int) inst);
				d3_RemoveObjectAnimation((char*) (*(int*) (*(int*) (inst + 0x34) + 0x1ec) + 0xf4), buf);
				r = (int) d3_FindAnimByName(buf);
				d3_ReleaseAnim((char*) r, 1);
				*(int*) (inst + 0x7c) = 0;
			}
			d3_RemoveObjectAnim(*(char**) (inst + 0x34));
			if (*(int*) (*(int*) (inst + 0x34) + 0x1cc) == 0) {
				ch_EnsureCharacterMeshes(inst);
			}
			if (*(int*) (inst + 0x124) != 0) {
				p = ch_AttachAni(inst, "bewegung/karren_ziehen", 1);
			}
			else {
				p = ch_AttachAni(inst, "bewegung/gehen", 1);
			}
			*(char**) (inst + 0x70) = p;
			if (p == 0) {
				if (ch_SceneDebugSwitch) {
					*(unsigned char*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
				}
				if (*(int*) (obj + 0xf4) != 0) {
					m_FreeTracked(*(char**) (obj + 0xf4));
					*(int*) (obj + 0xf4) = 0;
				}
				ch_RemoveQueueEntry(obj);
				return;
			}
			*(unsigned char*) (p + 0x6d) &= 0xef;
			*(int*) (*(char**) (inst + 0x70) + 0x70) = (*(int*) (*(char**) (inst + 0x70) + 0x70) & 0xfffffffd) | 1;
			*(int*) (*(char**) (inst + 0x70) + 0x4c) = *(int*) (obj + 0x124);
			*(int*) (*(char**) (inst + 0x70) + 0x50) = *(int*) (obj + 0x128);
			*(int*) (*(char**) (inst + 0x70) + 0x54) = *(int*) (obj + 0x12c);
			if (*(int*) (inst + 4) & 8) {
				*(float*) (*(char**) (inst + 0x70) + 0x5c) = 30.0f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				*(float*) (*(char**) (inst + 0x70) + 0x5c) = 60.0f;
			}
			else {
				*(float*) (*(char**) (inst + 0x70) + 0x5c) = 15.0f;
			}
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) |= 2;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) &= 0xf7;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) |= 4;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x6d) &= 0xdf;
			*(int*) (obj + 0x104) = 1;
		}
	}
	if (*(unsigned char*) (obj + 0x190) != 0) {
		sprintf(name, "%s_%s", "bewegung/gehen", *(char**) (obj + 0x14) + 0x130);
		vfs_ToSlashes(name);
		if (*(int*) (inst + 0x70) != 0) {
			d3_RemoveObjectAnimation(
				(char*) (*(int*) (*(int*) (*(char**) (obj + 0x14) + 0x34) + 0x1ec) + 0xf4),
				*(char**) (*(int*) (inst + 0x70) + 0x68)
			);
		}
		*(int*) (inst + 0x70) = 0;
		ch_AdjustHeightToGround(obj);
		if (ch_SceneDebugSwitch) {
			*(unsigned short*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (obj + 0xf4) != 0) {
			m_FreeTracked(*(char**) (obj + 0xf4));
			*(int*) (obj + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	if (*(int*) (obj + 0x104) == 0 && *(int*) (inst + 0x70) == 0) {
		if (ch_SceneDebugSwitch) {
			*(unsigned short*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
		}
		if (*(int*) (obj + 0xf4) != 0) {
			m_FreeTracked(*(char**) (obj + 0xf4));
			*(int*) (obj + 0xf4) = 0;
		}
		ch_RemoveQueueEntry(obj);
		return;
	}
	if (*(int*) (obj + 0x104) == 0 && *(int*) (inst + 0x70) != 0) {
		return;
	}
	state = (int) ch_AdjustHeightToGround(obj);
	p = *(char**) (inst + 0x70);
	if (p != 0 && d3snd_FootstepSampleBank != 0 && d3_ActiveScene == *(int*) (inst + 0x88) &&
		ch_RenderSceneId == *(int*) (inst + 0x2c) && *(int*) p != *(unsigned char*) (obj + 0x100) &&
		(*(int*) p == 4 || *(int*) p == 0x0c || *(int*) p == 0x12 || *(int*) p == 0x18)) {
		if ((*(unsigned char*) (inst + 4) & 1) && ch_FootstepVoicesThisFrame < 3 &&
			d3_GetContextIndex((void*) *(int*) (inst + 0x88)) != 0) {
			o = *(char**) (inst + 0x88);
			if (*(int*) (o + 0xac) != 0) {
				strcpy(buf, "Normal_s");
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
				if (state == 6 || state == 0x0b) {
					strcpy(buf, "Stein_s");
				}
				else if (state == 3) {
					strcpy(buf, "Erde_s");
				}
				else if (state == 4) {
					strcpy(buf, "Wiese_s");
				}
				else if (state == 8) {
					strcpy(buf, "Stein_s");
				}
				else if (state == 0x0a) {
					strcpy(buf, "Pfuetze_s");
				}
				r = (int) sb_PrepareVoice(d3snd_FootstepSampleBank, (int) buf);
			}
			else {
				r = (int) sb_PrepareVoice(d3snd_FootstepSampleBank, (int) ch_StepSampleName);
			}
			if (r != 0) {
				d3snd_PlayObjectSound((char*) r, *(char**) (inst + 0x34), 0x28, 500.0f);
				ch_FootstepVoicesThisFrame++;
			}
		}
		*(unsigned char*) (obj + 0x100) = *(unsigned char*) (*(char**) (inst + 0x70));
	}
	if (*(float*) (inst + 0x1a4) < 1.0) {
		*(float*) (inst + 0x1a4) += 0.01f;
	}
	if (*(int*) (obj + 0xf8) == 0 ||
		(*(int*) (inst + 0x70) != 0 && (*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) & 8) != 0)) {
		table = *(char**) (obj + 0xf4);
		i = *(int*) (obj + 0xf8) + 1;
		if (*(unsigned char*) (table + i * 2) == 0 && *(unsigned char*) (table + i * 2 + 1) == 0 &&
			i < *(int*) (obj + 0xf0)) {
			j = i;
			q = table + i * 2;
			while (j < (i + 0x20 > 0x100 ? 0x100 : i + 0x20)) {
				if (*(unsigned char*) q != 0 || *(unsigned char*) (q + 1) != 0) {
					*(int*) (obj + 0xf8) = j - 1;
					goto next;
				}
				j++;
				q += 2;
			}
			if (j != i) {
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) &= 0xfd;
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) |= 8;
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x6d) |= 0x20;
				return;
			}
		}
	next:
		i = ++*(int*) (obj + 0xf8);
		if (i >= *(int*) (obj + 0xf0)) {
			ch_FinishAni(inst);
			if (ch_SceneDebugSwitch) {
				*(unsigned char*) (*(int*) (obj + 0x14) + 0x8c) |= 8;
			}
			if (*(int*) (obj + 0xf4) != 0) {
				m_FreeTracked(*(char**) (obj + 0xf4));
				*(int*) (obj + 0xf4) = 0;
			}
			ch_RemoveQueueEntry(obj);
			return;
		}
		j = *(unsigned char*) (table + i * 2 + 1);
		t = *(unsigned char*) (table + i * 2);
		d3_GridPointToWorld((char*) v, t, j, (float*) (obj + 0x124));
		d = d3_ComputeYawToTarget(*(char**) (inst + 0x34), (float*) (obj + 0x124));
		*(float*) (obj + 0x108) = d;
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		relative[0] = *(float*) (o + 0x4c) - *(float*) (obj + 0x124);
		relative[1] = *(float*) (o + 0x50) - *(float*) (obj + 0x128);
		relative[2] = *(float*) (o + 0x54) - *(float*) (obj + 0x12c);
		a = sqrt(relative[2] * relative[2] + relative[1] * relative[1] + relative[0] * relative[0]);
		*(float*) (obj + 0x10c) = a;
		if (*(int*) (inst + 0x70) != 0) {
			if (*(int*) (obj + 0xf8) < *(int*) (obj + 0xf0) - 1 || *(int*) (obj + 0xf0) <= 1) {
				if (*(int*) (inst + 4) & 8) {
					f = 45.0f;
				}
				else if (*(int*) (inst + 4) & 0x10) {
					f = 60.0f;
				}
				else {
					f = 15.0f;
				}
			}
			else if (*(int*) (inst + 4) & 8) {
				f = 24.0f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				f = 45.0f;
			}
			else {
				f = 8.0f;
			}
			if (*(int*) (*(int*) (inst + 0x88) + 0xac) != 0) {
				f *= 3.0;
			}
			*(int*) (*(char**) (inst + 0x70) + 0x4c) = *(int*) (obj + 0x124);
			*(int*) (*(char**) (inst + 0x70) + 0x50) = *(int*) (obj + 0x128);
			*(int*) (*(char**) (inst + 0x70) + 0x54) = *(int*) (obj + 0x12c);
			*(float*) (*(char**) (inst + 0x70) + 0x5c) = f;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) |= 2;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x74) &= 0xf7;
			*(unsigned char*) (*(char**) (inst + 0x70) + 0x6d) &= 0xdf;
		}
	}
	o = *(char**) (*(int*) (obj + 0x14) + 0x34);
	if (*(float*) (obj + 0x108) < 0.0f) {
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		d = d3_ComputeYawToTarget(o, (float*) (obj + 0x124));
		base = *(float*) (o + 0x88);
		*(float*) (obj + 0x108) = d;
		if (d <= 0.04 && d >= -0.04) {
			a = d + *(float*) (o + 0x88);
			*(int*) (obj + 0x108) = 0;
		}
		else {
			t = ch_UpdateTime - ch_LastUpdateTime;
			f = t * 0.9090908765792847f;
			if (*(int*) (inst + 4) & 8) {
				f *= 0.4f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				f *= 1.4f;
			}
			if (fabs(d) > 2.094395160675049 && !(*(int*) (inst + 4) & 8)) {
				a = base - f * 0.32f;
			}
			else if (fabs(d) > 1.5707963705062866) {
				a = base - f * 0.19999998807907104f;
			}
			else if (fabs(d) > 1.0471975803375244) {
				a = base - f * 0.14f;
			}
			else if (fabs(d) > 0.5235987901687622) {
				a = base - f * 0.08f;
			}
			else {
				a = base - f * 0.04f;
			}
			a = fmod(a, 6.2831855f);
			if (a < 0.0) {
				a += 6.2831855f;
			}
			if (a < d + *(float*) (o + 0x88)) {
				a = d + *(float*) (o + 0x88);
			}
		}
		d3_SetObjectEulerRotation((int) o, *(int*) (o + 0x84), *(int*) &a, *(int*) (o + 0x8c));
	}
	else if (*(float*) (obj + 0x108) > 0.0f) {
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		d = d3_ComputeYawToTarget(o, (float*) (obj + 0x124));
		base = *(float*) (o + 0x88);
		*(float*) (obj + 0x108) = d;
		if (d <= 0.04 && d >= -0.04) {
			a = d + *(float*) (o + 0x88);
			*(int*) (obj + 0x108) = 0;
		}
		else {
			t = ch_UpdateTime - ch_LastUpdateTime;
			f = t * 0.9090908765792847f;
			if (*(int*) (inst + 4) & 8) {
				f *= 0.4f;
			}
			else if (*(int*) (inst + 4) & 0x10) {
				f *= 1.4f;
			}
			if (fabs(d) > 2.094395160675049 && !(*(int*) (inst + 4) & 8)) {
				a = base - f * 0.32f;
			}
			else if (fabs(d) > 1.5707963705062866) {
				a = base + f * 0.19999998807907104f;
			}
			else if (fabs(d) > 1.0471975803375244) {
				a = base + f * 0.14f;
			}
			else if (fabs(d) > 0.5235987901687622) {
				a = base + f * 0.08f;
			}
			else {
				a = base + f * 0.04f;
			}
			a = fmod(a, 6.2831855f);
			if (a < 0.0) {
				a += 6.2831855f;
			}
			if (a > d + *(float*) (o + 0x88)) {
				a = d + *(float*) (o + 0x88);
			}
		}
		d3_SetObjectEulerRotation((int) o, *(int*) (o + 0x84), *(int*) &a, *(int*) (o + 0x8c));
	}
	else {
		o = *(char**) (*(int*) (obj + 0x14) + 0x34);
		position[0] = *(float*) (o + 0x4c);
		position[1] = *(float*) (o + 0x50);
		position[2] = *(float*) (o + 0x54);
		relative[0] = position[0] - *(float*) (obj + 0x124);
		relative[1] = position[1] - *(float*) (obj + 0x128);
		relative[2] = position[2] - *(float*) (obj + 0x12c);
		if ((float) sqrt(relative[2] * relative[2] + relative[1] * relative[1] + relative[0] * relative[0]) >
			*(float*) (obj + 0x10c) * 1.2) {
			if (*(int*) (obj + 0xf8) >= *(int*) (obj + 0xf0) - 1) {
				ch_SetPosition(*(char**) (obj + 0x14), (float*) (obj + 0x124), 0);
			}
			if (*(int*) (inst + 0x70) != 0) {
				*(unsigned char*) (*(int*) (inst + 0x70) + 0x74) |= 8;
			}
			sprintf(
				buf,
				"ch_WalkOnPath(): Have missed my treshhold... %s [%f %f]",
				*(char**) (*(int*) (obj + 0x14) + 0x34),
				*(float*) (obj + 0x124),
				*(float*) (obj + 0x12c)
			);
		}
	}
	if (state == 0 || state == 0x0d || *(int*) (inst + 0x70) == 0) {
		return;
	}
	p = *(char**) (inst + 0x70);
	f = 0.7f;
	if (*(int*) (inst + 0x2c) == -1 && *(int*) (*(int*) (inst + 0x34) + CH_WALK_MODEL_FIELD) != 0) {
		f = ch_GameWalkSpeedScale;
		if (*(int*) (inst + 0x124) == 0) {
			f += 0.2f;
		}
	}
	if (*(unsigned char*) (inst + 4) & 8) {
		if (state != 0x0b && state != 6) {
			f *= *(float*) (inst + 0x1a0);
			f *= *(float*) (inst + 0x1a4);
			*(float*) (p + 0x60) = f * 1.7f;
			return;
		}
		f *= *(float*) (inst + 0x1a0);
		f *= *(float*) (inst + 0x1a4);
		*(float*) (p + 0x60) = f * 1.9f;
		return;
	}
	else {
		if (state != 0x0b && state != 6) {
			f *= *(float*) (inst + 0x1a0);
			f *= *(float*) (inst + 0x1a4);
			*(float*) (p + 0x60) = f * 2.2f;
			return;
		}
		f *= *(float*) (inst + 0x1a0);
		f *= *(float*) (inst + 0x1a4);
		*(float*) (p + 0x60) = f * 2.5f;
		return;
	}
}

/* --- ch_QueueWalkToDummy.c --- */

/* ADDRESS: GOLDDETL 0x0040a630 */
/* ADDRESS: GOLD 0x0040a900 */
/* ADDRESS: GOLDDE 0x0040a900 */
char* ch_QueueWalkToDummy(char* owner, char* target_object)
{
#if defined(REBREW_GOLD)
#define CH_WALK_DUMMY_SCENE 0x208
#else
#define CH_WALK_DUMMY_SCENE 0x20c
#endif
	char* walk_action;
	char* supermap;
	float world_position[4];
	int grid_x;
	int grid_y;
	int c;

	walk_action = 0;
	d3_TransformPoint(target_object, target_object + 0x4c, world_position);
	supermap = *(char**) (*(char**) (target_object + CH_WALK_DUMMY_SCENE) + 0xb0);
	if (supermap == 0) {
		supermap = (char*) d3sm_GetSceneSuperMap(*(char**) (target_object + CH_WALK_DUMMY_SCENE));
	}
	if (d3sm_3D2SuperMap((float*) supermap, world_position, &grid_x, &grid_y, (float*) &c)) {
		walk_action = ch_CreateAction(
			owner,
			0x2d,
			grid_x,
			grid_y,
			d3_GetContextIndex(*(char**) (target_object + CH_WALK_DUMMY_SCENE))
		);
		if (walk_action != 0) {
			((CH_ACTION_RECORD*) walk_action)->f_160 |= 0x10;
			((CH_ACTION_RECORD*) walk_action)->f_144 = world_position[0];
			((CH_ACTION_RECORD*) walk_action)->f_148 = world_position[1];
			((CH_ACTION_RECORD*) walk_action)->f_14c = world_position[2];
		}
	}
	return walk_action;
#undef CH_WALK_DUMMY_SCENE
}
#if defined(REBREW_GOLD)
#undef d3sm_3D2SuperMap
#undef d3_GetContextIndex
#endif

/* --- ch_RunWalkToRandomDummy.c --- */

/* Steps a walk-to-exit event: queues a walk to the room's exit cell. */
/* ADDRESS: GOLD 0x0040a9c0 */
/* ADDRESS: GOLDTL 0x0040b7f0 */
/* ADDRESS: GOLDDETL 0x0040a6f0 */
/* ADDRESS: GOLDDE 0x0040a9c0 */
void ch_RunWalkToRandomDummy(char* ev)
{
	char* map;
	char* door;
	CH_ACTION_RECORD* walk;
	int saved;
	int room;
	int col;
	int row;
	float height;
	float pos[4];

	if (*(int*) (ev + 0xc) != 0) {
		return;
	}
	map = (char*) d3sm_GetObjectSuperMap(*(char**) (ev + 0x14));
	saved = d3_CurrentContextIndex;
	room = d3_GetContextIndex((void*) *(int*) (*(char**) (ev + 0x14) + 0x88));
	if (room != *(int*) (ev + 0x30)) {
		ch_RemoveQueueEntry(ev);
		return;
	}
	d3_SelectSceneContext(room, 1);
	door = ch_SelectRandomDummy();
	if (door != 0 && map != 0) {
		d3_TransformPoint(door, door + 0x4c, pos);
		if (d3sm_3D2SuperMap((float*) map, pos, &col, &row, &height)) {
			walk = (CH_ACTION_RECORD*) ch_InsertAction(*(char**) (ev + 0x14), ev, 0x2d, col, row, room);
			walk->f_160 |= 0x10;
			walk->f_144 = pos[0];
			walk->f_148 = pos[1];
			walk->f_14c = pos[2];
			strcpy(((char*) walk) + 0x70, "Walk2RndDummy");
		}
	}
	ch_RemoveQueueEntry(ev);
	d3_SelectSceneContext(saved, 1);
}

/* --- ch_QueueWalkToDummyRotate.c --- */
#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object_view_gold.h"
#define SCENE_CONTEXT(object) (((D3_OBJECT_VIEW_GOLD*) (object))->f_208)
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
#define SCENE_CONTEXT(object) (((D3_OBJECT_VIEW_TL*) (object))->f_20c.p)
#endif

/* ADDRESS: GOLDTL 0x0040b920 */
/* ADDRESS: GOLDDETL 0x0040a820 */
/* ADDRESS: GOLD 0x0040aaf0 */
/* ADDRESS: GOLDDE 0x0040aaf0 */
void ch_QueueWalkToDummyRotate(char* owner, char* e)
{
	char* g;
	char* r;
	float a[4];
	float b[4];
	int x;
	int y;
	int z;
	float ang;

	g = (char*) d3sm_GetObjectSuperMap(owner);
	d3_TransformPoint(e, e + 0x4c, a);
	d3_TransformDirection(e, d3_UnitAxisVectors, b);
	ang = d3_SignedPlanarAngle(d3_UnitAxisVectors, b);
	if (d3sm_3D2SuperMap((float*) g, a, &x, &y, (float*) &z)) {
		r = ch_CreateAction(owner, 0x2d, x, y, d3_GetContextIndex(SCENE_CONTEXT(e)));
		((CH_ACTION_RECORD*) r)->f_160 |= 0x10;
		((CH_ACTION_RECORD*) r)->f_144 = a[0];
		((CH_ACTION_RECORD*) r)->f_148 = a[1];
		((CH_ACTION_RECORD*) r)->f_14c = a[2];
		ch_CreateAction(owner, 7, (int) (-ang * 57.29577791868204), 1);
	}
}

/* --- ch_DequeueIfIdle.c --- */
/* ch_DequeueIfIdle: if(!a[0xc]) { ch_SetVisible(a[0x14], a[0x30]); ch_RemoveQueueEntry(a); }. */

/* ADDRESS: GOLDDETL 0x0040a900 */
/* ADDRESS: GOLDDE 0x0040abd0 */
void ch_DequeueIfIdle(char* a)
{
	if (*(int*) (a + 0xc) != 0) {
		return;
	}
	ch_SetVisible((char*) *(int*) (a + 0x14), *(int*) (a + 0x30));
	ch_RemoveQueueEntry(a);
}

/* --- ch_UpdateFade.c --- */

typedef struct Col {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Col;
/* SIZE 0x4 */

typedef struct {
	char* ent;
	char pad4[0x7c];
} Hit;
/* SIZE 0x80 */

typedef struct {
	char pad0[0xc];
	int started;
	char pad10[4];
	char* ent;
	char pad18[0x30 - 0x18];
	int fade_in;
	char pad34[0x50 - 0x34];
	float start;
} Fade;
/* SIZE 0x54 */

/* ADDRESS: GOLDDETL 0x0040a930 */
/* ADDRESS: GOLDDE 0x0040ac00 */
void ch_UpdateFade(Fade* f)
{
	char* e;
	Col col;
	float alpha;
	Hit hit;

	e = f->ent;
	if (f->started == 0) {
		if (*(int*) (*(char**) (e + 0x34) + 0x1cc) == 0) {
			ch_RemoveQueueEntry((char*) (f));
			return;
		}
		if (ch_RenderSceneId != *(int*) (e + 0x2c) || ch_RenderSectorId != *(int*) (e + 0x30)) {
			if (*(int*) (e + 0x2c) != -1) {
				ch_SetVisible(e, 0);
			}
			else {
				ch_SetVisible(e, f->fade_in);
			}
			ch_RemoveQueueEntry((char*) (f));
			return;
		}
		ch_SetVisible(e, 1);
		memset(&col, 0, sizeof(col));
		col.c &= 0xfe;
		col.a = 0xff;
		d3_ChangeObjectTransparency(
			*(char**) (e + 0x34),
			(char*) *(int*) (*(char**) (e + 0x34) + 0x1cc),
			*(Key4_4027b0*) &col
		);
		if (*(char***) (e + 0x124) != 0) {
			d3_ChangeObjectTransparency(
				**(char***) (e + 0x124),
				(char*) *(int*) (**(char***) (e + 0x124) + 0x1cc),
				*(Key4_4027b0*) &col
			);
		}
		if (*(char**) (e + 0x22c) != 0) {
			d3_ChangeObjectTransparency(
				*(char**) (e + 0x22c),
				(char*) *(int*) (*(char**) (e + 0x22c) + 0x1cc),
				*(Key4_4027b0*) &col
			);
		}
		f->start = (ch_UpdateTime - 1);
		*(unsigned short*) (e + 0x8c) = (*(unsigned short*) (e + 0x8c) & 0xbfff) | 0x40;
	}
	alpha = f->fade_in == 0 ? 1.0f - (ch_UpdateTime - f->start) * 0.02f : (ch_UpdateTime - f->start) * 0.02f;
	if (!(alpha > 0.0f)) {
		alpha = 0.0f;
	}
	else if (!(alpha < 1.0f)) {
		alpha = 1.0f;
	}
	if (*(int*) (e + 0x88) == d3_ActiveScene && f->fade_in != 0 && (*(unsigned short*) (e + 0x8c) & 0x4000) == 0 &&
		alpha < 0.1 && ch_FindNearbyCharacters(e, &hit.ent, 30.0f) != 0) {
		f->start = (ch_UpdateTime - 1);
		*(unsigned short*) (hit.ent + 0x8c) |= 0x4000;
		ch_InsertAction(e, (char*) f, 0x3b, 0x4b);
		return;
	}
	alpha *= 255.0f;
	memset(&col, 0, sizeof(col));
	col.c &= 0xfe;
	col.a = alpha;
	if (alpha != 255.0f && alpha != 0.0f) {
		d3_ChangeObjectTransparency(
			*(char**) (e + 0x34),
			(char*) *(int*) (*(char**) (e + 0x34) + 0x1cc),
			*(Key4_4027b0*) &col
		);
		if (*(char***) (e + 0x124) != 0) {
			d3_ChangeObjectTransparency(
				**(char***) (e + 0x124),
				(char*) *(int*) (**(char***) (e + 0x124) + 0x1cc),
				*(Key4_4027b0*) &col
			);
		}
		if (*(char**) (e + 0x22c) != 0) {
			d3_ChangeObjectTransparency(
				*(char**) (e + 0x22c),
				(char*) *(int*) (*(char**) (e + 0x22c) + 0x1cc),
				*(Key4_4027b0*) &col
			);
		}
	}
	if (alpha == 0.0f || alpha == 255.0f) {
		*(unsigned short*) (e + 0x8c) &= 0xffbf;
		col.c &= 0xfe;
		col.a = 0xff;
		d3_ChangeObjectTransparency(
			*(char**) (e + 0x34),
			(char*) *(int*) (*(char**) (e + 0x34) + 0x1cc),
			*(Key4_4027b0*) &col
		);
		if (*(char***) (e + 0x124) != 0) {
			d3_ChangeObjectTransparency(
				**(char***) (e + 0x124),
				(char*) *(int*) (**(char***) (e + 0x124) + 0x1cc),
				*(Key4_4027b0*) &col
			);
		}
		if (*(char**) (e + 0x22c) != 0) {
			d3_ChangeObjectTransparency(
				*(char**) (e + 0x22c),
				(char*) *(int*) (*(char**) (e + 0x22c) + 0x1cc),
				*(Key4_4027b0*) &col
			);
		}
		if (alpha == 0.0f) {
			ch_SetVisible(e, 0);
		}
		else if (alpha == 255.0f) {
			ch_SetVisible(e, 1);
		}
		ch_RemoveQueueEntry((char*) (f));
	}
}

/* --- ch_UpdateWait.c --- */
extern volatile int gm_GameTicks;

/* ADDRESS: GOLDDETL 0x0040ac80 */
/* ADDRESS: GOLDDE 0x0040af50 */
void ch_UpdateWait(char* entry)
{
	if (*(int*) (entry + 0xc) == 0) {
		*(int*) (entry + 0x34) = *(int*) ((char*) &gm_GameTicks);
	}
	if (*(unsigned int*) ((char*) &gm_GameTicks) > (unsigned int) (*(int*) (entry + 0x34) + *(int*) (entry + 0x30)) ||
		*(unsigned char*) (entry + 0x190) != 0) {
		ch_RemoveQueueEntry(entry);
	}
}

/* --- ch_ResetGridAndUniverseCache.c --- */
extern char* ch_PathGridSceneCache;
extern char* ch_RenderContextSceneCache;
#ifdef REBREW_GOLD
#define VA_67530C ((int) &ch_RenderSceneId)
#define VA_675310 ((int) &ch_RenderSectorId)
#define VA_6B5C54 ((int) &ch_PathGridSceneCache)
#define VA_6B5C58 ((int) &ch_RenderContextSceneCache)
#else
#define VA_67530C ((int) &ch_RenderSceneId)
#define VA_675310 ((int) &ch_RenderSectorId)
#define VA_6B5C54 ((int) &ch_PathGridSceneCache)
#define VA_6B5C58 ((int) &ch_RenderContextSceneCache)
#endif

#if defined(REBREW_GOLDDETL)
#define GRID_CACHE_X ((int) &ch_RenderSceneId)
#define GRID_CACHE_Y ((int) &ch_RenderSectorId)
#define UNIVERSE_CACHE_A ((int) &ch_PathGridSceneCache)
#define UNIVERSE_CACHE_B ((int) &ch_RenderContextSceneCache)
#else
#define GRID_CACHE_X VA_67530C
#define GRID_CACHE_Y VA_675310
#define UNIVERSE_CACHE_A VA_6B5C54
#define UNIVERSE_CACHE_B VA_6B5C58
#endif

/* ADDRESS: GOLD 0x0040af90 */
/* ADDRESS: GOLDTL 0x0040bdc0 */
/* ADDRESS: GOLDDETL 0x0040acc0 */
/* ADDRESS: GOLDDE 0x0040af90 */
void ch_ResetGridAndUniverseCache(void)
{
	*(int*) GRID_CACHE_X = -1;
	*(int*) GRID_CACHE_Y = -1;
	*(int*) UNIVERSE_CACHE_A = 0;
	*(int*) UNIVERSE_CACHE_B = 0;
}

/* --- ch_InitActionQueue.c --- */

void ch_Move2Universe(char* action);
void ch_ExecuteTurn90(char* task);

/* Allocates the character action queue and registers the action handlers. */
/* ADDRESS: GOLDTL 0x0040bde0 */
/* ADDRESS: GOLDDETL 0x0040ace0 */
/* ADDRESS: GOLDDE 0x0040afb0 */
int ch_InitActionQueue(void)
{
	ch_ActionQueuePool = m_alloc(0xc5440, "ch:Open:ActionQueue");
	if (ch_ActionQueuePool == 0) {
		return 0;
	}
	memset(((int*) ch_ActionDefinitions), 0, sizeof(int[0x4c0]));
	memset(((int*) ch_CharacterSlots), 0, sizeof(int[0x300]));
	ch_DeclareAction(7, ch_ExecuteTurn90, 1, "bewegung/dreh_90_rechts", 2);
	ch_DeclareAction(0, ch_ExecFinishAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(23, ch_ExecPlayAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(45, ch_WalkOnPath, 1, "bewegung/gehen", 3);
	ch_DeclareAction(58, ch_WalkOnPath58, 1, "bewegung/gehen", 3);
	ch_DeclareAction(57, ch_RunWalkToRandomDummy, 1, &(*str_empty), 1);
	ch_DeclareAction(46, ch_ExecPlayAnimation, 1, &(*str_empty), 1);
	ch_DeclareAction(47, ch_RunAnimationEvent, 1, &(*str_empty), 0);
	ch_DeclareAction(48, (void (*)(CH_ACTION*)) ch_RunStandUpAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(49, ch_TakingObject, 1, &(*str_empty), 0);
	ch_DeclareAction(50, ch_DroppingObject, 1, &(*str_empty), 0);
	ch_DeclareAction(51, ch_Move2Universe, 1, &(*str_empty), 3);
	ch_DeclareAction(53, ch_ExecTurnTowards, 1, &(*str_empty), 1);
	ch_DeclareAction(54, ch_ExecuteAttachAnimation, 1, &(*str_empty), 0);
	ch_DeclareAction(55, ch_DequeueIfIdle, 1, &(*str_empty), 1);
	ch_DeclareAction(56, ch_UpdateFade, 1, &(*str_empty), 1);
	ch_DeclareAction(59, ch_UpdateWait, 1, &(*str_empty), 1);
	ch_DeclareAction(52, UsingGate, 1, &(*str_empty), 5);
	memset(ch_FadeSlots, 0, sizeof(ch_FadeSlots));
	(*(int*) &ch_PathGridMap) = ch_AllocMap(60.0f);
	return 1;
}

/* --- ch_ShutdownCharacters.c --- */
/* SIZE 0x194 */
typedef struct {
	char pad0[9];
	char kind;
	char pada[0xf4 - 0xa];
	void* data;
	char padf8[0x194 - 0xf8];
} Slot;

char* ch_ActionQueuePool;

/* ADDRESS: GOLDDETL 0x0040aed0 */
/* ADDRESS: GOLDDE 0x0040b1a0 */
void ch_ShutdownCharacters(void)
{
	int i;
	char** p;
	void** d;

	if (ch_PathGridMap != 0) {
		ch_FreeMap((int) ch_PathGridMap);
	}
	if ((*(Slot**) &ch_ActionQueuePool) != 0) {
		for (i = 0; i < 2000; i++) {
			if ((*(Slot**) &ch_ActionQueuePool)[i].kind == 0x2d && (*(Slot**) &ch_ActionQueuePool)[i].data != 0) {
				d = &(*(Slot**) &ch_ActionQueuePool)[i].data;
				m_FreeTracked(*d);
				*d = 0;
			}
		}
	}
	p = ((char**) ch_CharacterSlots);
	do {
		if (*p != 0) {
			ch_DestroyCharacter(*p);
		}
		p++;
	} while ((int) p < (int) &((char**) ch_CharacterSlots)[0x300]);
	if ((*(Slot**) &ch_ActionQueuePool) != 0) {
		m_FreeTracked((*(Slot**) &ch_ActionQueuePool));
		(*(Slot**) &ch_ActionQueuePool) = 0;
	}
}

/* --- ch_ClearCharacters.c --- */

/* ADDRESS: GOLDDETL 0x0040af70 */
/* ADDRESS: GOLDDE 0x0040b240 */
void ch_ClearCharacters(void)
{
	int a;
	int v;

	for (a = (int) &ch_CharacterSlots; a < ((int) &ch_CharacterSlots + 0xc00); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			ch_DestroyCharacter((char*) v);
			*(int*) a = 0;
		}
	}
}

/* --- ch_NewAction.c --- */

/* ADDRESS: GOLDDETL 0x0040afa0 */
/* ADDRESS: GOLDDE 0x0040b270 */
CH_ACTION* ch_NewAction(char* e)
{
	CH_ACTION* t;
	CH_ACTION* p;

	t = (CH_ACTION*) ch_GetFreeQueueEntry();
	if (t == 0) {
		ReportMessage("ch_InsertAction(): Could not ch_GetFreeQueueEntry()");
		return 0;
	}
	memset(t, 0, sizeof(CH_ACTION));
	if (*(CH_ACTION**) (e + 0x128) == 0) {
		*(CH_ACTION**) (e + 0x128) = t;
	}
	else {
		p = *(CH_ACTION**) (e + 0x128);
		while (p->naechste != 0) {
			p = p->naechste;
		}
		p->naechste = t;
		t->vorherige = p;
	}
	t->besitzer = e;
	t->zustand = 0;
	t->ausfuehren = 0;
	t->naechste = 0;
	t->merkmale = 0;
	ch_ValidateActionLinks(e, t);
	return t;
}

/* --- ch_CreateAction.c --- */

/* SIZE 0x4c. nargs sits at +0x48, the dword the copy loop indexes. */
typedef struct {
	void (*handler)(CH_ACTION* t);
	unsigned char kind;
	char name[0x43];
	int nargs;
} ChActionEntry;

/* Build a task for kind and copy the trailing stack dwords into its
 * params. i is the copy counter, so i = -1 reuses ecx (or ecx,-1) for
 * the kind 0x33 checks. Those checks are two separate ifs: an else
 * would jump over the second test instead of retesting param. */
/* ADDRESS: GOLDDETL 0x0040b020 */
/* ADDRESS: GOLDDE 0x0040b2f0 */
char* ch_CreateAction(char* e, int kind, ...)
{
	CH_ACTION* t;
	va_list ap;
	int i;

	if (e == 0) {
		return 0;
	}
	if (((ChActionEntry*) ch_ActionDefinitions)[kind].handler == 0) {
		kind = 0;
	}
	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->ausfuehren = ((ChActionEntry*) ch_ActionDefinitions)[kind].handler;
	t->art = kind;
	t->besitzer = e;
	t->zustand = 0;
	va_start(ap, kind);
	for (i = 0; i < ((ChActionEntry*) ch_ActionDefinitions)[(unsigned char) t->art].nargs; i++) {
		(&t->parameter)[i] = va_arg(ap, int);
	}
	va_end(ap);
	t->naechste = 0;
	t->merkmale = 0;
	if (kind == 0x33) {
		i = -1;
		if (t->unbekannt_034 != i && t->unbekannt_038 == i) {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			__asm {
				int 3 ; breakpoint trap
			}
#endif
		}
		if (t->parameter == 0 && t->unbekannt_034 != i) {
			goto drop;
		}
		if (t->parameter != 0 && t->unbekannt_034 == i) {
			goto drop;
		}
	}
	ch_ValidateActionLinks(e, t);
	if (t->ausfuehren == ch_ExecFinishAnimation) {
		t->parameter = (unsigned char) t->art;
	}
	return (char*) t;
drop:
	ch_RemoveQueueEntry((char*) (t));
	return 0;
}

/* --- ch_CreateQueuedAction.c --- */

/* ADDRESS: GOLDDETL 0x0040b130 */
/* ADDRESS: GOLDDE 0x0040b400 */
char* ch_CreateQueuedAction(char* e, void (*done)(CH_ACTION* t), unsigned char level, int kind, ...)
{
	CH_ACTION* t;
	va_list ap;
	int i;

	if (e == 0) {
		return 0;
	}
	if (((ChActionEntry*) ch_ActionDefinitions)[kind].handler == 0) {
		kind = 0;
	}
	t = ch_NewAction(e);
	if (t == 0) {
		return 0;
	}
	t->ausfuehren = ((ChActionEntry*) ch_ActionDefinitions)[kind].handler;
	t->art = kind;
	t->besitzer = e;
	t->zustand = 0;
	va_start(ap, kind);
	for (i = 0; i < ((ChActionEntry*) ch_ActionDefinitions)[(unsigned char) t->art].nargs; i++) {
		(&t->parameter)[i] = va_arg(ap, int);
	}
	va_end(ap);
	t->naechste = 0;
	t->merkmale = 0;
	t->abschluss = done;
	t->stufe = level;
	if (t->ausfuehren == ch_ExecFinishAnimation) {
		t->parameter = (unsigned char) t->art;
	}
	return (char*) t;
}

/* --- ch_ClearSceneActionFinishCallbacks.c --- */
/* SIZE 0x194 */
typedef struct {
	int a;
	int b;
	char pad[1];
	char on;
	char pad2[0xa];
	char* owner;
	char pad3[0x17c];
} T40c300;

/* ADDRESS: GOLDDETL 0x0040b200 */
/* ADDRESS: GOLDDE 0x0040b4d0 */
void ch_ClearSceneActionFinishCallbacks(int key)
{
	int i;

	for (i = 0; i < 2000; i++) {
		if (((T40c300*) ch_ActionQueuePool)[i].on != 0 && ((T40c300*) ch_ActionQueuePool)[i].a != 0 &&
			((T40c300*) ch_ActionQueuePool)[i].owner != 0 &&
			*(int*) (((T40c300*) ch_ActionQueuePool)[i].owner + 0x88) == key &&
			((T40c300*) ch_ActionQueuePool)[i].b != 0) {
			((T40c300*) ch_ActionQueuePool)[i].b = 0;
		}
	}
}

/* --- ch_StartLoopingAnimation.c --- */

/* ADDRESS: GOLDDETL 0x0040b260 */
/* ADDRESS: GOLDDE 0x0040b530 */
void ch_StartLoopingAnimation(char* e, char* name)
{
	char* s;

	s = ch_AttachAni(e, name, 1);
	*(char**) (e + 0x74) = s;
	*(int*) (e + 0x70) = 0;
	if (s != 0) {
		d3_SetAnimFrame(*(int*) (e + 0x34), s, -1);
		*(unsigned char*) (*(char**) (e + 0x74) + 0x6c) = 1;
		*(int*) (*(char**) (e + 0x74) + 0x70) &= ~3;
		*(unsigned char*) (*(char**) (e + 0x74) + 0x6d) |= 0x10;
	}
}
