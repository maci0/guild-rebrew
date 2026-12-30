/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/m_alloc/m_alloc_checks.h"
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/DieGildeAddOn/game/ch_ground.h"
#include <stdio.h>
#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <math.h>
#include "Develop/Units/d3/client_scene_transform.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/d3/d3_camera.h"
#include <stdarg.h>
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_scene_lookup.h"

/* clang-format on */

/* SIZE 0x4 */
typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c;
	unsigned char d;
} Bytes4;

extern float d3_UnitAxisVectors[3];
void d3r_World(char*, char*, float*);
void d3r_WorldNormal(char*, float*, float*);
void d3_SetObjectAngle(void*, float*);
void d3_SetObjectPosition(void*, float*);
int ch_PlayAnimation(char* e, char* name, int param);
SOUND_VOICE* sb_GetHandle(int a, int b);
char* ch_ActionCallback(char*, void (*)(), unsigned char, int, ...);
EVT_SCRIPT_RECORD* evt_OpenScript(const char* name);
void evt_RunScriptWithCommandline(char*, int, int);
int ch_FindCharacter(int);
int ch_TakeObject(char* e, char* name, char* src, int param);
int ch_TakeObjectLeft(char* e, char* name, char* src, int param);

#if defined(REBREW_GOLD)
void d3l_CalcObject(char*);
#endif
int d3t_GetUniverseByPtr(void*);
char* ch_GetSupermap(char*);
void d3fl_Project(char*, float*, int, int*, int*, float*);
char d3_SetObjectVisible(char*, char);
int d3t_KillAllAnimations(char*);
D3_OBJECT* d3_CreateObject(D3_OBJECT*, float*, float*, char*);
void d3_InvalidateObject(char*, int);
void ch_AniPreload(char*, int, ...);
int ch_DropObjectLeft(char* e, char* name, char* name2, int param);
char* ch_Action(char* e, int kind, ...);
void d3_ChangeObjectTransparency(int a, int b, Bytes4 c);

/* ADDRESS: GOLDDETL 0x0040b740 */
/* ADDRESS: GOLDDE 0x0040ba10 */
char* CreateCharacter(char** resource, float* x, float* y, float* z)
{
	float position[4];
	char* character;

	position[0] = *x;
	position[1] = *y;
	position[2] = *z;
	character = ch_Load(*resource, position);
	if (character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"CreateCharacter(): Could not load character"
		);
	}
	else {
		((CH_CHARACTER_RECORD*) character)->gate_entity_id = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	}
	return character;
}

/* CreateCharacterAtDummy(): loads a character at a dummy object, facing
 * along the dummy's forward axis. */
/* ADDRESS: GOLD 0x0040ba90 */
/* ADDRESS: GOLDTL 0x0040c9b0 */
/* ADDRESS: GOLDDETL 0x0040b7c0 */
/* ADDRESS: GOLDDE 0x0040ba90 */
char* CreateCharacterAtDummy(char** file, char** dummy, char** name)
{
	char* ch;
	float rot[3];
	float dir[3];
	float pos[4];

	if (*dummy == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"CreateCharacterAtDummy(): invalid dummy"
		);
		return 0;
	}
	d3r_World(*dummy, *dummy + 0x4c, pos);
	ch = ch_Load(*file, pos);
	if (ch != 0) {
		strcpy(ch + 8, *name);
		strcpy(((CH_CHARACTER_RECORD*) ch)->scene_object.p, *name);
		rot[0] = 0.0f;
		rot[1] = 0.0f;
		rot[2] = 0.0f;
		d3r_WorldNormal(*dummy, d3_UnitAxisVectors, dir);
		rot[1] = vGetYAngleBetweenOneWay(d3_UnitAxisVectors, dir);
		d3_SetObjectAngle(((CH_CHARACTER_RECORD*) ch)->scene_object.vp, rot);
		d3_SetObjectPosition(((CH_CHARACTER_RECORD*) ch)->scene_object.vp, pos);
		((CH_CHARACTER_RECORD*) ch)->gate_entity_id = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	}
	else {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"CreateCharacterAtDummy(): Could not load character"
		);
	}
	return ch;
}

/* ADDRESS: GOLDDETL 0x0040b8e0 */
/* ADDRESS: GOLDDE 0x0040bbb0 */
int KillCharacter(char** character)
{
	return ch_Kill(*character);
}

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
			if (m_is_valid_ptr(*dummy) && m_is_valid_ptr(*character)) {
				ch_WalkToDummy(*character, *dummy);
				if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
					*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummy;
				}
				return 1;
			}
		}
		else {
			evt_ScriptError(
				evt_CurrentScript,
				*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
				"WalkToDummy(): invalid character or dummy"
			);
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040b9b0 */
/* ADDRESS: GOLD 0x0040bc80 */
/* ADDRESS: GOLDDE 0x0040bc80 */
int WalkToDummyRotate(char** character, char** dummy)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) WalkToDummyRotate) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyRotate;
		}
		return 0;
	}
	if (*dummy == 0 || *character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"WalkToDummyRotate(): invalid character or dummy"
		);
		return 0;
	}
	if (!m_is_valid_ptr(*dummy)) {
		return 0;
	}
	if (!m_is_valid_ptr(*character)) {
		return 0;
	}
	ch_WalkToDummyAndRotate(*character, *dummy);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyRotate;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040ba70 */
/* ADDRESS: GOLD 0x0040bd40 */
/* ADDRESS: GOLDDE 0x0040bd40 */
int WalkToDummyRotateVerified(char** character, char** dummy, int* range)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) WalkToDummyRotateVerified) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyRotateVerified;
		}
		return 0;
	}
	if (*dummy == 0 || *character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"WalkToDummyRotateVerified(): invalid character or dummy"
		);
		return 0;
	}
	if (DummyBlocked(dummy, range)) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"WalkToDummyRotateVerified(): dummy blocked"
		);
		return 0;
	}
	ch_WalkToDummyAndRotate(*character, *dummy);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyRotateVerified;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040bb30 */
/* ADDRESS: GOLD 0x0040be00 */
/* ADDRESS: GOLDDE 0x0040be00 */
int WalkToDummyVerified(char** character, char** dummy, int* range)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) WalkToDummyVerified) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyVerified;
		}
		return 0;
	}
	if (*dummy == 0 || *character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"WalkToDummyVerified(): invalid character or dummy"
		);
		return 0;
	}
	if (DummyBlocked(dummy, range)) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"WalkToDummyVerified(): dummy blocked"
		);
		return 0;
	}
	ch_WalkToDummy(*character, *dummy);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) WalkToDummyVerified;
	}
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040bbf0 */
/* ADDRESS: GOLDDE 0x0040bec0 */
int PlayCharacterAni(char** character, char** name, int* param)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) PlayCharacterAni) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) PlayCharacterAni;
		}
		return 0;
	}
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"PlayCharacterAni(): invalid character or dummy"
		);
		return 1;
	}
	ch_PlayAnimation(*character, *name, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) PlayCharacterAni;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040bc90 */
/* ADDRESS: GOLDDE 0x0040bf60 */
void ecmd_playsound(char* cmd)
{
	char* e;
	SOUND_VOICE* r;

	e = *(char**) (cmd + 0x14);
	r = sb_GetHandle(0, (int) (cmd + 0x130));
	if (r != 0) {
		if (d3_CurrentFloor != 0) {
			d3snd_PlayOnce((char*) r, *(void**) (e + 0x34), 0x7f, 3000.0f);
		}
		else {
			d3snd_PlayOnce((char*) r, *(void**) (e + 0x34), 0x7f, 1000.0f);
		}
	}
}

/* PlayCharacterAniSound(): queues a character animation task with a sound;
 * the calling script waits for it when it blocks. */
/* ADDRESS: GOLD 0x0040bfc0 */
/* ADDRESS: GOLDTL 0x0040cee0 */
/* ADDRESS: GOLDDETL 0x0040bcf0 */
/* ADDRESS: GOLDDE 0x0040bfc0 */
int PlayCharacterAniSound(char** ch, char** ani, int* kind, unsigned char* level, char** sound)
{
	char* task;

	if (evt_WaitingScriptTask != 0 &&
		*(int (**)())(evt_WaitingScriptTask + 0x44) == (int (*)()) PlayCharacterAniSound) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) PlayCharacterAniSound;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"PlayCharacterAniSound(): invalid character"
		);
		return 1;
	}
	task = ch_ActionCallback(*ch, (void (*)()) ecmd_playsound, *level, 0x2e, *kind);
	if (task != 0) {
		strcpy(task + 0xf0, *ani);
		strcpy(task + 0x130, *sound);
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) PlayCharacterAniSound;
	}
	return 0;
}

/* Task callback for PlayCharacterAniScript(): loads the script named in the
 * task, runs it, and passes the task parameter to it. */
/* ADDRESS: GOLDTL 0x0040cfb0 */
/* ADDRESS: GOLDDETL 0x0040bdc0 */
/* ADDRESS: GOLDDE 0x0040c090 */
void ecmd_runscript(char* task)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_OpenScript(task + 0x90);
	if (script != 0) {
		evt_RunScript((char*) script);
		script->context = *(int*) (task + 0x17c);
	}
}

/* PlayCharacterAniScript(): queues a character animation task that runs a
 * script; the calling script waits for it when it blocks. */
/* ADDRESS: GOLD 0x0040c0d0 */
/* ADDRESS: GOLDTL 0x0040cff0 */
/* ADDRESS: GOLDDETL 0x0040be00 */
/* ADDRESS: GOLDDE 0x0040c0d0 */
int PlayCharacterAniScript(char** ch, char** script, int* kind, unsigned char* level, char** func)
{
	char* task;

	if (evt_WaitingScriptTask != 0 &&
		*(int (**)())(evt_WaitingScriptTask + 0x44) == (int (*)()) PlayCharacterAniScript) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) PlayCharacterAniScript;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"PlayCharacterAniScript(): invalid character"
		);
		return 1;
	}
	task = ch_ActionCallback(*ch, ecmd_runscript, *level, 0x2e, *kind);
	if (task != 0) {
		if (strlen(*script) >= 0x5f) {
			evt_ScriptError(
				evt_CurrentScript,
				*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
				"PlayCharacterAniScript(): script name too long"
			);
			return 1;
		}
		strncpy(task + 0xf0, *script, 0x3f);
		strncpy(task + 0x90, *func, 0x5f);
		((CH_ACTION_RECORD*) task)->f_17c.s32 = evt_ActiveContextId;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) PlayCharacterAniScript;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040bf00 */
/* ADDRESS: GOLDDE 0x0040c1d0 */
void ecmd_runscript_int(char* task)
{
	char* script;

	script = (char*) evt_OpenScript(task + 0x90);
	if (script != 0) {
		evt_RunScriptWithCommandline(script, 1, *(int*) (task + 0x180));
		*(int*) (script + 0x104) = *(int*) (task + 0x17c);
	}
}

/* PlayCharacterAniScriptInt(): like PlayCharacterAniScript() with an
 * integer parameter handed to the script. */
/* ADDRESS: GOLD 0x0040c210 */
/* ADDRESS: GOLDTL 0x0040d130 */
/* ADDRESS: GOLDDETL 0x0040bf40 */
/* ADDRESS: GOLDDE 0x0040c210 */
int PlayCharacterAniScriptInt(char** ch, char** script, int* kind, unsigned char* level, char** func, int* param)
{
	char* task;

	if (evt_WaitingScriptTask != 0 &&
		*(int (**)())(evt_WaitingScriptTask + 0x44) == (int (*)()) PlayCharacterAniScriptInt) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) PlayCharacterAniScriptInt;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"PlayCharacterAniScriptInt(): invalid character"
		);
		return 1;
	}
	task = ch_ActionCallback(*ch, ecmd_runscript_int, *level, 0x2e, *kind);
	if (task != 0) {
		if (strlen(*script) >= 0x5f) {
			err_Inform("PlayCharacterAniScript(): script name too long");
			return 1;
		}
		strncpy(task + 0xf0, *script, 0x3f);
		strncpy(task + 0x90, *func, 0x5f);
		((CH_ACTION_RECORD*) task)->f_17c.s32 = evt_ActiveContextId;
		((CH_ACTION_RECORD*) task)->f_180.s32 = *param;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) PlayCharacterAniScriptInt;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c060 */
/* ADDRESS: GOLDDE 0x0040c330 */
int GetCharacterHandle(int* character_name)
{
	char error_message[0x80];
	int character_handle;

	character_handle = ch_FindCharacter(*character_name);
	if (character_handle == 0) {
		sprintf(error_message, "GetCharacterHandle(): character '%s' not found", *character_name);
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			error_message
		);
	}
	return character_handle;
}

/* ADDRESS: GOLDDETL 0x0040c0c0 */
/* ADDRESS: GOLD 0x0040c390 */
/* ADDRESS: GOLDDE 0x0040c390 */
int TakeObject(char** character, char** name, int* param, char** src)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) TakeObject) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) TakeObject;
		}
		return 0;
	}
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"TakeObject(): Invalid character"
		);
		return 1;
	}
	if (*src == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"TakeObject(): Invalid dummy"
		);
		return 1;
	}
	ch_TakeObject(*character, *name, *src, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) TakeObject;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c170 */
/* ADDRESS: GOLD 0x0040c440 */
/* ADDRESS: GOLDDE 0x0040c440 */
int TakeObjectLeft(char** character, char** name, int* param, char** src)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) TakeObjectLeft) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) TakeObjectLeft;
		}
		return 0;
	}
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"TakeObjectLeft(): Invalid character"
		);
		return 1;
	}
	if (*src == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"TakeObjectLeft(): Invalid dummy"
		);
		return 1;
	}
	ch_TakeObjectLeft(*character, *name, *src, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) TakeObjectLeft;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c220 */
/* ADDRESS: GOLDDE 0x0040c4f0 */
int TakeObjectScript(char** ch, char** ani, int* kind, char** dummy, unsigned char* level, char** func)
{
	char* task;

	if (evt_WaitingScriptTask != 0 && *(int (**)())(evt_WaitingScriptTask + 0x44) == (int (*)()) TakeObjectScript) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) TakeObjectScript;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"TakeObjectScript(): Invalid character"
		);
		return 1;
	}
	if (*dummy == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"TakeObjectScript(): Invalid dummy"
		);
		return 1;
	}
	task = ch_ActionCallback(*ch, ecmd_runscript, *level, 0x31, *kind);
	if (task != 0) {
		strcpy(task + 0xf0, *ani);
		if (*dummy != 0 && *(D3_OBJECT_DRAW_DATA**) (*dummy + 0x1ec) != 0 &&
			(*(D3_OBJECT_DRAW_DATA**) (*dummy + 0x1ec))->teile[0].name != 0) {
			strcpy(task + 0x130, (*(D3_OBJECT_DRAW_DATA**) (*dummy + 0x1ec))->teile[0].name);
		}
		strcpy(task + 0x90, *func);
		((CH_ACTION_RECORD*) task)->f_17c.s32 = evt_ActiveContextId;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (**)())(evt_CurrentScript + 0xc60) = (int (*)()) TakeObjectScript;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c360 */
/* ADDRESS: GOLDDE 0x0040c630 */
int GiveObject(int* character, int* model_name)
{
	if (*character == 0) {
		return 0;
	}
	ch_AttachObject((char*) *character, 2, (char*) *model_name);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040c390 */
/* ADDRESS: GOLD 0x0040c660 */
/* ADDRESS: GOLDDE 0x0040c660 */
int DropObject(char** character, char** name, int* param, char** scene_object_name)
{
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"DropObject(): Invalid character"
		);
		return 1;
	}
	if (*scene_object_name != 0 && !d3_FindObject(0, 0x40, *scene_object_name, 0)) {
		return 1;
	}
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) DropObject) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObject;
		}
		return 0;
	}
	ch_DropObject(*character, *name, *scene_object_name, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObject;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c450 */
/* ADDRESS: GOLD 0x0040c720 */
/* ADDRESS: GOLDDE 0x0040c720 */
int DropObjectLeft(char** character, char** name, int* param, char** scene_object_name)
{
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"DropObjectLeft(): Invalid character"
		);
		return 1;
	}
	if (*scene_object_name != 0 && !d3_FindObject(0, 0x40, *scene_object_name, 0)) {
		return 1;
	}
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) DropObjectLeft) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObjectLeft;
		}
		return 0;
	}
	ch_DropObjectLeft(*character, *name, *scene_object_name, *param);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) DropObjectLeft;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c510 */
/* ADDRESS: GOLD 0x0040c7e0 */
/* ADDRESS: GOLDDE 0x0040c7e0 */
int SitDown(char** character, char** animation_name)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) SitDown) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDown;
		}
		return 0;
	}
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"SitDown(): Invalid character"
		);
		return 1;
	}
	ch_SitDown(*character, *animation_name);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDown;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c5a0 */
/* ADDRESS: GOLDDE 0x0040c870 */
int SitDownAtOnce(char** character, char** animation_name)
{
	char* action;

	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) SitDownAtOnce) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDownAtOnce;
		}
		return 0;
	}
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"SitDown(): Invalid character"
		);
		return 1;
	}
	action = ch_SitDown(*character, *animation_name);
	if (action != 0) {
		*(int*) (action + 0x18c) |= 1;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) SitDownAtOnce;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c640 */
/* ADDRESS: GOLD 0x0040c910 */
/* ADDRESS: GOLDDE 0x0040c910 */
int GetUp(char** character, int* animation_name)
{
	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) GetUp) {
		if (*(int*) (*character + 0x128) != 0) {
			*(void**) (evt_CurrentScript + 0xc60) = (void*) GetUp;
		}
		return 0;
	}
	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"GetUp(): Invalid character"
		);
		return 1;
	}
	ch_GetUp(*character, (char*) *animation_name);
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(void**) (evt_CurrentScript + 0xc60) = (void*) GetUp;
	}
	return 0;
}

/* SetCharacterCamera(): puts the camera into one of the character views. */
/* ADDRESS: GOLD 0x0040c9a0 */
/* ADDRESS: GOLDTL 0x0040d8c0 */
/* ADDRESS: GOLDDETL 0x0040c6d0 */
/* ADDRESS: GOLDDE 0x0040c9a0 */
int SetCharacterCamera(char** ch, char** view)
{
	if (*ch == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"SetCharacterCamera(): Invalid character"
		);
		return 1;
	}
	if (strcmp("CLOSEUP", *view) == 0) {
		ch_SetCamera(*ch, 0);
	}
	else if (strcmp("LEFT_SHOULDER", *view) == 0) {
		ch_SetCamera(*ch, 1);
	}
	else if (strcmp("RIGHT_SHOULDER", *view) == 0) {
		ch_SetCamera(*ch, 2);
	}
	else if (strcmp("EGO", *view) == 0) {
		ch_SetCamera(*ch, 3);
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
		evt_ScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"MoveCharacterCamera(): Invalid character"
		);
		return 1;
	}
	if (strcmp("CLOSEUP", *view) == 0) {
		ch_MoveCamera(*character, 0, *mode);
	}
	else if (strcmp("LEFT_SHOULDER", *view) == 0) {
		ch_MoveCamera(*character, 1, *mode);
	}
	else if (strcmp("RIGHT_SHOULDER", *view) == 0) {
		ch_MoveCamera(*character, 2, *mode);
	}
	else if (strcmp("EGO", *view) == 0) {
		ch_MoveCamera(*character, 3, *mode);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c870 */
/* ADDRESS: GOLDDE 0x0040cb40 */
int PreloadAnimation(void** objectRef, int* motion_name_1, int* motion_name_2, int* motion_name_3, int* motion_name_4)
{
	void* object;

	object = *objectRef;
	if (object == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"PreloadAnimation(): Invalid character"
		);
		return 1;
	}
	ch_AniPreload(object, 4, *motion_name_1, *motion_name_2, *motion_name_3, *motion_name_4);
	return 0;
}

/* One unused object argument is inferred from the native script registration. */
/* ADDRESS: GOLDTL 0x0040dac0 */
int PreloadSitMesh(char** character)
{
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c8d0 */
/* ADDRESS: GOLDDE 0x0040cba0 */
int CharacterIdle(int** charakter_argument)
{
	void* g;

	if (*charakter_argument == 0) {
		g = *(void**) ((char*) &evt_CurrentScript);
		evt_ScriptError(g, *(int*) ((char*) g + 0x118), "CharacterIdle(): Invalid character");
		return 0;
	}
	return *(*charakter_argument + 0x128 / 4) == 0;
}

/* ADDRESS: GOLDDETL 0x0040c910 */
/* ADDRESS: GOLDDE 0x0040cbe0 */
int StopCharacter(void* actorRef)
{
	void* actor;

	actor = *(void**) actorRef;
	if (actor == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"StopCharacter(): Invalid character"
		);
	}
	else {
		ch_Abort(actor);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c950 */
/* ADDRESS: GOLDDE 0x0040cc20 */
int KillCharacterAnimations(char** target)
{
	char* p;
	char* q;
	char* e;

	p = *target;
	if (p == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"DeleteCharacterAnimations(): Invalid character"
		);
	}
	else {
		q = *(char**) (p + 0x128);
		if (q != 0) {
			q[0x190] = 1;
			while ((e = *(char**) (q + 0x28)) != 0) {
				ch_DeleteAction(e);
			}
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040c9b0 */
/* ADDRESS: GOLDDE 0x0040cc80 */
char* DummyBlocked(char** dummy, int* range)
{
	float dummy_position[4];
	char* blocking_character;
	char* character;
	char* action;
	int slot_index;

	blocking_character = 0;
	if (*dummy == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"DummyBlocked(): invalid dummy"
		);
		return 0;
	}
	slot_index = 0;
	d3r_World(*dummy, *dummy + 0x4c, dummy_position);
	for (; slot_index < 0x300; slot_index++) {
		character = ((char**) ch_Storage.ch_CharacterStock)[slot_index];
		if (character != 0 && *(char**) (character + 0x88) == ((char*) d3_ActiveScene) &&
			*(int*) (character + 0x2c) == evt_ActiveContextId) {
			if (vCmp((float*) (*(char**) (character + 0x34) + 0x4c), dummy_position, *range)) {
				blocking_character = ((char**) ch_Storage.ch_CharacterStock)[slot_index];
				break;
			}
			action = *(char**) (((char**) ch_Storage.ch_CharacterStock)[slot_index] + 0x128);
			if (action != 0 && action[9] == 0x2d && vCmp((float*) (action + 0x134), dummy_position, *range)) {
				blocking_character = ((char**) ch_Storage.ch_CharacterStock)[slot_index];
				break;
			}
		}
	}
	return blocking_character;
}

/* CharacterCount: count nodes with [n+0x88]==[0x67a370]. */
/* ADDRESS: GOLD 0x0040cd70 */
/* ADDRESS: GOLDTL 0x0040dca0 */
/* ADDRESS: GOLDDETL 0x0040caa0 */
/* ADDRESS: GOLDDE 0x0040cd70 */
int CharacterCount(void)
{
	int i;
	int n;
	int find;
	find = d3_ActiveScene;
	n = 0;
	for (i = (int) ch_Storage.ch_CharacterStock; i < (int) ch_Storage.ch_CharacterStock + 0xc00; i += 4) {
		int p;
		p = *(int*) i;
		if (p != 0 && *(int*) (p + 0x88) == find) {
			n++;
		}
	}
	return n;
}

/* ADDRESS: GOLDDETL 0x0040cad0 */
/* ADDRESS: GOLDDE 0x0040cda0 */
int LookAtCharacter(char** character, char** target_character)
{
	float yaw_radians;
	float turn_angles[3];
	float wrapped_rotation[3];
	float wrapped_turn[3];
	char* actor;

	if (*character == 0 || *target_character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"LookAtCharacter(): invalid dest- or targetcharacter"
		);
		return 1;
	}
	yaw_radians =
		d3_GetYRotationAngle(*(char**) (*character + 0x34), (float*) (*(char**) (*target_character + 0x34) + 0x4c));
	turn_angles[0] = 0.0f;
	turn_angles[1] = yaw_radians;
	turn_angles[2] = 0.0f;
	vAngleSimplify(turn_angles, (float*) (*(char**) (*character + 0x34) + 0x84), wrapped_turn, wrapped_rotation);
	actor = *character;
	turn_angles[0] += *(float*) (*(char**) (actor + 0x34) + 0x84);
	turn_angles[1] += *(float*) (*(char**) (actor + 0x34) + 0x88);
	turn_angles[2] += *(float*) (*(char**) (actor + 0x34) + 0x8c);
	ch_Action(actor, 7, (int) (yaw_radians * 57.2957763671875f), 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040cbc0 */
/* ADDRESS: GOLDDE 0x0040ce90 */
int LookAtObject(char** character, char** target_object)
{
	float target_position[4];
	float yaw_degrees;

	if (*character == 0 || *target_object == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"LookAtObject(): invalid dest- or targetobject"
		);
		return 1;
	}
	d3r_World(*target_object, *target_object + 0x4c, target_position);
	yaw_degrees = d3_GetYRotationAngle(*(char**) (*character + 0x34), target_position) * 57.295776f;
	ch_Action(*character, 7, (int) yaw_degrees, 0);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040cc40 */
/* ADDRESS: GOLDDE 0x0040cf10 */
int SetCharacterToDummy(char** character, char** dummy)
{
	float rotation[3];
	float dummy_direction[3];
	float position[4];

	if (*character == 0 || *dummy == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"SetCharacterToDummy(): invalid character or dummy"
		);
		return 1;
	}
	d3r_World(*dummy, *dummy + 0x4c, position);
	ch_SetPosition(*character, position, 1);
	rotation[0] = 0.0f;
	rotation[1] = 0.0f;
	rotation[2] = 0.0f;
	d3r_WorldNormal(*dummy, d3_UnitAxisVectors, dummy_direction);
	rotation[1] = vGetYAngleBetweenOneWay(d3_UnitAxisVectors, dummy_direction);
	d3_SetObjectAngle(*(char**) (*character + 0x34), rotation);
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040cd00 */
/* ADDRESS: GOLD 0x0040cfd0 */
/* ADDRESS: GOLDDE 0x0040cfd0 */
int CharacterSitting(char** object)
{
	unsigned char* p;
	int flags;

	p = (unsigned char*) *object;
	if (p == 0) {
		evt_ScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"CharacterSitting(): invalid character"
		);
		return 0;
	}
	flags = p[0x8c];
	if (flags & 0x10) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040cd40 */
/* ADDRESS: GOLD 0x0040d010 */
/* ADDRESS: GOLDDE 0x0040d010 */
int GetCharacterSubObjectHandle(char** character, int* selector)
{
	char* p;

	p = *character;
	if (p == 0) {
		evt_ScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"GetCharacterSubObjectHandle(): invalid character"
		);
		return 0;
	}
	return (int) d3_FindObject((char*) *(int*) (p + 0x34), 0x140, 0, (char*) *selector);
}

/* ADDRESS: GOLDDETL 0x0040cd90 */
/* ADDRESS: GOLDDE 0x0040d060 */
int SetCharacterStepSample(char** sample_name)
{
	strcpy(ch_cur_stepsample, *sample_name);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040cdb0 */
/* ADDRESS: GOLDDE 0x0040d080 */
int SetLowPoly(char** target, int* on)
{
	void* script;

	if (*target == 0) {
		script = *(void**) ((char*) &evt_CurrentScript);
		evt_ScriptError(script, *(int*) ((char*) script + 0x118), "SetLowPoly(): invalid character or dummy");
		return 1;
	}
	if (*on != 0) {
		*(short*) (*target + 0x8c) |= 0x200;
	}
	else {
		*(short*) (*target + 0x8c) &= ~0x200;
	}
	return 1;
}

/* `slot` is left unset for an unknown name; the reference reads it from the
 * homed parameter slot. */
/* ADDRESS: GOLDDETL 0x0040ce00 */
/* ADDRESS: GOLDDE 0x0040d0d0 */
int AttachObject(char** character, const char* name, int* model_name)
{
	int slot;

	if (*character == 0) {
		return 0;
	}
	if (strcmp(name, "d3_LeftHand") == 0) {
		slot = 1;
	}
	else if (strcmp(name, "d3_RightHand") == 0) {
		slot = 2;
	}
	else if (strcmp(name, "d3_Head") == 0) {
		slot = 3;
	}
	ch_AttachObject(*character, slot, (char*) *model_name);
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040ce80 */
/* ADDRESS: GOLDDE 0x0040d150 */
int SetCharacterTransperancy(char** character, unsigned char* transparency)
{
	Bytes4 color;
	int scene_object;

	if (*character == 0) {
		evt_ScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) evt_CurrentScript)->skript_text_zeiger.s32,
			"PlayCharacterAni(): invalid character or dummy"
		);
		return 1;
	}
	scene_object = *(int*) (*character + 0x34);
	memset(&color, 0, sizeof(color));
	color.c &= 0xfe;
	color.a = *transparency;
	d3_ChangeObjectTransparency(scene_object, *(int*) (scene_object + 0x1cc), color);
	if (*(int*) (*character + 0x124) != 0) {
		scene_object = **(int**) (*character + 0x124);
		d3_ChangeObjectTransparency(scene_object, *(int*) (scene_object + 0x1cc), color);
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040cf10 */
/* ADDRESS: GOLD 0x0040d1e0 */
/* ADDRESS: GOLDDE 0x0040d1e0 */
int CharacterSitsDown(char** object)
{
	unsigned char* p;
	int flags;

	p = (unsigned char*) *object;
	if (p == 0) {
		evt_ScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"CharacterSitsDown(): invalid character"
		);
		return 0;
	}
	flags = p[0x8c];
	if (flags & 0x10) {
		return 1;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x0040cf50 */
/* ADDRESS: GOLD 0x0040d220 */
/* ADDRESS: GOLDDE 0x0040d220 */
int FindInCharacterName(char** character, int* needle)
{
	char* p;

	p = *character;
	if (p == 0) {
		evt_ScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"FindInCharacterName(): invalid character"
		);
		return 0;
	}
	return strstr(p + 8, (char*) *needle) != 0;
}

/* Inferred name and source placement; native recipes are identical in both clients. */
/* ADDRESS: GOLD 0x0040d270 */
/* ADDRESS: GOLDTL 0x0040e1a0 */
/* ADDRESS: GOLDDETL 0x0040cfa0 */
/* ADDRESS: GOLDDE 0x0040d270 */
void ecmd_ch_Open(void)
{
	evt_ImportCommand("CreateCharacter", (void*) CreateCharacter, 1, 4, 6, 7, 7, 7);
	evt_ImportCommand("CreateCharacterAtDummy", (void*) CreateCharacterAtDummy, 1, 3, 6, 1, 6);
	evt_ImportCommand("KillCharacter", (void*) KillCharacter, 5, 1, 1);
	evt_ImportCommand("WalkToDummy", (void*) WalkToDummy, 5, 2, 1, 1);
	evt_ImportCommand("WalkToDummyRotate", (void*) WalkToDummyRotate, 5, 2, 1, 1);
	evt_ImportCommand("WalkToDummyVerified", (void*) WalkToDummyVerified, 5, 3, 1, 1, 1);
	evt_ImportCommand("WalkToDummyRotateVerified", (void*) WalkToDummyRotateVerified, 5, 3, 1, 1, 1);
	evt_ImportCommand("PlayAnimation", (void*) PlayCharacterAni, 5, 3, 1, 6, 1);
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
