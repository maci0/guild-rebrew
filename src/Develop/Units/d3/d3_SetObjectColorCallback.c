void d3_ChangeObjectTransparency(char* a, char* e, int v);

#if defined(REBREW_GOLD)
#define D3_COLOR_OBJ_COUNT_OFF 0x96c
#define D3_COLOR_OBJ_STRIDE 0x198
#else
#define D3_COLOR_OBJ_COUNT_OFF 0x163c
#define D3_COLOR_OBJ_STRIDE 0x4a4
#endif

/* ADDRESS: GOLDTL 0x0043a540 */
/* ADDRESS: GOLDDETL 0x00433450 */
/* ADDRESS: GOLDDE 0x0043d630 */
char d3_SetObjectColorCallback(char* a, int* v)
{
	unsigned int i;

	if (*(char**) (a + 0x1ec) != 0) {
		for (i = 0; i < *(unsigned char*) (*(char**) (a + 0x1ec) + D3_COLOR_OBJ_COUNT_OFF); i++) {
			d3_ChangeObjectTransparency(a, *(char**) (a + 0x1ec) + i * D3_COLOR_OBJ_STRIDE + 0xf4, *v);
		}
	}
	return 1;
}
