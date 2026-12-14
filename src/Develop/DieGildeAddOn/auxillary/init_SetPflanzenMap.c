#include <stdio.h>
#include <string.h>

#include "Develop/Units/d3/d3_object_view_tl.h"
#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/Units/Error/error_message.h"
extern char s_681608[];
extern char s_68162c[];
extern char s_6815c0[];
extern char s_6815c8[];
extern char s_7e1ae0[];

int d3_LoadObjectFile(char* path, void* stream, char* parent);
extern void d3_SetNodePosition(void*, float*);


/* Loads the 3D object named by the plant info record, appends the caller's
 * object name and places it with the two axes of the placement cell. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x4aada0: addresses read from its body (D18) */
#define ADDR_6B8300 0x661620
#else
#define ADDR_6B8300 0x6b8300
#endif
/* ADDRESS: GOLDTL 0x004bcf20 */
/* ADDRESS: GOLDDE 0x004aada0 */
void init_SetPflanzenMap(char* a0, int a1)
{
	char b1[256];
	char b2[256];
	float pos[4];
	char* info;
	char* obj;
	char* mat;
	int iv;
	int n;

	info = plt_FindPlantInfo(*(unsigned short*) (a0 + 0xa));
	if (a1 == 0) {
		n = *(signed char*) (a0 + 0xd) / (unsigned char) info[0x43];
		if (n < 1) {
			n = 1;
		}
		sprintf(b1, s_68162c, s_7e1ae0, info + 2, n);
	}
	else {
		n = *(signed char*) (a0 + 0xd) / (unsigned char) info[0x43];
		if (n < 1) {
			n = 1;
		}
		sprintf(b1, s_681608, s_7e1ae0, info + 2, n);
	}
	obj = ((void* (*) (char*, int, int) ) d3_LoadObjectFile)(b1, 0, 0);
	if (obj == NULL) {
		sprintf(b2, s_6815c8, b1);
		ReportClientMessage(b2);
		return;
	}
	*(char**) (a0 + 0x14) = obj;
	sprintf(b2, s_6815c0, *(int*) a0);
	strcat(obj, b2);
	((D3_OBJECT_VIEW_TL*) obj)->unbekannt_220.s32 = 1;
	mat = (char*) *(int*) ADDR_6B8300;
	if (mat == NULL) {
		return;
	}
	pos[0] = *(float*) (mat + 0x50);
	pos[1] = *(float*) (mat + 0x54);
	pos[2] = *(float*) (mat + 0x58);
	iv = (unsigned char) a0[8];
	pos[0] += (float) iv * *(float*) (mat + 0x60);
	pos[1] += (float) iv * *(float*) (mat + 0x64);
	pos[2] += (float) iv * *(float*) (mat + 0x68);
	iv = (unsigned char) a0[9];
	pos[0] += (float) iv * *(float*) (mat + 0x70);
	pos[1] += (float) iv * *(float*) (mat + 0x74);
	pos[2] += (float) iv * *(float*) (mat + 0x78);
	iv = *(unsigned char*) (*(int*) mat * (unsigned char) a0[9] + *(int*) (mat + 0x10) + (unsigned char) a0[8]),
	pos[0] += (float) iv *
			  *(unsigned char*) (*(int*) mat * (unsigned char) a0[9] + *(int*) (mat + 0x10) + (unsigned char) a0[8]) *
			  *(float*) (mat + 0x80);
	iv = *(unsigned char*) (*(int*) mat * (unsigned char) a0[9] + *(int*) (mat + 0x10) + (unsigned char) a0[8]),
	pos[1] += (float) iv *
			  *(unsigned char*) (*(int*) mat * (unsigned char) a0[9] + *(int*) (mat + 0x10) + (unsigned char) a0[8]) *
			  *(float*) (mat + 0x84);
	iv = *(unsigned char*) (*(int*) mat * (unsigned char) a0[9] + *(int*) (mat + 0x10) + (unsigned char) a0[8]),
	pos[2] += (float) iv *
			  *(unsigned char*) (*(int*) mat * (unsigned char) a0[9] + *(int*) (mat + 0x10) + (unsigned char) a0[8]) *
			  *(float*) (mat + 0x88);
	d3_SetNodePosition(obj, pos);
}
