#include "display.h"

#include <string.h>

static struct {
	HWND window;
	HDC memory;
	HBITMAP bitmap;
	Image frame;
	Retained keep; /* what the last frame left as it was */
	HDC screen;    /* the private one of the window */
	int clipped;   /* to what the last frame changed */
	int shown;     /* the window has the frame before this one */
	int pending;
	int measuring;
	Blits blits;
} display;

int display_new(HWND window, int w, int h)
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
	if (!display.memory) {
		display.memory = CreateCompatibleDC(screen);
	}
	ReleaseDC(0, screen);
	if (!bitmap || !display.memory) {
		return 0;
	}
	SelectObject(display.memory, bitmap);
	if (display.bitmap) {
		DeleteObject(display.bitmap);
	}
	display.window = window;
	display.bitmap = bitmap;
	display.shown = 0;
	display.frame.w = w;
	display.frame.h = h;
	display.frame.px = (u32*) bits;
	return 1;
}

void display_draw(void)
{
	display.keep = ui_paint(&display.frame);
}

/* The private window DC keeps the paper clip between partial frames.
 * Restore it before Windows repaints an exposed area or the frame changes size. */
static void full_window(void)
{
	if (display.clipped) {
		SelectClipRgn(display.screen, 0);
		display.clipped = 0;
	}
}

static BOOL blit(void)
{
	HDC dc = display.screen;
	BOOL ok;

	if (!dc) {
		display.screen = dc = GetDC(display.window);
		if (!dc) {
			display.shown = 0;
			return FALSE;
		}
	}
	if (!display.shown || box_empty(&display.keep.paper)) {
		full_window();
	}
	else if (!display.clipped) {
		const Box* a = &display.keep.paper;
		const Box* b = &display.keep.above_seal;

		ExcludeClipRect(dc, a->x0, a->y0, a->x1, a->y1);
		ExcludeClipRect(dc, b->x0, b->y0, b->x1, b->y1);
		display.clipped = 1;
	}
	ok = BitBlt(dc, 0, 0, display.frame.w, display.frame.h, display.memory, 0, 0, SRCCOPY);
	display.shown = ok;
	return ok;
}

void display_show(void)
{
	blit();
}

void display_later(void)
{
	display.pending = 1;
}

/* The window thread blits the last picture as workers start the next. Finish all GDI reads
 * before the next frame reuses the bitmap. */
void display_present(void)
{
	LARGE_INTEGER start;
	LARGE_INTEGER end;
	BOOL ok;

	if (!display.pending) {
		return;
	}
	display.pending = 0;
	if (display.measuring) {
		QueryPerformanceCounter(&start);
	}
	ok = blit();
	if (!GdiFlush()) {
		display.shown = 0;
		ok = FALSE;
	}
	if (display.measuring) {
		QueryPerformanceCounter(&end);
		display.blits.ticks += (double) (end.QuadPart - start.QuadPart);
		if (ok) {
			display.blits.shown++;
		}
	}
}

void display_repaint(void)
{
	PAINTSTRUCT paint;

	full_window();
	BeginPaint(display.window, &paint);
	BitBlt(paint.hdc, 0, 0, display.frame.w, display.frame.h, display.memory, 0, 0, SRCCOPY);
	EndPaint(display.window, &paint);
}

void display_measure(void)
{
	display.measuring = 1;
}

Blits display_measured(void)
{
	Blits blits = display.blits;

	display.blits.shown = 0;
	display.blits.ticks = 0;
	return blits;
}

const Image* display_frame(void)
{
	return &display.frame;
}
