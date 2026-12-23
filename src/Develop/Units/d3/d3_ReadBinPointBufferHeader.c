typedef struct {
	char pad00[0x24];
	int n;
	int f28;
	int f2c;
	int f30;
} D3_BIN_POINT_BUF;

int vfs_ReadDwordTL(void* stream, void* dst);
int m_alloc(int flags, const char* name);

#if defined(REBREW_GOLD)
int vfs_ReadDword(void* stream, void* dst);
#define vfs_ReadDwordTL vfs_ReadDword
#endif

/* ADDRESS: GOLDTL 0x0044df60 */
/* ADDRESS: GOLDDETL 0x00443c70 */
/* ADDRESS: GOLDDE 0x0044f660 */
/* ADDRESS: GOLD 0x0044f630 */
void d3_ReadBinPointBufferHeader(void* stream, D3_BIN_POINT_BUF* r)
{
	vfs_ReadDwordTL(stream, &r->n);
	if (r->n <= 0) {
		return;
	}
	if (r->f30 != 0) {
		return;
	}
	r->f28 = 0;
	r->f2c = 0;
	r->f30 = m_alloc(0x60000, "d3_io_b:BGIPointBuffer");
}
