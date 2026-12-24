#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/d3_object.h"

#include <stdio.h>
#include <string.h>
extern int d3_CurrentFloor;
extern char s_7e1ae0[];

int d3_LoadObjectFile(char* path, void* stream, char* parent);
extern void d3_SetNodePosition(void*, float*);
#ifdef REBREW_GOLD
#define FLOOR_GRID 0x90 /* grid origin and axis vectors in the floor record */
#else
#define FLOOR_GRID 0x50
#endif

/* Loads the 3D object named by the plant info record, appends the caller's
 * object name and places it with the two axes of the placement cell. */
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x4aada0: addresses read from its body (D18) */
#define ADDR_6B8300 ((int) &d3_CurrentFloor)
#elif defined(REBREW_GOLD)
#define ADDR_6B8300 ((int) &d3_CurrentFloor)
#else
#define ADDR_6B8300 ((int) &d3_CurrentFloor)
#endif
/* ADDRESS: GOLDTL 0x004bcf20 */
/* ADDRESS: GOLD 0x004bc940 */
/* ADDRESS: GOLDDE 0x004bc940 */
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
		sprintf(model_path, "%svegetation/*pfl_%s_0%i.ogr", s_7e1ae0, info + 2, growth_stage);
	}
	else {
		growth_stage = *(signed char*) (slot + 0xd) / (unsigned char) info[0x43];
		if (growth_stage < 1) {
			growth_stage = 1;
		}
		sprintf(model_path, "%svegetation/*pfl_%s_0%i_FALL.ogr", s_7e1ae0, info + 2, growth_stage);
	}
	obj = ((void* (*)(char*, int, int) ) d3_LoadObjectFile)(model_path, 0, 0);
	if (obj == NULL) {
		sprintf(text_buffer, "init_SetPflanzenMap(): Could not load 3D-Objekt-roup '%s'...", model_path);
		ReportMessage(text_buffer);
		return;
	}
	*(char**) (slot + 0x14) = obj;
	sprintf(text_buffer, "_ID%i", *(int*) slot);
	strcat(obj, text_buffer);
	((D3_OBJECT*) obj)->pick_mask = 1;
	mat = (char*) *(int*) ADDR_6B8300;
	if (mat != NULL) {
		pos[0] = *(float*) (mat + FLOOR_GRID);
		pos[1] = *(float*) (mat + FLOOR_GRID + 0x4);
		pos[2] = *(float*) (mat + FLOOR_GRID + 0x8);
		axis_value = (unsigned char) slot[8];
		pos[0] = pos[0] + (axis_value * *(float*) (mat + FLOOR_GRID + 0x10));
		pos[1] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x14));
		pos[2] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x18));
		axis_value = (unsigned char) slot[9];
		pos[0] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x20));
		pos[1] = (axis_value * *(float*) (mat + FLOOR_GRID + 0x24)) + pos[1];
		pos[2] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x28));
		axis_value =
			*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
		pos[0] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x30));
		axis_value =
			*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
		pos[1] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x34));
		axis_value =
			*(unsigned char*) (*(int*) mat * (unsigned char) slot[9] + *(int*) (mat + 0x10) + (unsigned char) slot[8]);
		pos[2] += (axis_value * *(float*) (mat + FLOOR_GRID + 0x38));
		d3_SetNodePosition(obj, pos);
	}
#ifdef REBREW_GOLD
	d3_UpdateObjectHierarchyLighting(obj);
#endif
}
