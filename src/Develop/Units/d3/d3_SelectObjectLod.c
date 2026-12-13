#include <math.h>
#include <stdlib.h>
#include "Develop/client_types.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d3/d3_object_view_gold.h"
#include "Develop/Units/d3/d3_object_view_tl.h"
extern float flt_0_0;
extern float d3_InvViewportZFar;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0043a000 */
char* d3_SelectObjectLod(D3_OBJECT_VIEW_GOLD* object)
{
    int count;
    char* page;
    char* model;

    page = 0;
    model = object->f_1ec.p;
    if (model != 0 && *(unsigned char*) (model + 0x96c) > 0) {
        if ((object->f_213.u8 & 0x30) == 0 && d3_ActiveCamera != 0) {
            struct {
                float x;
                float y;
                float z;
                float w;
            } delta;
            float fn;
            float level;
            float cam_x;
            int index;

            delta.x = *(float*) (((char*) object) + 0x4c);
            delta.y = *(float*) (((char*) object) + 0x50);
            delta.z = *(float*) (((char*) object) + 0x54);
            cam_x = *(float*) (d3_ActiveCamera + 0x4c);
            delta.x -= cam_x;
            delta.y -= *(float*) (d3_ActiveCamera + 0x50);
            delta.z -= *(float*) (d3_ActiveCamera + 0x54);
            count = *(unsigned char*) (model + 0x96c);
            fn = (float) count;
            level = (float) sqrt(delta.z * delta.z + delta.y * delta.y + delta.x * delta.x);
            level *= fn;
            level *= d3_InvViewportZFar;
            index = (int) level;
            if (index >= count) {
                level = fn - 1.0f;
            } else if (level < flt_0_0) {
                level = flt_0_0;
            }
            index = (int) level;
            page = model + 0xf4 + index * 0x198;
        } else {
            int selected;
            int index;

            selected = ((object->f_213.u8 >> 4) & 3) - 1;
            index = __max(0, __min(*(unsigned char*) (model + 0x96c) - 1, selected));
            page = model + 0xf4 + index * 0x198;
        }
        if (*(int*) (page + 8) == 0 || *(int*) (page + 0xc) == 0) {
            page = 0;
        } else if (page != object->f_1cc.p || d3_LightingUpdatePending) {
            object->f_210.c |= 0x40;
            return page;
        }
    }
    return page;
}
#else
/* ADDRESS: GOLDTL 0x004382e0 */
/* ADDRESS: GOLDDE 0x00431530 */
int d3_SelectObjectLod(D3_OBJECT_VIEW_TL* obj)
{
	int count;
	char* entry;
	char* ext;

	entry = 0;
	ext = obj->zeichendaten.p;
	if (ext != 0 && *(unsigned char*) (ext + 0x163c) > 0) {
		if (*(unsigned char*) (ext + 0x163c) == 1) {
			entry = ext + 0xf4;
		}
		else if (((obj->rest2.u8 & 0xc) == 0) && (d3_ActiveCamera != 0)) {
			struct {
				float x;
				float y;
				float z;
				float w;
			} vec;
			float fn;
			float dist;
			int idx;

			vec.x = obj->f_4c.f32;
			vec.y = obj->f_50.f32;
			vec.z = obj->f_54.f32;
			vec.x -= *(float*) (d3_ActiveCamera + 0x4c);
			vec.y -= *(float*) (d3_ActiveCamera + 0x50);
			vec.z -= *(float*) (d3_ActiveCamera + 0x54);
			count = *(unsigned char*) (obj->zeichendaten.p + 0x163c);
			fn = (float) count;
			dist = sqrt(vec.z * vec.z + vec.y * vec.y + vec.x * vec.x);
			dist *= fn;
			dist *= d3_InvViewportZFar;
			idx = (int) dist;
			if (idx >= count) {
				dist = fn - 1.0f;
			}
			else if (dist < flt_0_0) {
				dist = flt_0_0;
			}
			idx = (int) dist;
			entry = ext + 0xf4 + idx * 0x4a4;
		}
		else {
			int max_idx;
			int idx;

			max_idx = (((obj->rest2.u8 >> 2) & 3) - 1);
			idx = __max(0, __min(*(unsigned char*) (ext + 0x163c) - 1, max_idx));
			entry = ext + 0xf4 + idx * 0x4a4;
		}
		if (*(int*) (entry + 0x310) == 0 || *(int*) (entry + 0x314) == 0) {
			entry = 0;
		}
		else if (entry != obj->kontext.p) {
			obj->flags0.u8 |= 0x10;
			return (int) entry;
		}
	}
	return (int) entry;
}
#endif
