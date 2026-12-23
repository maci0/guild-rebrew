typedef struct {
	unsigned char unbekannt_000;
	unsigned char bits_1;
	unsigned char unbekannt_002[6];
	unsigned char bit_8_0 : 1;
	unsigned char bit_8_1 : 1;
	unsigned char unbekannt_8_rest : 6;
	unsigned char unbekannt_009[3];
} flags_00412900;

typedef struct {
	int unbekannt_000;
	float position[3];
	char unbekannt_010[4];
	float drehung[3];
	char unbekannt_020[0x58 - 0x20];
} frame_00412900;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_camera.h"
extern float d3_CameraIntroOffsets[4][4];

int* d3_CreateObjectAnimation(char* object, flags_00412900 flags, int frameCount, frame_00412900* srcFrames);

/* ADDRESS: GOLDTL 0x00412900 */
int* d3_StartCameraAnimation(char* obj, float* pos, int id)
{
	flags_00412900 flags;
	frame_00412900 frames[5];
	unsigned char* r;

	*(unsigned int*) &flags = 0;
	flags.bit_8_1 = 1;
	flags.bits_1 = 4;
	flags.bit_8_0 = 1;
	frames[0].unbekannt_000 = id;
	frames[1].unbekannt_000 = id;
	flags.unbekannt_000 = 2;
	frames[1].position[0] = d3_CameraIntroOffsets[0][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[1].position[1] = d3_CameraIntroOffsets[0][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[1].position[2] = d3_CameraIntroOffsets[0][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[1].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[1].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[1].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	frames[2].unbekannt_000 = id;
	frames[2].position[0] = d3_CameraIntroOffsets[1][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[2].position[1] = d3_CameraIntroOffsets[1][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[2].position[2] = d3_CameraIntroOffsets[1][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[2].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[2].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[2].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	frames[3].unbekannt_000 = id;
	frames[3].position[0] = d3_CameraIntroOffsets[2][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[3].position[1] = d3_CameraIntroOffsets[2][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[3].position[2] = d3_CameraIntroOffsets[2][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[3].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[3].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[3].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	frames[4].unbekannt_000 = id;
	frames[4].position[0] = d3_CameraIntroOffsets[3][0] - *(float*) (d3_ActiveCamera + 0x4c);
	frames[4].position[1] = d3_CameraIntroOffsets[3][1] - *(float*) (d3_ActiveCamera + 0x50);
	frames[4].position[2] = d3_CameraIntroOffsets[3][2] - *(float*) (d3_ActiveCamera + 0x54);
	frames[4].drehung[0] = pos[0] - *(float*) (d3_ActiveCamera + 0x84);
	frames[4].drehung[1] = pos[1] - *(float*) (d3_ActiveCamera + 0x88);
	frames[4].drehung[2] = pos[2] - *(float*) (d3_ActiveCamera + 0x8c);
	r = (unsigned char*) d3_CreateObjectAnimation(d3_ActiveCamera, flags, 5, frames);
	d3_CameraAnimating = 1;
	d3_ActiveCameraAnimation = (int) r;
	r[0x2d] |= 8;
	return (int*) r;
}
