#ifndef D3D_DEVICE_VIEW_H
#define D3D_DEVICE_VIEW_H

typedef struct D3D_DEVICE_VIEW D3D_DEVICE_VIEW;

typedef struct D3D_DEVICE_VTABLE_VIEW {
	void* vtable_slots[37];
	long(__stdcall* SetTransform)(D3D_DEVICE_VIEW*, int, const float*);
	void* before_render_state[12];
	long(__stdcall* SetRenderState)(D3D_DEVICE_VIEW*, int, int);
	void* before_texture_stage_state[12];
	long(__stdcall* SetTextureStageState)(D3D_DEVICE_VIEW*, int, int, int);
} D3D_DEVICE_VTABLE_VIEW;

struct D3D_DEVICE_VIEW {
	D3D_DEVICE_VTABLE_VIEW* vtbl;
};

extern void* d3_Direct3DDevice8;
extern void* d3_LineVertexBuffer;
extern int dd_LineVertexCount;
extern void* dd_LineVertexData;

#ifndef REBREW_SERVER
void dd_EndLines(void);
void dd_Line(int x1, int y1, int x2, int y2, int color);
#endif

#endif
