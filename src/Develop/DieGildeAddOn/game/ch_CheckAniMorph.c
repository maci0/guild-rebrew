#include <stdio.h>
#include <string.h>

#include "Develop/Units/d3/d3_animation.h"

extern char ch_MorphAnimFmt[]; /* morph_%i */
extern char g_675584[]; /* character/%s/%s.baf */
extern char g_675548[]; /* could not attach CurrentAnimStream */
extern char g_675598[]; /* huston we got a problem */
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_675314;
extern int g_675318;

int __cdecl fcn_0064d41a(char*, char*, ...);
void __cdecl d3_RemoveObjectAnimation(char*, char*);
void __cdecl d3_ApplyAnimDelta(char*, char*, int, int, int);
void __cdecl d3_ReleaseAnim(char*, char);
int __cdecl d3_GetContextIndex(char*);
int __cdecl d3_CreateMorphAnimation(char*, char*, int, int, int, int, char*, int);
int __cdecl d3_UpdateObjectAnimPose(char*);
void __cdecl ReportClientMessage(const char*);

#if defined(REBREW_GOLD)
/* Model views differ at native Gold403f60/404058/404062. */
#define MORPH_MODEL_STREAM 0x10
#define MORPH_MODEL_FIELD1 0x84
#define MORPH_MODEL_FIELD2 0x100
#define ch_MorphAnimFmt ((char*)0x5f14c4)
#define g_675584 ((char*)0x5f150c)
#define g_675548 ((char*)0x5f14d0)
#define g_675598 ((char*)0x5f1520)
#define g_675314 (*(int*)0x5f129c)
#define g_675318 (*(int*)0x5f12a0)
#define g_6628cc (*(float*)0x5eb7ac)
int __cdecl d3_GetSceneContextIndex(char*);
#define d3_GetContextIndex d3_GetSceneContextIndex
#else
#define MORPH_MODEL_STREAM 0x318
#define MORPH_MODEL_FIELD1 0x390
#define MORPH_MODEL_FIELD2 0x40c
#endif


/* Completes a pending animation morph on the character. A finished morph is
 * reported and released, a pending morph stream is created against the
 * current animation, and a plain pending animation stream is attached after
 * its name is resolved. The entity's animation slot is cleared in each
 * completed path. */
/* ADDRESS: GOLDTL 0x004045c0 */
/* ADDRESS: GOLDDE 0x00403af0 */
void __cdecl ch_CheckAniMorph(char* obj)
{
	int cleared;
	char* entity;
	D3_ANIMATION_OPTIONS opt;
	char* src;
	char buf[0x60];
	char path[0x1f0];
	char* anim;
	char* frames;
	char* name;
	int frame;
	int step;
	int d;
	int prev;
	int interp;

	cleared = 0;
	src = *(char**) (obj + 0x70);
	entity = *(char**) (obj + 0x34);
	if (src != 0 && (src[0x6d] & 0x20) != 0 && (src[0x74] & 8) == 0 &&
	    (obj[0x8c] & 2) == 0) {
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
			sprintf(buf, ch_MorphAnimFmt, obj);
			d3_RemoveObjectAnimation(*(char**) (entity + 0x1ec) + 0xf4, buf);
			d3_ReleaseAnim(d3_FindAnimByName(buf), 1);
			*(char**) (obj + 0x7c) = 0;
			cleared = 1;
		} else {
			return;
		}
	}
	anim = *(char**) (obj + 0x80);
	if (anim != 0 && *(char**) (obj + 0x7c) == 0) {
		src = *(char**) (obj + 0x70);
		if (src != 0) {
			/* morph the running animation into the pending stream */
			frame = *(int*) (anim + 0x150);
			step = frame != -1 ? frame : 0;
			sprintf(buf, ch_MorphAnimFmt, obj);
			src = *(char**) (obj + 0x70);
			anim = *(char**) (obj + 0x80);
			frames = *(char**) (src + 0x68);
			d = *(int*) (*(char**) (anim + 0x15c) + step * 0xc0) -
			    *(int*) (*(char**) (frames + 0x15c) + *(int*) src * 0xc0);
			prev = *(int*) (*(char**) (frames + 0x15c) +
			                (*(int*) (frames + 0x148) - 1) * 0xc0);
			interp = (int) ((float) ((prev + d) / 2) + g_6628cc);
			name = *(char**) (entity + 0x1cc);
			if (name != 0) {
				if (d3_CreateMorphAnimation(*(char**) (name + MORPH_MODEL_STREAM), frames,
				                 *(int*) src * 0xc0 + *(int*) (frames + 0x15c),
				                 anim,
				                 *(int*) (anim + 0x15c) + step * 0xc0, 0,
				                 buf, interp)) {
					opt.mode = 0;
					opt.layer = 0x18;
					opt.loop = 0;
					opt.reverse = 0;
					opt.queue = 1;
					anim = d3_AttachAnimationToContext(*(char**) (entity + 0x1ec) + 0xf4,
					                    buf, opt);
					*(char**) (obj + 0x7c) = anim;
					if (anim != 0) {
						if (d3_GetContextIndex(*(char**) (obj + 0x88)) != 0) {
							*(int*) (*(char**) (obj + 0x7c) + 0x3c) = g_675314;
						} else {
							*(int*) (*(char**) (obj + 0x7c) + 0x3c) = -1;
						}
					}
				} else {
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
			if (name != 0 && *(int*) (name + MORPH_MODEL_FIELD1) != 0 &&
			    *(int*) (name + MORPH_MODEL_FIELD2) != 0) {
				ReportClientMessage(g_675598);
			}
			*(char**) (obj + 0x70) = 0;
			return;
		}
		if (*(char**) (obj + 0x7c) == 0 && *(char**) (obj + 0x70) == 0) {
			/* attach the pending animation stream by name */
			opt.mode = (signed char) obj[0x84] >= 1 ? (unsigned char) obj[0x84] : 1;
			opt.layer = (unsigned char) obj[0x84] == 1 ? 0x18 : 0x08;
			opt.loop = 0;
			opt.reverse = 0;
			opt.queue = 1;
			*(int*) (anim + 0x14c) = *(int*) (anim + 0x14c) - 1;
			if (d3_FindAnimByName(*(char**) (obj + 0x80)) == 0) {
				sprintf(path, g_675584, obj + 0x130, *(char**) (obj + 0x80), obj + 0x130);
				d3_LoadAnimStream(path, *(char**) (obj + 0x80), 0);
			}
			anim = d3_AttachAnimationToContext(*(char**) (entity + 0x1ec) + 0xf4, *(char**) (obj + 0x80), opt);
			*(char**) (obj + 0x70) = anim;
			*(char*) (obj + 0x85) = -1;
			if (anim != 0) {
				if (d3_GetContextIndex(*(char**) (obj + 0x88)) != 0) {
					*(int*) (*(char**) (obj + 0x70) + 0x3c) = g_675318;
				} else {
					*(int*) (*(char**) (obj + 0x70) + 0x3c) = -1;
				}
				frame = *(int*) (*(char**) (obj + 0x80) + 0x150);
				if (frame != -1 && cleared != 0) {
					*(int*) *(char**) (obj + 0x70) = frame;
					*(int*) (*(char**) (obj + 0x70) + 4) = frame + 1;
					d3_UpdateObjectAnimPose(*(char**) (obj + 0x34));
				}
			} else {
				sprintf(path, g_675548, *(char**) (obj + 0x80));
			}
			*(char**) (obj + 0x80) = 0;
		}
	}
}
