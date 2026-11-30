#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
void __cdecl CreateObject();
void __cdecl CreateObjectGroupAtDummy();
void __cdecl ecmd_KillObject();
void __cdecl ecmd_SetPos();
int __cdecl ecmd_SetAngle(char**, float*, float*, float*);
void __cdecl ecmd_MoveObject();
void __cdecl ecmd_RotateObject();
void __cdecl ecmd_MoveObjectRelative();
void __cdecl ecmd_RotateObjectRelative();
void __cdecl d3_SetSceneLightColor();
void __cdecl ecmd_ReplaceObject();
void __cdecl ecmd_LoadScene();
void __cdecl AttachAnim();
void __cdecl PreloadAnim();
void __cdecl AttachAnimLoopedToAll();
void __cdecl DetachAnimFromAll();
void __cdecl GetObjectHandle();
#include "Develop/Units/m_alloc/m_alloc.h"
void __cdecl ecmd_GetSubObjectHandle();
void __cdecl SetNoTextures();
void __cdecl SetLightSet();
void __cdecl SetFogSet();
void __cdecl ecmd_ZoomOnObject();
void __cdecl CameraFlightEnhanced();
void __cdecl NewCameraFlight();
void __cdecl ObjectFlight();
void __cdecl CreateRain();
void __cdecl CreateParticle();
void __cdecl cm_ExKillSpieler();
#include "Develop/Units/d3/d3_camera.h"
void __cdecl d3_RemoveCameraAnim();
void __cdecl RenameObject();
void __cdecl SetBlocked();
void __cdecl SetTransient();
void __cdecl CreateEmitter();
void __cdecl SetEmitterAmplitude();
void __cdecl SetEmitterPhasespeed();
void __cdecl evt_SetEmitterSize();
void __cdecl SetEmitterVelocity();
void __cdecl SetEmitterAcceleration();
void __cdecl SetEmitterRndVelocity();
void __cdecl SetEmitterPlane();
void __cdecl SetEmitterTimeAndAlpha();
void __cdecl SetEmitterColor();
void __cdecl SetEmitterFlags();
void __cdecl SetEmitterInitFill();
void __cdecl SetEmitterRebirthFill();
void __cdecl SetEmitterTextureMode();
void __cdecl SetEmitterIsTrigger();
void __cdecl SetEmitterTriggerOnce();
void __cdecl SetEmitterMaxTrigger();
void __cdecl TriggerEmitter();
void __cdecl SetParticlePos();
void __cdecl SelectAllTextureSets();
#if defined(REBREW_GOLD)
int __cdecl evt_ImportCommand(const char* name, void* fn, int flags, int nargs, ...);

/* 62 straight-line fcn_0042b5b0 calls: name string, handler address, then the
 * argument list. DATA TODO: the name strings
 * (0x5f2cc0..0x5f30f8) and handlers (0x40d680..0x40f8f0) are raw addresses. */
/* ADDRESS: GOLD 0x0040f960 */
void __cdecl evt_RegisterSceneCommands(void)
{
	evt_ImportCommand((const char*) 0x005f30f8, (void*) 0x0040d8d0, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand((const char*) 0x005f30e4, (void*) 0x0040d940, 1, 2, 6, 1);
	evt_ImportCommand((const char*) 0x005f30c8, (void*) 0x0040d9a0, 1, 2, 6, 1);
	evt_ImportCommand((const char*) 0x005f30bc, (void*) 0x0040da10, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f30b4, (void*) 0x0040da50, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand((const char*) 0x005f30a8, (void*) 0x0040dab0, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand((const char*) 0x005f309c, (void*) 0x0040db30, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f308c, (void*) 0x0040dbb0, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3078, (void*) 0x0040dc30, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3060, (void*) 0x0040dcb0, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3054, (void*) 0x0040dd50, 5, 3, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f3048, (void*) 0x0040dd90, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f3038, (void*) 0x0040ddb0, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f302c, (void*) 0x0040ddf0, 5, 1, 6);
	evt_ImportCommand((const char*) 0x005f3020, (void*) 0x0040de30, 1, 3, 1, 6, 1);
	evt_ImportCommand((const char*) 0x005f3014, (void*) 0x0040dfc0, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f3000, (void*) 0x0040e0e0, 1, 3, 1, 6, 1);
	evt_ImportCommand((const char*) 0x005f2fe8, (void*) 0x0040e430, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand((const char*) 0x005f2fd4, (void*) 0x0040e4f0, 5, 1, 6);
	evt_ImportCommand((const char*) 0x005f2fc4, (void*) 0x0040d680, 1, 1, 6);
	evt_ImportCommand((const char*) 0x005f2fb0, (void*) 0x0040d730, 1, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f98, (void*) 0x0040d7b0, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f84, (void*) 0x0040d860, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f74, (void*) 0x0040e620, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2f68, (void*) 0x0040e640, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2f5c, (void*) 0x0040e670, 5, 3, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2f4c, (void*) 0x0040e6f0, 5, 3, 1, 6, 6);
	evt_ImportCommand((const char*) 0x005f2f3c, (void*) 0x0040ea00, 5, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2f24, (void*) 0x0040e750, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand((const char*) 0x005f2f14, (void*) 0x0040e810, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand((const char*) 0x005f2f04, (void*) 0x0040e8b0, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand((const char*) 0x005f2ef8, (void*) 0x0040ea90, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2eec, (void*) 0x0040eaa0, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2edc, (void*) 0x0040ec70, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2ecc, (void*) 0x0040edc0, 5, 1, 1);
	evt_ImportCommand((const char*) 0x005f2eb8, (void*) 0x0040ee10, 5, 1, 6);
	evt_ImportCommand((const char*) 0x005f2ea4, (void*) 0x0040eea0, 5, 0);
	evt_ImportCommand((const char*) 0x005f2e94, (void*) 0x0040eec0, 1, 2, 1, 6);
	evt_ImportCommand((const char*) 0x005f2e88, (void*) 0x0040eef0, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e78, (void*) 0x0040ef40, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e68, (void*) 0x0040ef90, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e5c, (void*) 0x0040f0c0, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e48, (void*) 0x0040f110, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e30, (void*) 0x0040f1b0, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e1c, (void*) 0x0040f250, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2e0c, (void*) 0x0040f2c0, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2df8, (void*) 0x0040f320, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2de0, (void*) 0x0040f390, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2dc8, (void*) 0x0040f400, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2db8, (void*) 0x0040f470, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2da0, (void*) 0x0040f4f0, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d90, (void*) 0x0040f560, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d80, (void*) 0x0040f5d0, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d6c, (void*) 0x0040f690, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d54, (void*) 0x0040f6f0, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d3c, (void*) 0x0040f750, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d28, (void*) 0x0040f7a0, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2d10, (void*) 0x0040f800, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2cf8, (void*) 0x0040f850, 1, 2, 1, 1);
	evt_ImportCommand((const char*) 0x005f2ce8, (void*) 0x0040f8a0, 1, 1, 1);
	evt_ImportCommand((const char*) 0x005f2cd8, (void*) 0x0040f8f0, 1, 4, 1, 1, 1, 1);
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
