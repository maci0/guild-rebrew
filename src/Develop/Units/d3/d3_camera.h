#ifndef D3_CAMERA_H
#define D3_CAMERA_H

/* Inferred declaration home and camera role; original name and owner unknown. */
extern char* d3_ActiveCamera;

void __cdecl d3_SetActiveCamera(char* object);

int __cdecl SetCameraToDummy(char** name);
void __cdecl d3_GetObjectEulerRotation(void* obj, int a2);
void __cdecl d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity);
void __cdecl d3_SetCameraHeightFraction(float t);
char __cdecl d3_VisitRenderSceneNode(char* e, void* parent);
#endif
