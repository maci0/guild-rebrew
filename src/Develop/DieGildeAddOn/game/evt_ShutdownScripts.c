/* SIZE 0xc98 */
typedef struct {
	char used;
	char pad1[0xc97];
} Ctx;

/* SIZE 0x4c */
typedef struct {
	char name[0x4c];
} Var;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */
extern void* evt_CommandEntryTable;
extern void* evt_CommandLineArgs;
extern void* evt_ConsoleBuffer;
extern void* evt_ScriptErrorLog;

/* ADDRESS: GOLDDETL 0x00424220 */
void evt_ShutdownScripts(void)
{
	int i;

	for (i = 0; i < 0x80; i++) {
		if ((*(Ctx**) &evt_ScriptSlots)[i].used != 0) {
			evt_FreeScript((char*) &(*(Ctx**) &evt_ScriptSlots)[i]);
		}
	}
	for (i = 0; i < 0x100; i++) {
		(*(Var**) &evt_CommandEntryTable)[i].name[0] = 0;
	}
	if (evt_GlobalVariables != 0) {
		m_FreeTracked(evt_GlobalVariables);
		evt_GlobalVariables = 0;
	}
	if ((*(Var**) &evt_CommandEntryTable) != 0) {
		m_FreeTracked((*(Var**) &evt_CommandEntryTable));
		(*(Var**) &evt_CommandEntryTable) = 0;
	}
	if (evt_CommandLineArgs != 0) {
		m_FreeTracked(evt_CommandLineArgs);
		evt_CommandLineArgs = 0;
	}
	if (evt_ConsoleBuffer != 0) {
		m_FreeTracked(evt_ConsoleBuffer);
		evt_ConsoleBuffer = 0;
	}
	if (evt_ScriptErrorLog != 0) {
		m_FreeTracked(evt_ScriptErrorLog);
		evt_ScriptErrorLog = 0;
	}
	if ((*(Ctx**) &evt_ScriptSlots) != 0) {
		m_FreeTracked((*(Ctx**) &evt_ScriptSlots));
		(*(Ctx**) &evt_ScriptSlots) = 0;
	}
}
