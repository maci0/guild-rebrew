extern void* vfs_RootDir;
extern unsigned char g_6b85a4;

void* __cdecl vfs_Tfopen(const char*, const char*, void*);
int __cdecl fcn_004011f0(void* stream, void* dst);
void __cdecl CloseVfsStream(void* f);
char* __cdecl rd_object(void* stream, char* parent, unsigned int version, unsigned char resources);
void __cdecl d3_AppendObjectSibling(char* object, char* sibling);
void __cdecl d3_AttachSceneNode(char* object, char* child);

/* Reads one object, or a list of objects, and attaches them under the parent. */
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x440060: addresses read from its body (D18) */
#define ADDR_6750E8 0x620094
#else
#define ADDR_6750E8 0x6750e8
#endif
/* ADDRESS: GOLDTL 0x004488e0 */
/* ADDRESS: GOLDDE 0x00440060 */
int __cdecl d3_LoadObjectFile(char* path, void* stream, char* parent)
{
	int magic;
	int count;
	int i;
	void* s;
	char* result;
	char* object;

	result = 0;
	if (stream != 0) {
		s = stream;
	} else {
		s = vfs_Tfopen(path, (char*) ADDR_6750E8, vfs_RootDir);
	}
	if (s != 0) {
		fcn_004011f0(s, &magic);
		if ((magic & 0xffff0000) == 0x3a6c0000) {
			if (magic >= 0x3a6c00ae) {
				g_6b85a4 = 0;
				fcn_004011f0(s, &count);
				for (i = 0; i < count; i++) {
					object = rd_object(s, parent, magic, 1);
					if (result != 0 && object != 0 && parent != 0) {
						d3_AppendObjectSibling(result, object);
					}
					if (object != 0 && result == 0) {
						result = object;
					}
				}
			} else {
				result = rd_object(s, parent, magic, 1);
			}
			if (stream == 0) {
				CloseVfsStream(s);
			}
			if (result != 0 && parent != 0) {
				d3_AttachSceneNode(parent, result);
			}
		} else {
			if (stream == 0) {
				CloseVfsStream(s);
			}
		}
	}
	return (int) result;
}
