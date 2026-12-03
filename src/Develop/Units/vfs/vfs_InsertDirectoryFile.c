#include <stdio.h>
#include <string.h>
extern char vfs_ItemPool[4];
extern void* vfs_RootDir;

typedef struct VFS_FILE {
	char* name;
	unsigned int offset;
	struct VFS_DIR* source;
	int packed;
	int stamp;
	unsigned int archive;
} VFS_FILE;

/* SIZE 0x118 */
typedef struct VFS_ITEM {
	char name[0x100];
	unsigned int offset;
	struct VFS_DIR* source;
	int packed;
	int stamp;
	unsigned int archive;
	struct VFS_ITEM* next;
} VFS_ITEM;

/* SIZE 0x11c */
typedef struct VFS_DIR {
	char name[0x100];
	int count;
	VFS_FILE* files;
	struct VFS_DIR* next;
	struct VFS_DIR* child;
	struct VFS_DIR* parent;
	VFS_ITEM* items;
	char loaded;
} VFS_DIR;


void* __cdecl m_alloc(unsigned int, const char*);
void __cdecl m_FreeTracked(void*);
int __cdecl vfs_CompareNames(const char*, const char*);
/* Native Gold directory-tree, pool and helper entry views. */
#define g_vfs_root (*(VFS_DIR **) &vfs_RootDir)
#define g_vfs_item_pool vfs_ItemPool
#define g_file_extension_names ((const char *)0x5eba40)
#define vfs_FindFile ((VFS_FILE *(__cdecl *)(const char *, VFS_DIR *, VFS_DIR **, char))0x42ee60)
#define vfs_GetDirPath ((char *(__cdecl *)(VFS_DIR *, VFS_DIR *, char *))0x42fbf0)
#define m_PoolAlloc ((void *(__cdecl *)(void *, int, int))0x422a20)

/* Inferred name: inserts or updates sorted/pending directory file records. */
void __cdecl vfs_InsertDirectoryFile(char* name, VFS_DIR* dir, VFS_DIR* source, int stamp, int packed, unsigned int archive, unsigned int offset)
{
	VFS_FILE* f;
	VFS_FILE* mem;
	VFS_ITEM* it;
	VFS_ITEM* prev;
	VFS_DIR* found;
	char* names;
	int lo;
	int hi;
	int mid;
	int i;
	int len;
	int off;
	char* dst;
	char* src;
	int cnt;
	char msg[0x400];
	char dir_path[0x400];
	prev = 0;
	if (dir->loaded != 0) {
		f = vfs_FindFile(name, dir, &found, 0);
		if (f == 0) {
			if (dir->files != 0) {
				lo = 0;
				hi = dir->count - 1;
				while (hi >= lo) {
					mid = (lo + hi) >> 1;
					if (vfs_CompareNames(name, dir->files[mid].name) > 0) {
						lo = mid + 1;
					} else {
						hi = mid - 1;
					}
				}
				if (mid >= dir->count) {
					mid = dir->count;
				} else if (vfs_CompareNames(name, dir->files[mid].name) > 0) {
					mid++;
				}
				len = strlen(name) + 1;
				for (i = 0; i < dir->count; i++) {
					len += strlen(dir->files[i].name) + 1;
				}
				mem = m_alloc(len + (dir->count + 1) * sizeof(VFS_FILE), "vfs:AddFile(sorted, insert)");
				dst = (char*) mem;
				names = (char*) (mem + dir->count + 1);
				for (i = 0; i < dir->count; i++) {
					strcpy(names, dir->files[i].name);
					dir->files[i].name = names;
					names += strlen(dir->files[i].name) + 1;
				}
				off = mid * sizeof(VFS_FILE);
				src = (char*) dir->files;
				memcpy(dst, src, off);
				dst = (char*) (mem + mid + 1);
				src = (char*) dir->files + off;
				cnt = dir->count * sizeof(VFS_FILE) - off;
				memcpy(dst, src, cnt);
				m_FreeTracked(dir->files);
				dir->files = mem;
				f = (VFS_FILE*) ((char*) mem + off);
			} else {
				dir->count = 0;
				dir->files = m_alloc(strlen(name) + 1 + sizeof(VFS_FILE), "vfs:AddFile(sorted, first)");
				names = (char*) (dir->files + 1);
				f = dir->files;
			}
			strcpy(names, name);
			f->name = names;
			f->offset = offset;
			f->source = source;
			f->stamp = stamp;
			f->packed = packed;
			f->archive = archive;
			dir->count++;
			return;
		}
		if (offset > f->offset || offset == (unsigned int) -1 || archive < f->archive) {
			f->offset = offset;
			f->archive = archive;
			f->source = source;
			f->stamp = stamp;
			f->packed = packed;
		} else if (offset == f->offset && source == 0) {
			f->source = 0;
			f->stamp = 0;
			f->packed = 0;
			f->archive = 0;
		}
		return;
	}
	for (it = dir->items; it != 0; it = it->next) {
		if (vfs_CompareNames(name, it->name) == 0) {
			char old_path[0x400] = "";
			char new_path[0x400] = "";

			vfs_GetDirPath(dir, g_vfs_root, dir_path);
			if (it->source != 0) {
				vfs_GetDirPath(it->source, g_vfs_root, old_path);
				*strrchr(old_path, '/') = 0;
				strcat(old_path, g_file_extension_names + it->archive * 6);
				strcat(old_path, " ");
			}
			if (source != 0) {
				vfs_GetDirPath(source, g_vfs_root, new_path);
				*strrchr(new_path, '/') = 0;
				strcat(new_path, g_file_extension_names + archive * 6);
			}
			sprintf(msg, "vfs: name collision: \"%s%s\" %s%s", dir_path, name, old_path, new_path);
			if (offset > it->offset || offset == (unsigned int) -1 || archive < it->archive) {
				it->offset = offset;
				it->source = source;
				it->stamp = stamp;
				it->packed = packed;
				it->archive = archive;
			} else if (offset == it->offset && source == 0) {
				it->source = 0;
				it->stamp = 0;
				it->packed = 0;
				it->archive = 0;
			}
			return;
		}
		prev = it;
	}
	if (dir->items == 0) {
		it = (VFS_ITEM*) m_PoolAlloc(g_vfs_item_pool, sizeof(VFS_ITEM), 0x80);
		dir->items = it;
	} else {
		it = (VFS_ITEM*) m_PoolAlloc(g_vfs_item_pool, sizeof(VFS_ITEM), 0x80);
		prev->next = it;
	}
	strncpy(it->name, name, 0xff);
	it->source = source;
	it->stamp = stamp;
	it->packed = packed;
	it->archive = archive;
	it->offset = offset;
	it->next = 0;
}

