#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/Msx/client_sound.h"

#include <string.h>
char* ch_CreateQueuedAction(char*, void (*)(), unsigned char, int, ...);
EVT_SCRIPT_RECORD* evt_LoadGfxScript(const char* name);

void ch_RunAnimationScript();

#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
#define VA_40D130 ((int) PlayCharacterAniScriptInt)
#else
#define VA_40D130 ((int) PlayCharacterAniScriptInt)
#endif

#ifdef REBREW_GOLD
#define VA_40CFB0 ((int) ch_RunAnimationScript)
#define VA_40CFF0 ((int) PlayCharacterAniScript)
#else
#define VA_40CFB0 ((int) ch_RunAnimationScript)
#define VA_40CFF0 ((int) PlayCharacterAniScript)
#endif

#ifdef REBREW_GOLD
#define VA_40CEE0 ((int) PlayCharacterAniSound)
#else
#define VA_40CEE0 ((int) PlayCharacterAniSound)
#endif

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
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"PlayCharacterAniSound(): invalid character"
		);
		return 1;
	}
	task = ch_CreateQueuedAction(*ch, (void (*)()) PlayEntitySound, *level, 0x2e, *kind);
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
void ch_RunAnimationScript(char* task)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(task + 0x90);
	if (script != 0) {
		evt_RunScript((char*) script);
		script->f_104 = *(int*) (task + 0x17c);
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
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"PlayCharacterAniScript(): invalid character"
		);
		return 1;
	}
	task = ch_CreateQueuedAction(*ch, ch_RunAnimationScript, *level, 0x2e, *kind);
	if (task != 0) {
		if (strlen(*script) >= 0x5f) {
			evt_LogScriptError(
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
		evt_LogScriptError(
			evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			"PlayCharacterAniScriptInt(): invalid character"
		);
		return 1;
	}
	task = ch_CreateQueuedAction(*ch, ch_RunQueuedAniScript, *level, 0x2e, *kind);
	if (task != 0) {
		if (strlen(*script) >= 0x5f) {
			ReportClientMessage("PlayCharacterAniScript(): script name too long");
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
