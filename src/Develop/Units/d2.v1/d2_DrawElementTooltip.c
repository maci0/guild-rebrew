#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern int d2_DefaultFontId;
extern char* d2_BlackTexture;
int d2_SetCurrentFont(int font);
int d2_LockSurface(char* s);
int d3_UnlockSurfaceHandle(void* obj);
int d2_RenderWrappedText();
char d3_DrawRotatedTextureQuad(char* tex, int x, int y, int a4, float sx, float sy, float alpha);
#else
extern char* d2_BlackTexture;

void d2_SelectFont(int font);
void d2_FlushQueuedQuads(int a, int b, int c);
void d2_DrawTexturedQuad(int x, int y, int w, int h, int color, float alpha);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int surf, char* text, int flags);
#endif

/* ADDRESS: GOLD 0x0046d210 */
/* ADDRESS: GOLDTL 0x00469fd0 */
/* ADDRESS: GOLDDETL 0x0045d7c0 */
/* ADDRESS: GOLDDE 0x0046d220 */
void d2_DrawElementTooltip(char* e)
{
#if defined(REBREW_GOLD)
	char* name;
	volatile int fl;
	int backdrop;
	int x;
	int y;
	int fnt;

	name = e + 0xbc;
	if (*name != 0 && !(*(int*) (e + 0x1c0) & 0x40)) {
		fl = 8;
		if (*(int*) (e + 0x50) != 0) {
			fl = 9;
		}
		if (*(int*) (e + 0x60) != 0) {
			*(int*) &fl |= 0x10;
		}
		if (*(int*) (e + 0x44) != 0) {
			*(int*) &fl |= 4;
		}
		backdrop = 0x20;
		if (*(int*) (e + 0x1c0) & 8) {
			*(int*) &fl |= backdrop;
		}
		if (*(int*) (e + 0x1cc) != -1) {
			x = *(short*) (e + 0x10) + *(int*) (e + 0x1cc);
		}
		else {
			x = *(short*) (e + 0x10);
		}
		if (*(int*) (e + 0x1d0) != -1) {
			y = *(short*) (e + 0x12) + *(int*) (e + 0x1d0);
		}
		else {
			y = *(short*) (e + 0x12) - 0x10;
		}
		fnt = *(int*) (e + 0x1bc);
		d2_SetCurrentFont(fnt != 0 ? fnt : d2_DefaultFontId + 1);
		if (*(int*) (e + 0x1c0) & backdrop) {
			d3_UnlockSurfaceHandle(*(void**) &d2_ScreenSurface);
			d3_DrawRotatedTextureQuad(
				d2_BlackTexture,
				*(short*) (e + 0x10) + *(int*) (e + 0x1c4) / 2,
				*(short*) (e + 0x12) + *(int*) (e + 0x1c8) / 2,
				0,
				(float) *(int*) (e + 0x1c4) / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				(float) *(int*) (e + 0x1c8) / (float) *(unsigned int*) (d2_BlackTexture + 0x74),
				0.5f
			);
			d2_LockSurface(*(char**) &d2_ScreenSurface);
		}
		if (*(int*) (e + 0x1c0) & 4) {
			d2_RenderWrappedText(
				*(short*) (e + 0x10) - 0x30,
				*(short*) (e + 0x12) + *(short*) (e + 0x16),
				*(int*) (e + 0x1c4) + 0x60,
				*(short*) (e + 0x16),
				d2_ScreenSurface,
				name,
				fl
			);
		}
		else {
			d2_RenderWrappedText(
				x - 0x30,
				y,
				*(int*) (e + 0x1c4) + 0x60,
				*(short*) (e + 0x16),
				d2_ScreenSurface,
				name,
				fl
			);
		}
	}
#else
	char* name;
	unsigned char fl;
	int x;
	int y;

	name = e + 0xcc;
	if (*name != 0 && !(*(int*) (e + 0x1d0) & 0x40)) {
		fl = 8;
		if (*(int*) (e + 0x60) != 0) {
			fl = 9;
		}
		if (*(int*) (e + 0x70) != 0) {
			fl |= 0x10;
		}
		if (*(int*) (e + 0x54) != 0) {
			fl |= 4;
		}
		if (*(int*) (e + 0x1d0) & 8) {
			fl |= 0x20;
		}
		x = *(int*) (e + 0x10);
		if (*(int*) (e + 0x1dc) != -1) {
			x += *(int*) (e + 0x1dc);
		}
		y = *(int*) (e + 0x14);
		if (*(int*) (e + 0x1e0) != -1) {
			y += *(int*) (e + 0x1e0);
		}
		else {
			y -= 0x10;
		}
		d2_SelectFont(*(int*) (e + 0x1cc) != 0 ? *(int*) (e + 0x1cc) : d2_DefaultFont + 1);
		if (*(int*) (e + 0x1d0) & 0x20) {
			d2_FlushQueuedQuads(0, 0, 0);
			d2_DrawTexturedQuad(
				*(int*) (e + 0x10),
				*(int*) (e + 0x14),
				*(int*) (e + 0x1d4),
				*(int*) (e + 0x1d8),
				*(int*) (d2_BlackTexture + 0x50),
				0.5f
			);
		}
		if (*(int*) (e + 0x1d0) & 4) {
			d2_DrawWordWrappedText(
				*(int*) (e + 0x10) - 0x30,
				*(int*) (e + 0x14) + *(int*) (e + 0x1c),
				*(int*) (e + 0x1d4) + 0x60,
				*(int*) (e + 0x1c),
				d2_ScreenSurface,
				name,
				fl
			);
		}
		else {
			d2_DrawWordWrappedText(
				x - 0x30,
				y,
				*(int*) (e + 0x1d4) + 0x60,
				*(int*) (e + 0x1c),
				d2_ScreenSurface,
				name,
				fl
			);
		}
	}
#endif
}
