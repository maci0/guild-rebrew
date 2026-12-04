#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/d3/d3_object.h"
void __cdecl CreateObject();
int __cdecl CreateObjectGroupAtDummy(char**, char**);
int __cdecl ecmd_KillObject(void* objectRef);
int __cdecl ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ);
int __cdecl ecmd_SetAngle(char**, float*, float*, float*);
int __cdecl ecmd_MoveObject(char** a, int* x, int* y, int* z, int* w);
char** __cdecl ecmd_RotateObject(char** a, int* x, int* y, int* z, int* w);
int __cdecl ecmd_MoveObjectRelative(char** a, int* x, int* y, int* z, int* w);
int __cdecl ecmd_RotateObjectRelative(char** a, int* x, int* y, int* z, int* w);
int __cdecl d3_SetSceneLightColor(int* a, int* b, int* c);
int __cdecl ecmd_LoadScene(char** filename);
int __cdecl AttachAnimLoopedToAll(char** name, char** name2, int* a, int* b);
int __cdecl DetachAnimFromAll(char** args);
int __cdecl GetObjectHandle(int* id);
#include "Develop/Units/m_alloc/m_alloc.h"
int __cdecl SetNoTextures(int *value);
int __cdecl SetLightSet(int* a1);
int __cdecl SetFogSet(int* a, int* b, int* pct);
#include "Develop/DieGildeAddOn/game/spiel.h"
int __cdecl CameraFlightEnhanced(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int __cdecl NewCameraFlight(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int __cdecl ObjectFlight(int* a1, int* a2, int* a3, int* a4, int* a5, int* a6, int* a7);
int __cdecl CreateRain(int* arg);
int* __cdecl CreateParticle(int* a1);
int __cdecl cm_ExKillSpieler(int cmd);
#include "Develop/Units/d3/d3_camera.h"
void __cdecl fcn_0040d8d0(void);
void __cdecl ecmd_KillParticle(void);
void __cdecl d3_StopCameraFlight(void);
void __cdecl fcn_0040eef0(void);
void __cdecl fcn_0040ef40(void);
void __cdecl fcn_0040f0c0(void);
void __cdecl evt_SetEmitterDirection(void);
void __cdecl SetEmitterSize(void);
void __cdecl fcn_0040f320(void);
void __cdecl d3_UpdateParticleTimeAndAlpha(void);
void __cdecl evt_SetEmitterColor(void);
void __cdecl evt_SetEmitterFlags(void);
void __cdecl evt_SetEmitterInitFill(void);
void __cdecl evt_SetEmitterRebirthFill(void);
void __cdecl evt_SetEmitterTriggerOnce(void);
void __cdecl d3_TriggerEmitter(void);
void __cdecl d3_RemoveCameraAnim();
int __cdecl RenameObject(int* a1, int* sourceRef);
int __cdecl SetBlocked();
int __cdecl SetTransient();
void __cdecl CreateEmitter();
int __cdecl SetEmitterAmplitude(char** a, int* x, int* y, int* z, int* w, int* v);
int __cdecl SetEmitterPhasespeed(char** a, int* x, int* y, int* z, int* w, int* v);
int __cdecl evt_SetEmitterSize(char** a1, int* a2, int* a3, int* a4);
int __cdecl SetEmitterAcceleration(void** emitter, int* x, int* y, int* z);
int __cdecl SetEmitterRndVelocity(void** emitter, int* a2, int* a3, int* a4);
int __cdecl SetEmitterPlane(void** pp, int* normalX, int* normalY, int* normalZ, int* distance);
int __cdecl SetEmitterTimeAndAlpha(char** a, int* x, int* y, int* z, int* w);
int __cdecl SetEmitterColor(char** a, char* r, char* g, char* b, char* al);
int __cdecl SetEmitterFlags(char** a, int* s, unsigned char* k, unsigned char* b5, unsigned char* b6, unsigned char* b7, unsigned char* c0);
int __cdecl SetEmitterInitFill();
int __cdecl SetEmitterRebirthFill();
int __cdecl SetEmitterTextureMode(char** a, unsigned char* k);
int __cdecl SetEmitterIsTrigger(int *o, unsigned char *p);
int __cdecl SetEmitterTriggerOnce(char** a, unsigned char* v);
int __cdecl TriggerEmitter(char** emitterRef);
int __cdecl SelectAllTextureSets(char** args, char* pflag);
#if defined(REBREW_GOLD)
int __cdecl evt_ImportCommand(const char* name, void* fn, int flags, int nargs, ...);

/* 62 straight-line evt_ImportCommand calls: name string, handler address, then the
 * argument list. DATA TODO: the name strings
 * (0x5f2cc0..0x5f30f8) and handlers (0x40d680..0x40f8f0) are raw addresses. */
/* ADDRESS: GOLD 0x0040f960 */
void __cdecl evt_RegisterSceneCommands(void)
{
	evt_ImportCommand((const char*) 0x005f30f8, (void*) fcn_0040d8d0, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand((const char*) 0x005f30e4, (void*) CreateObjectAtDummy, 1, 2, 6, 1);
	evt_ImportCommand((const char*) 0x005f30c8, (void*) CreateObjectGroupAtDummy, 1, 2, 6, 1);
	evt_ImportCommand((const char*) 0x005f30bc, (void*) ecmd_KillObject, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f30b4, (void*) ecmd_SetPos, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand((const char*) 0x005f30a8, (void*) ecmd_SetAngle, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand((const char*) 0x005f309c, (void*) ecmd_MoveObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f308c, (void*) ecmd_RotateObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3078, (void*) ecmd_MoveObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3060, (void*) ecmd_RotateObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3054, (void*) d3_SetSceneLightColor, 5, 3, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3048, (void*) LightCalc, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f3038, (void*) ecmd_ReplaceObject, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f302c, (void*) ecmd_LoadScene, 5, 1, 6);
	evt_ImportCommand((const char*) 0x005f3020, (void*) AttachAnim, 1, 3, 1, 6, 1);
	evt_ImportCommand((const char*) 0x005f3014, (void*) PreloadAnim, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f3000, (void*) AttachAnimLooped, 1, 3, 1, 6, 1);
	evt_ImportCommand((const char*) 0x005f2fe8, (void*) AttachAnimLoopedToAll, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand((const char*) 0x005f2fd4, (void*) DetachAnimFromAll, 5, 1, 6);
	evt_ImportCommand((const char*) 0x005f2fc4, (void*) GetObjectHandle, 1, 1, 6);
	evt_ImportCommand((const char*) 0x005f2fb0, (void*) GetRndObjectHandle, 1, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f98, (void*) GetRndSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f84, (void*) ecmd_GetSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f74, (void*) 0x0040e620, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2f68, (void*) SetLightSet, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2f5c, (void*) SetFogSet, 5, 3, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2f4c, (void*) CameraFlight, 5, 3, 1, 6, 6);
	evt_ImportCommand((const char*) 0x005f2f3c, (void*) ecmd_ZoomOnObject, 5, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f24, (void*) CameraFlightEnhanced, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand((const char*) 0x005f2f14, (void*) NewCameraFlight, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand((const char*) 0x005f2f04, (void*) ObjectFlight, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand((const char*) 0x005f2ef8, (void*) CreateRain, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2eec, (void*) DeleteRain, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2edc, (void*) CreateParticle, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2ecc, (void*) ecmd_KillParticle, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2eb8, (void*) SetCameraToDummy, 5, 1, 6);
	evt_ImportCommand((const char*) 0x005f2ea4, (void*) d3_StopCameraFlight, 5, 0);
	evt_ImportCommand((const char*) 0x005f2e94, (void*) RenameObject, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2e88, (void*) fcn_0040eef0, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e78, (void*) fcn_0040ef40, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e68, (void*) CreateEmitter, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e5c, (void*) fcn_0040f0c0, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e48, (void*) SetEmitterAmplitude, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e30, (void*) SetEmitterPhasespeed, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e1c, (void*) evt_SetEmitterDirection, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e0c, (void*) SetEmitterSize, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2df8, (void*) fcn_0040f320, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2de0, (void*) SetEmitterAcceleration, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2dc8, (void*) SetEmitterRndVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2db8, (void*) SetEmitterPlane, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2da0, (void*) d3_UpdateParticleTimeAndAlpha, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d90, (void*) evt_SetEmitterColor, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d80, (void*) evt_SetEmitterFlags, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d6c, (void*) evt_SetEmitterInitFill, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d54, (void*) evt_SetEmitterRebirthFill, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d3c, (void*) SetEmitterTextureMode, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d28, (void*) 0x0040f7a0, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d10, (void*) evt_SetEmitterTriggerOnce, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2cf8, (void*) 0x0040f850, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2ce8, (void*) d3_TriggerEmitter, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2cd8, (void*) SetParticlePos, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2cc0, (void*) 0x0040e5a0, 1, 2, 6, 1);
}
#else
int __cdecl evt_ImportCommand(const char* name, void* fn, int flags, int nargs, ...);

/* Register every script command handled by this module. */
/* ADDRESS: GOLDTL 0x00410870 */
/* ADDRESS: GOLDDE 0x0040f670 */
void __cdecl evt_RegisterSceneCommands(void)
{
    evt_ImportCommand("CreateObject",(int) CreateObject,1,4,7,7,7,6);
    evt_ImportCommand("CreateObjectAtDummy",(int) CreateObjectAtDummy,1,2,6,1);
    evt_ImportCommand("CreateObjectGroupAtDummy",(int) CreateObjectGroupAtDummy,1,2,6,1);
    evt_ImportCommand("KillObject",(int) ecmd_KillObject,5,1,1);
    evt_ImportCommand("SetPos",(int) ecmd_SetPos,5,4,1,7,7,7);
    evt_ImportCommand("SetAngle",(int) ecmd_SetAngle,5,4,1,7,7,7);
    evt_ImportCommand("MoveObject",(int) ecmd_MoveObject,5,5,1,1,1,1,1);
    evt_ImportCommand("RotateObject",(int) ecmd_RotateObject,5,5,1,1,1,1,1);
    evt_ImportCommand("MoveObjectRelative",(int) ecmd_MoveObjectRelative,5,5,1,1,1,1,1);
    evt_ImportCommand("RotateObjectRelative",(int) ecmd_RotateObjectRelative,5,5,1,1,1,1,1);
    evt_ImportCommand("SetAmbiente",(int) d3_SetSceneLightColor,5,3,1,1,1);
    evt_ImportCommand("LightCalc",(int) LightCalc,5,1,1);
    evt_ImportCommand("ReplaceObject",(int) ecmd_ReplaceObject,1,2,1,6);
    evt_ImportCommand("LoadScene",(int) ecmd_LoadScene,5,1,6);
    evt_ImportCommand("AttachAnim",(int) AttachAnim,1,3,1,6,1);
    evt_ImportCommand("PreloadAnim",(int) PreloadAnim,1,2,1,6);
    evt_ImportCommand("AttachAnimLooped",(int) AttachAnimLooped,1,3,1,6,1);
    evt_ImportCommand("AttachAnimLoopedToAll",(int) AttachAnimLoopedToAll,1,4,6,6,1,1);
    evt_ImportCommand("DetachAnimFromAll",(int) DetachAnimFromAll,5,1,6);
    evt_ImportCommand("GetObjectHandle",(int) GetObjectHandle,1,1,6);
    evt_ImportCommand("GetRndObjectHandle",(int) GetRndObjectHandle,1,1,6);
    evt_ImportCommand("GetRndSubObjectHandle",(int) GetRndSubObjectHandle,1,2,1,6);
    evt_ImportCommand("GetSubObjectHandle",(int) ecmd_GetSubObjectHandle,1,2,1,6);
    evt_ImportCommand("SetNoTextures",(int) SetNoTextures,5,1,1);
    evt_ImportCommand("SetLightSet",(int) SetLightSet,5,1,1);
    evt_ImportCommand("SetFogSet",(int) SetFogSet,5,3,1,1,1);
    evt_ImportCommand("CameraFlight",(int) CameraFlight,5,3,1,6,6);
    evt_ImportCommand("ZoomOnObject",(int) ecmd_ZoomOnObject,5,2,1,6);
    evt_ImportCommand("CameraFlightEnhanced",(int) CameraFlightEnhanced,5,7,1,6,6,6,6,6,6);
    evt_ImportCommand("NewCameraFlight",(int) NewCameraFlight,5,7,1,6,6,6,6,6,6);
    evt_ImportCommand("ObjectFlight",(int) ObjectFlight,5,7,1,1,6,6,6,6,6);
    evt_ImportCommand("CreateRain",(int) CreateRain,1,1,1);
    evt_ImportCommand("DeleteRain",(int) DeleteRain,1,1,1);
    evt_ImportCommand("CreateParticle",(int) CreateParticle,5,1,1);
    evt_ImportCommand("KillParticle",(int) cm_ExKillSpieler,5,1,1);
    evt_ImportCommand("SetCameraToDummy",(int) SetCameraToDummy,5,1,6);
    evt_ImportCommand("StopCameraFlight",(int) d3_RemoveCameraAnim,5,0);
    evt_ImportCommand("RenameObject",(int) RenameObject,1,2,1,6);
    evt_ImportCommand("SetBlocked",(int) SetBlocked,1,2,1,1);
    evt_ImportCommand("SetTransient",(int) SetTransient,1,2,1,1);
    evt_ImportCommand("CreateEmitter",(int) CreateEmitter,1,7,1,1,1,1,6,1,1);
    evt_ImportCommand("KillEmitter",(int) KillEmitter,1,1,1);
    evt_ImportCommand("SetEmitterAmplitude",(int) SetEmitterAmplitude,1,6,1,1,1,1,1,1);
    evt_ImportCommand("SetEmitterPhasespeed",(int) SetEmitterPhasespeed,1,6,1,1,1,1,1,1);
    evt_ImportCommand("SetEmitterDirection",(int) SetEmitterDirection,1,4,1,1,1,1);
    evt_ImportCommand("SetEmitterSize",(int) evt_SetEmitterSize,1,4,1,1,1,1);
    evt_ImportCommand("SetEmitterVelocity",(int) SetEmitterVelocity,1,4,1,1,1,1);
    evt_ImportCommand("SetEmitterAcceleration",(int) SetEmitterAcceleration,1,4,1,1,1,1);
    evt_ImportCommand("SetEmitterRndVelocity",(int) SetEmitterRndVelocity,1,4,1,1,1,1);
    evt_ImportCommand("SetEmitterPlane",(int) SetEmitterPlane,1,5,1,1,1,1,1);
    evt_ImportCommand("SetEmitterTimeAndAlpha",(int) SetEmitterTimeAndAlpha,1,5,1,1,1,1,1);
    evt_ImportCommand("SetEmitterColor",(int) SetEmitterColor,1,5,1,1,1,1,1);
    evt_ImportCommand("SetEmitterFlags",(int) SetEmitterFlags,1,7,1,1,1,1,1,1,1);
    evt_ImportCommand("SetEmitterInitFill",(int) SetEmitterInitFill,1,2,1,1);
    evt_ImportCommand("SetEmitterRebirthFill",(int) SetEmitterRebirthFill,1,2,1,1);
    evt_ImportCommand("SetEmitterTextureMode",(int) SetEmitterTextureMode,1,2,1,1);
    evt_ImportCommand("SetEmitterIsTrigger",(int) SetEmitterIsTrigger,1,2,1,1);
    evt_ImportCommand("SetEmitterTriggerOnce",(int) SetEmitterTriggerOnce,1,2,1,1);
    evt_ImportCommand("SetEmitterMaxTrigger",(int) SetEmitterMaxTrigger,1,2,1,1);
    evt_ImportCommand("TriggerEmitter",(int) TriggerEmitter,1,1,1);
    evt_ImportCommand("SetParticlePos",(int) SetParticlePos,1,4,1,1,1,1);
    evt_ImportCommand("SelectAllTextureSets",(int) SelectAllTextureSets,1,2,6,1);
}
#endif
