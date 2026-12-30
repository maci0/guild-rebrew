/* The window of the launcher and everything between it and Windows. */
#include "art.h"
#include "scene.h"
#include "sound.h"
#include "text.h"
#include "win.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNITS_W 1200
#define UNITS_H 720
#define WM_FOUND (WM_APP + 1)
#define WORKERS_MAX 15
#define RES_ICON 1
#define RES_FONTS 10
#define RES_TOWN 11
#define RES_SOUNDS 12

static const char class_name[] = "GuildLauncher";

static struct {
	HWND window;
	HDC memory;
	HDC screen;
	int clipped;
	HBITMAP bitmap;
	Image frame;
	Retained keep;
	int shown;
	float zoom;
	int inside;
	int dirty; /* the player changed something that is not on disk yet */
	DWORD dirty_at;
	int dragging;
	POINT grab;
	HANDLE game;
	DWORD game_id;
	DWORD game_at;
	int minimized; /* by the launcher, while the game runs */
	int quiet;     /* nobody looks: do not draw */
	DWORD touched; /* the last time the player did something */
	DWORD took;    /* milliseconds for a picture, on average */
	int measuring;
	int pending;
	int submitted;
	double blit;
} app;

/* Threads that share the drawing. */

static struct {
	HANDLE go;
	HANDLE done;
	int workers;
	Job job;
	void* data;
	int count;
	LONG available;
	LONG remaining;
	LONG awake;
} pool;

/* Only a successful claim lets a worker read the current pass. A late
 * wakeup can take work from the next pass or go straight back to sleep. */
static int work(void)
{
	int finished = 0;

	for (;;) {
		LONG left = InterlockedDecrement(&pool.available);

		if (left < 0) {
			return finished;
		}
		pool.job(pool.data, pool.count - 1 - (int) left);
		finished++;
	}
}

static DWORD WINAPI worker(void* unused)
{
	(void) unused;
	for (;;) {
		int finished;

		WaitForSingleObject(pool.go, INFINITE);
		finished = work();
		InterlockedDecrement(&pool.awake);
		if (finished && InterlockedExchangeAdd(&pool.remaining, -finished) == finished) {
			SetEvent(pool.done);
		}
	}
}

static void present(void);

static void dispatch(Job job, void* data, int count, int first)
{
	int jobs = first ? count : count - 1;
	int n = jobs < pool.workers ? jobs : pool.workers;
	int finished;

	if (n < 1) {
		if (count == 1) {
			job(data, 0);
		}
		return;
	}
	pool.job = job;
	pool.data = data;
	pool.count = count;
	/* The window thread holds one extra count until it is ready to wait.
	 * Publish the jobs only after the pass and its counter are set up. */
	pool.remaining = count + 1;
	InterlockedExchange(&pool.available, count);
	/* The window thread alone adds permits. Count outstanding wakeups
	 * as well as workers already running to bound the semaphore. */
	n -= InterlockedExchangeAdd(&pool.awake, 0);
	if (n > 0) {
		InterlockedExchangeAdd(&pool.awake, n);
		ReleaseSemaphore(pool.go, n, 0);
	}
	if (first) {
		present();
	}
	finished = work() + 1;
	if (InterlockedExchangeAdd(&pool.remaining, -finished) != finished) {
		WaitForSingleObject(pool.done, INFINITE);
	}
}

static void share(Job job, void* data, int count)
{
	dispatch(job, data, count, 0);
}

static void share_first(Job job, void* data, int count)
{
	dispatch(job, data, count, 1);
}

static void pool_open(int limit)
{
	SYSTEM_INFO info;
	DWORD id;
	int i;

	GetSystemInfo(&info);
	pool.go = CreateSemaphoreA(0, 0, WORKERS_MAX, 0);
	pool.done = CreateEventA(0, FALSE, FALSE, 0);
	if (!pool.go || !pool.done) {
		return;
	}
	for (i = 1; i < (int) info.dwNumberOfProcessors && i <= limit; i++) {
		HANDLE thread = CreateThread(0, 0, worker, 0, 0, &id);

		if (!thread) {
			break;
		}
		CloseHandle(thread);
		pool.workers++;
	}
	if (pool.workers) {
		gfx_pool = share;
		scene_first_pass = share_first;
	}
}

/* The window. */

static const void* resource(int id, DWORD* size)
{
	HRSRC found = FindResourceA(0, MAKEINTRESOURCE(id), RT_RCDATA);
	HGLOBAL loaded = found ? LoadResource(0, found) : 0;

	*size = found ? SizeofResource(0, found) : 0;
	return loaded ? LockResource(loaded) : 0;
}

static int frame_new(int w, int h)
{
	BITMAPINFO info;
	void* bits = 0;
	HDC screen = GetDC(0);
	HBITMAP bitmap;

	memset(&info, 0, sizeof(info));
	info.bmiHeader.biSize = sizeof(info.bmiHeader);
	info.bmiHeader.biWidth = w;
	info.bmiHeader.biHeight = -h;
	info.bmiHeader.biPlanes = 1;
	info.bmiHeader.biBitCount = 32;
	bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, 0, 0);
	if (!app.memory) {
		app.memory = CreateCompatibleDC(screen);
	}
	ReleaseDC(0, screen);
	if (!bitmap || !app.memory) {
		return 0;
	}
	SelectObject(app.memory, bitmap);
	if (app.bitmap) {
		DeleteObject(app.bitmap);
	}
	app.bitmap = bitmap;
	app.shown = 0;
	app.frame.w = w;
	app.frame.h = h;
	app.frame.px = (u32*) bits;
	return 1;
}

static int dots_per_inch(void)
{
	typedef UINT(WINAPI * Dpi)(HWND);
	Dpi of_window = (Dpi) GetProcAddress(GetModuleHandleA("user32.dll"), "GetDpiForWindow");
	HDC screen;
	int dpi;

	if (of_window && app.window) {
		dpi = (int) of_window(app.window);
		if (dpi > 0) {
			return dpi;
		}
	}
	screen = GetDC(0);
	dpi = GetDeviceCaps(screen, LOGPIXELSY);
	ReleaseDC(0, screen);
	return dpi > 0 ? dpi : 96;
}

/* The desktop without the task bar, on the screen that has the window. */
static RECT work_area(void)
{
	/* MONITORINFO and its functions came with Windows 98, after these headers. */
	typedef struct {
		DWORD size;
		RECT all;
		RECT work;
		DWORD flags;
	} Screen;
	typedef HANDLE(WINAPI * From)(HWND, DWORD);
	typedef BOOL(WINAPI * Info)(HANDLE, Screen*);
	HMODULE user = GetModuleHandleA("user32.dll");
	From from = (From) GetProcAddress(user, "MonitorFromWindow");
	Info info = (Info) GetProcAddress(user, "GetMonitorInfoA");
	Screen screen;
	RECT area;

	screen.size = sizeof(screen);
	if (from && info && app.window && info(from(app.window, 2), &screen)) { /* MONITOR_DEFAULTTONEAREST */
		return screen.work;
	}
	SystemParametersInfoA(SPI_GETWORKAREA, 0, &area, 0);
	return area;
}

/* As large as the letters of the desktop ask for, larger on a wide screen, and never larger than the screen. */
static float best_zoom(void)
{
	RECT area = work_area();
	float w = (float) (area.right - area.left);
	float h = (float) (area.bottom - area.top);
	float zoom = (float) dots_per_inch() / 96;
	float roomy = h * 0.875f / UNITS_H;
	float most = w / UNITS_W < h / UNITS_H ? w / UNITS_W : h / UNITS_H;

	if (zoom < roomy) {
		zoom = roomy;
	}
	if (zoom > most) {
		zoom = most;
	}
	zoom = (float) ((int) (zoom * 8 + 0.01f)) / 8;
	return zoom < 0.5f ? 0.5f : zoom > 2.5f ? 2.5f : zoom;
}

static int resize(float zoom)
{
	RECT area = work_area();
	int w = (int) (UNITS_W * zoom + 0.5f);
	int h = (int) (UNITS_H * zoom + 0.5f);

	if (!frame_new(w, h) || !ui_zoom(zoom)) {
		return 0;
	}
	app.zoom = zoom;
	SetWindowPos(
		app.window,
		0,
		area.left + (area.right - area.left - w) / 2,
		area.top + (area.bottom - area.top - h) / 2,
		w,
		h,
		SWP_NOZORDER | SWP_NOACTIVATE
	);
	return 1;
}

/* The private window DC keeps the paper clip between partial frames.
 * Restore it before Windows repaints an exposed area or the frame changes size. */
static void full_window(void)
{
	if (app.clipped) {
		SelectClipRgn(app.screen, 0);
		app.clipped = 0;
	}
}

static BOOL show(void)
{
	HDC dc = app.screen;
	BOOL ok;

	if (!dc) {
		app.screen = dc = GetDC(app.window);
		if (!dc) {
			app.shown = 0;
			return FALSE;
		}
	}
	if (!app.shown || box_empty(&app.keep.paper)) {
		full_window();
	}
	else if (!app.clipped) {
		const Box* a = &app.keep.paper;
		const Box* b = &app.keep.above_seal;

		ExcludeClipRect(dc, a->x0, a->y0, a->x1, a->y1);
		ExcludeClipRect(dc, b->x0, b->y0, b->x1, b->y1);
		app.clipped = 1;
	}
	ok = BitBlt(dc, 0, 0, app.frame.w, app.frame.h, app.memory, 0, 0, SRCCOPY);
	app.shown = ok;
	return ok;
}

/* The window thread blits the last picture as workers start the next. Finish all GDI reads
 * before the next frame reuses the bitmap. */
static void present(void)
{
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	BOOL ok;

	if (!app.pending) {
		return;
	}
	app.pending = 0;
	if (app.measuring) {
		QueryPerformanceCounter(&start);
	}
	ok = show();
	if (!GdiFlush()) {
		app.shown = 0;
		ok = FALSE;
	}
	if (app.measuring) {
		QueryPerformanceCounter(&end);
		app.blit += (double) (end.QuadPart - start.QuadPart);
		if (ok) {
			app.submitted++;
		}
	}
}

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

/* The games. */

typedef struct {
	int count;
	Game game[GAMES_MAX];
	char folders[GAMES_MAX * MAX_PATH + 1];
} Found;

static DWORD WINAPI search(void* data)
{
	Found* found = (Found*) data;

	found->count = game_find(found->game, GAMES_MAX, found->folders);
	if (!PostMessageA(app.window, WM_FOUND, 0, (LPARAM) found)) {
		free(found);
	}
	return 0;
}

static void find_games(void)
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

static void games_found(Found* found)
{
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

static void add_folder(void)
{
	char folder[MAX_PATH];
	char title[200];
	BROWSEINFOA ask;
	LPITEMIDLIST picked;
	IMalloc* shell;
	Game game;

	memset(&ask, 0, sizeof(ask));
	ask.hwndOwner = app.window;
	ask.lpszTitle = from_utf8(title, sizeof(title), strings[S_ADD][ui.german], CP_ACP);
	ask.ulFlags = BIF_RETURNONLYFSDIRS | 0x0040; /* BIF_NEWDIALOGSTYLE */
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
	find_games();
}

static void save(void)
{
	app.dirty = 0;
	config_save();
	if (!ui.games) {
		return;
	}
	if (!config_write_game()) {
		ui_notice(S_E_WRITE, 1);
	}
}

static void play(void)
{
	int wrong;

	if (app.dirty) {
		save();
	}
	wrong = game_start(&app.game, &app.game_id);
	if (wrong >= 0) {
		ui_notice(wrong, 1);
		sound_play(SOUND_ERROR, 1, 0);
		return;
	}
	app.game_at = GetTickCount();
	ui.state = STATE_STARTING;
	ui_changed();
}

static BOOL CALLBACK game_window(HWND window, LPARAM found)
{
	DWORD id;
	RECT r;

	GetWindowThreadProcessId(window, &id);
	if (id != app.game_id || !IsWindowVisible(window) || !GetWindowRect(window, &r) || r.right - r.left < 300) {
		return TRUE;
	}
	*(int*) found = 1;
	return FALSE;
}

/* Steps aside once the game has a window, and comes back when it ends. */
static void watch_game(void)
{
	int shown = 0;

	if (!app.game) {
		return;
	}
	if (WaitForSingleObject(app.game, 0) == WAIT_OBJECT_0) {
		DWORD code = 0;

		GetExitCodeProcess(app.game, &code);
		CloseHandle(app.game);
		app.game = 0;
		if (ui.state == STATE_STARTING && GetTickCount() - app.game_at < 5000) {
			ui_notice(S_E_START, 1);
		}
		ui.state = STATE_IDLE;
		if (app.minimized) {
			app.minimized = 0;
			ShowWindow(app.window, SW_RESTORE);
			SetForegroundWindow(app.window);
		}
		config_read_game();
		ui_changed();
		return;
	}
	if (ui.state == STATE_STARTING) {
		EnumWindows(game_window, (LPARAM) &shown);
		if ((shown && GetTickCount() - app.game_at > 2500) || GetTickCount() - app.game_at > 30000) {
			ui.state = STATE_RUNNING;
			ui_changed();
			if (shown && !IsIconic(app.window)) {
				app.minimized = 1;
				ShowWindow(app.window, SW_MINIMIZE);
			}
		}
	}
}

/* The five letters and digits of the seal fit the system code page. */
static int copy_code(void)
{
	const char* code = ui_rules_code();
	HGLOBAL data = GlobalAlloc(GMEM_MOVEABLE, strlen(code) + 1);
	char* out = data ? (char*) GlobalLock(data) : 0;
	int ok = 0;

	if (out) {
		strcpy(out, code);
		GlobalUnlock(data);
		if (OpenClipboard(app.window)) {
			ok = EmptyClipboard() && SetClipboardData(CF_TEXT, data) != NULL;
			CloseClipboard();
		}
	}
	if (!ok && data) {
		GlobalFree(data);
	}
	return ok;
}

static void obey(Command command)
{
	char path[MAX_PATH];

	switch (command) {
	case CMD_COPY_CODE:
		ui_copy_result(copy_code());
		break;
	case CMD_PLAY:
		play();
		break;
	case CMD_ADD:
		add_folder();
		break;
	case CMD_SEARCH:
		find_games();
		break;
	case CMD_OPEN:
		from_utf8(path, sizeof(path), ui.game[ui.target].folder, CP_ACP);
		ShellExecuteA(app.window, "open", path, 0, 0, SW_SHOWNORMAL);
		break;
	case CMD_FORGET:
		config_forget(from_utf8(path, sizeof(path), ui.game[ui.target].folder, CP_ACP));
		save();
		find_games();
		break;
	case CMD_SELECT:
		config_read_game();
		ui_changed();
		/* fall through */
	case CMD_SAVE:
		sound_on(ui.sound);
		app.dirty = 1;
		app.dirty_at = GetTickCount();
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

static void paste(void)
{
	HANDLE data;
	const char* text;
	char utf8[256];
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
		obey(ui_type(to_utf8(utf8, sizeof(utf8), line, CP_ACP)));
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

static LRESULT CALLBACK handle(HWND window, UINT message, WPARAM w, LPARAM l)
{
	float x = (float) (short) LOWORD(l) / (app.zoom > 0 ? app.zoom : 1);
	float y = (float) (short) HIWORD(l) / (app.zoom > 0 ? app.zoom : 1);
	PAINTSTRUCT paint;

	if (app.measuring && ((message >= WM_MOUSEFIRST && message <= WM_MOUSELAST) ||
						  (message >= WM_KEYFIRST && message <= WM_KEYLAST) || message == WM_MOUSELEAVE)) {
		return 0;
	}
	/* A message may replace the bitmap, open a dialog or close the window. */
	if (!app.measuring) {
		present();
	}
	switch (message) {
	case WM_PAINT:
		full_window();
		BeginPaint(window, &paint);
		BitBlt(paint.hdc, 0, 0, app.frame.w, app.frame.h, app.memory, 0, 0, SRCCOPY);
		EndPaint(window, &paint);
		return 0;
	case WM_ERASEBKGND:
		return 1;
	case WM_MOUSEMOVE:
		if (app.dragging) {
			drag();
			return 0;
		}
		if (!app.inside) {
			TRACKMOUSEEVENT track;

			track.cbSize = sizeof(track);
			track.dwFlags = TME_LEAVE;
			track.hwndTrack = window;
			track.dwHoverTime = 0;
			_TrackMouseEvent(&track);
			app.inside = 1;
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
			HCURSOR hand = ui_hot() ? LoadCursorA(0, MAKEINTRESOURCE(32649)) : 0; /* IDC_HAND */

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
			char local[2];
			char utf8[8];

			local[0] = (char) w;
			local[1] = 0;
			obey(ui_type(to_utf8(utf8, sizeof(utf8), local, CP_ACP)));
		}
		return 0;
	case WM_FOUND:
		games_found((Found*) l);
		return 0;
	case WM_DISPLAYCHANGE:
	case 0x02e0: /* WM_DPICHANGED */
		if (!app.measuring && app.zoom > 0 && best_zoom() != app.zoom && !IsIconic(window)) {
			resize(best_zoom());
		}
		return 0;
	case WM_CLOSE:
		if (!app.measuring) {
			if (app.dirty) {
				save();
			}
			config_save();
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

static int make_window(void)
{
	typedef HRESULT(WINAPI * Attribute)(HWND, DWORD, const void*, DWORD);
	HMODULE dwm;
	WNDCLASSA kind;
	int round = 2;

	memset(&kind, 0, sizeof(kind));
	kind.style = CS_OWNDC | 0x00020000; /* CS_DROPSHADOW, unknown before Windows XP */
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
	dwm = LoadLibraryA("dwmapi.dll");
	if (app.window && dwm) {
		Attribute set = (Attribute) GetProcAddress(dwm, "DwmSetWindowAttribute");

		if (set) {
			set(app.window, 33, &round, sizeof(round)); /* DWMWA_WINDOW_CORNER_PREFERENCE */
		}
	}
	return app.window != 0;
}

static void draw_frame(float seconds, DWORD now, int fast)
{
	if (ui_tick(seconds) || ui.motion || ui_stale()) {
		app.keep = ui_paint(&app.frame);
		if (fast && pool.workers) {
			app.pending = 1;
		}
		else {
			show();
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

static int run(int uncapped)
{
	DWORD last = timeGetTime();
	DWORD minute = GetTickCount();
	DWORD watched = 0;
	LARGE_INTEGER frequency;
	LARGE_INTEGER frame_at;
	int fast = uncapped && QueryPerformanceFrequency(&frequency);
	int was_fast = 0;
	MSG message;

	app.touched = last;
	for (;;) {
		DWORD wait = 250;
		int hidden;

		while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
			if (message.message == WM_QUIT) {
				return (int) message.wParam;
			}
			if ((message.message >= WM_MOUSEFIRST && message.message <= WM_MOUSELAST) ||
				(message.message >= WM_KEYFIRST && message.message <= WM_KEYLAST)) {
				app.touched = timeGetTime();
			}
			TranslateMessage(&message);
			DispatchMessageA(&message);
		}
		if (GetTickCount() - minute > 5000) {
			minute = GetTickCount();
			read_time();
		}
		if (GetTickCount() - watched > 250) {
			watched = GetTickCount();
			watch_game();
		}
		if (app.dirty && GetTickCount() - app.dirty_at > 700) {
			save();
		}
		hidden = IsIconic(app.window) || ui.state == STATE_RUNNING;
		sound_rest(hidden);
		if (fast && !hidden && ui.motion && GetForegroundWindow() == app.window) {
			LARGE_INTEGER now;

			if (!QueryPerformanceCounter(&now)) {
				fast = 0;
			}
			else {
				DWORD tick = timeGetTime();
				float seconds =
					was_fast ? (float) ((double) (now.QuadPart - frame_at.QuadPart) / (double) frequency.QuadPart)
							 : (float) (tick - last) / 1000;

				frame_at = now;
				was_fast = 1;
				last = tick;
				draw_frame(seconds, tick, 1);
				continue;
			}
		}
		was_fast = 0;
		present();
		if (!hidden) {
			/* Input arrives more often than pictures are due. */
			DWORD due = last + pace();
			DWORD now = timeGetTime();

			if ((int) (due - now) <= 0) {
				float seconds = (float) (now - last) / 1000;

				last = now;
				draw_frame(seconds, now, 0);
				due = last + pace();
				now = timeGetTime();
			}
			wait = (int) (due - now) > 2 ? due - now : 2;
		}
		else {
			last = timeGetTime();
		}
		MsgWaitForMultipleObjects(0, 0, FALSE, wait, QS_ALLINPUT);
	}
}

static int fail(const char* english, const char* german)
{
	int which = (GetUserDefaultLangID() & 0x3ff) == LANG_GERMAN;

	MessageBoxA(0, which ? german : english, "Europa 1400", MB_ICONERROR);
	return 1;
}

static int benchmark(void)
{
	enum {
		WARMUP = 120,
		FRAMES = 300
	};
	LARGE_INTEGER frequency;
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	double elapsed = 0;
	u32 pixels = 2166136261u;
	int i;

	if (!QueryPerformanceFrequency(&frequency)) {
		return 2;
	}
	for (i = -WARMUP; i < FRAMES; i++) {
		MSG message;

		while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
			if (message.message == WM_QUIT) {
				return 2;
			}
			DispatchMessageA(&message);
		}
		if (i == 0) {
			if (app.submitted != WARMUP) {
				return 2;
			}
			app.blit = 0;
			app.submitted = 0;
		}
		QueryPerformanceCounter(&start);
		ui_tick(1.0f / 60);
		app.keep = ui_paint(&app.frame);
		app.pending = 1;
		/* Drain both batches so every timed frame includes its presentation. */
		if (!pool.workers || i == -1 || i == FRAMES - 1) {
			present();
		}
		QueryPerformanceCounter(&end);
		if (i >= 0) {
			elapsed += (double) (end.QuadPart - start.QuadPart);
		}
	}
	if (app.submitted != FRAMES) {
		return 2;
	}
	for (i = 0; i < app.frame.w * app.frame.h; i++) {
		pixels = (pixels ^ app.frame.px[i]) * 16777619u;
	}
	printf(
		"%d x %d, %d render thread(s), %d frames: %.2f us total (includes %.2f us blit), %.2f frames/s, pixels %08lx\n",
		app.frame.w,
		app.frame.h,
		pool.workers + 1,
		FRAMES,
		elapsed * 1e6 / ((double) frequency.QuadPart * FRAMES),
		app.blit * 1e6 / ((double) frequency.QuadPart * FRAMES),
		(double) frequency.QuadPart * FRAMES / elapsed,
		(unsigned long) pixels
	);
	return 0;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE before, LPSTR command, int how)
{
	const void* data;
	DWORD size;
	BOOL animate = TRUE;
	HWND other = FindWindowA(class_name, 0);
	int measure = !strncmp(command, "--benchmark", 11) && (command[11] == ' ' || !command[11]);
	int limit = WORKERS_MAX;
	int code;

	(void) instance;
	(void) before;
	(void) how;
	app.measuring = measure;
	if (measure && command[11]) {
		char* end;
		long threads = strtol(command + 12, &end, 10);

		if (*end || threads < 1 || threads > WORKERS_MAX + 1) {
			return 2;
		}
		limit = (int) threads - 1;
	}
	if (other) {
		if (measure) {
			fprintf(stderr, "Close the running launcher before benchmarking.\n");
			return 2;
		}
		ShowWindow(other, SW_RESTORE);
		SetForegroundWindow(other);
		return 0;
	}
	CoInitialize(0);
	timeBeginPeriod(1);
	pool_open(limit);
	ui_init();
	if (SystemParametersInfoA(0x1042, 0, &animate, 0)) { /* SPI_GETCLIENTAREAANIMATION */
		ui.motion = animate != 0;
	}
	if (measure) {
		ui.motion = 1;
		ui.hour = 14;
		ui.minute = 0;
		ui.season = WINTER;
	}
	else {
		config_load();
		read_time();
	}
	data = resource(RES_FONTS, &size);
	if (!data || !text_load(data, size)) {
		return fail("The launcher is damaged.", "Der Starter ist besch\344digt.");
	}
	data = resource(RES_TOWN, &size);
	if (!data || !art_open(data, size)) {
		return fail("The launcher is damaged.", "Der Starter ist besch\344digt.");
	}
	data = resource(RES_SOUNDS, &size);
	if (!measure && data && sound_load(data, size)) {
		sound_on(ui.sound);
		sound_open();
	}
	if (!make_window() || !resize(measure ? 1.0f : best_zoom())) {
		return fail(
			"There is not enough memory for the launcher.",
			"Der Speicher reicht f\374r den Starter nicht aus."
		);
	}
	ui.searching = 0;
	if (!measure) {
		find_games();
	}
	ui_tick(0);
	app.keep = ui_paint(&app.frame);
	ShowWindow(app.window, SW_SHOW);
	SetForegroundWindow(app.window);
	code = measure ? benchmark() : run(!strcmp(command, "--uncapped"));
	sound_close();
	timeEndPeriod(1);
	return code;
}
