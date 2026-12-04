#include "Develop/DieGildeAddOn/game/ch_script.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/ch_action_record.h"
extern char* evt_WaitingScriptTask;
extern char* evt_CurrentScript;

#include "Develop/Units/Msx/client_sound.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
char* __cdecl ch_CreateQueuedAction(char*, void (__cdecl*)(), unsigned char, int, ...);
void __cdecl evt_LogScriptError(char*, int, const char*);
EVT_SCRIPT_RECORD* __cdecl evt_LoadGfxScript(const char* name);

extern int evt_ActiveContextId;

void __cdecl ch_RunAnimationScript();
char* __cdecl ch_CreateQueuedAction(char*, void (__cdecl*)(), unsigned char, int, ...);
void __cdecl evt_LogScriptError(char*, int, const char*);

char* __cdecl ch_CreateQueuedAction(char*, void (__cdecl*)(), unsigned char, int, ...);
void __cdecl evt_LogScriptError(char*, int, const char*);
#include "Develop/Units/Error/error_message.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"

#ifdef REBREW_GOLD
#define VA_40D130 0x40c210
#else
#define VA_40D130 0x40d130
#endif


#ifdef REBREW_GOLD
#define VA_40CFB0 0x40c090
#define VA_40CFF0 0x40c0d0
#else
#define VA_40CFB0 0x40cfb0
#define VA_40CFF0 0x40cff0
#endif


#ifdef REBREW_GOLD
#define VA_40CEE0 0x40bfc0
#else
#define VA_40CEE0 0x40cee0
#endif


/* PlayCharacterAniSound(): queues a character animation task with a sound;
 * the calling script waits for it when it blocks. */
/* ADDRESS: GOLD 0x0040bfc0 */
/* ADDRESS: GOLDTL 0x0040cee0 */
/* ADDRESS: GOLDDE 0x0040bcf0 */
int __cdecl PlayCharacterAniSound(char** ch, char** ani, int* kind, unsigned char* level, char** sound)
{
	char* task;

	if (evt_WaitingScriptTask != 0 && *(int (__cdecl**)()) (evt_WaitingScriptTask + 0x44) == (int (__cdecl*)()) PlayCharacterAniSound) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (__cdecl**)()) (evt_CurrentScript + 0xc60) = (int (__cdecl*)()) PlayCharacterAniSound;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "PlayCharacterAniSound(): invalid character");
		return 1;
	}
	task = ch_CreateQueuedAction(*ch, (void (__cdecl*)())PlayEntitySound, *level, 0x2e, *kind);
	if (task != 0) {
		strcpy(task + 0xf0, *ani);
		strcpy(task + 0x130, *sound);
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (__cdecl**)()) (evt_CurrentScript + 0xc60) = (int (__cdecl*)()) PlayCharacterAniSound;
	}
	return 0;
}

/* Task callback for PlayCharacterAniScript(): loads the script named in the
 * task, runs it, and passes the task parameter to it. */
/* ADDRESS: GOLDTL 0x0040cfb0 */
/* ADDRESS: GOLDDE 0x0040bdc0 */
void __cdecl ch_RunAnimationScript(char* task)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(task + 0x90);
	if (script != 0) {
		evt_RunScript((char *) script);
		script->f_104 = *(int*) (task + 0x17c);
	}
}

/* PlayCharacterAniScript(): queues a character animation task that runs a
 * script; the calling script waits for it when it blocks. */
/* ADDRESS: GOLD 0x0040c0d0 */
/* ADDRESS: GOLDTL 0x0040cff0 */
/* ADDRESS: GOLDDE 0x0040be00 */
int __cdecl PlayCharacterAniScript(char** ch, char** script, int* kind, unsigned char* level, char** func)
{
	char* task;

	if (evt_WaitingScriptTask != 0 && *(int (__cdecl**)()) (evt_WaitingScriptTask + 0x44) == (int (__cdecl*)()) PlayCharacterAniScript) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (__cdecl**)()) (evt_CurrentScript + 0xc60) = (int (__cdecl*)()) PlayCharacterAniScript;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "PlayCharacterAniScript(): invalid character");
		return 1;
	}
	task = ch_CreateQueuedAction(*ch, ch_RunAnimationScript, *level, 0x2e, *kind);
	if (task != 0) {
		if (strlen(*script) >= 0x5f) {
			evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "PlayCharacterAniScript(): script name too long");
			return 1;
		}
		strncpy(task + 0xf0, *script, 0x3f);
		strncpy(task + 0x90, *func, 0x5f);
		((CH_ACTION_RECORD*) task)->f_17c.s32 = evt_ActiveContextId;
	}
	if (*(int*) (evt_CurrentScript + 0xc84) == 1) {
		*(int (__cdecl**)()) (evt_CurrentScript + 0xc60) = (int (__cdecl*)()) PlayCharacterAniScript;
	}
	return 0;
}

/* PlayCharacterAniScriptInt(): like PlayCharacterAniScript() with an
 * integer parameter handed to the script. */
/* ADDRESS: GOLD 0x0040c210 */
/* ADDRESS: GOLDTL 0x0040d130 */
/* ADDRESS: GOLDDE 0x0040bf40 */
int __cdecl PlayCharacterAniScriptInt(char** ch, char** script, int* kind, unsigned char* level, char** func, int* param)
{
	char* task;

	if (evt_WaitingScriptTask != 0 && *(int (__cdecl**)()) (evt_WaitingScriptTask + 0x44) == (int (__cdecl*)()) PlayCharacterAniScriptInt) {
		if (*(int*) (*ch + 0x128) != 0) {
			*(int (__cdecl**)()) (evt_CurrentScript + 0xc60) = (int (__cdecl*)()) PlayCharacterAniScriptInt;
		}
		return 0;
	}
	if (*ch == 0) {
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), "PlayCharacterAniScriptInt(): invalid character");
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
		*(int (__cdecl**)()) (evt_CurrentScript + 0xc60) = (int (__cdecl*)()) PlayCharacterAniScriptInt;
	}
	return 0;
}
