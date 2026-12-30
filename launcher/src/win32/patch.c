#include "patch.h"

#include "config.h"

#include <stdio.h>
#include <string.h>

/* Whether a game holds the mutex that keeps it from starting twice. */
static int game_running(void)
{
	HANDLE mutex = OpenMutexA(SYNCHRONIZE, FALSE, "Die Gilde");

	if (!mutex) {
		return 0;
	}
	CloseHandle(mutex);
	return 1;
}

/* All spans must hold the known bytes before the first one changes. */
static int spans_fit(HANDLE process, int module)
{
	unsigned char now[256];
	int f;
	int i;

	for (f = 0; f < fix_count; f++) {
		const FixSpan* span = fix_table[f].spans[module];

		if (!ui_fix_active(f)) {
			continue;
		}
		for (i = 0; i < fix_table[f].span_count[module]; i++) {
			DWORD got = 0;

			if (!ReadProcessMemory(process, (void*) span[i].address, now, span[i].length, &got) ||
				got != span[i].length || memcmp(now, span[i].before, got) != 0) {
				return 0;
			}
		}
	}
	return 1;
}

static int write_span(HANDLE process, const FixSpan* span)
{
	void* at = (void*) span->address;
	DWORD old;
	DWORD done = 0;
	int fine;

	if (!VirtualProtectEx(process, at, span->length, PAGE_EXECUTE_READWRITE, &old)) {
		return 0;
	}
	fine = WriteProcessMemory(process, at, (void*) span->after, span->length, &done) && done == span->length;
	VirtualProtectEx(process, at, span->length, old, &old);
	FlushInstructionCache(process, at, span->length);
	return fine;
}

static int write_fixes(HANDLE process, int module)
{
	int f;
	int i;

	if (!spans_fit(process, module)) {
		return 0;
	}
	for (f = 0; f < fix_count; f++) {
		for (i = 0; ui_fix_active(f) && i < fix_table[f].span_count[module]; i++) {
			if (!write_span(process, fix_table[f].spans[module] + i)) {
				return 0;
			}
		}
	}
	return 1;
}

/* Appends the compatibility settings that Windows keeps for this EXE. The variable below replaces them. */
static void old_layers(HKEY root, const char* exe, char* layers, size_t size)
{
	char text[256];
	char* word;
	HKEY key;
	DWORD type = 0;
	DWORD n = sizeof(text) - 1;

	if (RegOpenKeyExA(
			root,
			"Software\\Microsoft\\Windows NT\\CurrentVersion\\AppCompatFlags\\Layers",
			0,
			KEY_READ,
			&key
		)) {
		return;
	}
	if (RegQueryValueExA(key, exe, 0, &type, (BYTE*) text, &n) || type != REG_SZ) {
		n = 0;
	}
	RegCloseKey(key);
	text[n] = 0;
	for (word = strtok(text, " ~$"); word; word = strtok(0, " ~$")) {
		if (strcmp(word, "RUNASADMIN") != 0 && !strstr(layers, word) && strlen(layers) + strlen(word) + 2 < size) {
			strcat(layers, " ");
			strcat(layers, word);
		}
	}
}

/* Creates the process of the game, stopped before its first instruction if `stopped`. */
static int create_game(const char* exe, const char* folder, int stopped, PROCESS_INFORMATION* made)
{
	char command[MAX_PATH + 128];
	char layers[512];
	STARTUPINFOA start;
	int fine;

	sprintf(command, "\"%s\"", exe);
	if (ui.join && ui.field[FIELD_ADDRESS][0]) {
		sprintf(command + strlen(command), " IP=\"%s\" PORT=\"%s\"", ui.field[FIELD_ADDRESS], ui.field[FIELD_PORT]);
	}
	/* The game draws in fixed sizes and must not be scaled. It does not need an administrator. */
	strcpy(layers, "RunAsInvoker HIGHDPIAWARE");
	old_layers(HKEY_LOCAL_MACHINE, exe, layers, sizeof(layers));
	old_layers(HKEY_CURRENT_USER, exe, layers, sizeof(layers));
	SetEnvironmentVariableA("__COMPAT_LAYER", layers);
	memset(&start, 0, sizeof(start));
	start.cb = sizeof(start);
	fine = CreateProcessA(exe, command, 0, 0, FALSE, stopped ? CREATE_SUSPENDED : 0, 0, folder, &start, made);
	SetEnvironmentVariableA("__COMPAT_LAYER", 0);
	return fine;
}

int game_start(HANDLE* process, DWORD* id)
{
	const Game* game = ui_game();
	int module = ui_module();
	int known = module >= 0;
	char folder[MAX_PATH];
	char exe[MAX_PATH];
	PROCESS_INFORMATION made;

	if (!game || !game->exe[ui.edition][0]) {
		return S_NO_EDITION;
	}
	if (game_running()) {
		return S_E_ALREADY;
	}
	if (!config_repair(game) || !config_write_game()) {
		return S_E_WRITE;
	}
	from_utf8(folder, MAX_PATH, game->folder, CP_ACP);
	if (!path_join(exe, folder, game->exe[ui.edition]) || !create_game(exe, folder, known, &made)) {
		return S_E_START;
	}
	if (known) {
		if (!write_fixes(made.hProcess, module)) {
			TerminateProcess(made.hProcess, 1);
			CloseHandle(made.hThread);
			CloseHandle(made.hProcess);
			return S_E_BYTES;
		}
		ResumeThread(made.hThread);
	}
	CloseHandle(made.hThread);
	*process = made.hProcess;
	*id = made.dwProcessId;
	return -1;
}
