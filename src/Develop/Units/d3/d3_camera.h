#ifndef D3_CAMERA_H
#define D3_CAMERA_H

/* Inferred declaration home and camera role; original name and owner unknown. */
extern char* d3_ActiveCamera;

void d3_SetActiveCamera(char* object);

int SetCameraToDummy(char** name);
void d3_GetObjectEulerRotation(void* obj, int out_angles);
void d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity);
void d3_SetCameraHeightFraction(float t);
char d3_VisitRenderSceneNode(char* e, void* parent);
#endif
