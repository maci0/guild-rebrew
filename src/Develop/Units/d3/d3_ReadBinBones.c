/* SIZE 0x58 */
typedef struct Bone {
	char name[0x40];
	float a[3];
	float b[3];
} Bone;

#if defined(REBREW_GOLD)
int vfs_ReadDword(void* stream, void* dst);
#else
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
int vfs_ReadByte(void* stream, void* dst);
char* vfs_ReadCString(void* stream, char* text);
void vfs_ReadVec3(void* stream, void* dst);

/* ADDRESS: GOLD 0x0044f7e0 */
/* ADDRESS: GOLDDETL 0x00443e00 */
/* ADDRESS: GOLDDE 0x0044f7f0 */
void d3_ReadBinBones(void* stream, char* obj)
{
	int n;
	char c;
	int i;

	n = 0;
#if defined(REBREW_GOLD)
	vfs_ReadDword(stream, &n);
#else
	vfs_ReadDwordTL(stream, &n);
#endif
	*(int*) (obj + 0x34) = n;
	for (i = 0; i < n; i++) {
		vfs_ReadByte(stream, &c);
		vfs_ReadCString(stream, ((Bone*) (obj + 0x38))[i].name);
		vfs_ReadByte(stream, &c);
		vfs_ReadVec3(stream, ((Bone*) (obj + 0x38))[i].a);
		vfs_ReadByte(stream, &c);
		vfs_ReadVec3(stream, ((Bone*) (obj + 0x38))[i].b);
	}
}
