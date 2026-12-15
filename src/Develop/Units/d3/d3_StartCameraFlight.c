#include "Develop/Units/d2.v1/d2_gui.h"
#include <stdarg.h>
#include <string.h>

/* SIZE 0x58 */
typedef struct {
	int type;
	float pos[3];
	float f10;
	float rot[3];
	char pad20[0x38];
} Ent4cf450;

/* SIZE 0xc */
typedef struct {
	unsigned char b0;
	unsigned char r0 : 2;
	unsigned char a : 1;
	unsigned char c : 1;
	unsigned char b : 1;
	unsigned char r1 : 3;
	unsigned char pad2[6];
	unsigned char r2 : 1;
	unsigned char e : 1;
	unsigned char r3 : 6;
	unsigned char pad9[3];
} Flags4cf450;

int d3_CameraAnimating = 0;
extern char* d3_ActiveCamera;

int d3_FindSceneObject(int a1, int a2, int a3, char* name);
int d3_CreateObjectAnimation(char* obj, Flags4cf450 fl, int n, void* ents);

/* ADDRESS: GOLDTL 0x00414d20 */
/* ADDRESS: GOLDDE 0x004132d0 */
int d3_StartCameraFlight(int duration, int count, ...)
{
	char rec[0x1600];
	char name[0x60];
	int h[16];
	Flags4cf450 fl;
	int n;
	int i;
	int k;
	int m;
	int quot;
	char* s;
	float* camera;
	va_list ap;

	h[12] = 0;
	h[13] = 0;
	h[14] = 0;
	h[15] = 0;
	n = 0;
	h[0] = 0;
	h[1] = 0;
	h[2] = 0;
	h[3] = 0;
	h[4] = 0;
	h[5] = 0;
	h[6] = 0;
	h[7] = 0;
	h[8] = 0;
	h[9] = 0;
	h[10] = 0;
	h[11] = 0;
	if (d3_CameraAnimating != 0) {
		return 0;
	}
	{
		int dst;
		int len;

		len = sizeof(rec);
		dst = (int) rec;
		__asm {
			mov edi, dst
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L1
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L1:
			add ecx, ebx
			rep stosb
		}
	}
	{
		int len;
		int dst;

		len = sizeof(fl);
		dst = (int) &fl;
		__asm {
			mov edi, dst
			mov ebx, len
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L2
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L2:
			add ecx, ebx
			rep stosb
		}
	}
	fl.a = 1;
	fl.b = 1;
	fl.e = 1;
	fl.c = 1;
	i = 0;
	if (count > 0) {
		va_start(ap, count);
		for (k = 0; k < count; k++) {
			s = va_arg(ap, char*);
			strcpy(name, s);
			if (name[0] != 0) {
				m = d3_FindSceneObject(0, 0x160, 0, name);
				h[n] = m;
				if (m == 0) {
					return 0;
				}
				n++;
			}
		}
		va_end(ap);
	}
	quot = duration / n;
	camera = d3_ActiveCamera;
	{
		Ent4cf450* ents;
		int e;

		ents = (Ent4cf450*) rec;
		ents[0].type = quot;
		ents[0].rot[0] = 0.0f;
		ents[0].rot[1] = 0.0f;
		ents[0].rot[2] = 0.0f;
		ents[0].pos[0] = 0.0f;
		ents[0].pos[1] = 0.0f;
		ents[0].pos[2] = 0.0f;
		m = 1;
		for (k = 0; k < n; k++) {
			e = h[k];
			if (e == 0) {
				continue;
			}
			if ((*(unsigned char*) (e + 0x214) & 0x40) != 0) {
				ents[m].pos[0] = *(float*) (e + 0x5c);
				ents[m].pos[1] = *(float*) (e + 0x60);
				ents[m].pos[2] = *(float*) (e + 0x64);
				ents[m].rot[0] = *(float*) (e + 0x90);
				ents[m].rot[1] = *(float*) (e + 0x94);
				ents[m].rot[2] = *(float*) (e + 0x98);
				ents[m].pos[0] -= camera[0x13];
				ents[m].pos[1] -= camera[0x14];
				ents[m].pos[2] -= camera[0x15];
				ents[m].rot[0] -= camera[0x21];
				ents[m].rot[1] -= camera[0x22];
				ents[m].rot[2] -= camera[0x23];
			}
			ents[m - 1].type = quot;
			m++;
		}
		ents[m].type = 0;
	}
	d3_ActiveCameraAnimation = d3_CreateObjectAnimation((char*) camera, fl, n + 1, rec);
	d3_CameraAnimating = 1;
	return 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")

