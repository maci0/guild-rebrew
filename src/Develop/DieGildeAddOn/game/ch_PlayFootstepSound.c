extern char d3_ActiveScene[];
/* Plays the surface walking sound for the current path step: picks the
 * material name from the step type and remembers the step type on the object. */

/* clang-format off */
#include <string.h>
/* clang-format on */

extern int d3snd_FootstepSampleBank;
extern int ch_RenderSceneId;
extern int ch_FootstepVoicesThisFrame;

/* Surface name pools referenced by the reference body. */
extern char s_675ae8[]; /* "Pfuetze_s" */
extern char s_675af4[]; /* "Stein_s" */
extern char s_675afc[]; /* "Wiese_s" */
extern char s_675b04[]; /* "Erde_s" */
extern char s_675b0c[]; /* "Normal_s" */
extern char s_6752a8[]; /* "normal_s" */

int d3_GetContextIndex(int);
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
		d3_GetContextIndex(*(int*) (e + 0x88)) != 0) {
		if (*(int*) (*(int*) (e + 0x88) + 0xac) != 0) {
			memcpy(name, s_675b0c, 9);
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (surface == 6 || surface == 0xb) {
				memcpy(name, s_675af4, 8);
			}
			else if (surface == 3) {
				memcpy(name, s_675b04, 7);
			}
			else if (surface == 4) {
				memcpy(name, s_675afc, 8);
			}
			else if (surface == 8) {
				memcpy(name, s_675af4, 8);
			}
			else if (surface == 0xa) {
				memcpy(name, s_675ae8, 10);
			}
			r = sb_PrepareVoice(d3snd_FootstepSampleBank, (int) name);
		}
		else {
			r = sb_PrepareVoice(d3snd_FootstepSampleBank, (int) s_6752a8);
		}
		if (r != 0) {
			d3snd_PlayObjectSound(r, *(void**) (e + 0x34), 0x28, 500.0f);
			ch_FootstepVoicesThisFrame++;
		}
	}
	*(unsigned char*) (obj + 0x100) = *(unsigned char*) *(int**) (e + 0x70);
}
