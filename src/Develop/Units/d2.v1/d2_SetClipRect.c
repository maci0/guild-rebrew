extern int d2_ClipLeft;
extern int d2_ClipRight;
#if defined(REBREW_GOLDDE)
#define CLIP_ORIGIN_VA 0x71b918
#define CLIP_LIMIT_VA 0x6280fc
#else
#define CLIP_ORIGIN_VA 0x7725f8
#define CLIP_LIMIT_VA 0x67d964
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0047cb30 */
void __cdecl d2_SetClipRect(int x, int y, int w, int h)
{
	d2_ClipLeft = x;
	*(int*) 0x6f045c = y;
	d2_ClipRight = w;
	*(int*) 0x5fed60 = h;
}
#else
/* ADDRESS: GOLDTL 0x0047a040 */
/* ADDRESS: GOLDDE 0x004692f0 */
void __cdecl d2_SetClipRect(int left, int top, int right, int bottom)
{
	*(int*) CLIP_ORIGIN_VA = left;
	*(int*) (CLIP_ORIGIN_VA + 4) = top;
	*(int*) CLIP_LIMIT_VA = right;
	*(int*) (CLIP_LIMIT_VA + 4) = bottom;
}
#endif
