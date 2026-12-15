extern short d2_GoldScreenHeight;
extern short d2_GoldViewportWidth;
extern int g_623858;
extern int g_623848;
extern void* g_6f22c0;
extern char* g_6ed92c;
extern int d3_GoldViewportLeft;
extern int d3_GoldViewportTop;
extern int d3_GoldViewportRight;
extern int d3_GoldViewportBottom;
extern int d2_GoldDirtyMaxX;
extern int d2_GoldDirtyMaxY;
extern int d2_GoldDirtyMinX;
extern int d2_GoldDirtyMinY;
extern unsigned char g_6f0454;
extern unsigned char g_6f0455;
extern unsigned char g_6f0456;
extern int g_7662e0[15];
extern int g_62385c;
extern int g_6238ac;
extern int* g_f8f080;
extern char* g_6f22c8;

void d2_SetClipRect(int x, int y, int w, int h);
int d2_AllocHudRectSlot(int x, int y, int w, int h, int flag);
int d2_CreateGuiWindow(int x, int y, int w, int h, int flag);
void d2_CenterWindow(int window, int flag);
void m_FreeTracked(void* ptr);
char* d2_GetResourceData(int id);
int d2_LockSurface(char* surface);
int d2_ClearSurface(char* surface);
int d2_DrawShapeFrame(int x, int y, char* surface, char* shape, unsigned char frame);
void* shp_CreateShapeFromSurface(int x, int y, int w, int h, char* surface, int a, int b);
int d3_UnlockSurfaceHandle(void* surface);
char* gfx_CreateSurface(int* desc, int type);
int d2_CreateElementAt(int a, int b, int c);
void d2_ApplyElementEnabled(int id, int flag);
/* ADDRESS: GOLD 0x00521eb0 */
void d2_InitScreenControls(int resource_id)
{
	int i;
	int surface_description[16];
	char* shape;

	d2_SetClipRect(0, 0, d2_GoldViewportWidth, d2_GoldScreenHeight);
	g_623858 = d2_AllocHudRectSlot(d2_GoldViewportWidth - 0x50, 0x11, 0x30, 0x30, 0);
	g_623848 = d2_CreateGuiWindow(4, 0xa, 0x288, 0x30, 0);
	d2_CenterWindow(g_623848, 1);

	if (g_6f22c0 != 0) {
		m_FreeTracked(g_6f22c0);
		g_6f22c0 = 0;
	}

	shape = d2_GetResourceData(resource_id);
	if (d2_LockSurface(g_6ed92c)) {
		d2_ClearSurface(g_6ed92c);
		d2_DrawShapeFrame(0, 0, g_6ed92c, shape, 0);
		g_6f0454 = 0;
		g_6f0455 = 0;
		g_6f0456 = 0;
		g_6f22c0 = shp_CreateShapeFromSurface(
			d3_GoldViewportLeft,
			d3_GoldViewportTop,
			d3_GoldViewportRight - d3_GoldViewportLeft + 1,
			d3_GoldViewportBottom - d3_GoldViewportTop,
			g_6ed92c,
			0,
			1
		);
		d2_ClearSurface(g_6ed92c);
		d3_UnlockSurfaceHandle(g_6ed92c);
	}

	for (i = 0; i < 15; i++) {
		g_7662e0[i] = -1;
	}

	d2_GoldDirtyMaxX = d3_GoldViewportLeft;
	d2_GoldDirtyMaxY = d3_GoldViewportTop;
	d2_GoldDirtyMinX = d3_GoldViewportRight;

	for (i = 0; i < 16; i++) {
		surface_description[i] = 0;
	}

	g_62385c = resource_id;
	d2_GoldDirtyMinY = d3_GoldViewportBottom;
	surface_description[1] = 0x68;
	surface_description[2] = 0x6e;

	g_6f22c8 = gfx_CreateSurface(surface_description, 3);
	d2_ClearSurface(g_6f22c8);

	g_6238ac = d2_CreateElementAt(0x286, 0x23c, 0x544);
	*(int*) ((char*) (g_f8f080 + g_6238ac * 187) + 0x4c) = 1;
	d2_ApplyElementEnabled(g_6238ac, 0);
}
