extern short d2_GoldScreenHeight;
extern short d2_GoldViewportWidth;
extern int d2_GoldHudClockRectSlot;
extern int d2_GoldHudTopBarWindowId;
extern void* d2_GoldHudRightBarShape;
extern char* d2_GoldUiDrawingSurface;
extern int d3_GoldViewportLeft;
extern int d3_GoldViewportTop;
extern int d3_GoldViewportRight;
extern int d3_GoldViewportBottom;
extern int d2_GoldDirtyMaxX;
extern int d2_GoldDirtyMaxY;
extern int d2_GoldDirtyMinX;
extern int d2_GoldDirtyMinY;
extern unsigned char shp_GoldKeyColorRed;
extern unsigned char shp_GoldKeyColorGreen;
extern unsigned char shp_GoldKeyColorBlue;
extern int d2_GoldGroundplanElements[15];
extern int d2_GoldHudThemeResourceId;
extern int d2_GoldEventBarToggleButtonId;
extern int* d2_GoldControlTable;
extern char* d2_GoldHudAuxSurface;

void d2_SetClipRect(int left, int top, int right, int bottom);
int d2_AllocHudRectSlot(int x, int y, int w, int h, int flag);
int d2_CreateGuiWindow(int x, int y, int w, int h, int flag);
void d2_CenterWindow(int window, int flag);
void m_FreeTracked(void* ptr);
char* d2_GetResourceData(int id);
int d2_LockSurface(char* surface);
int d2_ClearSurface(char* surface);
int d2_DrawShapeFrame(int x, int y, char* surface, char* shape, unsigned char frame);
void* shp_CreateShapeFromSurface(int originX, int originY, int width, int height, char* surface, int mode, int alpha);
int d3_UnlockSurfaceHandle(void* surface);
char* gfx_CreateSurface(int* desc, int type);
int d2_CreateElementAt(int a, int b, int c);
void d2_ApplyElementEnabled(int id, int flag);
/* ADDRESS: GOLD 0x00521eb0 */
/* ADDRESS: GOLDDE 0x00521e70 */
void d2_InitScreenControls(int resource_id)
{
	int i;
	int surface_description[16];
	char* shape;

	d2_SetClipRect(0, 0, d2_GoldViewportWidth, d2_GoldScreenHeight);
	d2_GoldHudClockRectSlot = d2_AllocHudRectSlot(d2_GoldViewportWidth - 0x50, 0x11, 0x30, 0x30, 0);
	d2_GoldHudTopBarWindowId = d2_CreateGuiWindow(4, 0xa, 0x288, 0x30, 0);
	d2_CenterWindow(d2_GoldHudTopBarWindowId, 1);

	if (d2_GoldHudRightBarShape != 0) {
		m_FreeTracked(d2_GoldHudRightBarShape);
		d2_GoldHudRightBarShape = 0;
	}

	shape = d2_GetResourceData(resource_id);
	if (d2_LockSurface(d2_GoldUiDrawingSurface)) {
		d2_ClearSurface(d2_GoldUiDrawingSurface);
		d2_DrawShapeFrame(0, 0, d2_GoldUiDrawingSurface, shape, 0);
		shp_GoldKeyColorRed = 0;
		shp_GoldKeyColorGreen = 0;
		shp_GoldKeyColorBlue = 0;
		d2_GoldHudRightBarShape = shp_CreateShapeFromSurface(
			d3_GoldViewportLeft,
			d3_GoldViewportTop,
			d3_GoldViewportRight - d3_GoldViewportLeft + 1,
			d3_GoldViewportBottom - d3_GoldViewportTop,
			d2_GoldUiDrawingSurface,
			0,
			1
		);
		d2_ClearSurface(d2_GoldUiDrawingSurface);
		d3_UnlockSurfaceHandle(d2_GoldUiDrawingSurface);
	}

	for (i = 0; i < 15; i++) {
		d2_GoldGroundplanElements[i] = -1;
	}

	d2_GoldDirtyMaxX = d3_GoldViewportLeft;
	d2_GoldDirtyMaxY = d3_GoldViewportTop;
	d2_GoldDirtyMinX = d3_GoldViewportRight;

	for (i = 0; i < 16; i++) {
		surface_description[i] = 0;
	}

	d2_GoldHudThemeResourceId = resource_id;
	d2_GoldDirtyMinY = d3_GoldViewportBottom;
	surface_description[1] = 0x68;
	surface_description[2] = 0x6e;

	d2_GoldHudAuxSurface = gfx_CreateSurface(surface_description, 3);
	d2_ClearSurface(d2_GoldHudAuxSurface);

	d2_GoldEventBarToggleButtonId = d2_CreateElementAt(0x286, 0x23c, 0x544);
	*(int*) ((char*) (d2_GoldControlTable + d2_GoldEventBarToggleButtonId * 187) + 0x4c) = 1;
	d2_ApplyElementEnabled(d2_GoldEventBarToggleButtonId, 0);
}
