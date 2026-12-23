#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"

#include <stdio.h>
#include <string.h>
extern char vfs_ItemPool[4];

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

/* Native Gold directory-tree, pool and helper entry views. */
#define g_vfs_root (*(VFS_DIR**) &vfs_RootDir)
#define vfs_ServerItemPool vfs_ItemPool
static const char vfs_ArchiveExtensions[][6] = {".BIN5", ".BIN4", ".BIN3", ".BIN2", ".BIN1", ".BIN0", ".BIN"};
VFS_FILE* vfs_FindFile(const char*, VFS_DIR*, VFS_DIR**, char);
char* vfs_BuildDirPath(VFS_DIR*, VFS_DIR*, char*);

/* Inferred name: inserts or updates sorted/pending directory file records. */
/* ADDRESS: GOLDDE 0x0042ef10 */
/* ADDRESS: GOLD 0x0042ef10 */
void vfs_AddFile(
	char* name,
	VFS_DIR* dir,
	VFS_DIR* source,
	int stamp,
	int packed,
	unsigned int archive,
	unsigned int offset
)
{
	VFS_FILE* f;
	VFS_FILE* mem;
	VFS_ITEM* it;
	VFS_ITEM* prev;
	VFS_DIR* found;
	int lo;
	int hi;
	int mid;
	char* names;
	int len;
	int bytes;
	char msg[0x400];
	char dir_path[0x400];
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
					}
					else {
						hi = mid - 1;
					}
				}
				if (mid >= dir->count) {
					mid = dir->count;
				}
				else if (vfs_CompareNames(name, dir->files[mid].name) > 0) {
					mid++;
				}
				len = strlen(name) + 1;
				for (lo = 0; lo < dir->count; lo++) {
					len += strlen(dir->files[lo].name) + 1;
				}
				mem = m_alloc(len + (dir->count + 1) * sizeof(VFS_FILE), "vfs:AddFile(sorted, insert)");
				names = (char*) (mem + dir->count + 1);
				for (lo = 0; lo < dir->count; lo++) {
					strcpy(names, dir->files[lo].name);
					dir->files[lo].name = names;
					names += strlen(dir->files[lo].name) + 1;
				}
				bytes = mid * sizeof(VFS_FILE);
				{
					char* src;
					int i;
					i = bytes;
					src = (char*) (dir->files);
#ifdef NOASM
					{
						char* copy_dst_ = (char*) mem;
						const char* copy_src_ = (const char*) src;
						int copy_len_ = (int) i;

						while (copy_len_-- > 0) {
							*copy_dst_++ = *copy_src_++;
						}
					}
#else
					/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
					 * destination boundary, then dwords, then the tail. Inputs: edi
					 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
					 * edi. Asm because the original likely used an inline asm copy macro, and
					 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format i */
					__asm {
						mov edi, mem         ; edi = destination
						mov esi, src         ; esi = source
						mov ebx, i         ; ebx = byte count
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L1         ; too short for the aligned path: do it all bytewise
						rep movsb            ; copy one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep movsd            ; copy four bytes at a time
					L1:
						add ecx, ebx         ; ecx = remaining bytes
						rep movsb            ; copy one byte at a time
					}
					/* clang-format on */
#endif
				}
				{
					char* dst2;
					char* src;
					int cnt;
					cnt = dir->count * sizeof(VFS_FILE) - bytes;
					src = (char*) (dir->files + mid);
					dst2 = (char*) (mem + mid + 1);
#ifdef NOASM
					{
						char* copy_dst_ = (char*) dst2;
						const char* copy_src_ = (const char*) src;
						int copy_len_ = (int) cnt;

						while (copy_len_-- > 0) {
							*copy_dst_++ = *copy_src_++;
						}
					}
#else
					/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
					 * destination boundary, then dwords, then the tail. Inputs: edi
					 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
					 * edi. Asm because the original likely used an inline asm copy macro, and
					 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format i */
					__asm {
						mov edi, dst2        ; edi = destination
						mov esi, src         ; esi = source
						mov ebx, cnt         ; ebx = byte count
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L2         ; too short for the aligned path: do it all bytewise
						rep movsb            ; copy one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep movsd            ; copy four bytes at a time
					L2:
						add ecx, ebx         ; ecx = remaining bytes
						rep movsb            ; copy one byte at a time
					}
					/* clang-format on */
#endif
				}
				m_FreeTracked(dir->files);
				dir->files = mem;
				f = mem + mid;
			}
			else {
				len = strlen(name) + 1;
				dir->count = 0;
				mem = m_alloc(len + sizeof(VFS_FILE), "vfs:AddFile(sorted, first)");
				dir->files = mem;
				names = (char*) (mem + 1);
				f = mem;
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
		}
		else if (offset == f->offset && source == 0) {
			f->source = 0;
			f->stamp = 0;
			f->packed = 0;
			f->archive = 0;
		}
		return;
	}
	prev = 0;
	it = dir->items;
	while (it != 0) {
		if (vfs_CompareNames(name, it->name) != 0) {
			prev = it;
			it = it->next;
			continue;
		}
		{
			char old_path[0x400] = "";
			char new_path[0x400] = "";

			vfs_BuildDirPath(dir, g_vfs_root, dir_path);
			if (it->source != 0) {
				vfs_BuildDirPath(it->source, g_vfs_root, old_path);
				*strrchr(old_path, '/') = 0;
				strcat(old_path, vfs_ArchiveExtensions[it->archive]);
				strcat(old_path, " ");
			}
			if (source != 0) {
				vfs_BuildDirPath(source, g_vfs_root, new_path);
				*strrchr(new_path, '/') = 0;
				strcat(new_path, vfs_ArchiveExtensions[archive]);
			}
			sprintf(msg, "vfs: name collision: \"%s%s\" %s%s", dir_path, name, old_path, new_path);
			if (offset > it->offset || offset == (unsigned int) -1 || archive < it->archive) {
				it->offset = offset;
				it->stamp = stamp;
				it->packed = packed;
				it->source = source;
				it->archive = archive;
			}
			else if (offset == it->offset && source == 0) {
				it->source = 0;
				it->stamp = 0;
				it->packed = 0;
				it->archive = 0;
			}
			return;
		}
	}
	if (dir->items == 0) {
		it = (VFS_ITEM*) m_PoolAlloc(vfs_ServerItemPool, sizeof(VFS_ITEM), 0x80);
		dir->items = it;
	}
	else {
		it = (VFS_ITEM*) m_PoolAlloc(vfs_ServerItemPool, sizeof(VFS_ITEM), 0x80);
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
