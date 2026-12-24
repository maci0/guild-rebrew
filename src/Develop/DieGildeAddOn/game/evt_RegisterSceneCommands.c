/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
void CreateObject();
int ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ);
/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d3/d3_camera.h" /* NOLINT(readability-duplicate-include): the consolidated TU reaches this guarded header twice */
/* clang-format on */
void CreateObject(void);
#if defined(REBREW_GOLD)
void ecmd_KillParticle(void);
#else
int ecmd_KillParticle(int cmd);
#endif
void ecmd_SetBlocked(void);
void ecmd_SetTransient(void);
void ecmd_KillEmitter(void);
void evt_SetEmitterDirection(void);
void SetEmitterSize(void);
void d3_UpdateParticleTimeAndAlpha(void);
void evt_SetEmitterColor(void);
void evt_SetEmitterFlags(void);
void evt_SetEmitterInitFill(void);
void evt_SetEmitterRebirthFill(void);
void evt_SetEmitterTriggerOnce(void);
void d3_TriggerEmitter(void);
void d3_RemoveCameraAnim();
int SetBlocked();
int SetTransient();
void CreateEmitter();
int SetEmitterInitFill();
int SetEmitterRebirthFill();
#if defined(REBREW_GOLD)

/* 62 straight-line evt_ImportCommand calls: name string, handler address, then the
 * argument list. DATA TODO: the name strings
 * (0x5f2cc0..0x5f30f8) and handlers (0x40d680..0x40f8f0) are raw addresses. */
/* ADDRESS: GOLD 0x0040f960 */
/* ADDRESS: GOLDDE 0x0040f960 */
void evt_RegisterSceneCommands(void)
{
	evt_ImportCommand("CreateObject", (void*) CreateObject, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand("CreateObjectAtDummy", (void*) CreateObjectAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("CreateObjectGroupAtDummy", (void*) CreateObjectGroupAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("KillObject", (void*) ecmd_KillObject, 5, 1, 1);
	evt_ImportCommand("SetPos", (void*) ecmd_SetPos, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("SetAngle", (void*) ecmd_SetAngle, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("MoveObject", (void*) ecmd_MoveObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObject", (void*) ecmd_RotateObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("MoveObjectRelative", (void*) ecmd_MoveObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObjectRelative", (void*) ecmd_RotateObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetAmbiente", (void*) d3_SetSceneLightColor, 5, 3, 1, 1, 1);
	evt_ImportCommand("LightCalc", (void*) LightCalc, 5, 1, 1);
	evt_ImportCommand("ReplaceObject", (void*) ecmd_ReplaceObject, 1, 2, 1, 6);
	evt_ImportCommand("LoadScene", (void*) ecmd_LoadScene, 5, 1, 6);
	evt_ImportCommand("AttachAnim", (void*) AttachAnim, 1, 3, 1, 6, 1);
	evt_ImportCommand("PreloadAnim", (void*) PreloadAnim, 1, 2, 1, 6);
	evt_ImportCommand("AttachAnimLooped", (void*) AttachAnimLooped, 1, 3, 1, 6, 1);
	evt_ImportCommand("AttachAnimLoopedToAll", (void*) AttachAnimLoopedToAll, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand("DetachAnimFromAll", (void*) DetachAnimFromAll, 5, 1, 6);
	evt_ImportCommand("GetObjectHandle", (void*) GetObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndObjectHandle", (void*) GetRndObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndSubObjectHandle", (void*) GetRndSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("GetSubObjectHandle", (void*) ecmd_GetSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("SetNoTextures", (void*) SetNoTextures, 5, 1, 1);
	evt_ImportCommand("SetLightSet", (void*) SetLightSet, 5, 1, 1);
	evt_ImportCommand("SetFogSet", (void*) SetFogSet, 5, 3, 1, 1, 1);
	evt_ImportCommand("CameraFlight", (void*) CameraFlight, 5, 3, 1, 6, 6);
	evt_ImportCommand("ZoomOnObject", (void*) ecmd_ZoomOnObject, 5, 2, 1, 6);
	evt_ImportCommand("CameraFlightEnhanced", (void*) CameraFlightEnhanced, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("NewCameraFlight", (void*) NewCameraFlight, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("ObjectFlight", (void*) ObjectFlight, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand("CreateRain", (void*) CreateRain, 1, 1, 1);
	evt_ImportCommand("DeleteRain", (void*) DeleteRain, 1, 1, 1);
	evt_ImportCommand("CreateParticle", (void*) CreateParticle, 5, 1, 1);
	evt_ImportCommand("KillParticle", (void*) ecmd_KillParticle, 5, 1, 1);
	evt_ImportCommand("SetCameraToDummy", (void*) SetCameraToDummy, 5, 1, 6);
	evt_ImportCommand("StopCameraFlight", (void*) d3_StopCameraFlight, 5, 0);
	evt_ImportCommand("RenameObject", (void*) RenameObject, 1, 2, 1, 6);
	evt_ImportCommand("SetBlocked", (void*) ecmd_SetBlocked, 1, 2, 1, 1);
	evt_ImportCommand("SetTransient", (void*) ecmd_SetTransient, 1, 2, 1, 1);
	evt_ImportCommand("CreateEmitter", (void*) CreateEmitter, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand("KillEmitter", (void*) ecmd_KillEmitter, 1, 1, 1);
	evt_ImportCommand("SetEmitterAmplitude", (void*) SetEmitterAmplitude, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPhasespeed", (void*) SetEmitterPhasespeed, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterDirection", (void*) evt_SetEmitterDirection, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterSize", (void*) SetEmitterSize, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterVelocity", (void*) SetEmitterVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterAcceleration", (void*) SetEmitterAcceleration, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterRndVelocity", (void*) SetEmitterRndVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPlane", (void*) SetEmitterPlane, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterTimeAndAlpha", (void*) d3_UpdateParticleTimeAndAlpha, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterColor", (void*) evt_SetEmitterColor, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterFlags", (void*) evt_SetEmitterFlags, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterInitFill", (void*) evt_SetEmitterInitFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterRebirthFill", (void*) evt_SetEmitterRebirthFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTextureMode", (void*) SetEmitterTextureMode, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterIsTrigger", (void*) SetEmitterIsTrigger, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTriggerOnce", (void*) evt_SetEmitterTriggerOnce, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterMaxTrigger", (void*) SetEmitterMaxTrigger, 1, 2, 1, 1);
	evt_ImportCommand("TriggerEmitter", (void*) d3_TriggerEmitter, 1, 1, 1);
	evt_ImportCommand("SetParticlePos", (void*) SetParticlePos, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SelectAllTextureSets", (void*) SelectAllTextureSets, 1, 2, 6, 1);
}
#else

/* Register every script command handled by this module. */
/* ADDRESS: GOLDTL 0x00410870 */
/* ADDRESS: GOLDDETL 0x0040f670 */
void evt_RegisterSceneCommands(void)
{
	evt_ImportCommand("CreateObject", (void*) CreateObject, 1, 4, 7, 7, 7, 6);
	evt_ImportCommand("CreateObjectAtDummy", (void*) CreateObjectAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("CreateObjectGroupAtDummy", (void*) CreateObjectGroupAtDummy, 1, 2, 6, 1);
	evt_ImportCommand("KillObject", (void*) ecmd_KillObject, 5, 1, 1);
	evt_ImportCommand("SetPos", (void*) ecmd_SetPos, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("SetAngle", (void*) ecmd_SetAngle, 5, 4, 1, 7, 7, 7);
	evt_ImportCommand("MoveObject", (void*) ecmd_MoveObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObject", (void*) ecmd_RotateObject, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("MoveObjectRelative", (void*) ecmd_MoveObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("RotateObjectRelative", (void*) ecmd_RotateObjectRelative, 5, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetAmbiente", (void*) d3_SetSceneLightColor, 5, 3, 1, 1, 1);
	evt_ImportCommand("LightCalc", (void*) LightCalc, 5, 1, 1);
	evt_ImportCommand("ReplaceObject", (void*) ecmd_ReplaceObject, 1, 2, 1, 6);
	evt_ImportCommand("LoadScene", (void*) ecmd_LoadScene, 5, 1, 6);
	evt_ImportCommand("AttachAnim", (void*) AttachAnim, 1, 3, 1, 6, 1);
	evt_ImportCommand("PreloadAnim", (void*) PreloadAnim, 1, 2, 1, 6);
	evt_ImportCommand("AttachAnimLooped", (void*) AttachAnimLooped, 1, 3, 1, 6, 1);
	evt_ImportCommand("AttachAnimLoopedToAll", (void*) AttachAnimLoopedToAll, 1, 4, 6, 6, 1, 1);
	evt_ImportCommand("DetachAnimFromAll", (void*) DetachAnimFromAll, 5, 1, 6);
	evt_ImportCommand("GetObjectHandle", (void*) GetObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndObjectHandle", (void*) GetRndObjectHandle, 1, 1, 6);
	evt_ImportCommand("GetRndSubObjectHandle", (void*) GetRndSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("GetSubObjectHandle", (void*) ecmd_GetSubObjectHandle, 1, 2, 1, 6);
	evt_ImportCommand("SetNoTextures", (void*) SetNoTextures, 5, 1, 1);
	evt_ImportCommand("SetLightSet", (void*) SetLightSet, 5, 1, 1);
	evt_ImportCommand("SetFogSet", (void*) SetFogSet, 5, 3, 1, 1, 1);
	evt_ImportCommand("CameraFlight", (void*) CameraFlight, 5, 3, 1, 6, 6);
	evt_ImportCommand("ZoomOnObject", (void*) ecmd_ZoomOnObject, 5, 2, 1, 6);
	evt_ImportCommand("CameraFlightEnhanced", (void*) CameraFlightEnhanced, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("NewCameraFlight", (void*) NewCameraFlight, 5, 7, 1, 6, 6, 6, 6, 6, 6);
	evt_ImportCommand("ObjectFlight", (void*) ObjectFlight, 5, 7, 1, 1, 6, 6, 6, 6, 6);
	evt_ImportCommand("CreateRain", (void*) CreateRain, 1, 1, 1);
	evt_ImportCommand("DeleteRain", (void*) DeleteRain, 1, 1, 1);
	evt_ImportCommand("CreateParticle", (void*) CreateParticle, 5, 1, 1);
	evt_ImportCommand("KillParticle", (void*) ecmd_KillParticle, 5, 1, 1);
	evt_ImportCommand("SetCameraToDummy", (void*) SetCameraToDummy, 5, 1, 6);
	evt_ImportCommand("StopCameraFlight", (void*) d3_RemoveCameraAnim, 5, 0);
	evt_ImportCommand("RenameObject", (void*) RenameObject, 1, 2, 1, 6);
	evt_ImportCommand("SetBlocked", (void*) SetBlocked, 1, 2, 1, 1);
	evt_ImportCommand("SetTransient", (void*) SetTransient, 1, 2, 1, 1);
	evt_ImportCommand("CreateEmitter", (void*) CreateEmitter, 1, 7, 1, 1, 1, 1, 6, 1, 1);
	evt_ImportCommand("KillEmitter", (void*) KillEmitter, 1, 1, 1);
	evt_ImportCommand("SetEmitterAmplitude", (void*) SetEmitterAmplitude, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPhasespeed", (void*) SetEmitterPhasespeed, 1, 6, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterDirection", (void*) SetEmitterDirection, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterSize", (void*) evt_SetEmitterSize, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterVelocity", (void*) SetEmitterVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterAcceleration", (void*) SetEmitterAcceleration, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterRndVelocity", (void*) SetEmitterRndVelocity, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterPlane", (void*) SetEmitterPlane, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterTimeAndAlpha", (void*) SetEmitterTimeAndAlpha, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterColor", (void*) SetEmitterColor, 1, 5, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterFlags", (void*) SetEmitterFlags, 1, 7, 1, 1, 1, 1, 1, 1, 1);
	evt_ImportCommand("SetEmitterInitFill", (void*) SetEmitterInitFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterRebirthFill", (void*) SetEmitterRebirthFill, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTextureMode", (void*) SetEmitterTextureMode, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterIsTrigger", (void*) SetEmitterIsTrigger, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterTriggerOnce", (void*) SetEmitterTriggerOnce, 1, 2, 1, 1);
	evt_ImportCommand("SetEmitterMaxTrigger", (void*) SetEmitterMaxTrigger, 1, 2, 1, 1);
	evt_ImportCommand("TriggerEmitter", (void*) TriggerEmitter, 1, 1, 1);
	evt_ImportCommand("SetParticlePos", (void*) SetParticlePos, 1, 4, 1, 1, 1, 1);
	evt_ImportCommand("SelectAllTextureSets", (void*) SelectAllTextureSets, 1, 2, 6, 1);
}
#endif
