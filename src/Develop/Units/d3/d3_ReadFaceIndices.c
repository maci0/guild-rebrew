/* SIZE 0x38 */
typedef struct D3_MESH_FACE_RECORD {
	int pad[6];
	int vertexIndices[3];
	int rest[5];
} D3_MESH_FACE_RECORD;

int vfs_ReadDwordTL(void* stream, void* dst);

#if defined(REBREW_GOLD)
int vfs_ReadDword(void* stream, void* dst);
#define vfs_ReadDwordTL vfs_ReadDword
#endif

/* ADDRESS: GOLDDETL 0x00443a80 */
/* ADDRESS: GOLDDE 0x0044f470 */
void d3_ReadFaceIndices(void* stream, char* ctx)
{
	int t;

	vfs_ReadDwordTL(stream, &t);
	(*(D3_MESH_FACE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].vertexIndices[0] = *(int*) (ctx + 0x2c) + t;
	vfs_ReadDwordTL(stream, &t);
	(*(D3_MESH_FACE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].vertexIndices[1] = *(int*) (ctx + 0x2c) + t;
	vfs_ReadDwordTL(stream, &t);
	(*(D3_MESH_FACE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].vertexIndices[2] = *(int*) (ctx + 0x2c) + t;
}
