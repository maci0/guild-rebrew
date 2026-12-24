/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern void* vfs_RootDir;
extern unsigned char d3_MissingLodFlag;

void* vfs_Tfopen(const char*, const char*, void*);
int vfs_ReadDwordTL(void* stream, void* dst);
void CloseVfsStream(void* f);
void d3_AppendObjectSibling(char* object, char* sibling);
void d3_AttachSceneNode(char* object, char* child);

/* Reads one object, or a list of objects, and attaches them under the parent. */
#if defined(REBREW_GOLD)
int vfs_ReadDword(void* stream, void* dst);
#define vfs_ReadDwordTL vfs_ReadDword
#endif

/* ADDRESS: GOLDTL 0x004488e0 */
/* ADDRESS: GOLDDETL 0x00440060 */
/* ADDRESS: GOLDDE 0x0044c3f0 */
/* ADDRESS: GOLD 0x0044c3f0 */
int d3_LoadObjectFile(char* path, void* stream, char* parent)
{
	int magic;
	int count;
	int i;
	void* s;
	char* result;
	char* object;

	if (stream != 0) {
		result = 0;
		s = stream;
	}
	else {
		result = 0;
		s = vfs_Tfopen(path, "rb", vfs_RootDir);
	}
	if (s != 0) {
		vfs_ReadDwordTL(s, &magic);
		if ((magic & 0xffff0000) == 0x3a6c0000) {
			if (magic >= 0x3a6c00ae) {
				d3_MissingLodFlag = 0;
				vfs_ReadDwordTL(s, &count);
				for (i = 0; i < count; i++) {
					object = rd_object(s, parent, magic, 1);
					if (result != 0 && object != 0 && parent != 0) {
						d3_AppendObjectSibling(result, object);
					}
					if (object != 0 && result == 0) {
						result = object;
					}
				}
			}
			else {
				result = rd_object(s, parent, magic, 1);
			}
			if (stream == 0) {
				CloseVfsStream(s);
			}
		}
		else {
			if (stream == 0) {
				CloseVfsStream(s);
			}
		}
		if (result != 0 && parent != 0) {
			d3_AttachSceneNode(parent, result);
		}
	}
	return (int) result;
}
