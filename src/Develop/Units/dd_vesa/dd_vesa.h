#ifndef DD_VESA_H
#define DD_VESA_H

#ifndef REBREW_SERVER
void __cdecl dd_BeginLines(void);
void* __cdecl dd_LockPrimarySurface(void* surface);
#endif

#endif /* DD_VESA_H */
