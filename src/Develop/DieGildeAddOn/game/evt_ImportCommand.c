/* clang-format off */
#include <stdarg.h>
#include <string.h>
/* clang-format on */

/* SIZE 0x4c */
struct cmd_429ed0 {
	char name[0x20];
	int nargs;
	int types[8];
	void* fn;
	int flags;
};

extern void* evt_CommandEntryTable;

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
int evt_FindCommand(const char*);

/* evt_ImportCommand: registers a script command with its argument types. */
/* ADDRESS: GOLDTL 0x00429ed0 */
/* ADDRESS: GOLDDETL 0x004248a0 */
/* ADDRESS: GOLDDE 0x0042b5b0 */
int evt_ImportCommand(const char* name, void* fn, int flags, int nargs, ...)
{
	int i;
	int k;
	va_list ap;

	i = 0;
	if (strlen(name) > 0x1f) {
		ReportClientMessage("evt_ImportCommand: Commandnamelength is invalid...");
		return 0;
	}
	if (evt_FindCommand(name)) {
		ReportClientMessage("evt_ImportCommand: Commandname already exists...");
		return 0;
	}
	for (; i < 0x100; i++) {
		if (((struct cmd_429ed0*) evt_CommandEntryTable)[i].fn == 0) {
			break;
		}
	}
	if (i >= 0x100) {
		ReportClientMessage("evt_ImportCommand: Too many commands!");
		return 0;
	}
	((struct cmd_429ed0*) evt_CommandEntryTable)[i].fn = fn;
	((struct cmd_429ed0*) evt_CommandEntryTable)[i].nargs = nargs;
	((struct cmd_429ed0*) evt_CommandEntryTable)[i].flags = flags;
	va_start(ap, nargs);
	for (k = 0; k < nargs; k++) {
		((struct cmd_429ed0*) evt_CommandEntryTable)[i].types[k] = va_arg(ap, int);
	}
	va_end(ap);
	strcpy(((struct cmd_429ed0*) evt_CommandEntryTable)[i].name, name);
	return 1;
}
