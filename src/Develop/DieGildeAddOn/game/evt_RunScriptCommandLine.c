#include <string.h>
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"

void __cdecl evt_CallScriptFunction(char* o, int n, ...);
int __cdecl _isctype(int c, int mask);
int __cdecl atoi(char* s);


#if defined(REBREW_GOLD)
/* Native Gold delimiter, CRT character tables and script-call entry. */
#define evt_CallScriptFunction ((void (__cdecl *)(char *, int, ...))0x429ab0)
#endif

/* Splits a script call line on spaces and runs the script with up to seven
 * arguments; numeric tokens are converted, other tokens pass as text. */
/* Inferred name: tokenizes a script command line and dispatches arguments. */
void __cdecl evt_RunScriptCommandLine(char* o, char* line)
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

	*(unsigned short*) delim = *(const unsigned short*) 0x5f70c4;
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
		if (*(int*) 0x62e3a0 > 1) {
			num = _isctype(*p, 4);
		} else {
			num = *(unsigned char*) (*(unsigned char**) 0x62e194 + *p * 2) & 4;
		}
		if (num != 0) {
			values[i] = atoi(p);
		} else {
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
