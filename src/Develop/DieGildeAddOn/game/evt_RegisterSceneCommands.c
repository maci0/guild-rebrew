#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Unassigned/unassigned.h"
void __cdecl CreateObject();
int __cdecl ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ);
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_camera.h"
extern char str_CreateObject[13];
extern char str_CreateObjectAtDummy[20];
extern char str_CreateObjectGroupAtDummy[25];
extern char str_KillObject[11];
extern char str_SetPos[7];
extern char str_SetAngle[9];
extern char str_MoveObject[11];
extern char str_RotateObject[13];
extern char str_MoveObjectRelative[19];
extern char str_RotateObjectRelative[21];
extern char str_SetAmbiente[12];
extern char str_LightCalc[10];
extern char str_ReplaceObject[14];
extern char str_LoadScene[10];
extern char str_AttachAnim[11];
extern char str_PreloadAnim[12];
extern char str_AttachAnimLooped[17];
extern char str_AttachAnimLoopedToAll[22];
extern char str_DetachAnimFromAll[18];
extern char str_GetObjectHandle[16];
extern char str_GetRndObjectHandle[19];
extern char str_GetRndSubObjectHandle[22];
extern char str_GetSubObjectHandle[19];
extern char str_SetNoTextures[14];
extern char str_SetLightSet[12];
extern char str_SetFogSet[10];
extern char str_CameraFlight[13];
extern char str_ZoomOnObject[13];
extern char str_CameraFlightEnhanced[21];
extern char str_NewCameraFlight[16];
extern char str_ObjectFlight[13];
extern char str_CreateRain[11];
extern char str_DeleteRain[11];
extern char str_CreateParticle[15];
extern char str_KillParticle[13];
extern char str_SetCameraToDummy[17];
extern char str_StopCameraFlight[17];
extern char str_RenameObject[13];
extern char str_SetBlocked[11];
extern char str_SetTransient[13];
extern char str_CreateEmitter[14];
extern char str_KillEmitter[12];
extern char str_SetEmitterAmplitude[20];
extern char str_SetEmitterPhasespeed[21];
extern char str_SetEmitterDirection[20];
extern char str_SetEmitterSize[15];
extern char str_SetEmitterVelocity[19];
extern char str_SetEmitterAcceleration[23];
extern char str_SetEmitterRndVelocity[22];
extern char str_SetEmitterPlane[16];
extern char str_SetEmitterTimeAndAlpha[23];
extern char str_SetEmitterColor[16];
extern char str_SetEmitterFlags[16];
extern char str_SetEmitterInitFill[19];
extern char str_SetEmitterRebirthFill[22];
extern char str_SetEmitterTextureMode[22];
extern char str_SetEmitterIsTrigger[20];
extern char str_SetEmitterTriggerOnce[22];
extern char str_SetEmitterMaxTrigger[21];
extern char str_TriggerEmitter[15];
extern char str_SetParticlePos[15];
extern char str_SelectAllTextureSets[21];
void __cdecl fcn_0040d8d0(void);
void __cdecl ecmd_KillParticle(void);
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
int __cdecl SetBlocked();
int __cdecl SetTransient();
void __cdecl CreateEmitter();
int __cdecl SetEmitterInitFill();
int __cdecl SetEmitterRebirthFill();
#if defined(REBREW_GOLD)

/* 62 straight-line evt_ImportCommand calls: name string, handler address, then the
 * argument list. DATA TODO: the name strings
 * (0x5f2cc0..0x5f30f8) and handlers (0x40d680..0x40f8f0) are raw addresses. */
/* ADDRESS: GOLD 0x0040f960 */
void __cdecl evt_RegisterSceneCommands(void)
{
	evt_ImportCommand(str_CreateObject, (void*) fcn_0040d8d0, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand(str_CreateObjectAtDummy, (void*) CreateObjectAtDummy, 1, 2, 6, 1);
	evt_ImportCommand(str_CreateObjectGroupAtDummy, (void*) CreateObjectGroupAtDummy, 1, 2, 6, 1);
	evt_ImportCommand(str_KillObject, (void*) ecmd_KillObject, 5, 1, 1);
	evt_ImportCommand(str_SetPos, (void*) ecmd_SetPos, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand(str_SetAngle, (void*) ecmd_SetAngle, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand(str_MoveObject, (void*) ecmd_MoveObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_RotateObject, (void*) ecmd_RotateObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_MoveObjectRelative, (void*) ecmd_MoveObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_RotateObjectRelative, (void*) ecmd_RotateObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetAmbiente, (void*) d3_SetSceneLightColor, 5, 3, 1, 1, 1);
	evt_ImportCommand(str_LightCalc, (void*) LightCalc, 5, 1, 1);
	evt_ImportCommand(str_ReplaceObject, (void*) ecmd_ReplaceObject, 1, 2, 1, 6);
	evt_ImportCommand(str_LoadScene, (void*) ecmd_LoadScene, 5, 1, 6);
	evt_ImportCommand(str_AttachAnim, (void*) AttachAnim, 1, 3, 1, 6, 1);
	evt_ImportCommand(str_PreloadAnim, (void*) PreloadAnim, 1, 2, 1, 6);
	evt_ImportCommand(str_AttachAnimLooped, (void*) AttachAnimLooped, 1, 3, 1, 6, 1);
	evt_ImportCommand(str_AttachAnimLoopedToAll, (void*) AttachAnimLoopedToAll, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand(str_DetachAnimFromAll, (void*) DetachAnimFromAll, 5, 1, 6);
	evt_ImportCommand(str_GetObjectHandle, (void*) GetObjectHandle, 1, 1, 6);
	evt_ImportCommand(str_GetRndObjectHandle, (void*) GetRndObjectHandle, 1, 1, 6);
	evt_ImportCommand(str_GetRndSubObjectHandle, (void*) GetRndSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand(str_GetSubObjectHandle, (void*) ecmd_GetSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand(str_SetNoTextures, (void*) 0x0040e620, 5, 1, 1);
	evt_ImportCommand(str_SetLightSet, (void*) SetLightSet, 5, 1, 1);
	evt_ImportCommand(str_SetFogSet, (void*) SetFogSet, 5, 3, 1, 1, 1);
	evt_ImportCommand(str_CameraFlight, (void*) CameraFlight, 5, 3, 1, 6, 6);
	evt_ImportCommand(str_ZoomOnObject, (void*) ecmd_ZoomOnObject, 5, 2, 1, 6);
	evt_ImportCommand(str_CameraFlightEnhanced, (void*) CameraFlightEnhanced, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand(str_NewCameraFlight, (void*) NewCameraFlight, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand(str_ObjectFlight, (void*) ObjectFlight, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand(str_CreateRain, (void*) CreateRain, 1, 1, 1);
	evt_ImportCommand(str_DeleteRain, (void*) DeleteRain, 1, 1, 1);
	evt_ImportCommand(str_CreateParticle, (void*) CreateParticle, 5, 1, 1);
	evt_ImportCommand(str_KillParticle, (void*) ecmd_KillParticle, 5, 1, 1);
	evt_ImportCommand(str_SetCameraToDummy, (void*) SetCameraToDummy, 5, 1, 6);
	evt_ImportCommand(str_StopCameraFlight, (void*) d3_StopCameraFlight, 5, 0);
	evt_ImportCommand(str_RenameObject, (void*) RenameObject, 1, 2, 1, 6);
	evt_ImportCommand(str_SetBlocked, (void*) fcn_0040eef0, 1, 2, 1, 1);
	evt_ImportCommand(str_SetTransient, (void*) fcn_0040ef40, 1, 2, 1, 1);
	evt_ImportCommand(str_CreateEmitter, (void*) CreateEmitter, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand(str_KillEmitter, (void*) fcn_0040f0c0, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterAmplitude, (void*) SetEmitterAmplitude, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterPhasespeed, (void*) SetEmitterPhasespeed, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterDirection, (void*) evt_SetEmitterDirection, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterSize, (void*) SetEmitterSize, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterVelocity, (void*) fcn_0040f320, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterAcceleration, (void*) SetEmitterAcceleration, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterRndVelocity, (void*) SetEmitterRndVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterPlane, (void*) SetEmitterPlane, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterTimeAndAlpha, (void*) d3_UpdateParticleTimeAndAlpha, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterColor, (void*) evt_SetEmitterColor, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterFlags, (void*) evt_SetEmitterFlags, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand(str_SetEmitterInitFill, (void*) evt_SetEmitterInitFill, 1, 2, 1, 1);
	evt_ImportCommand(str_SetEmitterRebirthFill, (void*) evt_SetEmitterRebirthFill, 1, 2, 1, 1);
	evt_ImportCommand(str_SetEmitterTextureMode, (void*) SetEmitterTextureMode, 1, 2, 1, 1);
	evt_ImportCommand(str_SetEmitterIsTrigger, (void*) 0x0040f7a0, 1, 2, 1, 1);
	evt_ImportCommand(str_SetEmitterTriggerOnce, (void*) evt_SetEmitterTriggerOnce, 1, 2, 1, 1);
	evt_ImportCommand(str_SetEmitterMaxTrigger, (void*) 0x0040f850, 1, 2, 1, 1);
	evt_ImportCommand(str_TriggerEmitter, (void*) d3_TriggerEmitter, 1, 1, 1);
	evt_ImportCommand(str_SetParticlePos, (void*) SetParticlePos, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand(str_SelectAllTextureSets, (void*) 0x0040e5a0, 1, 2, 6, 1);
}
#else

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
