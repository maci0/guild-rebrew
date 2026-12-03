void __cdecl d3_RasterizeHeightSpanAndMarkGrid(void);
typedef void (__cdecl* CALLBACK)(int, int, int, int, int, int, int, int, int, int);
void __cdecl d3_FillDiamondAreaIfHeight(int, int, int, int, unsigned char*, int, int, int, int, int);
void __cdecl d3_RasterizeFlatHeightSpan(int, int, int, int, unsigned char*);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x44b4f0: addresses read from its body (D18) */
#define ADDR_1043290 0xd18e0f
#define ADDR_1040620 0xff78c0
#define ADDR_1042580 0xfe5a64
#define ADDR_1042A20 0xff78cc
#define ADDR_1043298 0xfe8190
#else
#define ADDR_1043290 0x1043290
#define ADDR_1040620 0x1040620
#define ADDR_1042580 0x1042580
#define ADDR_1042A20 0x1042a20
#define ADDR_1043298 0x1043298
#endif
/* ADDRESS: GOLDTL 0x00455d30 */
/* ADDRESS: GOLDDE 0x0044b4f0 */
void __cdecl d3_RasterizeTriangleSpans(int count, int stride, unsigned char flags, int unused, int startY)
{
	CALLBACK cb;
	int mode;
	int edgeInt;
	int i;
	int edge;

	i = 0;
	mode = 0;
	if ((flags & 5) != 0) {
		if ((flags & 1) == 0) {
			mode = 0xb;
		}
		if (flags & 2) {
			cb = (CALLBACK) d3_RasterizeHeightSpanAndMarkGrid;
		}
		else {
			cb = (CALLBACK) d3_FillDiamondAreaIfHeight;
		}
	}
	else {
		cb = (CALLBACK) d3_RasterizeFlatHeightSpan;
	}
	if (count <= 0)
		return;
	edge = *(int*) ADDR_1043290;
	do {
		edgeInt = (edge + 0xffff) >> 16;
		*(int*) 0x10529c0 = ((*(int*) ADDR_1043298 + 0xffff) >> 16) - edgeInt;
		if (*(int*) 0x10529c0 > 0) {
			cb(((((edgeInt << 16) - edge) * *(int*) 0x10529cc) >> 16) + *(int*) ADDR_1042A20,
			   *(int*) 0x10529cc, mode, *(int*) 0x10529c0,
			   *(int*) ADDR_1042580 + edgeInt, *(int*) 0x1040624, edgeInt,
			   i + startY, stride, *(int*) ADDR_1040620);
			edge = *(int*) ADDR_1043290;
		}
		*(int*) ADDR_1043298 += *(int*) 0x1042a2c;
		edge += *(int*) 0x1042a1c;
		*(int*) ADDR_1042A20 += *(int*) 0x1042a0c;
		i++;
		*(int*) ADDR_1043290 = edge;
		*(int*) ADDR_1042580 += stride;
	} while (i < count);
}
