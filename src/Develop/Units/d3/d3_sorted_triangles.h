#ifndef D3_SORTED_TRIANGLES_H
#define D3_SORTED_TRIANGLES_H

/* Gold render queue entries; field names inferred from the sorted triangle renderers. */

typedef struct D3_QUEUE_VERTEX {
	float x;
	float y;
	float z;
	float clip_u;
	float screen_x;
	float screen_y;
	char pad18[4];
	int reciprocal_w;
	float env_u;
	float env_v;
	char pad28[4];
	float clip_v;
	char pad30[0x10];
	int color;
	char pad44[8];
	union {
		unsigned char clip_flags; /* bits 0..5 outside planes, bit 7 projected */
		int specular;
	} status;
} D3_QUEUE_VERTEX;

/* SIZE 0x80 */
typedef struct D3_QUEUE_TEXTURE {
	char pad00[0x64];
	void* surface;
	unsigned char flags; /* bit 0 environment mapped, bit 3 uncompressed */
	unsigned char scroll_u;
	unsigned char scroll_v;
	char pad6b;
	unsigned char opacity;
	char pad6d;
	unsigned char blend_flags; /* bit 0 alpha, bit 1 alpha test */
	char pad6f[5];
	int width;
	char pad78[4];
	unsigned char bits_per_pixel;
	char pad7d[3];
} D3_QUEUE_TEXTURE;

typedef struct D3_CLIP_PLANES {
	int count;
	unsigned char mirrored;
} D3_CLIP_PLANES;

/* SIZE 0x28 */
typedef struct D3_QUEUE_TRIANGLE {
	D3_QUEUE_VERTEX* vertices[3];
	D3_CLIP_PLANES* planes;
	float* uv;
	D3_QUEUE_TEXTURE* texture;
	float depth_offset;
	float offset_u;
	float offset_v;
	unsigned char flags0 : 6;
	unsigned char one_sided : 1;
	unsigned char flags7 : 1;
	unsigned char pad25;
	unsigned char flags16 : 2;
	unsigned char reversed : 1;
	unsigned char flags19 : 5;
	unsigned char pad27;
} D3_QUEUE_TRIANGLE;

/* SIZE 0x08 */
typedef struct D3_QUEUE_ENTRY {
	int key;
	D3_QUEUE_TRIANGLE* triangle;
} D3_QUEUE_ENTRY;

extern int d3_PolyListCount;
extern D3_QUEUE_ENTRY* g_fc2de0;
extern int d3_TextureSwitchCount;
extern int d3_ClippedTriangleCount;
extern unsigned int d3_ClipInputCount;
extern unsigned int d3_ClipOutputCount;
extern D3_QUEUE_VERTEX* d3_ClipVertexLists[2][128];
extern float d3_ProjectionDist;
extern float d3_ProjectionScaleY;
extern float d3_ViewportCenterX;
extern float d3_ViewportCenterY;

int d3_ClipVertexList(unsigned int* planes);

#endif
