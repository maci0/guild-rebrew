

// SIZE 0xc
typedef struct {
	int a;
	int b;
	int c;
} T41b1c0;

extern T41b1c0 d3_FormatNameTable[];

/* ADDRESS: GOLDDE 0x00418f00 */
T41b1c0* __cdecl d3_GetFormatName(int index)
{
	if (index >= 0x14 && index <= 0x1f) {
		return &d3_FormatNameTable[index - 0x14];
	}
	return 0;
}
