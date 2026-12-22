extern int am_RunBuergermeisterUpgrade(void);
#ifndef REBREW_SERVER
#include "ch_script.h"

#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "ch_motion.h"

#include <string.h>

#ifdef REBREW_GOLD
#define VA_40CAE0 ((int) WalkToDummy)
#define VA_40D980 ((int) MoveCharacterCamera)
#define VA_40DAC0 ((int) am_RunBuergermeisterUpgrade)
#else
#define VA_40CAE0 ((int) WalkToDummy)
#define VA_40D980 ((int) MoveCharacterCamera)
#define VA_40DAC0 ((int) PreloadSitMesh)
#endif

char* ch_QueueWalkToDummy(char*, char*);
void evt_LogScriptError(char*, unsigned int, const char*);
int evt_ImportCommand(const char*, void*, int, int, ...);

/* ADDRESS: GOLDTL 0x0040cae0 */
/* ADDRESS: GOLDDETL 0x0040b8f0 */
/* ADDRESS: GOLD 0x0040bbc0 */
/* ADDRESS: GOLDDE 0x0040bbc0 */
int WalkToDummy(char** character, char** dummy)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) WalkToDummy) {
		if (*(void**) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummy;
			return 0;
		}
	}
	else {
		if (*dummy != 0 && *character != 0) {
			if (m_is_tracked(*dummy) && m_is_tracked(*character)) {
				ch_QueueWalkToDummy(*character, *dummy);
				if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
					*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummy;
				}
				return 1;
			}
		}
		else {
			evt_LogScriptError(
				evt_CurrentScript,
				*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
				"WalkToDummy(): invalid character or dummy"
			);
		}
	}
	return 0;
}

/* ADDRESS: GOLD 0x0040ca60 */
/* ADDRESS: GOLDTL 0x0040d980 */
/* ADDRESS: GOLDDETL 0x0040c790 */
/* ADDRESS: GOLDDE 0x0040ca60 */
int MoveCharacterCamera(char** character, char** view, int* mode)
{
	if (*character == 0) {
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"MoveCharacterCamera(): Invalid character"
		);
		return 1;
	}
	if (strcmp("CLOSEUP", *view) == 0) {
		ch_AnimateCameraView(*character, 0, *mode);
	}
	else if (strcmp("LEFT_SHOULDER", *view) == 0) {
		ch_AnimateCameraView(*character, 1, *mode);
	}
	else if (strcmp("RIGHT_SHOULDER", *view) == 0) {
		ch_AnimateCameraView(*character, 2, *mode);
	}
	else if (strcmp("EGO", *view) == 0) {
		ch_AnimateCameraView(*character, 3, *mode);
	}
	return 0;
}

/* One unused object argument is inferred from the native script registration. */
/* ADDRESS: GOLDTL 0x0040dac0 */
int PreloadSitMesh(char** character)
{
	return 0;
}

/* Inferred name and source placement; native recipes are identical in both clients. */
/* ADDRESS: GOLD 0x0040d270 */
/* ADDRESS: GOLDTL 0x0040e1a0 */
/* ADDRESS: GOLDDETL 0x0040cfa0 */
/* ADDRESS: GOLDDE 0x0040d270 */
void ch_RegisterScriptCommands(void)
{
	evt_ImportCommand("CreateCharacter", (void*) CreateCharacter, 1, 4, 6, 7, 7, 7);
	evt_ImportCommand("CreateCharacterAtDummy", (void*) CreateCharacterAtDummy, 1, 3, 6, 1, 6);
	evt_ImportCommand("KillCharacter", (void*) KillCharacter, 5, 1, 1);
	evt_ImportCommand("WalkToDummy", (void*) WalkToDummy, 5, 2, 1, 1);
	evt_ImportCommand("WalkToDummyRotate", (void*) WalkToDummyRotate, 5, 2, 1, 1);
	evt_ImportCommand("WalkToDummyVerified", (void*) WalkToDummyVerified, 5, 3, 1, 1, 1);
	evt_ImportCommand("WalkToDummyRotateVerified", (void*) WalkToDummyRotateVerified, 5, 3, 1, 1, 1);
	evt_ImportCommand("PlayAnimation", (void*) PlayAnimation, 5, 3, 1, 6, 1);
	evt_ImportCommand("PlayAnimationSound", (void*) PlayCharacterAniSound, 5, 5, 1, 6, 1, 1, 6);
	evt_ImportCommand("PlayAnimationScript", (void*) PlayCharacterAniScript, 5, 5, 1, 6, 1, 1, 6);
	evt_ImportCommand("PlayAnimationScriptInt", (void*) PlayCharacterAniScriptInt, 5, 6, 1, 6, 1, 1, 6, 1);
	evt_ImportCommand("GetCharacterHandle", (void*) GetCharacterHandle, 1, 1, 6);
	evt_ImportCommand("TakeObject", (void*) TakeObject, 1, 4, 1, 6, 1, 1);
	evt_ImportCommand("TakeObjectLeft", (void*) TakeObjectLeft, 1, 4, 1, 6, 1, 1);
	evt_ImportCommand("TakeObjectScript", (void*) TakeObjectScript, 1, 6, 1, 6, 1, 1, 1, 6);
	evt_ImportCommand("GiveObject", (void*) GiveObject, 1, 2, 1, 6);
	evt_ImportCommand("DropObject", (void*) DropObject, 1, 4, 1, 6, 1, 1);
	evt_ImportCommand("DropObjectLeft", (void*) DropObjectLeft, 1, 4, 1, 6, 1, 1);
	evt_ImportCommand("SitDown", (void*) SitDown, 1, 2, 1, 6);
	evt_ImportCommand("SitDownAtOnce", (void*) SitDownAtOnce, 1, 2, 1, 6);
	evt_ImportCommand("GetUp", (void*) GetUp, 1, 2, 1, 6);
	evt_ImportCommand("SetCharacterCamera", (void*) SetCharacterCamera, 5, 2, 1, 6);
	evt_ImportCommand("MoveCharacterCamera", (void*) MoveCharacterCamera, 5, 3, 1, 6, 1);
	evt_ImportCommand("PreloadAnimation", (void*) PreloadAnimation, 5, 5, 1, 6, 6, 6, 6);
	evt_ImportCommand("PreloadSitMesh", (void*) PreloadSitMesh, 5, 1, 1);
	evt_ImportCommand("CharacterIdle", (void*) CharacterIdle, 1, 1, 1);
	evt_ImportCommand("StopCharacter", (void*) StopCharacter, 5, 1, 1);
	evt_ImportCommand("KillCharacterAnimations", (void*) KillCharacterAnimations, 5, 1, 1);
	evt_ImportCommand("DummyBlocked", (void*) DummyBlocked, 1, 2, 1, 1);
	evt_ImportCommand("CharacterCount", (void*) CharacterCount, 1, 0);
	evt_ImportCommand("LookAtCharacter", (void*) LookAtCharacter, 5, 2, 1, 1);
	evt_ImportCommand("LookAtObject", (void*) LookAtObject, 5, 2, 1, 1);
	evt_ImportCommand("SetCharacterToDummy", (void*) SetCharacterToDummy, 5, 2, 1, 1);
	evt_ImportCommand("CharacterSitting", (void*) CharacterSitting, 5, 1, 1);
	evt_ImportCommand("GetCharacterSubObjectHandle", (void*) GetCharacterSubObjectHandle, 5, 2, 1, 6);
	evt_ImportCommand("SetCharacterStepSample", (void*) SetCharacterStepSample, 5, 1, 6);
	evt_ImportCommand("SetLowPoly", (void*) SetLowPoly, 5, 2, 1, 1);
	evt_ImportCommand("AttachObject", (void*) AttachObject, 5, 3, 1, 6, 6);
	evt_ImportCommand("SetCharacterTransperancy", (void*) SetCharacterTransperancy, 5, 2, 1, 1);
	evt_ImportCommand("CharacterSitsDown", (void*) CharacterSitsDown, 5, 1, 1);
	evt_ImportCommand("FindInCharacterName", (void*) FindInCharacterName, 1, 2, 1, 6);
}

#endif
