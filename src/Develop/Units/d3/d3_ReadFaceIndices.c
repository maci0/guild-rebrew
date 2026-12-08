

/* SIZE 0x38 */
typedef struct Face {
	int pad[6];
	int idx[3];
	int rest[5];
} Face;

int vfs_ReadDwordTL(void* stream, void* dst);

/* ADDRESS: GOLDDE 0x00443a80 */
void d3_ReadFaceIndices(void* stream, char* ctx)
{
	int t;

	vfs_ReadDwordTL(stream, &t);
	(*(Face**) (ctx + 0x20))[*(int*) (ctx + 0x18)].idx[0] = *(int*) (ctx + 0x2c) + t;
	vfs_ReadDwordTL(stream, &t);
	(*(Face**) (ctx + 0x20))[*(int*) (ctx + 0x18)].idx[1] = *(int*) (ctx + 0x2c) + t;
	vfs_ReadDwordTL(stream, &t);
	(*(Face**) (ctx + 0x20))[*(int*) (ctx + 0x18)].idx[2] = *(int*) (ctx + 0x2c) + t;
}
