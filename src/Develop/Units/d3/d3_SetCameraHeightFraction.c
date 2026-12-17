/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} Vec3;

/* SIZE 0x10 */
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

/* SIZE 0x90 */
typedef struct {
	char pad0[0x4c];
	Vec3 pos;
	char pad58[0x84 - 0x58];
	Vec3 rot;
} View;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern float d3_CameraPitchFraction;
extern float d3_CameraMinPitch;
extern float d3_CameraMaxPitch;

void d3_SetNodePosition(View* v, Vec4* p);
void d3_SetObjectRotation(View* v, Vec3* r);

/* ADDRESS: GOLDDETL 0x00513e70 */
void d3_SetCameraHeightFraction(float t)
{
	float h;
	Vec4 p;
	Vec3 r;

	if (d3_CurrentContextIndex == 0) {
		d3_CameraHeightFraction = t;
		d3_CameraPitchFraction = t;
		h = d3_SampleAverageTerrainHeight((float*) &((View*) d3_ActiveCamera)->pos);
		p.x = ((View*) d3_ActiveCamera)->pos.x;
		p.y = ((View*) d3_ActiveCamera)->pos.y;
		p.z = ((View*) d3_ActiveCamera)->pos.z;
		p.y = (d3_CameraMaxHeight - d3_CameraMinHeight) * d3_CameraHeightFraction + d3_CameraMinHeight + h;
		d3_SetNodePosition(((View*) d3_ActiveCamera), &p);
		r.x = ((View*) d3_ActiveCamera)->rot.x;
		r.y = ((View*) d3_ActiveCamera)->rot.y;
		r.z = ((View*) d3_ActiveCamera)->rot.z;
		r.x = (d3_CameraMaxPitch - d3_CameraMinPitch) * d3_CameraPitchFraction + d3_CameraMinPitch;
		d3_SetObjectRotation(((View*) d3_ActiveCamera), &r);
		(*d3_CameraTargetRotation) = ((View*) d3_ActiveCamera)->rot.x;
		d3_CameraTargetRotY = ((View*) d3_ActiveCamera)->rot.y;
		d3_CameraTargetRotZ = ((View*) d3_ActiveCamera)->rot.z;
		(*d3_SavedCameraPos) = ((View*) d3_ActiveCamera)->pos.x;
		d3_SavedCameraPosY = ((View*) d3_ActiveCamera)->pos.y;
		d3_SavedCameraPosZ = ((View*) d3_ActiveCamera)->pos.z;
	}
}
