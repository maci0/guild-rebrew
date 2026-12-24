#ifndef DD_VESA_H
#define DD_VESA_H

#ifndef REBREW_SERVER
extern void* dd_DD;
#ifdef REBREW_GOLD
extern void* dd_DDBase;     /* IDirectDraw */
extern void* dd_BackBuffer; /* IDirectDrawSurface4 */
extern unsigned char dd_BackBufferCleared;
extern unsigned char dd_BackBufferPresented;
#endif
extern unsigned char dd_HasMode800x600;
extern unsigned char dd_HasMode1024x768;
extern unsigned char dd_HasMode1152x864;
void dd_BeginLines(void);
void dd_BuildGlyphIndexTable(unsigned char* table);
void* dd_LockPrimarySurface(void* surface);
void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
int __stdcall dd_EnumVideoModesCallback(int surface_desc, int requested_bpp);
void dd_DrawLine(int a, int b, int c, int d, int e);
void dd_ReleaseDisplayResources(void);
void dd_ReleaseSurface(void* a);
unsigned char dd_RestoreAllSurfacesIfActive(void);
char dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag);
#endif

#endif /* DD_VESA_H */
