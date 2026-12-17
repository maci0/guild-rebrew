/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct {
	unsigned char r;
	unsigned char g;
	unsigned char b;
} Rgb5b52;

/* SIZE 0x1c */
typedef struct {
	int type;
	char pad4[0x18];
} Cell5b52;

typedef struct {
	char pad0[0x20];
	int n;
	Cell5b52* cells;
	unsigned char* data;
} Map5b52;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int ch_UpdateCharactersEnabled;
extern char str_misc_ShowSupermap[];

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
int main_RunFrameLoop(void*, int);
void d2_SetForm(int, int);
void d2_DestroyForm(int);
void d2_Plot(int, int, unsigned char, unsigned char, unsigned char);

/* ADDRESS: GOLDTL 0x005b5290 */
void d2_ShowSupermap(Map5b52* m, int x0, int y0, int x1, int y1)
{
	int frame;
	int h;
	Rgb5b52 pal[256];
	int x;
	int y;
	int c;
	int type;
	int v;
	int k;

	frame = 0;
	h = d2_LoadForm(0, 0, str_misc_ShowSupermap);
	d2_CenterForm(h, 3);
	tb_TimerPaused = 1;
	ch_UpdateCharactersEnabled = 0;
	while (main_RunFrameLoop((void*) d2_ShowSupermap, 0x277c7) != 0) {
		d2_SetForm(h, 1);
		if (m != 0) {
			if (frame % 8 == 0) {
				for (c = 0; c < 256; c++) {
					pal[c].r = c;
					pal[c].g = c;
					pal[c].b = c;
				}
				for (y = 0; y < m->n; y++) {
					for (x = 0; x < m->n; x++) {
						c = m->data[m->n * y + x];
						type = m->cells[m->n * y + x].type;
						if (type == 0 || type == 10 || type == 13) {
							v = pal[c].r + 0x20;
							if (v > 0xff) {
								k = 0xff;
							}
							else {
								k = v;
							}
							if (type != 13) {
								d2_Plot(x, y, k, 0, 0);
							}
							else {
								d2_Plot(x, y, k, 0, 0xff);
							}
						}
						else if (type == 11 || type == 12) {
							v = pal[c].r + 0x20;
							if (v > 0xff) {
								k = 0xff;
							}
							else {
								k = v;
							}
							if (type == 12) {
								d2_Plot(x, y, 0, k, 0);
							}
							else {
								d2_Plot(x, y, 0x60, k, 0);
							}
						}
						else {
							d2_Plot(x, y, pal[c].r, pal[c].g, pal[c].b);
						}
					}
				}
				d2_Plot(x0, y0, 0xff, 0xff, 0xff);
				d2_Plot(x1, y1, 0xff, 0xff, 0xff);
				frame++;
			}
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	}
	d2_DestroyForm(h);
	tb_TimerPaused = 0;
	ch_UpdateCharactersEnabled = 1;
}

