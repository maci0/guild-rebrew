typedef struct TexDesc {
	int pad0;
	int w;
	int h;
	int rest[0x14];
} TexDesc;
/* SIZE 0x5c */

typedef struct TexSlot {
	int a;
	int b;
	void* tex;
} TexSlot;
/* SIZE 0xc */

typedef struct Tag {
	int id;
	int val;
	int pad;
} Tag;
/* SIZE 0xc */

extern void* d2_OverlayCursorSurface;
extern TexSlot d2_OverlayTexSlots[3];
extern TexSlot d2_OverlayLargeTexSlot;

void d2_ReleaseSurface(void* p);

/* ADDRESS: GOLD 0x00477410 */
/* ADDRESS: GOLDTL 0x00473ed0 */
/* ADDRESS: GOLDDETL 0x00466bd0 */
/* ADDRESS: GOLDDE 0x00477420 */
void d2_ShutdownOverlayState(void)
{
	int i;

	if (d2_OverlayCursorSurface) {
		d2_ReleaseSurface(d2_OverlayCursorSurface);
		d2_OverlayCursorSurface = 0;
	}
	for (i = 0; i < 3; i++) {
		if (d2_OverlayTexSlots[i].tex) {
			d2_ReleaseSurface(d2_OverlayTexSlots[i].tex);
			d2_OverlayTexSlots[i].tex = 0;
			d2_OverlayTexSlots[i].a = -1;
			d2_OverlayTexSlots[i].b = -1;
		}
	}
	d2_ReleaseSurface(d2_OverlayLargeTexSlot.tex);
	d2_OverlayLargeTexSlot.a = -1;
	d2_OverlayLargeTexSlot.b = -1;
	d2_OverlayLargeTexSlot.tex = 0;
}
