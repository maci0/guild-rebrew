#ifndef DD_VESA_H
#define DD_VESA_H

#ifndef REBREW_SERVER
void dd_BeginLines(void);
void dd_BuildGlyphIndexTable(unsigned char* table);
void* dd_LockPrimarySurface(void* surface);
void dd_BuildPixelChannelTables(unsigned int red, unsigned int green, unsigned int blue, unsigned int* table);
int __stdcall dd_CollectSupportedDisplayModes(int obj, int key);
void dd_DrawLine(int a, int b, int c, int d, int e);
void dd_ReleaseDisplayResources(void);
void dd_ReleaseSurface(void* a);
unsigned char dd_RestoreAllSurfacesIfActive(void);
char dd_SetSurfaceStringTag(void* surface, char* text, unsigned char tag);
#endif

#endif /* DD_VESA_H */
