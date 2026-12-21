#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_object_view_tl.h"

#include <stdio.h>
#include <string.h>
extern char s_681608[];
extern char s_68162c[];
extern char s_6815c0[];
extern char s_6815c8[];
extern char s_7e1ae0[];

int d3_LoadObjectFile(char* path, void* stream, char* parent);
extern void d3_SetNodePosition(void*, float*);

/* Loads the 3D object named by the plant info record, appends the caller's
 * object name and places it with the two axes of the placement cell. */
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4aada0: addresses read from its body (D18) */
#define ADDR_6B8300 0x661620
#else
#define ADDR_6B8300 0x6b8300
#endif
/* ADDRESS: GOLDTL 0x004bcf20 */
/* ADDRESS: GOLDDETL 0x004aada0 */
void init_SetPflanzenMap(char* slot, int mode)
{
	char model_path[256];
	char text_buffer[256];
	float pos[4];
	char* info;
	char* obj;
	char* mat;
	int axis_value;
	int growth_stage;

	info = plt_FindPlantInfo(*(unsigned short*) (slot + 0xa));
	if (mode == 0) {
		growth_stage = *(signed char*) (slot + 0xd) / (unsigned char) info[0x43];
		if (growth_stage < 1) {
			growth_stage = 1;
		}
		sprintf(model_path, s_68162c, s_7e1ae0, info + 2, growth_stage);
	}
	else {
		growth_stage = *(signed char*) (slot + 0xd) / (unsigned char) info[0x43];
		if (growth_stage < 1) {
			growth_stage = 1;
		}
		sprintf(model_path, s_681608, s_7e1ae0, info + 2, growth_stage);
	}
	obj = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(model_path, 0, 0);
	if (obj == NULL) {
		sprintf(text_buffer, s_6815c8, model_path);
		ReportClientMessage(text_buffer);
		return;
	}
	*(char**) (slot + 0x14) = obj;
	sprintf(text_buffer, s_6815c0, *(int*) slot);
	strcat(obj, text_buffer);
	((D3_OBJECT_VIEW_TL*) obj)->pick_mask.s32 = 1;
	mat = (char*) *(int*) ADDR_6B8300;
	if (mat == NULL) {
		return;
	}
	pos[0] = *(float*) (mat + 0x50);
	pos[1] = *(float*) (mat + 0x54);
	pos[2] = *(float*) (mat + 0x58);
	axis_value = (unsigned char) slot[8];
	pos[0] += axis_value * *(float*) (mat + 0x60);
	pos[1] += axis_value * *(float*) (mat + 0x64);
	pos[2] += axis_value * *(float*) (mat + 0x68);
	axis_value = (unsigned char) slot[9];
	pos[0] += axis_value * *(float*) (mat + 0x70);
	pos[1] += axis_value * *(float*) (mat + 0x74);
	pos[2] += axis_value * *(float*) (mat + 0x78);
	axis_value =
		*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
	pos[0] += axis_value * *(float*) (mat + 0x80);
	axis_value =
		*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
	pos[1] += axis_value * *(float*) (mat + 0x84);
	axis_value =
		*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
	pos[2] += axis_value * *(float*) (mat + 0x88);
	d3_SetNodePosition(obj, pos);
}
