#ifndef D3_CAMERA_H
#define D3_CAMERA_H

/* Camera globals and helpers; storage owners live in their defining TUs. */
extern char* d3_ActiveCamera;
extern int d3_ActiveCameraAnimation;
extern float d3_CameraTargetPos[3];

void d3_SetActiveCamera(char* object);

int emcd_SetCameraToDummy(char** name);
void d3_GetObjectEulerRotation(void* obj, int out_angles);
void d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity);
void d3_SetCameraHeightFraction(float t);
char d3_VisitRenderSceneNode(char* e, void* parent);
#endif
