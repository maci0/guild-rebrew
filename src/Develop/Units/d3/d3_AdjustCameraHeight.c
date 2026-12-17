/* clang-format off */
#include <math.h>
/* clang-format on */

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* SIZE 0x80 */
typedef struct {
	char pad0[0x4c];
	float x;
	float y;
	float z;
	char pad58[0x7c - 0x58];
	float height;
} View;

/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern float d3_CameraHeightStep;

void d3_SetNodePosition(View* v, Vec4* p);

/* ADDRESS: GOLDDETL 0x00513f80 */
void d3_AdjustCameraHeight(void)
{
	float step;
	Vec4 p;
	float d;
	View* v;

	if (((View*) d3_ActiveCamera) != 0) {
		d = d3_SampleAverageTerrainHeight(&((View*) d3_ActiveCamera)->x);
		v = ((View*) d3_ActiveCamera);
		d = d + ((d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight) -
			(v->height + v->y);
		if (fabs(d) > 5.0) {
			step = d * 0.06666667f;
			if (step > 0.0f) {
				if (!(step < 10.0f)) {
					step = 10.0f;
				}
			}
			else if (step < 0.0f) {
				if (!(step > -10.0f)) {
					step = -10.0f;
				}
			}
			p.x = v->x;
			p.y = v->y;
			p.z = v->z;
			p.y = p.y + step;
			if (d3_ActiveCameraAnimation == 0) {
				d3_SetNodePosition(v, &p);
			}
			d3_CameraHeightStep = step;
		}
		else {
			d3_CameraHeightStep = 0.0f;
		}
	}
}
