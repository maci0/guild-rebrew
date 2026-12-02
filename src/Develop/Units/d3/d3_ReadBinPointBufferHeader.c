typedef struct
{
	char pad00[0x24];
	int n;
	int f28;
	int f2c;
	int f30;
} D3_BIN_POINT_BUF;

int __cdecl fcn_004011f0(void* stream, void* dst);
int __cdecl m_alloc(int flags, const char* name);

/* ADDRESS: GOLDTL 0x0044df60 */
/* ADDRESS: GOLDDE 0x00443c70 */
void __cdecl d3_ReadBinPointBufferHeader(void* stream, D3_BIN_POINT_BUF* r)
{
	fcn_004011f0(stream, &r->n);
	if (r->n <= 0)
		return;
	if (r->f30 != 0)
		return;
	r->f28 = 0;
	r->f2c = 0;
	r->f30 = m_alloc(0x60000, "d3_io_b:BGIPointBuffer");
}
