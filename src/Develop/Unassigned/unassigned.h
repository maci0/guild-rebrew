#ifndef UNASSIGNED_H
#define UNASSIGNED_H

#ifndef REBREW_SERVER
struct path_421350;
int AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b);
int CameraFlightEnhanced(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int CloseVideo(int id);
int CreateObjectGroupAtDummy(char** name, char** a);
int* CreateParticle(int* a1);
int CreateRain(int* arg);
int DetachAnimFromAll(char** args);
void DumpErrorContext(void);
unsigned short FindPath(struct path_421350* path, char* map, int x0, int y0, int x1, int y1, int flags);
char* FindVideoById(int id);
int GetObjectHandle(int* id);
int NewCameraFlight(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int OpenMovieWindow(char* name, void* hwnd, void* inst, int x, int y, int w, int h, int flags);
int PlayVideo(int id);
long PollVideoEvents(int id, long* p1, long* p2);
void ReleaseVideoInterfaces(char* video);
int RenameObject(int* a1, int* sourceRef);
int SelectAllTextureSets(char** args, char* pflag);
int SetEmitterAcceleration(void** emitter, int* x, int* y, int* z);
int SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance);
int SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4);
int SetFogSet(int* a, int* b, int* pct);
int SetLightSet(int* a1);
int SetNoTextures(int *value);
void ShutdownVideo(void);
extern void * ch_CharacterSlots[];
int d2_DrawShapeFrameHighlighted(int a, int b, int c, char *p, unsigned char index);
void d2_DrawSpritesWithSurfaceRestore(int arg);
int d2_GetWindowChildByIndex(int a, int b);
void d2_RunCurseContactDialog(char *p);
void d2_SetElementEnabledVisibility(int idx, int flag);
void d2_UpdateUiAndPresent(void);
void d2_UpdateWindowSpriteBounds(int index);
void d3_FillVertexRecordValues(int val, int n, int* out);
int d3_FindMappedVertex(char *p, int position, int kind, unsigned char value);
void d3_FreeSlotBufferTables(void);
void d3_RefreshFloorTexturesIfPresent(int a);
unsigned char d3_RefreshObjectEffects(int obj, int *pair);
void d3_ResetObjectAnimationContext(unsigned char *a, int b);
void d3_SetFloorTextureMode(unsigned char c);
void d3_SetFloorTextureResolution(unsigned int n);
void d3_UnpackSurfaceRgb(int wert, unsigned char *ziel_0, unsigned char *ziel_1, unsigned char *ziel_2);
void d3d_SetViewportProjection(float width, float height, float x, float y, float nearClip, float farClip);
void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
int __stdcall dd_CollectSupportedDisplayModes(int obj, int key);
void dd_DrawLine(int a, int b, int c, int d, int e);
void dd_ReleaseDisplayResources(void);
void dd_ReleaseSurface(void* a);
unsigned char dd_RestoreAllSurfacesIfActive(void);
char dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag);
int fcn_0042bdc0(int a1, int a2);
int fcn_0042be00(int a1, int a2);
int fcn_0042be40(int a1, int a2);
int fcn_0042c010(int a1, int a2);
int fcn_0042c050(int a1, int a2);
int msx_FindStreamIndexGold(int key);
char* fcn_0043c570(int kind, char* name);
void fcn_00458900(void* a1, int a2);
int fcn_0046bf00(int a, int b, int c, int d, int i);
void fcn_0046c250(int element, int breite);
void fcn_00479cc0(int a, int b, int c, int d, char* e);
void main_Menue(void);
int msx_FindSampleIndex(int key);
extern int * msx_SampleHandles[16];
int rt_CountRoutePoints(char* p);
int shp_BuildLightTable(signed char bias);
void tb_ShutdownTimer(void);
void __stdcall tb_TimerCallback(unsigned int id, unsigned int msg, unsigned long user, unsigned long dw1, unsigned long dw2);
extern unsigned int tb_TimerDelay;
extern int tb_TimerId;
extern volatile int tb_TimerOneshot;
#endif

#endif /* UNASSIGNED_H */
