#include "win.h"

#include <stdio.h>
#include <string.h>

typedef struct {
	DWORD size;
	DWORD stamp;
	DWORD entry;
	DWORD image;
} Identity;

/* The EXEs that the fixes were made for, in the order of FIX_GOLD and so on. */
static const Identity known[FIX_MODULES] = {
	{2301952, 0x3ffd3947, 0x1e0aa5, 0x10ed000},
	{2850888, 0x3ffed232, 0x2501e7, 0x1181000},
	{2301952, 0x3f7a867a, 0x1e0955, 0x10ed000},
	{2494464, 0x3f7a87ac, 0x2082a3, 0x1126000}
};

static const char* const exe_names[] =
	{"Europa1400Gold_TL.exe", "Europa1400Gold.exe", "GildeGold_TL.exe", "GildeGold.exe"};

typedef struct {
	int module;
	int edition;
	int wrapped;
} Exe;

char* to_utf8(char* out, int size, const char* in, unsigned int page)
{
	WCHAR wide[1024];

	out[0] = 0;
	if (!MultiByteToWideChar(page, 0, in, -1, wide, 1024) ||
		!WideCharToMultiByte(CP_UTF8, 0, wide, -1, out, size, 0, 0)) {
		out[0] = 0;
	}
	return out;
}

char* from_utf8(char* out, int size, const char* in, unsigned int page)
{
	WCHAR wide[1024];

	out[0] = 0;
	if (!MultiByteToWideChar(CP_UTF8, 0, in, -1, wide, 1024) ||
		!WideCharToMultiByte(page, 0, wide, -1, out, size, 0, 0)) {
		out[0] = 0;
	}
	return out;
}

int path_join(char* out, const char* folder, const char* name)
{
	size_t n = strlen(folder);

	if (n + strlen(name) + 2 > MAX_PATH) {
		out[0] = 0;
		return 0;
	}
	strcpy(out, folder);
	if (n && out[n - 1] != '\\') {
		strcat(out, "\\");
	}
	strcat(out, name);
	return 1;
}

int is_folder(const char* path)
{
	DWORD a = GetFileAttributesA(path);

	return a != 0xffffffff && (a & FILE_ATTRIBUTE_DIRECTORY);
}

int is_file(const char* path)
{
	DWORD a = GetFileAttributesA(path);

	return a != 0xffffffff && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

/* Reads the headers of an EXE. Returns 0 if it is none. */
static int exe_look(const char* path, Exe* exe)
{
	static const char wrapper[] = ".bind";
	static const char lighting[] = ".data1";
	union {
		BYTE byte[4096];
		IMAGE_DOS_HEADER dos;
	} head;
	const IMAGE_NT_HEADERS* nt;
	const IMAGE_SECTION_HEADER* section;
	HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
	DWORD size;
	DWORD got = 0;
	DWORD at;
	int i;

	if (file == INVALID_HANDLE_VALUE) {
		return 0;
	}
	size = GetFileSize(file, 0);
	memset(&head, 0, sizeof(head));
	if (!ReadFile(file, &head, sizeof(head), &got, 0)) {
		got = 0;
	}
	CloseHandle(file);
	at = (DWORD) head.dos.e_lfanew;
	if (got < sizeof(head) || head.dos.e_magic != IMAGE_DOS_SIGNATURE || at > sizeof(head) - sizeof(*nt)) {
		return 0;
	}
	nt = (const IMAGE_NT_HEADERS*) (head.byte + at);
	if (nt->Signature != IMAGE_NT_SIGNATURE || nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386) {
		return 0;
	}
	exe->module = -1;
	exe->edition = EDITION_CLASSIC;
	exe->wrapped = 0;
	for (i = 0; i < FIX_MODULES; i++) {
		if (size == known[i].size && nt->FileHeader.TimeDateStamp == known[i].stamp &&
			nt->OptionalHeader.AddressOfEntryPoint == known[i].entry &&
			nt->OptionalHeader.SizeOfImage == known[i].image) {
			exe->module = i;
			exe->edition = i == FIX_GOLDTL || i == FIX_GOLDDETL ? EDITION_TL : EDITION_CLASSIC;
			return 1;
		}
	}
	section = IMAGE_FIRST_SECTION(nt);
	for (i = 0; i < nt->FileHeader.NumberOfSections; i++) {
		if ((const BYTE*) (section + i + 1) > head.byte + sizeof(head)) {
			break;
		}
		if (!memcmp(section[i].Name, wrapper, sizeof(wrapper))) {
			exe->wrapped = 1;
		}
		if (!memcmp(section[i].Name, lighting, sizeof(lighting))) {
			exe->edition = EDITION_TL;
		}
	}
	return 1;
}

int game_look(const char* folder, Game* game)
{
	char path[MAX_PATH];
	Exe exe;
	int i;
	int any = 0;

	memset(game, 0, sizeof(*game));
	game->module[0] = -1;
	game->module[1] = -1;
	game->language = -1;
	for (i = 0; i < (int) (sizeof(exe_names) / sizeof(exe_names[0])); i++) {
		if (!path_join(path, folder, exe_names[i]) || !is_file(path) || !exe_look(path, &exe)) {
			continue;
		}
		if (game->exe[exe.edition][0] && (exe.module < 0 || game->module[exe.edition] >= 0)) {
			continue;
		}
		strcpy(game->exe[exe.edition], exe_names[i]);
		game->module[exe.edition] = exe.module;
		game->wrapped |= exe.wrapped;
		if (exe.module >= 0) {
			game->language = exe.module >= FIX_GOLDDE ? GERMAN : ENGLISH;
		}
		any = 1;
	}
	if (!any) {
		return 0;
	}
	if (game->language < 0) {
		path_join(path, folder, "Resources\\textbin_german.bin");
		game->language = is_file(path) ? GERMAN : ENGLISH;
	}
	strcpy(path, folder);
	CharLowerA(path);
	game->shop = strstr(path, "\\steamapps\\") ? SHOP_STEAM : SHOP_FOLDER;
	if (game->shop == SHOP_FOLDER && path_join(path, folder, "goggame.dll") && is_file(path)) {
		game->shop = SHOP_GOG;
	}
	game->broken_paths = config_broken(folder);
	to_utf8(game->folder, sizeof(game->folder), folder, CP_ACP);
	return game->folder[0] != 0;
}

/* The search in progress. */
typedef struct {
	Game* found;
	int count;
	int most;
} Search;

static void try_folder(Search* s, const char* folder)
{
	char full[MAX_PATH];
	char* name;
	Game game;
	DWORD n = GetFullPathNameA(folder, MAX_PATH, full, &name);
	int i;

	if (!n || n >= MAX_PATH || s->count >= s->most) {
		return;
	}
	while (n > 3 && full[n - 1] == '\\') {
		full[--n] = 0;
	}
	if (!game_look(full, &game)) {
		return;
	}
	for (i = 0; i < s->count; i++) {
		if (!lstrcmpiA(s->found[i].folder, game.folder)) {
			return;
		}
	}
	s->found[s->count++] = game;
}

/* Tries every folder inside `folder`. */
static void try_inside(Search* s, const char* folder)
{
	char path[MAX_PATH];
	WIN32_FIND_DATAA entry;
	HANDLE find;

	if (!path_join(path, folder, "*") || (find = FindFirstFileA(path, &entry)) == INVALID_HANDLE_VALUE) {
		return;
	}
	do {
		if ((entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && entry.cFileName[0] != '.' &&
			path_join(path, folder, entry.cFileName)) {
			try_folder(s, path);
		}
	} while (FindNextFileA(find, &entry));
	FindClose(find);
}

static int read_value(HKEY root, const char* key, const char* value, char* out)
{
	HKEY open;
	DWORD type = 0;
	DWORD size = MAX_PATH - 1;
	LONG error;

	out[0] = 0;
	if (RegOpenKeyExA(root, key, 0, KEY_READ, &open)) {
		return 0;
	}
	error = RegQueryValueExA(open, value, 0, &type, (BYTE*) out, &size);
	RegCloseKey(open);
	if (error || type != REG_SZ) {
		out[0] = 0;
		return 0;
	}
	out[size < MAX_PATH ? size : MAX_PATH - 1] = 0;
	return out[0] != 0;
}

/* Tries the folder that every subkey of `key` names in `value`. */
static void try_keys(Search* s, HKEY root, const char* key, const char* value)
{
	char name[200];
	char path[MAX_PATH];
	HKEY open;
	DWORD i;

	if (RegOpenKeyExA(root, key, 0, KEY_READ, &open)) {
		return;
	}
	for (i = 0; !RegEnumKeyA(open, i, name, sizeof(name)); i++) {
		if (read_value(open, name, value, path)) {
			char* p = path[0] == '"' ? path + 1 : path;
			char* end = strchr(p, '"');

			if (end) {
				*end = 0;
			}
			try_folder(s, p);
		}
	}
	RegCloseKey(open);
}

static void try_library(Search* s, const char* library)
{
	char path[MAX_PATH];

	if (path_join(path, library, "steamapps\\common")) {
		try_inside(s, path);
	}
}

/* Steam lists its libraries as "path" "D:\\SteamLibrary". */
static void try_steam(Search* s, const char* steam)
{
	static char text[65536];
	char path[MAX_PATH];
	FILE* f;
	char* p;
	size_t n;

	try_library(s, steam);
	if (!path_join(path, steam, "steamapps\\libraryfolders.vdf") || (f = fopen(path, "rb")) == 0) {
		return;
	}
	n = fread(text, 1, sizeof(text) - 1, f);
	fclose(f);
	text[n] = 0;
	for (p = strstr(text, "\"path\""); p; p = strstr(p, "\"path\"")) {
		char library[MAX_PATH];
		char local[MAX_PATH];
		int i = 0;

		p = strchr(p + 6, '"');
		if (!p) {
			break;
		}
		for (p++; *p && *p != '"' && i < MAX_PATH - 1; p++) {
			if (p[0] == '\\' && p[1] == '\\') {
				p++;
			}
			library[i++] = *p;
		}
		library[i] = 0;
		try_library(s, from_utf8(local, sizeof(local), library, CP_ACP));
	}
}

static void try_drives(Search* s)
{
	static const char* const parents[] = {
		"GOG Games",
		"Games",
		"Spiele",
		"Program Files\\JoWooD",
		"Program Files (x86)\\JoWooD",
		"Program Files\\GOG Galaxy\\Games",
		"Program Files (x86)\\GOG Galaxy\\Games",
		"Program Files",
		"Program Files (x86)",
		"SteamLibrary\\steamapps\\common",
		""
	};
	DWORD drives = GetLogicalDrives();
	char path[MAX_PATH];
	int d;
	int i;

	for (d = 2; d < 26; d++) {
		char root[4] = "A:\\";

		root[0] = (char) ('A' + d);
		if (!(drives >> d & 1) || GetDriveTypeA(root) != DRIVE_FIXED) {
			continue;
		}
		for (i = 0; i < (int) (sizeof(parents) / sizeof(parents[0])); i++) {
			if (path_join(path, root, parents[i])) {
				try_inside(s, path);
			}
		}
	}
}

int game_find(Game* found, int most, const char* extra)
{
	static const char uninstall[] = "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall";
	static const char gog[] = "Software\\GOG.com\\Games";
	Search s;
	char path[MAX_PATH];
	char* end;
	int i;

	s.found = found;
	s.count = 0;
	s.most = most;
	for (; *extra; extra += strlen(extra) + 1) {
		try_folder(&s, extra);
	}
	for (i = 0; i < s.count; i++) {
		found[i].by_hand = 1;
	}
	GetModuleFileNameA(0, path, MAX_PATH);
	end = strrchr(path, '\\');
	if (end) {
		*end = 0;
		try_folder(&s, path);
		try_inside(&s, path);
		end = strrchr(path, '\\');
		if (end) {
			*end = 0;
			try_folder(&s, path);
			if (strchr(path, '\\')) {
				try_inside(&s, path);
			}
		}
	}
	try_keys(&s, HKEY_LOCAL_MACHINE, gog, "path");
	if (read_value(HKEY_CURRENT_USER, "Software\\Valve\\Steam", "SteamPath", path)) {
		for (end = path; *end; end++) {
			if (*end == '/') {
				*end = '\\';
			}
		}
		try_steam(&s, path);
	}
	if (read_value(HKEY_LOCAL_MACHINE, "Software\\Valve\\Steam", "InstallPath", path)) {
		try_steam(&s, path);
	}
	try_keys(&s, HKEY_LOCAL_MACHINE, uninstall, "InstallLocation");
	try_keys(&s, HKEY_CURRENT_USER, uninstall, "InstallLocation");
	try_drives(&s);
	return s.count;
}
