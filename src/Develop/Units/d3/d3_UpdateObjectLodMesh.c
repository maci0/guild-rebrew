/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_draw_part_gold.h"
/* clang-format on */
void* d3_SelectObjectLod(void*);
int d3_BuildViewMatrix(void*, int, int, void*);

/* ADDRESS: GOLDDE 0x0043d7c0 */
void d3_UpdateObjectLodMesh(void* obj)
{
	void* r;
	char buf1[0x40];
	typedef int (*method_t)(void*, void*, void*);

	r = d3_SelectObjectLod(obj);
	if (r != 0) {
		if ((int) r != *(int*) ((char*) obj + 0x1cc)) {
			*(int*) ((char*) obj + 0x1cc) = (int) r;
		}
		d3_BuildViewMatrix(obj, (*(unsigned char*) ((char*) obj + 0x210) & 0x80) ? 0 : (int) d3_ActiveCamera, 0, buf1);
		((method_t) (*(void**) (((D3_DRAW_PART_GOLD*) r)->f_10 + 0x1f0)))(obj, r, buf1);
		*(unsigned char*) ((char*) obj + 0x210) |= 4;
	}
}
