#include "errands.h"

#include "../sound.h"
#include "config.h"
#include "games.h"
#include "patch.h"

#include <stdlib.h>
#include <string.h>

static HWND owner;

static int unsaved;
static DWORD changed_at;

static struct {
	HANDLE process;
	DWORD id;
	DWORD since;
	int minimized; /* the launcher, by itself */
} running;

void errands_open(HWND window)
{
	owner = window;
}

/* ---- Settings ---- */

static void settings_save(void)
{
	unsaved = 0;
	config_save();
	if (!ui.games) {
		return;
	}
	if (!config_write_game()) {
		ui_notice(S_E_WRITE, 1);
	}
}

void settings_changed(void)
{
	unsaved = 1;
	changed_at = GetTickCount();
}

void settings_save_due(void)
{
	if (unsaved && GetTickCount() - changed_at > 700) {
		settings_save();
	}
}

void settings_close(void)
{
	if (unsaved) {
		settings_save();
	}
	config_save();
}

/* ---- The search for games ---- */

typedef struct {
	int count;
	Game game[GAMES_MAX];
	char folders[GAMES_MAX * MAX_PATH + 1];
} Found;

static DWORD WINAPI search(void* data)
{
	Found* found = (Found*) data;

	found->count = game_find(found->game, GAMES_MAX, found->folders);
	if (!PostMessageA(owner, WM_FOUND, 0, (LPARAM) found)) {
		free(found);
	}
	return 0;
}

void games_search(void)
{
	const char* folders = config_folders();
	const char* end = folders;
	Found* found;
	HANDLE thread;
	DWORD id;

	if (ui.searching || (found = (Found*) malloc(sizeof(Found))) == 0) {
		return;
	}
	while (*end) {
		end += strlen(end) + 1;
	}
	memcpy(found->folders, folders, (size_t) (end - folders + 1));
	thread = CreateThread(0, 0, search, found, 0, &id);
	if (!thread) {
		free(found);
		return;
	}
	CloseHandle(thread);
	ui.searching = 1;
	ui_changed();
}

void games_found(LPARAM message)
{
	Found* found = (Found*) message;

	ui.searching = 0;
	ui.games = found->count;
	memcpy(ui.game, found->game, sizeof(ui.game));
	free(found);
	config_choose();
	config_read_game();
	ui_changed();
}

static int CALLBACK browse_event(HWND window, UINT message, LPARAM unused, LPARAM data)
{
	(void) unused;
	if (message == BFFM_INITIALIZED && data) {
		SendMessageA(window, BFFM_SETSELECTIONA, TRUE, data);
	}
	return 0;
}

void game_add(void)
{
	char folder[MAX_PATH];
	char title[200];
	BROWSEINFOA ask;
	LPITEMIDLIST picked;
	IMalloc* shell;
	Game game;

	memset(&ask, 0, sizeof(ask));
	ask.hwndOwner = owner;
	ask.lpszTitle = from_utf8(title, sizeof(title), strings[S_ADD][ui.german], CP_ACP);
	ask.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
	ask.lpfn = browse_event;
	picked = SHBrowseForFolderA(&ask);
	if (!picked) {
		return;
	}
	folder[0] = 0;
	SHGetPathFromIDListA(picked, folder);
	if (!SHGetMalloc(&shell)) {
		shell->lpVtbl->Free(shell, picked);
		shell->lpVtbl->Release(shell);
	}
	if (!folder[0]) {
		return;
	}
	if (!game_look(folder, &game)) {
		sound_play(SOUND_ERROR, 1, 0);
		ui_notice(S_NOT_A_GAME, 1);
		return;
	}
	config_add(folder);
	sound_play(SOUND_CHEST, 1, 0);
	ui_notice(S_ADDED, 0);
	games_search();
}

void game_forget(int i)
{
	char path[MAX_PATH];

	config_forget(from_utf8(path, sizeof(path), ui.game[i].folder, CP_ACP));
	settings_save();
	games_search();
}

void game_open_folder(int i)
{
	char path[MAX_PATH];

	from_utf8(path, sizeof(path), ui.game[i].folder, CP_ACP);
	ShellExecuteA(owner, "open", path, 0, 0, SW_SHOWNORMAL);
}

/* ---- The game ---- */

void game_play(void)
{
	int wrong;

	if (unsaved) {
		settings_save();
	}
	wrong = game_start(&running.process, &running.id);
	if (wrong >= 0) {
		ui_notice(wrong, 1);
		sound_play(SOUND_ERROR, 1, 0);
		return;
	}
	running.since = GetTickCount();
	ui.state = STATE_STARTING;
	ui_changed();
}

static BOOL CALLBACK game_window(HWND window, LPARAM found)
{
	DWORD id;
	RECT r;

	GetWindowThreadProcessId(window, &id);
	if (id != running.id || !IsWindowVisible(window) || !GetWindowRect(window, &r) || r.right - r.left < 300) {
		return TRUE;
	}
	*(int*) found = 1;
	return FALSE;
}

static void game_ended(void)
{
	CloseHandle(running.process);
	running.process = 0;
	if (ui.state == STATE_STARTING && GetTickCount() - running.since < 5000) {
		ui_notice(S_E_START, 1);
	}
	ui.state = STATE_IDLE;
	if (running.minimized) {
		running.minimized = 0;
		ShowWindow(owner, SW_RESTORE);
		SetForegroundWindow(owner);
	}
	config_read_game();
	ui_changed();
}

void game_watch(void)
{
	int shown = 0;
	DWORD age = GetTickCount() - running.since;

	if (!running.process) {
		return;
	}
	if (WaitForSingleObject(running.process, 0) == WAIT_OBJECT_0) {
		game_ended();
		return;
	}
	if (ui.state != STATE_STARTING) {
		return;
	}
	EnumWindows(game_window, (LPARAM) &shown);
	if ((shown && age > 2500) || age > 30000) {
		ui.state = STATE_RUNNING;
		ui_changed();
		if (shown && !IsIconic(owner)) {
			running.minimized = 1;
			ShowWindow(owner, SW_MINIMIZE);
		}
	}
}

/* ---- The clipboard ---- */

int code_copy(void)
{
	const char* code = ui_rules_code();
	HGLOBAL data = GlobalAlloc(GMEM_MOVEABLE, strlen(code) + 1);
	char* out = data ? (char*) GlobalLock(data) : 0;
	int ok = 0;

	if (out) {
		strcpy(out, code);
		GlobalUnlock(data);
		if (OpenClipboard(owner)) {
			ok = EmptyClipboard() && SetClipboardData(CF_TEXT, data) != NULL;
			CloseClipboard();
		}
	}
	if (!ok && data) {
		GlobalFree(data);
	}
	return ok;
}
