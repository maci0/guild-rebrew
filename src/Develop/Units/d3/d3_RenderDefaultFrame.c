extern char g_6b8018;
extern int d3_SceneRenderLock;


void __cdecl d3_RenderFrame(int, int, int);

#if defined(REBREW_GOLD)
void __cdecl d3_ClearViewport(void*);
void __cdecl d3_ClearSoftwareViewport(void*, unsigned char, unsigned char, unsigned char);
#define g_6b8018 (*(char*)0x633451)
#define d3_SceneRenderLock (*(int*)0x633b04)
#endif

/* ADDRESS: GOLD 0x00448a50 */
/* ADDRESS: GOLDDE 0x0043c460 */
void __cdecl d3_RenderDefaultFrame(void)
{
	if (g_6b8018 == 0) {
		return;
	}
	if (*(int*) &d3_SceneRenderLock > 0) {
		return;
	}
#if defined(REBREW_GOLD)
	if (*(unsigned char*)0x633450) {
		d3_ClearViewport((void*)0xfc2930);
	} else if (!*(unsigned char*)0x631222) {
		unsigned int c = *(unsigned int*)0x6334a0;
		d3_ClearSoftwareViewport((void*)0xfc2930, *(unsigned char*)0x6334a2,
		    (unsigned char)(((unsigned short)c) >> 8), (unsigned char)c);
	}
#endif
	d3_RenderFrame(0x40, 1, 1);
}
