/* The window of the launcher: messages, the loop that draws, and the start. */
#include "../art.h"
#include "../scene.h"
#include "../sound.h"
#include "../text.h"
#include "benchmark.h"
#include "config.h"
#include "desktop.h"
#include "display.h"
#include "errands.h"
#include "pool.h"
#include "win.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RES_ICON 1
#define RES_FONTS 10
#define RES_TOWN 11
#define RES_SOUNDS 12

static const char class_name[] = "GuildLauncher";

static struct {
	HWND window;
	float zoom;
	int inside; /* Windows will tell when the mouse leaves */
	int dragging;
	POINT grab;
	DWORD touched; /* the last time the player did something */
	DWORD took;    /* milliseconds for a picture, on average */
	int measuring;
} app;

static int resize(float zoom)
{
	int w = (int) (SCENE_W * zoom + 0.5f);
	int h = (int) (SCENE_H * zoom + 0.5f);

	if (!display_new(app.window, w, h) || !ui_zoom(zoom)) {
		return 0;
	}
	app.zoom = zoom;
	desktop_center(app.window, w, h);
	return 1;
}

/* ---- Input ---- */

static void obey(Command command)
{
	switch (command) {
	case CMD_COPY_CODE:
		ui_copy_result(code_copy());
		break;
	case CMD_PLAY:
		game_play();
		break;
	case CMD_ADD:
		game_add();
		break;
	case CMD_SEARCH:
		games_search();
		break;
	case CMD_OPEN:
		game_open_folder(ui.target);
		break;
	case CMD_FORGET:
		game_forget(ui.target);
		break;
	case CMD_SELECT:
		config_read_game();
		ui_changed();
		/* fall through */
	case CMD_SAVE:
		sound_on(ui.sound);
		settings_changed();
		break;
	case CMD_DRAG:
		app.dragging = 1;
		GetCursorPos(&app.grab);
		break;
	case CMD_MINIMIZE:
		ShowWindow(app.window, SW_MINIMIZE);
		break;
	case CMD_CLOSE:
		PostMessageA(app.window, WM_CLOSE, 0, 0);
		break;
	default:
		break;
	}
}

static void drag(void)
{
	POINT at;
	RECT r;

	GetCursorPos(&at);
	GetWindowRect(app.window, &r);
	SetWindowPos(
		app.window,
		0,
		r.left + at.x - app.grab.x,
		r.top + at.y - app.grab.y,
		0,
		0,
		SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE
	);
	app.grab = at;
}

/* Text in the code page of the system. */
static void type(const char* text)
{
	char utf8[256];

	obey(ui_type(to_utf8(utf8, sizeof(utf8), text, CP_ACP)));
}

static void paste(void)
{
	HANDLE data;
	const char* text;
	char line[128];

	if (!ui_editing() || !OpenClipboard(app.window)) {
		return;
	}
	data = GetClipboardData(CF_TEXT);
	text = data ? (const char*) GlobalLock(data) : 0;
	if (text) {
		lstrcpynA(line, text, sizeof(line));
		line[strcspn(line, "\r\n")] = 0;
		GlobalUnlock(data);
		type(line);
	}
	CloseClipboard();
}

static int press_key(WPARAM code)
{
	static const struct {
		int code;
		Key key;
	} keys[] = {
		{VK_RETURN, KEY_ENTER},
		{VK_SPACE, KEY_SPACE},
		{VK_ESCAPE, KEY_ESCAPE},
		{VK_LEFT, KEY_LEFT},
		{VK_RIGHT, KEY_RIGHT},
		{VK_UP, KEY_UP},
		{VK_DOWN, KEY_DOWN},
		{VK_PRIOR, KEY_PAGE_UP},
		{VK_NEXT, KEY_PAGE_DOWN},
		{VK_HOME, KEY_HOME},
		{VK_END, KEY_END},
		{VK_BACK, KEY_BACKSPACE},
		{VK_DELETE, KEY_DELETE}
	};
	int control = GetKeyState(VK_CONTROL) < 0;
	int shift = GetKeyState(VK_SHIFT) < 0;
	int i;

	if (code == VK_TAB) {
		obey(ui_key(control ? (shift ? KEY_LAST_PAGE : KEY_NEXT_PAGE) : (shift ? KEY_BACKTAB : KEY_TAB)));
		return 1;
	}
	if (control && code == 'C' && (ui.page == PAGE_PLAY || ui.page == PAGE_FIXES) && ui_rules_code()[0]) {
		obey(CMD_COPY_CODE);
		return 1;
	}
	if ((control && code == 'V') || (shift && code == VK_INSERT)) {
		paste();
		return 1;
	}
	if (code == VK_SPACE && ui_editing()) {
		return 0;
	}
	for (i = 0; i < (int) (sizeof(keys) / sizeof(keys[0])); i++) {
		if ((WPARAM) keys[i].code == code) {
			obey(ui_key(keys[i].key));
			return 1;
		}
	}
	return 0;
}

static int is_input(UINT message)
{
	return (message >= WM_MOUSEFIRST && message <= WM_MOUSELAST) || (message >= WM_KEYFIRST && message <= WM_KEYLAST);
}

static void watch_leaving(void)
{
	TRACKMOUSEEVENT track;

	track.cbSize = sizeof(track);
	track.dwFlags = TME_LEAVE;
	track.hwndTrack = app.window;
	track.dwHoverTime = 0;
	_TrackMouseEvent(&track);
	app.inside = 1;
}

static LRESULT CALLBACK handle(HWND window, UINT message, WPARAM w, LPARAM l)
{
	float x = (float) (short) LOWORD(l) / (app.zoom > 0 ? app.zoom : 1);
	float y = (float) (short) HIWORD(l) / (app.zoom > 0 ? app.zoom : 1);

	if (app.measuring && (is_input(message) || message == WM_MOUSELEAVE)) {
		return 0;
	}
	/* A message may replace the bitmap, open a dialog or close the window. */
	if (!app.measuring) {
		display_present();
	}
	switch (message) {
	case WM_PAINT:
		display_repaint();
		return 0;
	case WM_ERASEBKGND:
		return 1;
	case WM_MOUSEMOVE:
		if (app.dragging) {
			drag();
			return 0;
		}
		if (!app.inside) {
			watch_leaving();
		}
		ui_mouse(x, y);
		return 0;
	case WM_MOUSELEAVE:
		app.inside = 0;
		ui_mouse_leave();
		return 0;
	case WM_LBUTTONDOWN:
		SetCapture(window);
		ui_mouse(x, y);
		obey(ui_press());
		return 0;
	case WM_LBUTTONUP:
		if (app.dragging) {
			app.dragging = 0;
			ReleaseCapture();
			return 0;
		}
		ReleaseCapture();
		obey(ui_release());
		return 0;
	case WM_CAPTURECHANGED:
		app.dragging = 0;
		return 0;
	case WM_MOUSEWHEEL:
		ui_wheel((float) (short) HIWORD(w) / 120);
		return 0;
	case WM_SETCURSOR:
		if (LOWORD(l) == HTCLIENT) {
			HCURSOR hand = ui_hot() ? LoadCursorA(0, IDC_HAND) : 0;

			SetCursor(hand ? hand : LoadCursorA(0, IDC_ARROW));
			return TRUE;
		}
		break;
	case WM_KEYDOWN:
		if (press_key(w)) {
			return 0;
		}
		break;
	case WM_CHAR:
		if (w >= ' ' && w != 127 && ui_editing()) {
			char letter[2];

			letter[0] = (char) w;
			letter[1] = 0;
			type(letter);
		}
		return 0;
	case WM_FOUND:
		games_found(l);
		return 0;
	case WM_DISPLAYCHANGE:
	case WM_DPICHANGED:
		if (!app.measuring && app.zoom > 0 && desktop_zoom(window) != app.zoom && !IsIconic(window)) {
			resize(desktop_zoom(window));
		}
		return 0;
	case WM_CLOSE:
		if (!app.measuring) {
			settings_close();
		}
		DestroyWindow(window);
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	default:
		break;
	}
	return DefWindowProcA(window, message, w, l);
}

/* ---- The loop ---- */

/* What the calendar and the clock say. */
static void read_time(void)
{
	/* A season starts with the month that shows it, not at the solstice. */
	static const char seasons[12] =
		{WINTER, WINTER, SPRING, SPRING, SPRING, SUMMER, SUMMER, SUMMER, AUTUMN, AUTUMN, AUTUMN, WINTER};
	SYSTEMTIME now;

	GetLocalTime(&now);
	ui.hour = (float) now.wHour + (float) now.wMinute / 60;
	ui.minute = now.wMinute;
	ui.season = seasons[(now.wMonth + 11) % 12];
}

/* With `ahead` the picture is shown while the workers draw the next one. */
static void draw_frame(float seconds, DWORD now, int ahead)
{
	if (ui_tick(seconds) || ui.motion || ui_stale()) {
		display_draw();
		if (ahead && pool_workers()) {
			display_later();
		}
		else {
			display_show();
		}
		app.took = (app.took * 7 + timeGetTime() - now + 4) / 8;
	}
}

/* Milliseconds from one picture to the next: short while the player acts, long behind another window. A slow computer
 * gets fewer pictures and keeps two thirds of its time. */
static DWORD pace(void)
{
	DWORD least = 33;

	if (GetForegroundWindow() != app.window) {
		least = 80;
	}
	else if (timeGetTime() - app.touched < 6000 || ui_lively()) {
		return 16;
	}
	return app.took * 3 > least ? app.took * 3 : least;
}

/* Returns 0 when the launcher has to end, with the exit code in `code`. */
static int pump(int* code)
{
	MSG message;

	while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
		if (message.message == WM_QUIT) {
			*code = (int) message.wParam;
			return 0;
		}
		if (is_input(message.message)) {
			app.touched = timeGetTime();
		}
		TranslateMessage(&message);
		DispatchMessageA(&message);
	}
	return 1;
}

/* Looks at the clock, the game and unsaved changes now and then. */
static void chores(void)
{
	static DWORD minute;
	static DWORD watched;
	DWORD now = GetTickCount();

	if (now - minute > 5000) {
		minute = now;
		read_time();
	}
	if (now - watched > 250) {
		watched = now;
		game_watch();
	}
	settings_save_due();
}

/* Draws the picture if it is due. Input arrives more often than that. Returns how long to wait for the next one. */
static DWORD draw_due(DWORD* last)
{
	DWORD due = *last + pace();
	DWORD now = timeGetTime();

	if ((int) (due - now) <= 0) {
		float seconds = (float) (now - *last) / 1000;

		*last = now;
		draw_frame(seconds, now, 0);
		due = *last + pace();
		now = timeGetTime();
	}
	return (int) (due - now) > 2 ? due - now : 2;
}

/* Draws without a pause while the player looks, if `uncapped`. */
static int run(int uncapped)
{
	LARGE_INTEGER frequency;
	LARGE_INTEGER counted; /* at the last picture without a pause */
	LARGE_INTEGER count;
	DWORD last = timeGetTime();
	int counting = 0;
	int code = 0;

	uncapped = uncapped && QueryPerformanceFrequency(&frequency);
	app.touched = last;
	while (pump(&code)) {
		DWORD wait = 250;
		int hidden;

		chores();
		hidden = IsIconic(app.window) || ui.state == STATE_RUNNING;
		sound_rest(hidden);
		if (uncapped && !hidden && ui.motion && GetForegroundWindow() == app.window) {
			uncapped = QueryPerformanceCounter(&count);
			if (uncapped) {
				DWORD now = timeGetTime();
				float seconds = (float) (now - last) / 1000;

				if (counting) {
					seconds = (float) ((double) (count.QuadPart - counted.QuadPart) / (double) frequency.QuadPart);
				}
				counted = count;
				counting = 1;
				last = now;
				draw_frame(seconds, now, 1);
				continue;
			}
		}
		counting = 0;
		display_present();
		if (hidden) {
			last = timeGetTime();
		}
		else {
			wait = draw_due(&last);
		}
		MsgWaitForMultipleObjects(0, 0, FALSE, wait, QS_ALLINPUT);
	}
	return code;
}

/* ---- The start ---- */

static const void* resource(int id, DWORD* size)
{
	HRSRC found = FindResourceA(0, MAKEINTRESOURCE(id), RT_RCDATA);
	HGLOBAL loaded = found ? LoadResource(0, found) : 0;

	*size = found ? SizeofResource(0, found) : 0;
	return loaded ? LockResource(loaded) : 0;
}

/* Windows 11 can round the corners. */
static void round_corners(void)
{
	typedef HRESULT(WINAPI * SetAttribute)(HWND, DWORD, const void*, DWORD);
	HMODULE dwm = LoadLibraryA("dwmapi.dll");
	SetAttribute set = dwm ? (SetAttribute) GetProcAddress(dwm, "DwmSetWindowAttribute") : 0;
	int round = DWMWCP_ROUND;

	if (app.window && set) {
		set(app.window, DWMWA_WINDOW_CORNER_PREFERENCE, &round, sizeof(round));
	}
}

static int make_window(void)
{
	WNDCLASSA kind;

	memset(&kind, 0, sizeof(kind));
	kind.style = CS_OWNDC | CS_DROPSHADOW; /* unknown before Windows XP */
	kind.lpfnWndProc = handle;
	kind.hInstance = GetModuleHandleA(0);
	kind.hIcon = LoadIconA(kind.hInstance, MAKEINTRESOURCE(RES_ICON));
	kind.lpszClassName = class_name;
	if (!RegisterClassA(&kind)) {
		kind.style = CS_OWNDC;
		if (!RegisterClassA(&kind)) {
			return 0;
		}
	}
	app.window = CreateWindowExA(
		WS_EX_APPWINDOW,
		class_name,
		"Europa 1400",
		WS_POPUP | WS_SYSMENU | WS_MINIMIZEBOX,
		0,
		0,
		0,
		0,
		0,
		0,
		kind.hInstance,
		0
	);
	round_corners();
	errands_open(app.window);
	return app.window != 0;
}

static int fail(const char* english, const char* german)
{
	int in_german = PRIMARYLANGID(GetUserDefaultLangID()) == LANG_GERMAN;

	MessageBoxA(0, in_german ? german : english, "Europa 1400", MB_ICONERROR);
	return 1;
}

/* Reads "--benchmark" or "--benchmark THREADS". Returns the threads, 0 for something else and -1 for a bad number. */
static int benchmark_threads(const char* command)
{
	static const char option[] = "--benchmark";
	const char* rest = command + sizeof(option) - 1;
	char* end;
	long threads;

	if (strncmp(command, option, sizeof(option) - 1) || (*rest && *rest != ' ')) {
		return 0;
	}
	if (!*rest) {
		return WORKERS_MAX + 1;
	}
	threads = strtol(rest + 1, &end, 10);
	return *end || threads < 1 || threads > WORKERS_MAX + 1 ? -1 : (int) threads;
}

static int load_pictures(void)
{
	DWORD size;
	const void* fonts = resource(RES_FONTS, &size);
	const void* pictures;

	if (!fonts || !text_load(fonts, size)) {
		return 0;
	}
	pictures = resource(RES_TOWN, &size);
	return pictures && art_open(pictures, size);
}

static void load_sounds(void)
{
	DWORD size;
	const void* sounds = resource(RES_SOUNDS, &size);

	if (sounds && sound_load(sounds, size)) {
		sound_on(ui.sound);
		sound_open();
	}
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE before, LPSTR command, int how)
{
	HWND other = FindWindowA(class_name, 0);
	int threads = benchmark_threads(command);
	BOOL animate = TRUE;
	int code;

	(void) instance;
	(void) before;
	(void) how;
	if (threads < 0) {
		return 2;
	}
	app.measuring = threads > 0;
	if (other && app.measuring) {
		fprintf(stderr, "Close the running launcher before benchmarking.\n");
		return 2;
	}
	if (other) {
		ShowWindow(other, SW_RESTORE);
		SetForegroundWindow(other);
		return 0;
	}
	CoInitialize(0);
	timeBeginPeriod(1);
	pool_open(app.measuring ? threads - 1 : WORKERS_MAX, display_present);
	ui_init();
	if (SystemParametersInfoA(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0)) {
		ui.motion = animate != 0;
	}
	if (app.measuring) {
		benchmark_ready();
	}
	else {
		config_load();
		read_time();
	}
	if (!load_pictures()) {
		return fail("The launcher is damaged.", "Der Starter ist besch\344digt.");
	}
	if (!app.measuring) {
		load_sounds();
	}
	if (!make_window() || !resize(app.measuring ? 1.0f : desktop_zoom(app.window))) {
		return fail(
			"There is not enough memory for the launcher.",
			"Der Speicher reicht f\374r den Starter nicht aus."
		);
	}
	if (!app.measuring) {
		games_search();
	}
	ui_tick(0);
	display_draw();
	ShowWindow(app.window, SW_SHOW);
	SetForegroundWindow(app.window);
	code = app.measuring ? benchmark() : run(!strcmp(command, "--uncapped"));
	sound_close();
	timeEndPeriod(1);
	return code;
}
