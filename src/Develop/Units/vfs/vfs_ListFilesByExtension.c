#include "Develop/Units/vfs/vfs.h"

#include <stdio.h>
#include <string.h>

/* SIZE 0x18 */
typedef struct {
	char* name;
	int pad[5];
} DirEntry;

typedef struct {
	char pad[0x100];
	int count;
	DirEntry* items;
} DirList;

/* SIZE 0x210 */
typedef struct {
	char pad[9];
	char name[0x100];
	char path[0x107];
} FileSlot;

typedef struct VFS_DIR VFS_DIR;
struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);

/* ADDRESS: GOLDDETL 0x005c0fd0 */
/* ADDRESS: GOLDDE 0x005d33b0 */
int vfs_ListFilesByExtension(char* dir, char* ext, FileSlot* output_slot)
{
	int match_count;
	int entry_index;
	char extension_buffer[0x20];
	DirList* list;
	DirEntry* entry;
	char* extension_dot;

	list = (DirList*) vfs_FindPathNode(dir, vfs_RootDir);
	if (list == 0) {
		return 0;
	}
	match_count = 0;
	for (entry_index = 0; entry_index < list->count; entry_index++) {
		entry = &list->items[entry_index];
		extension_dot = strrchr(entry->name, '.');
		if (extension_dot != 0) {
			strncpy(extension_buffer, extension_dot, 0x20);
		}
		if (_strcmpi(extension_buffer, ext) == 0) {
			strcpy(output_slot->name, entry->name);
			sprintf(output_slot->path, "%s/%s", dir, entry->name);
			extension_dot = strrchr(output_slot->name, '.');
			if (extension_dot != 0) {
				*extension_dot = 0;
			}
			match_count++;
			output_slot++;
		}
	}
	return match_count;
}
