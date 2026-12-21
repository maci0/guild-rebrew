/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int sprintf(char* buf, char* fmt, ...);

/* ADDRESS: GOLDTL 0x004bdda0 */
/* ADDRESS: GOLDDETL 0x004ab920 */
/* ADDRESS: GOLDDE 0x004bd500 */
void rd_AllBauplatzToSupermap(char** context, char* object)
{
	char msg[0x40];
	float corner[4];
	float points[8];
	float* box;
	float t;

	box = (float*) rd_GetBKSize(object);
	if (box == 0) {
		sprintf(msg, "rd_AllBauplatzToSupermap(): Unbekannter Bauplatz '%s'", object);
		return;
	}
	t = box[0x10];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x12];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[0], &points[1], corner, object, context);
	t = box[0x14];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x12];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[2], &points[3], corner, object, context);
	t = box[0x14];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x16];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[4], &points[5], corner, object, context);
	t = box[0x10];
	corner[0] = t;
	t = box[0x11];
	corner[1] = t;
	t = box[0x16];
	corner[2] = t;
	rd_ProjectWorldToSupermap(&points[6], &points[7], corner, object, context);
	rd_FillSupermapQuad(context, points, 0xff, 0);
}
