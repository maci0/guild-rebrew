#ifndef UNASSIGNED_H
#define UNASSIGNED_H

#ifndef REBREW_SERVER
struct path_421350;
int __cdecl AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b);
int __cdecl CameraFlightEnhanced(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int __cdecl CloseVideo(int id);
int __cdecl CreateObjectGroupAtDummy(char** name, char** a);
int* __cdecl CreateParticle(int* a1);
int __cdecl CreateRain(int* arg);
int __cdecl DetachAnimFromAll(char** args);
void __cdecl DumpErrorContext(void);
unsigned short __cdecl FindPath(struct path_421350* path, char* map, int x0, int y0, int x1, int y1, int flags);
char* __cdecl FindVideoById(int id);
int __cdecl GetObjectHandle(int* id);
int __cdecl NewCameraFlight(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int __cdecl OpenMovieWindow(char* name, void* hwnd, void* inst, int x, int y, int w, int h, int flags);
int __cdecl PlayVideo(int id);
long __cdecl PollVideoEvents(int id, long* p1, long* p2);
void __cdecl ReleaseVideoInterfaces(char* video);
int __cdecl RenameObject(int* a1, int* sourceRef);
int __cdecl SelectAllTextureSets(char** args, char* pflag);
int __cdecl SetEmitterAcceleration(void** emitter, int* x, int* y, int* z);
int __cdecl SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance);
int __cdecl SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4);
int __cdecl SetFogSet(int* a, int* b, int* pct);
int __cdecl SetLightSet(int* a1);
int __cdecl SetNoTextures(int *value);
void __cdecl ShutdownVideo(void);
extern void * ch_CharacterSlots[];
int __cdecl d2_DrawShapeFrameHighlighted(int a, int b, int c, char *p, unsigned char index);
void __cdecl d2_DrawSpritesWithSurfaceRestore(int arg);
int __cdecl d2_GetWindowChildByIndex(int a, int b);
void __cdecl d2_RunCurseContactDialog(char *p);
void __cdecl d2_SetElementEnabledVisibility(int idx, int flag);
void __cdecl d2_UpdateUiAndPresent(void);
void __cdecl d2_UpdateWindowSpriteBounds(int index);
void __cdecl d3_FillVertexRecordValues(int val, int n, int* out);
int __cdecl d3_FindMappedVertex(char *p, int position, int kind, unsigned char value);
void __cdecl d3_FreeSlotBufferTables(void);
void __cdecl d3_RefreshFloorTexturesIfPresent(int a);
unsigned char __cdecl d3_RefreshObjectEffects(int obj, int *pair);
void __cdecl d3_ResetObjectAnimationContext(unsigned char *a, int b);
void __cdecl d3_SetFloorTextureMode(unsigned char c);
void __cdecl d3_SetFloorTextureResolution(unsigned int n);
void __cdecl d3_UnpackSurfaceRgb(int wert, unsigned char *ziel_0, unsigned char *ziel_1, unsigned char *ziel_2);
void __cdecl d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip);
void __cdecl dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
int __stdcall dd_CollectSupportedDisplayModes(int obj, int key);
void __cdecl dd_DrawLine(int a, int b, int c, int d, int e);
void __cdecl dd_ReleaseDisplayResources(void);
void __cdecl dd_ReleaseSurface(void* a);
unsigned char __cdecl dd_RestoreAllSurfacesIfActive(void);
char __cdecl dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag);
int __cdecl fcn_0042bdc0(int a1, int a2);
int __cdecl fcn_0042be00(int a1, int a2);
int __cdecl fcn_0042be40(int a1, int a2);
int __cdecl fcn_0042c010(int a1, int a2);
int __cdecl fcn_0042c050(int a1, int a2);
int __cdecl fcn_0042c2c0(int key);
char* __cdecl fcn_0043c570(int kind, char* name);
void __cdecl fcn_00458900(void* a1, int a2);
int __cdecl fcn_0046bf00(int a, int b, int c, int d, int i);
void __cdecl fcn_0046c250(int element, int breite);
void __cdecl fcn_00479cc0(int a, int b, int c, int d, char* e);
void __cdecl main_Menue(void);
int __cdecl msx_FindSampleIndex(int key);
extern int * msx_SampleHandles[16];
int __cdecl rt_CountRoutePoints(char* p);
int __cdecl shp_BuildLightTable(signed char bias);
void __cdecl tb_ShutdownTimer(void);
void __stdcall tb_TimerCallback(unsigned int id, unsigned int msg, unsigned long user, unsigned long dw1, unsigned long dw2);
extern unsigned int tb_TimerDelay;
extern int tb_TimerId;
extern volatile int tb_TimerOneshot;
#endif

#endif /* UNASSIGNED_H */
