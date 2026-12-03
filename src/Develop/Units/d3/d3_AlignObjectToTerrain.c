/*
 * Room building alignment probe.
 *
 * Collects the ground height range of the room map, samples four world
 * points around the mid height, and derives axis aligned bounds from them.
 * A global tuning object can replace the four sample points; without it the
 * bounds are taken from the samples and the distance scan is skipped.
 * When arg2 is 0 the low bound feeds the result, otherwise the high bound.
 * A positive outcome moves the building by that bound minus the map low
 * height, marks it aligned (flag 0x04) and returns 0; every rejection
 * returns 1.
 */

#include "Develop/Units/d3/client_lighting.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct S143b0Box {
	char* obj;
	float lo;
	float hi;
	float level;
	float loAligned;
	float hiAligned;
	float pt[4][4];
	float min[4];
	float max[4];
} S143b0Box;

void __cdecl d3_SetObjectEulerRotation(char*, int, int, int);
int __cdecl d3_GetObjectVerticalBounds(char*, float*, float*);
int __cdecl d3_ComputeObjectFootprintCorners(char*, float, float*, float*, float*, float*);
int __cdecl d3_ComputeQuadHeightRange(char*, float*, float*, float*, float*, float*, float*);
int __cdecl d3_AccumulateMeshHeightRange(S143b0Box*, char*);

#if defined(REBREW_GOLD)
void __cdecl d3_SetNodePositionXYZ(int, int, int, int);
void __cdecl d3_SetNodePosition(char*, int*);
void __cdecl d3_SetObjectRotation(char*, int*);
#define D3_ALIGN_PARENT 0x1f8
#define D3_ALIGN_PREVIOUS 0x1f4
#define D3_ALIGN_NEXT 0x1f0
#define D3_ALIGN_FLAGS 0x210
#else
#define D3_ALIGN_PARENT 0x1fc
#define D3_ALIGN_PREVIOUS 0x1f8
#define D3_ALIGN_NEXT 0x1f4
#define D3_ALIGN_FLAGS 0x214
#endif

/* ADDRESS: GOLDTL 0x004143b0 */
/* ADDRESS: GOLDDE 0x00412960 */
/* ADDRESS: GOLD 0x00412a70 */
int __cdecl d3_AlignObjectToTerrain(char* self, int arg1, int arg2)
{
	S143b0Box box;
	char* node;
	int link;
	int ok;
	float value;
#if defined(REBREW_GOLD)
	int savedCameraPosition[4];
	int savedCameraRotation[3];
#endif

	link = *(int*) (self + D3_ALIGN_PARENT);
	if (link != 0) {
		d3_ReparentObject(self, 0);
		d3_SetObjectEulerRotation(self, 0, *(int*) (self + 0x88), 0);
	} else {
		link = 0;
	}
	if (*(int*) (self + 0x1cc) == 0) {
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
	box.obj = self;
#if defined(REBREW_GOLD)
	savedCameraPosition[0] = *(int*) (d3_ActiveCamera + 0x4c);
	savedCameraPosition[1] = *(int*) (d3_ActiveCamera + 0x50);
	savedCameraPosition[2] = *(int*) (d3_ActiveCamera + 0x54);
	savedCameraRotation[0] = *(int*) (d3_ActiveCamera + 0x84);
	savedCameraRotation[1] = *(int*) (d3_ActiveCamera + 0x88);
	savedCameraRotation[2] = *(int*) (d3_ActiveCamera + 0x8c);
	d3_SetNodePositionXYZ((int) d3_ActiveCamera, 0, 0, 0);
	d3_SetObjectEulerRotation(d3_ActiveCamera, 0, 0, 0);
#endif
	if (d3_GetObjectVerticalBounds(self, &box.lo, &box.hi) != 0) {
#if defined(REBREW_GOLD)
		d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
		d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
	box.level = (box.hi - box.lo) * 0.1f + box.lo;
	if (d3_ComputeObjectFootprintCorners(self, box.level, box.pt[0], box.pt[1], box.pt[2], box.pt[3]) != 0) {
#if defined(REBREW_GOLD)
		d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
		d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
#if defined(REBREW_GOLD)
	d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
	d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
	if (d3_CurrentFloor != 0) {
		if (d3_ComputeQuadHeightRange((char*) d3_CurrentFloor, &box.loAligned, &box.hiAligned, box.pt[0], box.pt[1], box.pt[2], box.pt[3]) != 0) {
			if (link != 0) {
				d3_ReparentObject(self, link);
			}
			return 1;
		}
		if (arg1 != 0) {
			if (arg2 != 0) {
				value = box.hiAligned;
			} else {
				value = box.loAligned;
			}
			*(unsigned char*) (self + D3_ALIGN_FLAGS) |= 4;
			*(float*) (self + 0x50) = value - box.lo + *(float*) (self + 0x50);
			if (link != 0) {
				d3_ReparentObject(self, link);
			}
			return 0;
		}
	} else {
		if (arg1 != 0) {
			if (link != 0) {
				d3_ReparentObject(self, link);
			}
			return 1;
		}
		box.loAligned = 1e35f;
		box.hiAligned = -1e35f;
	}
	box.min[0] = MIN(MIN(MIN(box.pt[0][0], box.pt[1][0]), box.pt[2][0]), box.pt[3][0]);
	box.min[1] = box.lo;
	box.min[2] = MIN(MIN(MIN(box.pt[0][2], box.pt[1][2]), box.pt[2][2]), box.pt[3][2]);
	box.max[0] = MAX(MAX(MAX(box.pt[0][0], box.pt[1][0]), box.pt[2][0]), box.pt[3][0]);
	box.max[1] = box.hi;
	box.max[2] = MAX(MAX(MAX(box.pt[0][2], box.pt[1][2]), box.pt[2][2]), box.pt[3][2]);
#if defined(REBREW_GOLD)
	savedCameraPosition[0] = *(int*) (d3_ActiveCamera + 0x4c);
	savedCameraPosition[1] = *(int*) (d3_ActiveCamera + 0x50);
	savedCameraPosition[2] = *(int*) (d3_ActiveCamera + 0x54);
	savedCameraRotation[0] = *(int*) (d3_ActiveCamera + 0x84);
	savedCameraRotation[1] = *(int*) (d3_ActiveCamera + 0x88);
	savedCameraRotation[2] = *(int*) (d3_ActiveCamera + 0x8c);
	d3_SetNodePositionXYZ((int) d3_ActiveCamera, 0, 0, 0);
	d3_SetObjectEulerRotation(d3_ActiveCamera, 0, 0, 0);
#endif
	ok = 1;
	node = self;
	while (*(char**) (node + D3_ALIGN_PREVIOUS) != 0) {
		node = *(char**) (node + D3_ALIGN_PREVIOUS);
	}
	do {
		if (node != self) {
			ok &= d3_AccumulateMeshHeightRange(&box, node);
		}
		node = *(char**) (node + D3_ALIGN_NEXT);
	} while (node != 0);
#if defined(REBREW_GOLD)
	d3_SetNodePosition(d3_ActiveCamera, savedCameraPosition);
	d3_SetObjectRotation(d3_ActiveCamera, savedCameraRotation);
#endif
	if (ok != 0 && d3_CurrentFloor == 0) {
		if (link != 0) {
			d3_ReparentObject(self, link);
		}
		return 1;
	}
	if (arg2 != 0) {
		value = box.hiAligned;
	} else {
		value = box.loAligned;
	}
	*(unsigned char*) (self + D3_ALIGN_FLAGS) |= 4;
	*(float*) (self + 0x50) = value - box.lo + *(float*) (self + 0x50);
	if (link != 0) {
		d3_ReparentObject(self, link);
	}
	return 0;
}
