extern char evt_CurrentScript[];

/*
 * Ghidra decompilation reference:
 * /+ [rebrew] FUNCTION: RELOC
 *    Origin: GAME
 *    Size: 72B
 *    CFlags:
 *    Symbol: _CmdKillPlayer
 *    Files: DieGildeAddOn/command/command.c * / *
 * int __cdecl cm_ExKillSpieler(int param_1)
 *
 * {
 *   ushort *puVar1;
 *
 *   puVar1 = (ushort *)gm_LookupEntityRecordById(*(int *)(param_1 + 0x10));
 *   if (puVar1 != (ushort *)0x0) {
 *     gm_KillSpieler((uint)*puVar1,*(int *)(param_1 + 0x14));
 *     return 0;
 *   }
 *   LogMessageInternal(s_D__Develop_DieGildeAddOn_command_1002c748,0x397d,
 *                      s_cm_ExKillSpieler___Could_not_fin,1);
 *   return 0;
 * }
 */

#include "../command_internal.h"
#include "../../../Units/Error/error.h"

#include "Develop/Units/m_alloc/m_alloc_checks.h"
int __cdecl d3_FreeMeshObject(int);
int __cdecl evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDE 0x0040ead0 */
int __cdecl cm_ExKillSpieler(int cmd)
{
	void* e;
	e = m_is_tracked(*(int*) cmd);
	if (e != 0) {
		d3_FreeMeshObject(*(int*) cmd);
	} else {
		evt_LogScriptError(*(void**) &evt_CurrentScript, *(int*) ((char*) *(void**) &evt_CurrentScript + 0x118), "ecmd_KillParticle: invalid handle...");
	}
	return 0;
}
