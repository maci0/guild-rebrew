#ifndef DD_VESA_H
#define DD_VESA_H

#ifndef REBREW_SERVER
void dd_BeginLines(void);
void* dd_LockPrimarySurface(void* surface);
#endif

#endif /* DD_VESA_H */
