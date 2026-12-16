#if defined(REBREW_GOLD)
typedef struct {
	int f0;
	char pad4[0x18];
	int f1c;
	int f20;
	char pad24[0x1c];
} req40;

typedef struct {
	char pad0[4];
	int f4;
	int f8;
} res_small;

res_small* gfx_CreateSurface(req40*, int);
void d2_BlitSurfaceToSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	req40* src,
	int dst_x,
	int dst_y,
	res_small* dst
);

/* ADDRESS: GOLD 0x00479770 */
res_small* d2_CloneSurface(req40* req)
{
	req40 copy;
	res_small* r;

	copy = *req;
	copy.f20 = 0;
	copy.f1c = 0;
	r = gfx_CreateSurface(&copy, req->f0);
	d2_BlitSurfaceToSurface(0, 0, r->f4, r->f8, req, 0, 0, r);
	return r;
}
#else
typedef struct {
	int f0;
	char pad4[0x18];
	int f1c;
	int f20;
	char pad24[0x38];
} D2_CLONE_SURFACE_SRC;
/* SIZE 0x5c */

typedef struct {
	char pad0[0x4];
	int f4;
	int f8;
} D2_CLONE_SURFACE_DST;

D2_CLONE_SURFACE_DST* d2_CreateSurface(D2_CLONE_SURFACE_SRC*, int);
void d2_BlitSurfaceToSurface(
	int src_x,
	int src_y,
	int width,
	int height,
	D2_CLONE_SURFACE_SRC* src,
	int dst_x,
	int dst_y,
	D2_CLONE_SURFACE_DST* dst
);

/* ADDRESS: GOLDTL 0x00476a00 */
D2_CLONE_SURFACE_DST* d2_CloneSurface(D2_CLONE_SURFACE_SRC* req)
{
	D2_CLONE_SURFACE_SRC copy;
	D2_CLONE_SURFACE_DST* r;

	copy = *req;
	copy.f20 = 0;
	copy.f1c = 0;
	r = d2_CreateSurface(&copy, req->f0);
	d2_BlitSurfaceToSurface(0, 0, r->f4, r->f8, req, 0, 0, r);
	return r;
}
#endif
