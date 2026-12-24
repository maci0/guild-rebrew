/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"
/* clang-format on */
void d3_DeactivateObjectAnimation(char*, const char*);
void d3_SetObjectAnimationActive(char*, char*, char);

/* clang-format off */
#include "Develop/Units/d3/client_scene_transform.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00405540 */
/* ADDRESS: GOLDDETL 0x00404950 */
/* ADDRESS: GOLD 0x00404c20 */
/* ADDRESS: GOLDDE 0x00404c20 */
void ch_SetAnimationPaused(unsigned char* object, int paused)
{
	unsigned char* animation;

	if (*(void**) (object + 0x128) == 0) {
		return;
	}
	animation = *(unsigned char**) (object + 0x70);
	if (animation == 0) {
		return;
	}
	if (paused) {
		d3_DeactivateObjectAnimation(
			*(char**) (*(char**) (object + 0x34) + 0x1ec) + 0xf4,
			*(const char**) (animation + 0x68)
		);
		*(unsigned short*) (object + 0x8c) |= 4;
	}
	else {
		d3_SetObjectAnimationActive(
			*(char**) (*(char**) (object + 0x34) + 0x1ec) + 0xf4,
			*(char**) (animation + 0x68),
			1
		);
		*(unsigned short*) (object + 0x8c) &= ~4;
	}
}

/* Returns the camera offset and rotation for one of the four character
 * views, relative to the character's node. */
/* ADDRESS: GOLDDETL 0x004049b0 */
/* ADDRESS: GOLDDE 0x00404c80 */
void ch_GetCameraView(char* obj, int view, float* pos, float* rot)
{
	if (obj == 0) {
		return;
	}
	switch (view) {
	case 0:
		pos[0] = -3.0f;
		pos[1] = 63.0f;
		pos[2] = 36.0f;
		rot[1] = 3.14159274f;
		rot[0] = 0.0f;
		rot[2] = 0.0f;
		break;
	case 1:
		pos[0] = -10.0f;
		pos[1] = 63.0f;
		pos[2] = -14.0f;
		rot[0] = 0.0872664675f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		break;
	case 2:
		pos[0] = 10.0f;
		pos[1] = 63.0f;
		pos[2] = -14.0f;
		rot[0] = 0.0872664675f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		break;
	case 3:
		pos[0] = 0.0f;
		pos[1] = 65.0f;
		pos[2] = 0.0f;
		rot[1] = 0.0f;
		rot[0] = 0.0f;
		rot[2] = 0.0f;
		break;
	}
	if (obj[0x8c] & 0x10) {
		pos[1] = (pos[1] - 15.0);
	}
	d3_TransformToObjectSpace(*(char**) (obj + 0x34), pos, pos);
	rot[0] = *(float*) (*(char**) (obj + 0x34) + 0x84) + rot[0];
	rot[1] = *(float*) (*(char**) (obj + 0x34) + 0x88) + rot[1];
	rot[2] = *(float*) (*(char**) (obj + 0x34) + 0x8c) + rot[2];
}
