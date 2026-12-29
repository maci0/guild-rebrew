/* Compares the memory of a running game with the fix table: which fixes are in, which are not.
 *
 *   memory GAME.EXE MODULE(0-3) */
#include "../src/fix_table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* clang-format off */
#include <windows.h>
#include <tlhelp32.h>
/* clang-format on */

static HANDLE find(const char* exe)
{
	HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	PROCESSENTRY32 entry;
	BOOL more;

	entry.dwSize = sizeof(entry);
	for (more = Process32First(all, &entry); more; more = Process32Next(all, &entry)) {
		if (!lstrcmpiA(entry.szExeFile, exe)) {
			return OpenProcess(PROCESS_VM_READ | PROCESS_TERMINATE, FALSE, entry.th32ProcessID);
		}
	}
	return 0;
}

int main(int argc, char** argv)
{
	unsigned char now[256];
	HANDLE game;
	int module;
	int count[3] = {0, 0, 0};
	int i;
	int j;

	if (argc != 3 || (module = atoi(argv[2])) < 0 || module >= FIX_MODULES) {
		fprintf(stderr, "usage: memory GAME.EXE MODULE\n");
		return 2;
	}
	game = find(argv[1]);
	if (!game) {
		fprintf(stderr, "%s does not run\n", argv[1]);
		return 2;
	}
	for (i = 0; i < fix_count; i++) {
		for (j = 0; j < fix_table[i].span_count[module]; j++) {
			const FixSpan* s = fix_table[i].spans[module] + j;
			int state = 2;
			DWORD got = 0;

			if (ReadProcessMemory(game, (void*) s->address, now, s->length, &got) && got == s->length) {
				state = !memcmp(now, s->after, s->length) ? 0 : !memcmp(now, s->before, s->length) ? 1 : 2;
			}
			count[state]++;
			if (state != (fix_table[i].on ? 0 : 1)) {
				printf("%s span %d is %s\n", fix_table[i].id, j, state == 0 ? "in" : state == 1 ? "not in" : "strange");
			}
		}
	}
	/* The test ends the game that it checked. */
	TerminateProcess(game, 0);
	printf("module %d: %d spans fixed, %d original, %d strange\n", module, count[0], count[1], count[2]);
	return count[2] != 0;
}
