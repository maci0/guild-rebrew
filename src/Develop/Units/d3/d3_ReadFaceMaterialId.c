typedef struct {
	char pad00[0xc];
	int f0c;
	char pad10[8];
	int n;
	char pad1c[4];
	char* recs;
} D3_MESH_STREAM_CTX;

typedef struct {
	char pad00[0x24];
	int f24;
	int f28;
	char pad2c[0xc];
} D3_FACE_MAT_REC;

int vfs_ReadDwordTL(void* stream, void* dst);
char* vfs_ReadByte(void* stream, void* dst);

#if defined(REBREW_GOLD)
int vfs_ReadDword(void* stream, void* dst);
#define vfs_ReadDwordTL vfs_ReadDword
#endif

/* ADDRESS: GOLD 0x0044f540 */
/* ADDRESS: GOLDTL 0x0044de70 */
/* ADDRESS: GOLDDETL 0x00443bb0 */
/* ADDRESS: GOLDDE 0x0044f5a0 */
void d3_ReadFaceMaterialId(void* stream, D3_MESH_STREAM_CTX* c)
{
	unsigned char materialIdByte;

	((D3_FACE_MAT_REC*) c->recs)[c->n].f24 = -1;
	if (c->f0c > 0xfe) {
		vfs_ReadDwordTL(stream, &((D3_FACE_MAT_REC*) c->recs)[c->n].f28);
		c->n++;
		return;
	}
	vfs_ReadByte(stream, &materialIdByte);
	if (materialIdByte == 0xff) {
		((D3_FACE_MAT_REC*) c->recs)[c->n].f28 = -1;
		c->n++;
		return;
	}
	((D3_FACE_MAT_REC*) c->recs)[c->n].f28 = materialIdByte;
	c->n++;
}
