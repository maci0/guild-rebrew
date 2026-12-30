#ifndef CLIENT_LIGHTING_H
#define CLIENT_LIGHTING_H

/* Inferred lighting interface. These are access views, not storage owners. */
/* ADDRESS: GOLDTL 0x006b8300 */
/* ADDRESS: GOLD 0x00633738 */
extern int d3_CurrentFloor;

#if defined(REBREW_GOLD)
/* Complete backing allocation remains unknown. */
/* ADDRESS: GOLD 0x00633b14 */
extern unsigned char d3_LightingUpdatePending;
/* Preserve the existing byte declaration's signedness. */
/* ADDRESS: GOLD 0x00633438 */
extern char d3_EditorModeEnabled;
#endif

/* Gold uses the byte flag; TL's native implementation ignores it. */
void d3l_Calc(unsigned char flag);

#endif
