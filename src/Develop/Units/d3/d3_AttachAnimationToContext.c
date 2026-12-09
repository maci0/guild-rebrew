#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include "Develop/Units/d3/d3_anim.h"
extern volatile int gm_GameTicks;

void d3_CalculateAnimNormals(char* anim, char* mesh);
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS flags, int v, int lo, int hi, int max);
int d3_CreateObjectMesh(char* e);
void d3_UpdateObjectAnimPose(int obj);

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00435550 */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options)
{
	D3_ANIM* object;
	char* base;
	char* entry;
	char* scan;
	int slot;
	int table;

	if (context != 0) {
		object = (D3_ANIM*) d3_FindAnimByName(name);
		for (slot = 0, scan = context + 0x84; slot < 3; slot++, scan += 0x7c) {
			if (*(int*) scan == 0) {
				break;
			}
		}
		if (object != 0) {
			if (object->f_140 == *(int*) (context + 0x8)) {
				if (slot < 3) {
					d3_SceneRenderLock++;
					entry = context + 0x1c + slot * 0x7c;
					table = *(int*) (context + 0x18);
					base = (char*) table;
					*(int*) (table + 0x40) = gm_GameTicks;
					context[0x194] = 1;
					*(char**) (entry + 0x68) = (char *) object;
					*(float*) (entry + 0x60) = 1.0f;
					*(int*) (entry + 0x64) = 0;
					*(int*) (entry + 0x3c) = 100;
					object->f_14c += 1;
					object->f_158 = d3_CurrentTick;
					if (object->f_168 == 0) {
						if (*(int*) (context + 0x10) != 0) {
							d3_CalculateAnimNormals((char *) object, *(char**) (context + 0x10));
							object->f_168 = 1;
						}
					}
					*(D3_ANIMATION_OPTIONS*) (entry + 0x6c) = options;
					*(unsigned char*) (entry + 0x6d) &= 0xdf;
					*(unsigned char*) (entry + 0x74) = (*(unsigned char*) (entry + 0x74) & 0xb7) | 0x10;
					if (options.mode == 1) {
						*(unsigned char*) (entry + 0x6d) |= 0x10;
					}
					*(int*) (entry + 0x1c) = -1;
					*(int*) (entry + 0x18) = -1;
					*(int*) (entry + 0x14) = -1;
					*(int*) (entry + 0x30) = 0;
					*(int*) (entry + 0x38) = 0;
					*(int*) (entry + 0x34) = 0;
					*(float*) (entry + 0x48) = 1.0f;
					*(float*) (entry + 0x44) = 1.0f;
					*(float*) (entry + 0x40) = 1.0f;
					*(int*) (entry + 0x10) = 0;
					if (object->f_169 != 0) {
						*(int*) (entry + 0xc) = 0;
					} else {
						*(int*) (entry + 0xc) = object->f_150;
					}
					if (*(unsigned char*) (entry + 0x6d) & 2) {
						*(int*) entry = object->f_148 - 1;
						*(int*) (entry + 8) = *(int*) (object->f_15c + *(int*) entry * 0xc0 + 4) - 1;
						*(int*) (entry + 4) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (entry + 0x6c), *(int*) entry,
							object->f_150, object->f_154, object->f_148);
					} else {
						*(int*) (entry + 8) = 0;
						*(int*) entry = 0;
						*(int*) (entry + 4) = 1;
					}
					d3_BindAnimTrackNodes(base);
					d3_UpdateObjectAnimPose((int) base);
					d3_SceneRenderLock--;
					return entry;
				}
			}
		}
	}
	return 0;
}
#else
/* Claims the first free animation slot of the context, fills it from the
 * named animation and the 12-byte options block, and returns the slot. */
/* ADDRESS: GOLDTL 0x00434970 */
/* ADDRESS: GOLDDE 0x0042df30 */
char* d3_AttachAnimationToContext(char* context, char* name, D3_ANIMATION_OPTIONS options)
{
	D3_ANIM* object;
	char* base;
	char* entry;
	char* scan;
	int slot;
	int table;

	if (context != 0) {
		object = (D3_ANIM*) d3_FindAnimByName(name);
		for (slot = 0, scan = context + 0x390; slot < 3; slot++, scan += 0x7c) {
			if (*(int*) scan == 0) {
				break;
			}
		}
		if (object != 0) {
			if (object->f_140 == *(int*) (context + 0x310)) {
				if (slot < 3) {
					d3_SceneRenderLock++;
					entry = context + 0x328 + slot * 0x7c;
					table = *(int*) (context + 0x320);
					base = (char*) table;
					*(int*) (table + 0x40) = gm_GameTicks;
					context[0x4a0] = 1;
					*(char**) (entry + 0x68) = (char *) object;
					*(float*) (entry + 0x60) = 1.0f;
					*(int*) (entry + 0x64) = 0;
					*(int*) (entry + 0x3c) = 100;
					object->f_14c += 1;
					object->f_158 = d3_CurrentTick;
					if (object->f_168 == 0) {
						if (*(int*) (context + 0x318) != 0) {
							d3_CalculateAnimNormals((char *) object, *(char**) (context + 0x318));
							object->f_168 = 1;
						}
					}
					*(D3_ANIMATION_OPTIONS*) (entry + 0x6c) = options;
					*(unsigned char*) (entry + 0x6d) &= 0xdf;
					*(unsigned char*) (entry + 0x74) = (*(unsigned char*) (entry + 0x74) & 0xb7) | 0x10;
					if (options.mode == 1) {
						*(unsigned char*) (entry + 0x6d) |= 0x10;
					}
					*(int*) (entry + 0x1c) = -1;
					*(int*) (entry + 0x18) = -1;
					*(int*) (entry + 0x14) = -1;
					*(int*) (entry + 0x30) = 0;
					*(int*) (entry + 0x38) = 0;
					*(int*) (entry + 0x34) = 0;
					*(float*) (entry + 0x48) = 1.0f;
					*(float*) (entry + 0x44) = 1.0f;
					*(float*) (entry + 0x40) = 1.0f;
					*(int*) (entry + 0x10) = 0;
					if (object->f_169 != 0) {
						*(int*) (entry + 0xc) = 0;
					} else {
						*(int*) (entry + 0xc) = object->f_150;
					}
					if (*(unsigned char*) (entry + 0x6d) & 2) {
						*(int*) entry = object->f_148 - 1;
						*(int*) (entry + 8) = *(int*) (object->f_15c + *(int*) entry * 0xc0 + 4) - 1;
						*(int*) (entry + 4) = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (entry + 0x6c), *(int*) entry,
							object->f_150, object->f_154, object->f_148);
					} else {
						*(int*) (entry + 8) = 0;
						*(int*) entry = 0;
						*(int*) (entry + 4) = 1;
					}
					if (*(int*) (context + 0x318) != 0) {
						table = *(int*) (context + 0x318);
						if (*(int*) (table + 0x264) != 0) {
							if (*(unsigned char*) (table + 0x2a1) & 2) {
								if (*(int*) (table + 0x268) == 0) {
									*(int*) (*(int*) (context + 0x318) + 0x268) = d3_CreateObjectMesh(*(char**) (context + 0x318));
								}
							}
						}
					}

					d3_BindAnimTrackNodes(base);
					d3_UpdateObjectAnimPose((int) base);
					d3_SceneRenderLock--;
					return entry;
				}
			}
		}
	}
	return 0;
}
#endif
