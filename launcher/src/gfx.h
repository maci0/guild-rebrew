/* Software drawing: anti-aliased paths, gradients, masks and blurs on 32-bit images. Portable C89. */
#ifndef LAUNCHER_GFX_H
#define LAUNCHER_GFX_H

#ifdef _MSC_VER
#pragma warning(disable : 4514) /* unused inline functions in the header of the SSE2 instructions */
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Pixels are premultiplied 0xAARRGGBB, the memory order of a 32-bit DIB. */
typedef struct {
	int w;
	int h;
	u32* px;
} Image;

typedef struct {
	int x0;
	int y0;
	int x1;
	int y1;
} Box;

typedef struct {
	float x;
	float y;
} Point;

typedef struct {
	float a, b, c, d, e, f;
} Matrix;

typedef struct {
	Image pixels;
	int x, y;
	float ox, oy, scale;
	u32 inner, outer;
} RadialBand;

/* The drawing state: target, clip in pixels, transform from units to pixels and the path under construction. */
typedef struct {
	Image* im;
	Box clip;
	Matrix m;
	Point* pt;
	int points;
	int point_cap;
	int* first;
	int contours;
	int contour_cap;
	Point* spare_pt;
	int spare_point_cap;
	int* spare_first;
	int spare_contour_cap;
	Point at;
	float alpha;
	float zoom; /* pixels in a unit before any transform */
	float* cells;
	int cell_cap;
	int prefix;     /* pixels to the left in the same band, for paths crossing a tile boundary */
	int rows_above; /* preceding rows of this band, for edge stepping */
	RadialBand radial;
	const Box* covered; /* optional area hidden by an opaque layer in the final image */
} Gfx;

#define PACK_RGB(r, g, b) (0xff000000u | ((u32) (r) << 16) | ((u32) (g) << 8) | (u32) (b))
#define HEX(rgb) (0xff000000u | (u32) (rgb))

void* gfx_alloc(unsigned int bytes);
/* Frees the old pixels, so `im` must start zeroed. */
int image_new(Image* im, int w, int h);
void image_free(Image* im);
void image_clear(Image* im, u32 color);
/* An `area` or `clip` of 0 means everything. */
void image_copy(Image* to, const Image* from, const Box* area);
void image_blend(Image* to, const Image* from, int x, int y, const Box* clip, float alpha);

/* True if compositing this rectangle hides every background pixel. The box must fit im. */
int image_hides_back(const Image* im, Box b);

/* Composite over a separate background. The rows must fit both back and to. */
void image_compose(Image* to, const Image* back, const Image* front, int x, int y, Box rows);

/* Blend premultiplied pixels into an already clipped span. */
void image_over_span(u32* to, const u32* from, int width);

/* Draws a picture that was made at the zoom of `g`, its corner at x, y in units, through the transform. */
void gfx_picture(Gfx* g, const Image* from, float x, float y);

/* Runs `job` for 0 to count - 1, on several processors if `gfx_pool` is set, and returns when all are done. */
typedef void (*Job)(void* data, int i);
extern void (*gfx_pool)(Job job, void* data, int count);
void gfx_each(Job job, void* data, int count);

u32 color_mix(u32 a, u32 b, float t);
u32 color_mul(u32 a, u32 b);
u32 color_alpha(u32 color, float alpha);

Box box_make(int x0, int y0, int x1, int y1);
Box box_cut(Box a, Box b);
Box box_join(Box a, Box b);
int box_empty(const Box* b);

/* Prepares ellipse vertices before any drawing jobs start. */
void gfx_prepare(void);
void gfx_begin(Gfx* g, Image* im, float zoom);
/* Begins a draw with the buffers of an initialized or zeroed context. */
void gfx_reuse(Gfx* g, Image* im, float zoom);
void gfx_end(Gfx* g);
void gfx_clip(Gfx* g, float x, float y, float w, float h);
void gfx_translate(Gfx* g, float x, float y);
void gfx_scale(Gfx* g, float x, float y);
void gfx_rotate(Gfx* g, float radians);
float gfx_zoom(const Gfx* g);

void gfx_move(Gfx* g, float x, float y);
void gfx_line(Gfx* g, float x, float y);
void gfx_quad(Gfx* g, float cx, float cy, float x, float y);
void gfx_cubic(Gfx* g, float ax, float ay, float bx, float by, float x, float y);
void gfx_rect(Gfx* g, float x, float y, float w, float h);
void gfx_round(Gfx* g, float x, float y, float w, float h, float r);
void gfx_ellipse(Gfx* g, float cx, float cy, float rx, float ry);
void gfx_hole(Gfx* g, float cx, float cy, float rx, float ry);
void gfx_arc(Gfx* g, float cx, float cy, float r, float from, float to);
void gfx_poly(Gfx* g, const float* xy, int count);

/* Each of these draws the path and empties it. */
void gfx_fill(Gfx* g, u32 color);
void gfx_fill_linear(Gfx* g, float x0, float y0, u32 c0, float x1, float y1, u32 c1);
void gfx_fill_radial(Gfx* g, float cx, float cy, float r, u32 inner, u32 outer);
void gfx_stroke(Gfx* g, float width, u32 color);
/* A pen stroke that is width0 wide at the start, width1 in the middle and width2 at the end. */
void gfx_pen(Gfx* g, float width0, float width1, float width2, u32 color);
/* Coverage of the path in a w x h byte mask instead of color. */
void gfx_mask(Gfx* g, u8* mask, int w, int h);
void gfx_stroke_mask(Gfx* g, float width, u8* mask, int w, int h);

/* Fills a rectangle of the target with a vertical gradient of `count` stops at rising y. */
void gfx_sky(Gfx* g, const float* y, const u32* color, int count, const Box* area);

/* Three box blurs, close to a gaussian. */
void mask_blur(u8* mask, int w, int h, int radius);

float noise1(float x, int seed);
float noise2(float x, float y, int seed);
u32 rnd(u32* state);
float rnd_float(u32* state, float low, float high);
float clampf(float v, float low, float high);
/* A step toward a value that ends there. */
float toward(float v, float to, float step);
float smooth(float t);
/* Repeats the range from `low` to `high` along all numbers. */
float wrap(float v, float low, float high);
/* floor() and ceil() as integers. The library functions reload the state of the FPU each time. */
int below(double v);
int above(double v);

#endif
