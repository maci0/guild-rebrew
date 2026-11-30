#ifndef D3_CAMERA_H
#define D3_CAMERA_H

/* Inferred declaration home and camera role; original name and owner unknown. */
extern char* d3_ActiveCamera;

void __cdecl d3_SetActiveCamera(char* object);

int __cdecl SetCameraToDummy(char** name);
#endif
