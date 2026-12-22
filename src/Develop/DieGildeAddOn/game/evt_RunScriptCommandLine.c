/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
extern int crt_CtypeTablePtr;
extern int crt_MbCurMax;
/* clang-format on */

void evt_CallScriptFunction(char* o, int n, ...);
int _isctype(int c, int mask);
int atoi(char* s);

/* Native Gold delimiter and CRT character tables. */

/* Splits a script call line on spaces and runs the script with up to seven
 * arguments; numeric tokens are converted, other tokens pass as text. */
/* Inferred name: tokenizes a script command line and dispatches arguments. */
/* ADDRESS: GOLDDE 0x00429c40 */
void evt_RunScriptCommandLine(char* o, char* line)
{
	char delim[2];
	unsigned int values[16];
	char buf[256];
	char tokens[0x400];
	char* p;
	char* q;
	char* d;
	char* s;
	char c;
	int count;
	int i;
	int num;

	*(unsigned short*) delim = *(const unsigned short*) " ";
	count = 0;
	strcpy(buf, line);
	p = strtok(buf, delim);
	if (p != 0) {
		q = tokens;
		do {
			d = q;
			count++;
			s = p;
			q += 0x40;
			do {
				c = *s++;
				*d++ = c;
			} while (c != 0);
			p = strtok(0, delim);
		} while (p != 0);
	}
	for (i = 0; i < count; i++) {
		p = tokens + i * 0x40;
		if (crt_MbCurMax > 1) {
			num = _isctype(*p, 4);
		}
		else {
			num = *(*(unsigned char**) &crt_CtypeTablePtr + *p * 2) & 4;
		}
		if (num != 0) {
			values[i] = atoi(p);
		}
		else {
			values[i] = (unsigned int) (tokens + i * 0x40);
		}
	}
	switch (count) {
	case 0:
		evt_RunScript(o);
		return;
	case 1:
		evt_CallScriptFunction(o, 1, values[0]);
		return;
	case 2:
		evt_CallScriptFunction(o, 2, values[0], values[1]);
		return;
	case 3:
		evt_CallScriptFunction(o, 3, values[0], values[1], values[2]);
		return;
	case 4:
		evt_CallScriptFunction(o, 4, values[0], values[1], values[2], values[3]);
		return;
	case 5:
		evt_CallScriptFunction(o, 5, values[0], values[1], values[2], values[3], values[4]);
		return;
	case 6:
		evt_CallScriptFunction(o, 6, values[0], values[1], values[2], values[3], values[4], values[5]);
		return;
	case 7:
		evt_CallScriptFunction(o, 7, values[0], values[1], values[2], values[3], values[4], values[5], values[6]);
		return;
	default:
		return;
	}
}
