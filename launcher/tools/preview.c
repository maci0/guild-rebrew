/* Draws the launcher on the build host and writes a PPM, to review the design without Windows.
 *
 *   preview FONTS OUT.ppm [word ...]
 *
 * Words run in order: zoom=1.5 page=1 german=1 hour=21.5 season=3 lang=1 edition=1 games=2 fixes=all|none
 * mouse=X,Y press click=X,Y tab=3 key=enter type=TEXT wheel=-3 state=1 notice=N wait=SECONDS frames=N (times them) */
#include "../src/art.h"
#include "../src/text.h"
#include "../src/ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef THREADS
#include <pthread.h>

static struct {
	Job job;
	void* data;
	int count;
	int next;
	pthread_mutex_t lock;
} pool = {0, 0, 0, 0, PTHREAD_MUTEX_INITIALIZER};

static void* work(void* unused)
{
	for (;;) {
		int i;

		pthread_mutex_lock(&pool.lock);
		i = pool.next++;
		pthread_mutex_unlock(&pool.lock);
		if (i >= pool.count) {
			return unused;
		}
		pool.job(pool.data, i);
	}
}

/* Finds data that threads must not share: build with -DTHREADS -pthread -fsanitize=thread. */
static void share(Job job, void* data, int count)
{
	pthread_t thread[THREADS];
	int i;

	pool.job = job;
	pool.data = data;
	pool.count = count;
	pool.next = 0;
	for (i = 0; i < THREADS; i++) {
		pthread_create(thread + i, 0, work, 0);
	}
	for (i = 0; i < THREADS; i++) {
		pthread_join(thread[i], 0);
	}
}
#endif

static Image frame;

static void game(int i, const char* folder, int language, int shop, int known)
{
	static const int modules[2][2] = {{FIX_GOLDTL, FIX_GOLD}, {FIX_GOLDDETL, FIX_GOLDDE}};
	Game* g = ui.game + i;

	memset(g, 0, sizeof(*g));
	strcpy(g->folder, folder);
	strcpy(g->exe[0], "tl.exe");
	strcpy(g->exe[1], "classic.exe");
	g->module[0] = known ? modules[language][0] : -1;
	g->module[1] = known ? modules[language][1] : -1;
	g->language = language;
	g->shop = shop;
}

static void set_games(int n)
{
	ui.games = n;
	ui.chosen[0] = n > 0 ? 0 : -1;
	ui.chosen[1] = n > 1 ? 1 : -1;
	game(0, "C:\\GOG Games\\The Guild Gold Edition", ENGLISH, SHOP_GOG, 1);
	game(1, "C:\\GOG Games\\Die Gilde Gold-Edition", GERMAN, SHOP_GOG, 1);
	game(2, "D:\\SteamLibrary\\steamapps\\common\\Europa 1400 Gold", ENGLISH, SHOP_STEAM, 0);
	ui.game[1].broken_paths = 1;
	ui.game[2].by_hand = 1;
	ui_changed();
}

static void run(float seconds)
{
	for (; seconds > 0; seconds -= 0.033f) {
		ui_tick(0.033f);
		ui_paint(&frame);
	}
}

static void word(const char* w)
{
	const char* v = strchr(w, '=');
	float x = 0;
	float y = 0;
	int i;

	v = v ? v + 1 : "";
	sscanf(v, "%f,%f", &x, &y);
	if (!strncmp(w, "zoom", 4)) {
		image_new(&frame, (int) (1200 * x + 0.5f), (int) (720 * x + 0.5f));
		ui_zoom(x);
	}
	else if (!strncmp(w, "page", 4)) {
		ui_mouse(150, 80);
		while (ui.page != atoi(v)) {
			ui_key(KEY_NEXT_PAGE);
		}
		ui_mouse_leave();
	}
	else if (!strncmp(w, "german", 6)) {
		ui.german = atoi(v);
		ui_zoom((float) frame.w / 1200);
	}
	else if (!strncmp(w, "hour", 4)) {
		ui.hour = x;
		ui.minute = (int) ((x - (int) x) * 60);
	}
	else if (!strncmp(w, "season", 6)) {
		ui.season = atoi(v);
	}
	else if (!strncmp(w, "lang", 4)) {
		ui.language = atoi(v);
	}
	else if (!strncmp(w, "edition", 7)) {
		ui.edition = atoi(v);
	}
	else if (!strncmp(w, "games", 5)) {
		set_games(atoi(v));
	}
	else if (!strncmp(w, "fixes", 5)) {
		for (i = 0; i < fix_count; i++) {
			ui.fix_on[i] = (unsigned char) !strcmp(v, "all");
		}
	}
	else if (!strncmp(w, "mouse", 5)) {
		ui_mouse(x, y);
	}
	else if (!strncmp(w, "press", 5)) {
		ui_press();
	}
	else if (!strncmp(w, "click", 5)) {
		ui_mouse(x, y);
		ui_press();
		printf("command %d\n", (int) ui_release());
	}
	else if (!strncmp(w, "tab", 3)) {
		for (i = 0; i < atoi(v); i++) {
			ui_key(KEY_TAB);
		}
	}
	else if (!strncmp(w, "type", 4)) {
		ui_type(v);
	}
	else if (!strncmp(w, "wheel", 5)) {
		ui_wheel(x);
	}
	else if (!strncmp(w, "state", 5)) {
		ui.state = atoi(v);
	}
	else if (!strncmp(w, "notice", 6)) {
		ui_notice(atoi(v), 1);
	}
	else if (!strncmp(w, "wait", 4)) {
		run(x);
	}
	else if (!strncmp(w, "frames", 6)) {
		clock_t from = clock();

		for (i = 0; i < atoi(v); i++) {
			ui_tick(0.033f);
			ui_paint(&frame);
		}
		printf("%.2f ms for a frame\n", 1000.0 * (double) (clock() - from) / CLOCKS_PER_SEC / atoi(v));
	}
	ui_changed();
}

static int open_town(const char* path)
{
	FILE* f = fopen(path, "rb");
	long size;
	u8* data;

	if (!f) {
		return 0;
	}
	fseek(f, 0, SEEK_END);
	size = ftell(f);
	rewind(f);
	data = (u8*) malloc((size_t) size);
	if (!data || fread(data, 1, (size_t) size, f) != (size_t) size) {
		fclose(f);
		return 0;
	}
	fclose(f);
	return art_open(data, (u32) size);
}

int main(int argc, char** argv)
{
	static u8 fonts[600000];
	unsigned int size;
	FILE* f;
	int i;

	if (argc < 3 || (f = fopen(argv[1], "rb")) == 0) {
		fprintf(stderr, "usage: preview FONTS OUT.ppm [word ...]\n");
		return 2;
	}
	size = (unsigned int) fread(fonts, 1, sizeof(fonts), f);
	fclose(f);
#ifdef THREADS
	gfx_pool = share;
#endif
	ui_init();
	if (!text_load(fonts, size)) {
		return 1;
	}
	if (!open_town("res/town.bin")) {
		fprintf(stderr, "preview: no town\n");
		return 1;
	}
	word("zoom=1");
	set_games(2);
	if (argc < 4 || strcmp(argv[3], "fall") != 0) {
		ui_tick(0.001f);
		ui_key(KEY_ESCAPE);
		ui_tick(0.001f);
	}
	for (i = 3; i < argc; i++) {
		word(argv[i]);
	}
	run(1.6f);
	f = fopen(argv[2], "wb");
	if (!f) {
		return 1;
	}
	fprintf(f, "P6 %d %d 255\n", frame.w, frame.h);
	for (i = 0; i < frame.w * frame.h; i++) {
		fputc((int) (frame.px[i] >> 16 & 255), f);
		fputc((int) (frame.px[i] >> 8 & 255), f);
		fputc((int) (frame.px[i] & 255), f);
	}
	fclose(f);
	ui_free();
	image_free(&frame);
	return 0;
}
