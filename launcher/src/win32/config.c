#include "config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FOLDERS_BYTES (GAMES_MAX * MAX_PATH)

/* The names in game.ini are drawn with the letters of this code page. */
#define GAME_PAGE 1252

typedef struct {
	const char* section;
	const char* key;
} IniKey;

/* In the order of SET_MASTER and so on. The screen mode is a word, not a number. */
static const IniKey set_keys[SETS] = {
	{"Sound", "master_vol"},
	{"Sound", "msx_vol"},
	{"Sound", "sfx_vol"},
	{"Sound", "speech_vol"},
	{"General", "Bildmodus"},
	{"Gfx", "cur_res"},
	{"General", "show_intro"},
	{"Game", "show_cursor_txt"},
	{"Game", "invert_mouse"}
};
static const int set_most[SETS] = {127, 127, 127, 127, 1, 2, 1, 1, 1};

static const char* const field_keys[FIELD_COUNT] = {"Name", "Familienname", "Host", "Port"};
static const char* const chosen_keys[2] = {"English", "German"};
static const char* const path_keys[3] = {"GfxPath", "GamePath", "MoviePath"};

static char folders[FOLDERS_BYTES + 1];
static char chosen[2][MAX_PATH];
static char own[MAX_PATH];

static const char* own_file(void)
{
	char folder[MAX_PATH];
	DWORD n;

	if (own[0]) {
		return own;
	}
	n = GetEnvironmentVariableA("APPDATA", folder, MAX_PATH);
	if (!n || n >= MAX_PATH - 40) {
		GetWindowsDirectoryA(folder, MAX_PATH - 40);
	}
	strcat(folder, "\\Guild Launcher");
	CreateDirectoryA(folder, 0);
	path_join(own, folder, "launcher.ini");
	return own;
}

static int own_number(const char* key, int other, int most)
{
	int v = (int) GetPrivateProfileIntA("Launcher", key, other, own_file());

	return v < 0 || v > most ? other : v;
}

static void own_write(const char* section, const char* key, int v)
{
	char text[16];

	sprintf(text, "%d", v);
	WritePrivateProfileStringA(section, key, text, own_file());
}

void config_load(void)
{
	char key[16];
	int german = PRIMARYLANGID(GetUserDefaultLangID()) == LANG_GERMAN;
	char* p = folders;
	int i;

	ui.german = own_number("german", german, 1);
	ui.language = own_number("language", german ? GERMAN : ENGLISH, 1);
	ui.edition = own_number("edition", EDITION_TL, 1);
	ui.motion = own_number("motion", ui.motion, 1);
	ui.sound = own_number("sound", ui.sound, 1);
	ui.met = own_number("met", 0, 1);
	ui.join = own_number("join", 0, 1);
	for (i = 0; i < fix_count; i++) {
		ui.fix_on[i] =
			(unsigned char) (GetPrivateProfileIntA("Fixes", fix_table[i].id, fix_table[i].on, own_file()) != 0);
	}
	for (i = 0; i < 2; i++) {
		GetPrivateProfileStringA("Chosen", chosen_keys[i], "", chosen[i], MAX_PATH, own_file());
	}
	for (i = 0; i < GAMES_MAX; i++) {
		sprintf(key, "Folder%d", i + 1);
		if (GetPrivateProfileStringA("Folders", key, "", p, MAX_PATH, own_file())) {
			p += strlen(p) + 1;
		}
	}
	*p = 0;
}

void config_save(void)
{
	char key[16];
	const char* p = folders;
	int i;

	own_write("Launcher", "german", ui.german);
	own_write("Launcher", "language", ui.language);
	own_write("Launcher", "edition", ui.edition);
	own_write("Launcher", "motion", ui.motion);
	own_write("Launcher", "sound", ui.sound);
	own_write("Launcher", "met", 1);
	own_write("Launcher", "join", ui.join);
	for (i = 0; i < fix_count; i++) {
		own_write("Fixes", fix_table[i].id, ui.fix_on[i]);
	}
	for (i = 0; i < 2; i++) {
		if (ui.chosen[i] >= 0 && ui.chosen[i] < ui.games) {
			from_utf8(chosen[i], MAX_PATH, ui.game[ui.chosen[i]].folder, CP_ACP);
		}
		WritePrivateProfileStringA("Chosen", chosen_keys[i], chosen[i], own_file());
	}
	for (i = 0; i < GAMES_MAX; i++) {
		sprintf(key, "Folder%d", i + 1);
		WritePrivateProfileStringA("Folders", key, *p ? p : 0, own_file());
		p += *p ? strlen(p) + 1 : 0;
	}
}

const char* config_folders(void)
{
	return folders;
}

void config_forget(const char* folder)
{
	char* p = folders;

	while (*p) {
		size_t n = strlen(p) + 1;

		if (lstrcmpiA(p, folder)) {
			p += n;
			continue;
		}
		memmove(p, p + n, (size_t) (folders + sizeof(folders) - (p + n)));
	}
}

void config_add(const char* folder)
{
	char* p = folders;
	int n = 1;

	config_forget(folder);
	for (; *p; p += strlen(p) + 1) {
		n++;
	}
	if (n > GAMES_MAX || strlen(folder) >= MAX_PATH) {
		return;
	}
	strcpy(p, folder);
	p[strlen(p) + 1] = 0;
}

static int worth(const Game* game)
{
	return (game->module[0] >= 0) + (game->module[1] >= 0) + (game->exe[0][0] != 0) + (game->exe[1][0] != 0);
}

void config_choose(void)
{
	int language;
	int i;

	for (language = 0; language < 2; language++) {
		char last[sizeof(ui.game[0].folder)];
		int best = -1;

		to_utf8(last, sizeof(last), chosen[language], CP_ACP);
		for (i = 0; i < ui.games; i++) {
			if (ui.game[i].language != language) {
				continue;
			}
			if (last[0] && !lstrcmpiA(ui.game[i].folder, last)) {
				best = i;
				break;
			}
			if (best < 0 || worth(ui.game + i) > worth(ui.game + best)) {
				best = i;
			}
		}
		ui.chosen[language] = best;
	}
	/* A player with one game sees that game. */
	if (ui.chosen[ui.language] < 0 && ui.chosen[!ui.language] >= 0) {
		ui.language = !ui.language;
	}
}

static int ini_of(const Game* game, char* path)
{
	char folder[MAX_PATH];

	return path_join(path, from_utf8(folder, MAX_PATH, game->folder, CP_ACP), "game.ini");
}

void config_read_game(void)
{
	const Game* game = ui_game();
	char path[MAX_PATH];
	char text[64];
	int i;

	if (!game || !ini_of(game, path)) {
		return;
	}
	for (i = 0; i < SETS; i++) {
		int v;

		if (i == SET_FULL) {
			GetPrivateProfileStringA(set_keys[i].section, set_keys[i].key, "FULLSCREEN", text, sizeof(text), path);
			ui.set[i] = lstrcmpiA(text, "DIRECTWINDOW") != 0;
			continue;
		}
		v = (int) GetPrivateProfileIntA(set_keys[i].section, set_keys[i].key, ui.set[i], path);
		ui.set[i] = v < 0 ? 0 : v > set_most[i] ? set_most[i] : v;
	}
	for (i = 0; i < FIELD_COUNT; i++) {
		static const char* const letters[FIELD_COUNT] =
			{0, 0, "0123456789.-abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ", "0123456789"};

		/* An address or a port goes into the command line, so it must be nothing else. */
		GetPrivateProfileStringA("Network", field_keys[i], "", text, sizeof(text), path);
		if (text[0] && (!letters[i] || !text[strspn(text, letters[i])])) {
			to_utf8(ui.field[i], FIELD_MAX, text, GAME_PAGE);
		}
	}
}

/* Leaves the file alone if it already says so. */
static int put(const char* section, const char* key, const char* text, const char* path)
{
	char now[MAX_PATH];

	GetPrivateProfileStringA(section, key, "\1", now, sizeof(now), path);
	return !strcmp(now, text) || WritePrivateProfileStringA(section, key, text, path);
}

int config_write_game(void)
{
	const Game* game = ui_game();
	char path[MAX_PATH];
	char text[64];
	int fine = 1;
	int i;

	if (!game || !ini_of(game, path)) {
		return 1;
	}
	for (i = 0; i < SETS; i++) {
		if (i == SET_FULL) {
			strcpy(text, ui.set[i] ? "FULLSCREEN" : "DIRECTWINDOW");
		}
		else {
			sprintf(text, "%d", ui.set[i]);
		}
		fine &= put(set_keys[i].section, set_keys[i].key, text, path);
	}
	for (i = 0; i < FIELD_COUNT; i++) {
		if (ui.field[i][0]) {
			fine &= put("Network", field_keys[i], from_utf8(text, sizeof(text), ui.field[i], GAME_PAGE), path);
		}
	}
	return fine;
}

/* Whether game.ini names a folder that is not there. An empty value means the folder of the game. */
static int lost_path(const char* ini, const char* key)
{
	char path[MAX_PATH];

	return GetPrivateProfileStringA("General", key, "", path, sizeof(path), ini) && !is_folder(path);
}

static int lost_server(const char* folder, const char* ini)
{
	char server[MAX_PATH];
	char path[MAX_PATH];

	GetPrivateProfileStringA("Network", "Server", "Server\\Server.dll", server, sizeof(server), ini);
	if (!strchr(server, '\\')) {
		return 1;
	}
	if (server[1] == ':' || server[0] == '\\') {
		return !is_file(server);
	}
	return !path_join(path, folder, server) || !is_file(path);
}

int config_broken(const char* folder)
{
	char ini[MAX_PATH];
	int i;

	if (!path_join(ini, folder, "game.ini") || !is_file(ini)) {
		return 0;
	}
	for (i = 0; i < 3; i++) {
		if (lost_path(ini, path_keys[i])) {
			return 1;
		}
	}
	return lost_server(folder, ini);
}

int config_repair(const Game* game)
{
	char folder[MAX_PATH];
	char ini[MAX_PATH];
	char copy[MAX_PATH];
	int fine = 1;
	int i;

	from_utf8(folder, MAX_PATH, game->folder, CP_ACP);
	if (!config_broken(folder)) {
		return 1;
	}
	if (!path_join(ini, folder, "game.ini") || !path_join(copy, folder, "game.ini.before-launcher")) {
		return 0;
	}
	CopyFileA(ini, copy, TRUE);
	for (i = 0; i < 3; i++) {
		if (lost_path(ini, path_keys[i])) {
			fine &= WritePrivateProfileStringA("General", path_keys[i], "", ini) != 0;
		}
	}
	if (lost_server(folder, ini)) {
		fine &= WritePrivateProfileStringA("Network", "Server", "Server\\Server.dll", ini) != 0;
	}
	return fine;
}
