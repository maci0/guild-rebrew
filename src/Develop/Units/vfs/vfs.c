#ifndef REBREW_SERVER
#define g_vfs_root vfs_RootDir
#define vfs_ServerItemPool vfs_ItemPool
#define g_vfs_case_sensitive vfs_CaseSensitive
#define vfs_ServerStreamPool vfs_StreamPool
#endif
#include "vfs.h"
#if defined(REBREW_SERVERDE)
#define VFS_ZLIB_VERSION ZLIB_VERSION
#else
extern char g_zlib_version[];
#define VFS_ZLIB_VERSION g_zlib_version
#endif
#include "../Error/error.h"
#ifdef __clang__
struct M_POOL_BLOCK;
#endif
#include "../m_alloc/m_alloc.h"
#include "zlib.h"

#include <stdio.h>
#include <stdlib.h>

int unzCloseCurrentFile(char*);
int unzClose(char*);
typedef struct VFS_INFLATE {
	void* inbuf;
	char* next_in;
	unsigned int avail_in;
	char pad_00c[4];
	char* next_out;
	unsigned int avail_out;
	unsigned int total_out;
	char pad_01c[0x20];
	int in_off;
	char pad_040[0x10];
	unsigned int crc;
	char pad_054[4];
	unsigned int remaining;
	unsigned int cap;
	void* file;
	int flag;
	int base_off;
} VFS_INFLATE;
/* SIZE 0x6c */
#ifndef __clang__
extern unsigned int crc32(unsigned int crc, unsigned char* buf, unsigned int len);
extern int inflate(void* zstrm, int flush);
#endif

#include "../../DieGildeAddOn/game/entity.h"

#ifndef __clang__
int gzclose(int);
#endif

extern char vfs_ServerStreamPool[];
#include <string.h>

/* shortcut: unproven historical logs preserve SERVER layout; remove after source recovery. */
#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
#define REBREW_VFS_LAYOUT_LOG(file, line, msg, level) LogMessageInternal(file, line, msg, level)
#else
#define REBREW_VFS_LAYOUT_LOG(file, line, msg, level) ((void) 0)
#endif
extern int unzReadCurrentFile(int zstrm, char* buf, unsigned int total);
#ifndef __clang__
extern int gzread(void* handle, char* buf, unsigned int total);
#endif

#include <ctype.h>

typedef struct {
	unsigned char read : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char compressed : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} vfs_mode_bits;

/* Reads a single byte from a VFS stream. Advances the read
 * position and returns the byte value, or error on EOF. */

/* Data span SERVER 0x1002944c..0x100294a0
 *
 * The reference places "rb\\0\\0" (fopen mode), then the gzip magic dwords
 * 0x1f / 0x8b, then the vfs.c path and the gz-compressed-file message.
 * Without the 12-byte prefix, this TU's named strings start at 0x1002944c
 * and displace everything after them.  Callers already push/cmp the raw
 * addresses (gm_Open, vfs_OpenStream, vfs_ReadData); nothing names these
 * symbols, but they must occupy this exact span. */
char s_gzip_mode_rb[4] = {'r', 'b', 0, 0};
unsigned int g_gzip_magic_1f = 0x1f;

unsigned int g_gzip_magic_8b = 0x8b;

/* The client's directory tree (TL client 0x42e4d0..0x42fe60, in its order). The server never calls these
 * functions and /OPT:REF discards them. Their references still count: the file search calls KERNEL32's
 * FindFirstFileA, FindNextFileA, FindClose, FileTimeToLocalFileTime and FileTimeToSystemTime directly (the
 * reference's game library pass loads them between Error.c's and server.c's imports), remove loads
 * unlink.obj, bsearch and qsort their members, and mkdir and stricmp are old names that OLDNAMES resolves
 * after LIBCMT's first pass. The tree root and the pending-item pool are the two dwords before the stream
 * pool, as in the client (0x6b7fdc, 0x6b7fe0 below 0x6b7fe4). */
/* Keep the MSVC CRT declaration order for the native link. */
/* clang-format off */
#include <io.h>
#include <direct.h>
#if defined(REBREW_GOLD)
extern int vfs_GzipMagic1f;
extern int vfs_GzipMagic8b;
#endif

/* clang-format on */

extern char g_vfs_case_sensitive;
extern const char vfs_ArchiveExtensions[];

/* SIZE 0x18 */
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

#if defined(REBREW_SERVER)
extern VFS_DIR* g_vfs_root;
#endif
extern char vfs_ServerItemPool[];

VFS_FILE* vfs_FindFile(const char* name, VFS_DIR* dir, VFS_DIR** found_dir, char recurse);
char* vfs_BuildDirPath(VFS_DIR* dir, VFS_DIR* stop, char* out);
void vfs_ScanArchive(char* path, VFS_DIR* parent, unsigned int archive);

/* Compares two VFS names: case-insensitively when g_vfs_case_sensitive is set. */
/* ADDRESS: GOLDDETL 0x00427f90 */
/* ADDRESS: GOLDDE 0x0042eca0 */
/* ADDRESS: GOLD 0x0042eca0 */
int vfs_CompareNames(const char* a, const char* b)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 139, "vfs_CompareNames(): enter", 1);
	if (g_vfs_case_sensitive != 0) {
		return stricmp(a, b);
	}
	return strcmp(a, b);
}

/* Upper-cases a name unless the file system is case-sensitive. */
/* ADDRESS: GOLDDETL 0x00427fe0 */
/* ADDRESS: GOLDDE 0x0042ecf0 */
char* vfs_NormalizeCase(char* name)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 150, "vfs_NormalizeCase(): enter", 1);
	if (g_vfs_case_sensitive != 0) {
		return name;
	}
	return _strupr(name);
}

/* Turns backslashes into slashes. */
/* ADDRESS: GOLDDETL 0x00428000 */
/* ADDRESS: GOLDDE 0x0042ed10 */
void vfs_ToSlashes(char* p)
{
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 163, "vfs_ToSlashes(): enter", 1);
	if (p == 0) {
		return;
	}
	n = (int) strlen(p);
	if (n <= 0) {
		return;
	}
	do {
		if (*p == '\\') {
			*p = '/';
		}
		p++;
		n--;
	} while (n != 0);
}

/* Turns slashes into backslashes. */
/* ADDRESS: GOLDDETL 0x00428030 */
/* ADDRESS: GOLDDE 0x0042ed40 */
void vfs_ToBackslashes(char* p)
{
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 186, "vfs_ToBackslashes(): enter", 1);
	if (p == 0) {
		return;
	}
	n = (int) strlen(p);
	if (n <= 0) {
		return;
	}
	do {
		if (*p == '/') {
			*p = '\\';
		}
		p++;
		n--;
	} while (n != 0);
}

/* Returns parent's child directory called name, creating and appending it when missing. */
/* ADDRESS: GOLDDETL 0x00428060 */
/* ADDRESS: GOLDDE 0x0042ed70 */
VFS_DIR* vfs_GetSubDir(char* name, VFS_DIR* parent)
{
	VFS_DIR* p;
	VFS_DIR* n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 210, "vfs_GetSubDir(): enter", 1);
	if (parent != 0) {
		for (p = parent->child; p != 0; p = p->next) {
			if (vfs_CompareNames(name, p->name) == 0) {
				return p;
			}
		}
	}
	n = (VFS_DIR*) m_alloc(sizeof(VFS_DIR), "vfs:IGetSubDir");
	strcpy(n->name, name);
	n->loaded = 0;
	n->parent = parent;
	if (parent != 0) {
		if (parent->child == 0) {
			parent->child = n;
		}
		else {
			p = parent->child;
			while (p->next != 0) {
				p = p->next;
			}
			p->next = n;
		}
	}
	return n;
}

/* bsearch comparator: a name against a file entry. */
int vfs_CompareKey(const char* key, const char** file)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 240, "vfs_CompareKey(): enter", 1);
	return strcmp(key, *file);
}

/* bsearch comparator: a name against a file entry, ignoring case. */
int vfs_CompareKeyNoCase(const char* key, const char** file)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 248, "vfs_CompareKeyNoCase(): enter", 1);
	return stricmp(key, *file);
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x0042e640 */
/* ADDRESS: GOLD 0x0042ee10 */
/* ADDRESS: GOLDDETL 0x00428100 */
/* ADDRESS: GOLDDE 0x0042ee10 */
int vfs_CompareFileKey(const char* a, const char** b)
{
	return strcmp(a, *b);
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x0042e680 */
/* ADDRESS: GOLDDETL 0x00428140 */
int vfs_ComparePathNoCase(int lookup_path, int* entry_path)
{
	return strcmpi((const char*) lookup_path, (const char*) *entry_path);
}
#endif

/* Binary-searches dir's sorted files for name, optionally recursing into subdirectories; stores the
 * owning directory in *found_dir. */
/* ADDRESS: GOLDDETL 0x00428150 */
/* ADDRESS: GOLDDE 0x0042ee60 */
/* ADDRESS: GOLD 0x0042ee60 */
VFS_FILE* vfs_FindFile(const char* name, VFS_DIR* dir, VFS_DIR** found_dir, char recurse)
{
	VFS_FILE* f;

	if (name == 0 || *name == 0 || dir == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 260, "vfs_FindFile(): invalid parameter", 1);
		return 0;
	}
	if (dir->count > 0 && dir->loaded != 0) {
		f = (VFS_FILE*) bsearch(
			name,
			dir->files,
			dir->count,
			sizeof(VFS_FILE),
			(int (*)(const void*, const void*))(g_vfs_case_sensitive != 0 ? vfs_CompareKeyNoCase : vfs_CompareKey)
		);
		if (f != 0) {
			*found_dir = dir;
			return f;
		}
	}
	if (recurse) {
		for (dir = dir->child; dir != 0; dir = dir->next) {
			f = vfs_FindFile(name, dir, found_dir, 1);
			if (f != 0) {
				return f;
			}
		}
	}
	return 0;
}

/* Adds a file to dir: inserts it into the sorted file array once the
 * directory is loaded, else appends it to the pending item list. A name
 * already present is overwritten when the new offset is larger or -1 or its
 * archive index is lower, and cleared when it repeats the offset with no
 * source; a pending-list collision also formats a message that is unused. */
#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00428200 */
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
	char* names;
	int lo;
	int hi;
	int mid;
	int len;
	int off;
	char* dst;
	char* src;
	int cnt;
	char msg[0x400];
	char dir_path[0x400];

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 308, "vfs_AddFile(): enter", 1);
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
				mem = (VFS_FILE*) m_alloc(len + (dir->count + 1) * sizeof(VFS_FILE), "vfs:AddFile(sorted, insert)");
				dst = (char*) mem;
				names = (char*) (mem + dir->count + 1);
				for (lo = 0; lo < dir->count; lo++) {
					strcpy(names, dir->files[lo].name);
					dir->files[lo].name = names;
					names += strlen(dir->files[lo].name) + 1;
				}
				off = mid * sizeof(VFS_FILE);
				src = (char*) dir->files;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (dst);
					const char* copy_src_ = (const char*) (src);
					int copy_len_ = (int) (off);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
				 * 4-byte destination boundary, then dwords, then the tail.
				 * Inputs: edi destination, esi source, ebx byte count.
				 * Clobbers ebx, ecx, esi and edi; the compiler saves the ebx,
				 * esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, off         ; ebx = byte count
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
				dst = (char*) (mem + mid + 1);
				cnt = dir->count * sizeof(VFS_FILE) - off;
				src = (char*) dir->files + off;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) (dst);
					const char* copy_src_ = (const char*) (src);
					int copy_len_ = (int) (cnt);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
				 * 4-byte destination boundary, then dwords, then the tail.
				 * Inputs: edi destination, esi source, ebx byte count.
				 * Clobbers ebx, ecx, esi and edi; the compiler saves the ebx,
				 * esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling
				 * emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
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
				m_FreeTracked(dir->files);
				dir->files = mem;
				f = (VFS_FILE*) ((char*) mem + off);
			}
			else {
				dir->count = 0;
				dir->files = (VFS_FILE*) m_alloc(strlen(name) + 1 + sizeof(VFS_FILE), "vfs:AddFile(sorted, first)");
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
			f->stamp = stamp;
			f->source = source;
			f->archive = archive;
			f->offset = offset;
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
	for (it = dir->items; it != 0; it = it->next) {
		if (vfs_CompareNames(name, it->name) == 0) {
			char old_path[0x400] = "";
			char new_path[0x400] = "";

			vfs_BuildDirPath(dir, g_vfs_root, dir_path);
			if (it->source != 0) {
				vfs_BuildDirPath(it->source, g_vfs_root, old_path);
				*strrchr(old_path, '/') = 0;
				strcat(old_path, vfs_ArchiveExtensions + it->archive * 6);
				strcat(old_path, " ");
			}
			if (source != 0) {
				vfs_BuildDirPath(source, g_vfs_root, new_path);
				*strrchr(new_path, '/') = 0;
				strcat(new_path, vfs_ArchiveExtensions + archive * 6);
			}
			sprintf(msg, "vfs: name collision: \"%s%s\" %s%s", dir_path, name, old_path, new_path);
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 432, msg, 1);
			if (offset > it->offset || offset == (unsigned int) -1 || archive < it->archive) {
				it->offset = offset;
				it->source = source;
				it->stamp = stamp;
				it->packed = packed;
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
		prev = it;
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
#endif

#if defined(REBREW_SERVER)
/* Adds a file path below parent: creates the directories of its path, then the file. */
void vfs_AddFilePath(
	char* path,
	VFS_DIR* parent,
	VFS_DIR* source,
	int stamp,
	int packed,
	unsigned int archive,
	unsigned int offset
)
{
	char buf[0x100];
	char part[0x100];
	char* s;
	char* p;
	VFS_DIR* node;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 475, "vfs_AddPath(): enter", 1);
	if (path[strlen(path) - 1] != '/') {
		node = parent;
		strcpy(buf, path);
		s = buf;
		p = strchr(buf, '/');
		while (p != 0) {
			strcpy(part, s);
			strchr(part, '/')[1] = 0;
			node = vfs_GetSubDir(part, node);
			s = p + 1;
			p = strchr(s, '/');
		}
		vfs_AddFile(s, node, source, stamp, packed, archive, offset);
	}
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x0042f4d0 */
/* ADDRESS: GOLDTL 0x0042ed00 */
/* ADDRESS: GOLDDETL 0x004287c0 */
/* ADDRESS: GOLDDE 0x0042f4d0 */
void vfs_AddFilePath(char* path, void* parent, VFS_DIR* source, int stamp, int packed, int archive, int offset)
{
	char buf[0x100];
	char part[0x100];
	char* s;
	char* p;
	void* node;

	if (path[strlen(path) - 1] != '/') {
		node = parent;
		strcpy(buf, path);
		s = buf;
		p = strchr(buf, '/');
		while (p != 0) {
			strcpy(part, s);
			strchr(part, '/')[1] = 0;
			node = vfs_GetSubDir(part, (VFS_DIR*) node);
			s = p + 1;
			p = strchr(s, '/');
		}
		vfs_AddFile(s, (VFS_DIR*) node, source, stamp, packed, archive, offset);
	}
}
#endif

/* qsort comparator: orders two file entries by name. */
/* ADDRESS: GOLDDETL 0x004288b0 */
/* ADDRESS: GOLDDE 0x0042f5c0 */
int vfs_CompareFiles(const char** a, const char** b)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 496, "vfs_CompareFiles(): enter", 1);
	return strcmp(*a, *b);
}

/* qsort comparator: orders two file entries by name, ignoring case. */
/* ADDRESS: GOLDDETL 0x004288f0 */
/* ADDRESS: GOLDDE 0x0042f600 */
int vfs_CompareFilesNoCase(const void* a, const void* b)
{
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 504, "vfs_CompareFilesNoCase(): enter", 1);
	return stricmp(*(const char**) a, *(const char**) b);
}

/* Turns a directory's pending items into its sorted file array, then does the same for its
 * subdirectories and following siblings when recurse is set. */
/* ADDRESS: GOLDDETL 0x00428910 */
/* ADDRESS: GOLDDE 0x0042f620 */
void vfs_FinishFiles(VFS_DIR* dir, char recurse)
{
	VFS_ITEM* e;
	VFS_ITEM* next;
	char* names;
	int n;
	int len;
	int i;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 520, "vfs_FinishFiles(): enter", 1);
	if (dir->items != 0 && dir->loaded == 0) {
		len = 0;
		n = 0;
		for (e = dir->items; e != 0; e = e->next) {
			n++;
			len += strlen(e->name) + 1;
		}
		dir->count = n;
		dir->files = (VFS_FILE*) m_alloc(len + n * sizeof(VFS_FILE), "vfs:FinishedFiles");
		names = (char*) (dir->files + dir->count);
		for (e = dir->items, i = 0; e != 0; e = next) {
			strcpy(names, e->name);
			dir->files[i].name = names;
			dir->files[i].offset = e->offset;
			dir->files[i].source = e->source;
			dir->files[i].stamp = e->stamp;
			dir->files[i].packed = e->packed;
			dir->files[i].archive = e->archive;
			i++;
			names += strlen(e->name) + 1;
			next = e->next;
			m_pool_free(vfs_ServerItemPool, e);
		}
		dir->items = 0;
		if (g_vfs_case_sensitive != 0) {
			qsort(dir->files, dir->count, sizeof(VFS_FILE), vfs_CompareFilesNoCase);
		}
		else {
			qsort(dir->files, dir->count, sizeof(VFS_FILE), (int (*)(const void*, const void*)) vfs_CompareFiles);
		}
	}
	else if (dir->items == 0) {
		dir->count = 0;
	}
	dir->loaded = 1;
	if (recurse) {
		if (dir->child != 0) {
			vfs_FinishFiles(dir->child, 1);
		}
		if (dir->next != 0) {
			vfs_FinishFiles(dir->next, 1);
		}
	}
}

#if defined(REBREW_SERVER)
/* Walks the '/'-separated directory path from dir down its children;
 * returns the matching node, dir for an empty path, or 0 when path is 0
 * or a component is missing. */
VFS_DIR* vfs_FindPathNode(char* path, VFS_DIR* dir)
{
	char buf[0x100];
	char name[0x100];
	char* p;
	VFS_DIR* cur;
	VFS_DIR* c;

	cur = dir;
	if (path == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 578, "vfs_FindDir(): path == NULL", 1);
		return 0;
	}
	if (*path != 0) {
		strcpy(buf, path);
		vfs_NormalizeCase(buf);
		if (buf[strlen(buf) - 1] != '/') {
			strcat(buf, "/");
		}
		strcpy(name, buf);
		for (p = strchr(name, '/'); p != 0 && cur != 0; p = strchr(name, '/')) {
			p++;
			strcpy(buf, p);
			*p = 0;
			for (c = cur->child; c != 0; c = c->next) {
				if (vfs_CompareNames(c->name, name) == 0) {
					break;
				}
			}
			cur = c;
			strcpy(name, buf);
		}
	}
	return cur;
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x0042f7e0 */
/* ADDRESS: GOLDTL 0x0042f010 */
/* ADDRESS: GOLDDETL 0x00428ad0 */
/* ADDRESS: GOLDDE 0x0042f7e0 */
VFS_DIR* vfs_FindPathNode(char* path, VFS_DIR* dir)
{
	char buf[0x100];
	char name[0x100];
	char* p;
	VFS_DIR* cur;
	VFS_DIR* c;

	cur = dir;
	if (path == 0) {
		return 0;
	}
	if (*path != 0) {
		strcpy(buf, path);
		vfs_NormalizeCase(buf);
		if (buf[strlen(buf) - 1] != '/') {
			strcat(buf, "/");
		}
		strcpy(name, buf);
		for (p = strchr(name, '/'); p != 0 && cur != 0; p = strchr(name, '/')) {
			p++;
			strcpy(buf, p);
			*p = 0;
			for (c = cur->child; c != 0; c = c->next) {
				if (vfs_CompareNames(c->name, name) == 0) {
					break;
				}
			}
			cur = c;
			strcpy(name, buf);
		}
	}
	return cur;
}
#endif

/* Looks a path up: resolves its directory part, then the file name, which may start with '*' to search
 * the subdirectories too; returns the file entry and stores its directory in *found_dir. */
/* ADDRESS: GOLDDETL 0x00428be0 */
/* ADDRESS: GOLDDE 0x0042f8f0 */
VFS_FILE* vfs_LookupPath(char* path, VFS_DIR* root, VFS_DIR** found_dir)
{
	VFS_DIR* dir;
	char* p;
	char* s;
	VFS_FILE* f;
	char buf[0x100];
	char name[0x100];

	dir = root;
	strcpy(buf, path);
	vfs_NormalizeCase(buf);
	vfs_ToSlashes(buf);
	p = buf;
	while (*p != 0 && *p == '/') {
		p++;
	}
	strcpy(name, p);
	if (p != buf) {
		strcpy(buf, name);
	}
	s = strrchr(buf, '/');
	if (s != 0) {
		s++;
		strcpy(name, s);
		*s = 0;
		dir = vfs_FindPathNode(buf, dir);
		if (dir == 0) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 635, "vfs_LookupPath(): directory not found", 1);
			return 0;
		}
	}
	if (name[0] == '*') {
		f = vfs_FindFile(name + 1, dir, &dir, 1);
	}
	else {
		f = vfs_FindFile(name, dir, &dir, 0);
	}
	if (f != 0) {
		*found_dir = dir;
	}
	return f;
}

#if defined(REBREW_SERVER)
/* Writes the path of file (or of dir itself, without its trailing '/', when
 * file is 0) relative to dir's ancestor stop into out; returns out, or 0
 * when dir is 0. */
char* vfs_FormatFilePath(VFS_FILE* file, VFS_DIR* dir, VFS_DIR* stop, char* out)
{
	char tmp[0x100];
	VFS_DIR* p;

	if (dir == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 660, "vfs_GetFilePath(): dir == NULL", 1);
		return 0;
	}
	if (dir != stop) {
		strcpy(out, dir->name);
		if (file != 0) {
			strcat(out, file->name);
			p = dir;
			while (p->parent != 0 && p->parent != stop) {
				p = p->parent;
				strcpy(tmp, p->name);
				strcat(tmp, out);
				strcpy(out, tmp);
			}
			return out;
		}
		else {
			out[strlen(out) - 1] = 0;
			p = dir;
			while (p->parent != 0 && p->parent != stop) {
				p = p->parent;
				strcpy(tmp, p->name);
				strcat(tmp, out);
				strcpy(out, tmp);
			}
		}
	}
	else {
		strcpy(out, file->name);
	}
	return out;
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042f240 */
/* ADDRESS: GOLDDETL 0x00428d00 */
char* vfs_FormatFilePath(VFS_FILE* file, VFS_DIR* dir, VFS_DIR* stop, char* out)
{
	char tmp[0x100];
	VFS_DIR* p;

	if (dir == 0) {
		return 0;
	}
	if (dir != stop) {
		strcpy(out, dir->name);
		if (file != 0) {
			strcat(out, file->name);
			p = dir;
			while (p->parent != 0 && p->parent != stop) {
				p = p->parent;
				strcpy(tmp, p->name);
				strcat(tmp, out);
				strcpy(out, tmp);
			}
			return out;
		}
		else {
			out[strlen(out) - 1] = 0;
			p = dir;
			while (p->parent != 0 && p->parent != stop) {
				p = p->parent;
				strcpy(tmp, p->name);
				strcat(tmp, out);
				strcpy(out, tmp);
			}
		}
	}
	else {
		strcpy(out, file->name);
	}
	return out;
}
#endif

#if defined(REBREW_SERVER)
/* Writes the path of dir relative to its ancestor stop into out. */
char* vfs_BuildDirPath(VFS_DIR* dir, VFS_DIR* stop, char* out)
{
	char tmp[0x100];
	VFS_DIR* p;

	p = dir;
	if (p == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 700, "vfs_GetDirPath(): dir == NULL", 1);
		return 0;
	}
	strcpy(out, p->name);
	while (p != 0) {
		if (p->parent == stop) {
			break;
		}
		p = p->parent;
		strcpy(tmp, p->name);
		strcat(tmp, out);
		strcpy(out, tmp);
	}
	return out;
}
#endif

#if !defined(REBREW_SERVER)
/* SIZE 0x11c */
typedef struct Node {
	char name[0x100];
	int count;
	int data;
	struct Node* next;
	struct Node* child;
	struct Node* parent;
	int pad114;
	char flag;
} Node;

/* ADDRESS: GOLDTL 0x0042f420 */
/* ADDRESS: GOLD 0x0042fbf0 */
/* ADDRESS: GOLDDETL 0x00428ee0 */
/* ADDRESS: GOLDDE 0x0042fbf0 */
char* vfs_BuildDirPath(VFS_DIR* dir, VFS_DIR* stop, char* out)
{
	char tmp[0x100];
	Node* p;

	p = (Node*) dir;
	if (p == 0) {
		return 0;
	}
	strcpy(out, p->name);
	while (p != 0) {
		if (p->parent == (Node*) stop) {
			break;
		}
		p = p->parent;
		strcpy(tmp, p->name);
		strcat(tmp, out);
		strcpy(out, tmp);
	}
	return out;
}
#endif

/* Strips the directory path of dir (root first) from the front of path and
 * writes the remainder into out; returns 0 when path is not below dir. */
char* vfs_GetRelativePath(const char* path, VFS_DIR* dir, char* out)
{
	int len;
	int nlen;
	int i;
	VFS_DIR* cur;
	VFS_DIR* p;
	char buf[0x100];
	char tmp[0x100];

	strcpy(buf, path);
	vfs_NormalizeCase(buf);
	vfs_ToSlashes(buf);
	cur = g_vfs_root;
	while (cur != 0) {
		len = strlen(buf);
		nlen = strlen(cur->name);
		if (g_vfs_case_sensitive != 0) {
			for (i = 0; i < len; i++) {
				if (i >= nlen || toupper(cur->name[i]) != toupper(buf[i])) {
					break;
				}
			}
		}
		else {
			for (i = 0; i < len; i++) {
				if (i >= nlen || cur->name[i] != buf[i]) {
					break;
				}
			}
		}
		if (i != nlen) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG(
				"D:\\Develop\\Units\\vfs\\vfs.c",
				750,
				"vfs_GetRelativePath(): path is outside the root",
				1
			);
			return 0;
		}
		strcpy(tmp, buf + i);
		strcpy(buf, tmp);
		for (p = dir; p != 0 && p->parent != cur; p = p->parent) {
		}
		cur = p;
	}
	strcpy(out, buf);
	return out;
}

/* Writes the path of the directory path names below stop into out; returns out, or 0 when it is missing. */
char* vfs_GetDirPathOf(char* path, VFS_DIR* root, VFS_DIR* stop, char* out)
{
	VFS_DIR* dir;

	dir = vfs_FindPathNode(path, root);
	if (dir != 0) {
		if (dir != stop) {
			vfs_BuildDirPath(dir, stop, out);
		}
		else {
			strcpy(out, "");
		}
		return out;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 778, "vfs_GetDirPathOf(): directory not found", 1);
	return 0;
}

/* Writes the path of the file path names below stop into out; returns out, or 0 when it is missing. */
char* vfs_GetFilePathOf(char* path, VFS_DIR* root, VFS_DIR* stop, char* out)
{
	VFS_FILE* f;

	f = vfs_LookupPath(path, root, &root);
	if (f != 0) {
		vfs_FormatFilePath(f, root, stop, out);
		return out;
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 793, "vfs_GetFilePathOf(): file not found", 1);
	return 0;
}

#if !defined(REBREW_SERVER)

/* ADDRESS: GOLDTL 0x0042f690 */
/* ADDRESS: GOLD 0x0042fca0 */
/* ADDRESS: GOLDDETL 0x00428f90 */
/* ADDRESS: GOLDDE 0x0042fca0 */
int vfs_ResolvePath(int path, int root, int a3, int a4)
{
	VFS_FILE* file;

	file = vfs_LookupPath((char*) path, (VFS_DIR*) root, (VFS_DIR**) &root);
	if (file != 0) {
		vfs_FormatFilePath((VFS_FILE*) file, (VFS_DIR*) root, (VFS_DIR*) a3, (char*) a4);
		return a4;
	}
	return 0;
}
#endif

#if defined(REBREW_SERVER)
/* Mounts path below parent: a .BIN archive directly, or a directory tree
 * whose files and .BIN archives are added recursively; returns the new
 * directory node (sorted when parent is 0). */
VFS_DIR* vfs_MountPath(char* path, VFS_DIR* parent)
{
	VFS_DIR* dir;
	char* ext;
	HANDLE h;
	SYSTEMTIME st;
	FILETIME ft;
	char buf[0x100];
	char dirpath[0x100];
	WIN32_FIND_DATAA fd;
	char name[0x100];
	char sub[0x100];
	char* s;
	char found;
	int i;
	int n;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 818, "vfs_ScanDir(): enter", 1);
	dir = 0;
	strcpy(dirpath, path);
	vfs_NormalizeCase(dirpath);
	if (parent == 0) {
		vfs_ToSlashes(dirpath);
	}
	ext = strrchr(dirpath, '.');
	n = strlen(dirpath) - 1;
	if ((n <= 0 || (dirpath[n] != '/' && dirpath[n] != '\\')) && ext != 0) {
		for (i = 0; i <= 6; i++) {
			if (vfs_CompareNames(ext, vfs_ArchiveExtensions + i * 6) == 0) {
				vfs_ScanArchive(dirpath, parent, i);
			}
		}
	}
	else {
		if (dirpath[strlen(dirpath) - 1] != '/') {
			strcat(dirpath, "/");
		}
		strcpy(buf, dirpath);
		strcat(buf, "*");
		strcpy(sub, buf);
		h = FindFirstFileA(buf, &fd);
		if (h != INVALID_HANDLE_VALUE) {
			if (parent != 0) {
				strcpy(buf, dirpath);
				s = strrchr(buf, '/');
				if (s != 0) {
					*s = 0;
					s = strrchr(buf, '/');
				}
				if (s != 0) {
					strcpy(name, s + 1);
					strcat(name, "/");
				}
				else {
					strcpy(name, "");
				}
			}
			else {
				strcpy(name, dirpath);
			}
			dir = vfs_GetSubDir(name, parent);
			do {
				if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) {
					continue;
				}
				if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
					strcpy(buf, dirpath);
					strcat(buf, fd.cFileName);
					strcat(buf, "/");
					vfs_MountPath(buf, dir);
					continue;
				}
				found = 0;
				strcpy(buf, fd.cFileName);
				vfs_NormalizeCase(buf);
				ext = strrchr(buf, '.');
				if (ext != 0) {
					for (i = 0; i <= 6; i++) {
						if (vfs_CompareNames(ext, vfs_ArchiveExtensions + i * 6) == 0) {
							strcpy(sub, dirpath);
							strcat(sub, buf);
							vfs_MountPath(sub, dir);
							found = 1;
						}
					}
					if (found) {
						continue;
					}
				}
				FileTimeToLocalFileTime(&fd.ftLastWriteTime, &ft);
				FileTimeToSystemTime(&ft, &st);
				vfs_AddFile(
					buf,
					dir,
					0,
					0,
					0,
					0,
					((unsigned long) (st.wYear - 1980) << 25) | ((unsigned long) st.wMonth << 21) |
						((unsigned long) st.wDay << 16) | ((unsigned long) st.wHour << 11) |
						((unsigned long) st.wMinute << 5) | (st.wSecond >> 1)
				);
			} while (FindNextFileA(h, &fd));
			FindClose(h);
		}
	}
	if (parent == 0 && dir != 0) {
		vfs_FinishFiles(dir, 1);
	}
	return dir;
}
#endif

#if !defined(REBREW_SERVER)
/* Mounts path below parent: a .BIN archive directly, or a directory tree whose
 * files and .BIN archives are added recursively; returns the new directory
 * node (sorted when parent is 0). */
/* ADDRESS: GOLDTL 0x0042f6d0 */
/* ADDRESS: GOLD 0x0042fce0 */
/* ADDRESS: GOLDDETL 0x00428fd0 */
/* ADDRESS: GOLDDE 0x0042fce0 */
VFS_DIR* vfs_MountPath(char* path, VFS_DIR* parent)
{
	VFS_DIR* dir;
	char* ext;
	HANDLE h;
	SYSTEMTIME st;
	FILETIME ft;
	char buf[0x100];
	char dirpath[0x100];
	WIN32_FIND_DATAA fd;
	char name[0x100];
	char sub[0x100];
	char* s;
	char found;
	int i;
	int n;

	dir = 0;
	strcpy(dirpath, path);
	vfs_NormalizeCase(dirpath);
	if (parent == 0) {
		vfs_ToSlashes(dirpath);
	}
	ext = strrchr(dirpath, '.');
	n = strlen(dirpath) - 1;
	if ((n <= 0 || (dirpath[n] != '/' && dirpath[n] != '\\')) && ext != 0) {
		for (i = 0; i <= 6; i++) {
			if (vfs_CompareNames(ext, vfs_ArchiveExtensions + i * 6) == 0) {
				vfs_ScanArchive(dirpath, parent, i);
			}
		}
	}
	else {
		if (dirpath[strlen(dirpath) - 1] != '/') {
			strcat(dirpath, "/");
		}
		strcpy(buf, dirpath);
		strcat(buf, "*");
		strcpy(sub, buf);
		h = FindFirstFileA(buf, &fd);
		if (h != INVALID_HANDLE_VALUE) {
			if (parent != 0) {
				strcpy(buf, dirpath);
				s = strrchr(buf, '/');
				if (s != 0) {
					*s = 0;
					s = strrchr(buf, '/');
				}
				if (s != 0) {
					strcpy(name, s + 1);
					strcat(name, "/");
				}
				else {
					strcpy(name, "");
				}
			}
			else {
				strcpy(name, dirpath);
			}
			dir = vfs_GetSubDir(name, parent);
			do {
				if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) {
					continue;
				}
				if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
					strcpy(buf, dirpath);
					strcat(buf, fd.cFileName);
					strcat(buf, "/");
					vfs_MountPath(buf, dir);
					continue;
				}
				found = 0;
				strcpy(buf, fd.cFileName);
				vfs_NormalizeCase(buf);
				ext = strrchr(buf, '.');
				if (ext != 0) {
					for (i = 0; i <= 6; i++) {
						if (vfs_CompareNames(ext, vfs_ArchiveExtensions + i * 6) == 0) {
							strcpy(sub, dirpath);
							strcat(sub, buf);
							vfs_MountPath(sub, dir);
							found = 1;
						}
					}
					if (found) {
						continue;
					}
				}
				FileTimeToLocalFileTime(&fd.ftLastWriteTime, &ft);
				FileTimeToSystemTime(&ft, &st);
				vfs_AddFile(
					buf,
					dir,
					0,
					0,
					0,
					0,
					((unsigned long) (st.wYear - 1980) << 25) | ((unsigned long) st.wMonth << 21) |
						((unsigned long) st.wDay << 16) | ((unsigned long) st.wHour << 11) |
						((unsigned long) st.wMinute << 5) | (st.wSecond >> 1)
				);
			} while (FindNextFileA(h, &fd));
			FindClose(h);
		}
	}
	if (parent == 0 && dir != 0) {
		vfs_FinishFiles(dir, 1);
	}
	return dir;
}
#endif

char* unzOpen(const char* path);
int unzGetCurrentFileInfo(
	char* file,
	unsigned long* info,
	char* name,
	unsigned long name_size,
	void* extra,
	unsigned long extra_size,
	char* comment,
	unsigned long comment_size
);
int unzGetFilePos(char* file, unsigned long* pos, unsigned long* num);
int unzGoToNextFile(char* file);

/* Mounts every entry of a zip archive under a directory named after the archive. */
/* ADDRESS: GOLDDETL 0x00429420 */
/* ADDRESS: GOLDDE 0x00430130 */
void vfs_ScanArchive(char* path, VFS_DIR* parent, unsigned int archive)
{
	char* zip;
	VFS_DIR* dir;
	char* name;
	unsigned long pos;
	unsigned long num;
	unsigned long info[0x14];
	char buf[0x100];

	zip = unzOpen(path);
	if (zip == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 923, "vfs_ScanArchive(): Can't open archive", 1);
		return;
	}
	strcpy(buf, path);
	*strrchr(buf, '.') = 0;
	name = strrchr(buf, '/');
	if (name == 0) {
		name = buf;
	}
	else {
		name++;
	}
	strcat(name, "/");
	dir = vfs_GetSubDir(name, parent);
	do {
		if (unzGetCurrentFileInfo(zip, info, buf, 0x100, 0, 0, 0, 0) == 0) {
			vfs_NormalizeCase(buf);
			vfs_ToSlashes(buf);
			if (info[7] > 0) {
				unzGetFilePos(zip, &pos, &num);
				vfs_AddFilePath(buf, dir, dir, pos, num, archive, info[4]);
			}
		}
	} while (unzGoToNextFile(zip) == 0);
	unzClose(zip);
}

/* Frees dir, its siblings and their subtrees with their files and pending items. */
#ifndef REBREW_SERVER
extern char vfs_ItemPool[];
#endif
/* ADDRESS: GOLDDETL 0x00429550 */
/* ADDRESS: GOLDDE 0x00430260 */
void vfs_FreeDirs(VFS_DIR* n)
{
	VFS_DIR* next;
	VFS_ITEM* it;
	VFS_ITEM* nx;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 957, "vfs_FreeDirs(): enter", 1);
	while (n != 0) {
		it = n->items;
		next = n->next;
		while (it != 0) {
			nx = it->next;
			m_pool_free(vfs_ServerItemPool, it);
			it = nx;
		}
		if (n->files != 0) {
			m_FreeTracked(n->files);
			n->files = 0;
		}
		if (n->child != 0) {
			vfs_FreeDirs(n->child);
		}
		m_FreeTracked(n);
		n = next;
	}
}

/* Creates every missing directory of path below dir. */
/* ADDRESS: GOLDDETL 0x004295d0 */
/* ADDRESS: GOLD 0x004302e0 */
/* ADDRESS: GOLDDE 0x004302e0 */
char vfs_MakeDirs(char* path, VFS_DIR* dir)
{
	char* s;
	long h;
	char p[0x100];
	char rest[0x100];
	char cur[0x100];
	char base[0x100];
	struct _finddata_t fd;

	if (path == 0 || *path == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 991, "vfs_MakeDirs(): empty path", 1);
		return 0;
	}
	strcpy(p, path);
	s = strrchr(p, '/');
	if (s != 0) {
		vfs_BuildDirPath(dir, 0, base);
		s[1] = 0;
		strcpy(rest, p);
		s = strchr(rest, '/');
		while (s != 0) {
			s++;
			strcpy(p, s);
			*s = 0;
			strcat(base, rest);
			strcpy(cur, base);
			s = strrchr(cur, '/');
			if (s != 0) {
				*s = 0;
			}
			h = _findfirst(cur, &fd);
			if (h == -1) {
				if (mkdir(cur) != 0) {
					/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
					REBREW_VFS_LAYOUT_LOG(
						"D:\\Develop\\Units\\vfs\\vfs.c",
						1015,
						"vfs_MakeDirs(): Can't create directory",
						1
					);
					return 0;
				}
			}
			else {
				_findclose(h);
			}
			strcpy(rest, p);
			s = strchr(rest, '/');
		}
	}
	return 1;
}

/* Deletes a loose file (one not inside an archive) from disk and from its directory's file array. */
char vfs_RemoveFile(char* path, VFS_DIR* root)
{
	VFS_DIR* dir;
	char buf[0x100];
	VFS_FILE* e;
	VFS_DIR* d;

	e = vfs_LookupPath(path, root, &dir);
	if (e != 0 && e->source == 0) {
		d = dir;
		if (d != 0 && d->loaded != 0) {
			vfs_FormatFilePath(e, d, 0, buf);
			vfs_ToBackslashes(buf);
			if (--d->count == 0) {
				m_FreeTracked(d->files);
				d->files = 0;
			}
			else {
				memmove(e, e + 1, (d->count - (e - d->files)) * sizeof(VFS_FILE));
			}
			return remove(buf) == 0;
		}
	}
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1052, "vfs_RemoveFile(): file not found", 1);
	return 0;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
extern int unzGoToFilePos(char* file, unsigned long pos, unsigned long num);
extern int unzOpenCurrentFile(char* file);
/* Opens path below root (TL client 0x42ff50; its messages name it vfs:Open and vfs_Tfopen). mode letters:
 * R or W read or write, B or T binary or text, Z or N gzip or plain. A file inside a zip archive opens as
 * the archive member; a loose or new file through gzopen or fopen. */
/* ADDRESS: GOLDDE 0x00430470 */
void* vfs_Tfopen(char* path, char* mode, VFS_DIR* root)
{
	char* stream;
	unsigned char packed;
	unsigned char binary;
	unsigned char read;
	VFS_DIR* dir;
	char* modes[2];
	char* p;
	VFS_FILE* file;
	char* zip;
	void* h;
	int err;
	char name[0x100];
	unsigned long info[0x14];
	char arch[0x100];
	char entry[0x100];

	stream = 0;
	if (path == 0 || *path == 0 || mode == 0 || root == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1088, "vfs_Tfopen(): invalid parameter", 1);
		goto done;
	}
	binary = 1;
	read = 1;
	packed = 1;
	for (p = mode; *p != 0; p++) {
		switch (toupper(*p)) {
		case 'B':
			binary = 1;
			break;
		case 'N':
			packed = 0;
			break;
		case 'R':
			read = 1;
			break;
		case 'T':
			binary = 0;
			break;
		case 'W':
			read = 0;
			break;
		case 'Z':
			packed = 1;
			break;
		}
	}
	if (read) {
		file = vfs_LookupPath(path, root, &dir);
		if (file == 0) {
			goto not_found;
		}
		if (file->source != 0) {
			if (!binary) {
				ReportMessage("Unsupported Read-Mode in vfs:Open (textfile inside zip)");
				return 0;
			}
			vfs_FormatFilePath(0, file->source, 0, arch);
			strcat(arch, vfs_ArchiveExtensions + file->archive * 6);
			vfs_ToBackslashes(arch);
			zip = unzOpen(arch);
			if (zip == 0) {
				goto not_found;
			}
			vfs_FormatFilePath(file, dir, file->source, entry);
			_strupr(entry);
			if ((unsigned long) file->stamp > 0) {
				err = unzGoToFilePos(zip, file->stamp, file->packed);
				if (unzGetCurrentFileInfo(zip, info, name, 0x100, 0, 0, 0, 0) != 0) {
					goto close;
				}
				_strupr(name);
				vfs_ToSlashes(name);
				if (info[8] > 0 && strcmp(entry, name) == 0) {
				open_member:
					err = unzOpenCurrentFile(zip);
				}
				if (err != 0) {
					goto close;
				}
				stream = (char*) m_PoolAlloc(vfs_ServerStreamPool, 0x140, 0x10);
				((vfs_mode_bits*) (stream + 0x13c))->b2 = 1;
				((vfs_mode_bits*) (stream + 0x13c))->b4 = 1;
				*(char**) (stream + 0x100) = zip;
				goto opened;
			}
			do {
				if (unzGetCurrentFileInfo(zip, info, name, 0x100, 0, 0, 0, 0) == 0) {
					_strupr(name);
					vfs_ToSlashes(name);
					if (info[8] > 0 && strcmp(entry, name) == 0) {
						goto open_member;
					}
				}
			} while (unzGoToNextFile(zip) == 0);
		close:
			unzClose(zip);
		not_found:
			sprintf(entry, "vfs_Tfopen: Could not find \"%s\"!!", path);
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1169, entry, 1);
			return stream;
		}
		modes[0] = "rt";
		modes[1] = "rb";
		vfs_FormatFilePath(file, dir, 0, arch);
		vfs_ToBackslashes(arch);
		if (packed) {
			h = gzopen(arch, modes[binary]);
		}
		else {
			h = fopen(arch, modes[binary]);
		}
		if (h == 0) {
			goto not_found;
		}
		stream = (char*) m_PoolAlloc(vfs_ServerStreamPool, 0x140, 0x10);
		*(void**) (stream + 0x100) = h;
		((vfs_mode_bits*) (stream + 0x13c))->b4 = 0;
	opened:
		strcpy(stream, path);
		((vfs_mode_bits*) (stream + 0x13c))->b5 = 0;
		((vfs_mode_bits*) (stream + 0x13c))->read = 1;
	set_mode:
		((vfs_mode_bits*) (stream + 0x13c))->b1 = binary;
		((vfs_mode_bits*) (stream + 0x13c))->compressed = packed;
		vfs_OpenStreamCount++;
		return stream;
	}
	for (p = path; *p == '\\' || *p == '/'; p++) {
	}
	strcpy(name, p);
	vfs_ToSlashes(name);
	strcpy(entry, name);
	vfs_NormalizeCase(name);
	file = vfs_LookupPath(name, root, &dir);
	if (file == 0 || file->source != 0) {
		if (!vfs_MakeDirs(entry, root)) {
			/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1207, "vfs_Tfopen(): Can't create directories", 1);
			return 0;
		}
		if (file == 0) {
			vfs_AddFilePath(name, root, 0, 0, 0, 0, -1);
			file = vfs_LookupPath(name, root, &dir);
			if (file == 0) {
				sprintf(entry, "vfs_Tfopen: Could write to \"%s\"!!", path);
				ReportMessage(entry);
				return stream;
			}
		}
	}
	modes[0] = "wt";
	modes[1] = "wb";
	file->offset = -1;
	file->source = 0;
	file->stamp = 0;
	vfs_FormatFilePath(file, dir, 0, arch);
	vfs_ToBackslashes(arch);
	if (packed) {
		h = gzopen(arch, modes[binary]);
	}
	else {
		h = fopen(arch, modes[binary]);
	}
	if (h == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1234, "vfs_Tfopen(): Can't open file for writing", 1);
		goto done;
	}
	stream = (char*) m_PoolAlloc(vfs_ServerStreamPool, 0x140, 0x10);
	*(void**) (stream + 0x100) = h;
	strcpy(stream, path);
	((vfs_mode_bits*) (stream + 0x13c))->read = 0;
	((vfs_mode_bits*) (stream + 0x13c))->b5 = 0;
	goto set_mode;
done:
	return stream;
}
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
typedef struct VFS_FILE_42ff50 {
	char* name;
	unsigned int offset;
	struct VFS_DIR* source;
	int packed;
	int stamp;
	unsigned int archive;
} VFS_FILE_42ff50;

typedef struct {
	unsigned char read : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char compressed : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} VFS_MODE_BITS_42ff50;

int unzGoToFilePos(char* file, unsigned long pos, unsigned long num);
int unzOpenCurrentFile(char* file);
void ReportMessage(const char*);

/* ADDRESS: GOLDTL 0x0042ff50 */
/* ADDRESS: GOLDDETL 0x00429760 */
void* vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root)
{
	char* stream;
	unsigned char packed;
	unsigned char binary;
	unsigned char read;
	struct VFS_DIR* dir;
	char* modes[2];
	char* p;
	VFS_FILE_42ff50* file;
	char* zip;
	void* h;
	int err;
	char name[0x100];
	char entry[0x100];
	char arch[0x100];
	unsigned long info[0x14];

	stream = 0;
	if (!path || !*path || !root || !mode) {
		return stream;
	}
	binary = 1;
	read = 1;
	packed = 1;
	for (p = mode; *p; p++) {
		switch (toupper(*p)) {
		case 'B':
			binary = 1;
			break;
		case 'N':
			packed = 0;
			break;
		case 'R':
			read = 1;
			break;
		case 'T':
			binary = 0;
			break;
		case 'W':
			read = 0;
			break;
		case 'Z':
			packed = 1;
			break;
		}
	}
	if (read) {
		file = (VFS_FILE_42ff50*) vfs_LookupPath(path, root, &dir);
		if (!file) {
			goto not_found;
		}
		if (file->source) {
			if (!binary) {
				ReportMessage("Unsupported Read-Mode in vfs:Open (textfile inside zip)");
				return 0;
			}
			vfs_FormatFilePath(0, (VFS_DIR*) file->source, 0, arch);
			strcat(arch, vfs_ArchiveExtensions + file->archive * 6);
			vfs_ToBackslashes(arch);
			zip = unzOpen(arch);
			if (!zip) {
				goto not_found;
			}
			vfs_FormatFilePath((VFS_FILE*) file, (VFS_DIR*) dir, (VFS_DIR*) file->source, entry);
			strupr(entry);
			if ((unsigned long) file->stamp > 0) {
				err = unzGoToFilePos(zip, file->stamp, file->packed);
				if (unzGetCurrentFileInfo(zip, info, name, 0x100, 0, 0, 0, 0) == 0) {
					strupr(name);
					vfs_ToSlashes(name);
					if (info[8] > 0 && strcmp(entry, name) == 0) {
						if (unzOpenCurrentFile(zip) != 0) {
							goto close_zip;
						}
					allocate_member:
						stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
						((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b2 = 1;
						((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b4 = 1;
						*(char**) (stream + 0x100) = zip;
						goto opened;
					}
				}
				else {
					goto close_zip;
				}
				if (err != 0) {
					goto close_zip;
				}
				goto allocate_member;
			}
			do {
				if (unzGetCurrentFileInfo(zip, info, name, 0x100, 0, 0, 0, 0) == 0) {
					strupr(name);
					vfs_ToSlashes(name);
					if (info[8] > 0 && strcmp(entry, name) == 0) {
						if (unzOpenCurrentFile(zip) == 0) {
							goto allocate_member;
						}
						break;
					}
				}
			} while (unzGoToNextFile(zip) == 0);
		close_zip:
			unzClose(zip);
		not_found:
			sprintf(entry, "vfs_Tfopen: Could not find \"%s\"!!", path);
			return stream;
		}
		modes[0] = "rt";
		modes[1] = "rb";
		vfs_FormatFilePath((VFS_FILE*) file, (VFS_DIR*) dir, 0, arch);
		vfs_ToBackslashes(arch);
		if (packed) {
			h = gzopen(arch, modes[binary]);
		}
		else {
			h = fopen(arch, modes[binary]);
		}
		if (h == 0) {
			goto not_found;
		}
		stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
		*(void**) (stream + 0x100) = h;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b4 = 0;
	opened:
		strcpy(stream, path);
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b5 = 0;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->read = 1;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b1 = binary;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->compressed = packed;
		vfs_OpenStreamCount = vfs_OpenStreamCount + 1;
	}
	else {
		for (p = path; *p && (*p == '\\' || *p == '/'); p++) {
		}
		strcpy(name, p);
		vfs_ToSlashes(name);
		strcpy(entry, name);
		vfs_NormalizeCase(name);
		file = (VFS_FILE_42ff50*) vfs_LookupPath(name, root, &dir);
		if (!file || file->source) {
			if (!vfs_MakeDirs(entry, root)) {
				return 0;
			}
			if (!file) {
				vfs_AddFilePath(name, root, 0, 0, 0, 0, -1);
				file = (VFS_FILE_42ff50*) vfs_LookupPath(name, root, &dir);
			}
		}
		if (file) {
			modes[0] = "wt";
			modes[1] = "wb";
			file->offset = -1;
			file->source = 0;
			file->stamp = 0;
			vfs_FormatFilePath((VFS_FILE*) file, (VFS_DIR*) dir, 0, arch);
			vfs_ToBackslashes(arch);
			if (packed) {
				h = gzopen(arch, modes[binary]);
			}
			else {
				h = fopen(arch, modes[binary]);
			}
			if (h == 0) {
				return stream;
			}
			stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
			*(void**) (stream + 0x100) = h;
			strcpy(stream, path);
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->read = 0;
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b5 = 0;
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b1 = binary;
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->compressed = packed;
			vfs_OpenStreamCount = vfs_OpenStreamCount + 1;
			return stream;
		}
		sprintf(entry, "vfs_Tfopen: Could write to \"%s\"!!", path);
		ReportMessage(entry);
	}
	return stream;
}
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00430aa0 */
int CloseVfsStream(void* stream)
{
	int result;
	int n;
	unsigned int value;
	char* write_cursor;

	result = 0;
	if (stream != 0) {
		if (*(unsigned char*) ((char*) stream + 0x13c) & 0x20) {
			if (*(unsigned char*) ((char*) stream + 0x13c) & 8) {
				if (*(unsigned char*) ((char*) stream + 0x13c) & 1) {
					inflateEnd((z_streamp) ((char*) stream + 0x100));
				}
				else {
					deflate((z_streamp) ((char*) stream + 0x100), 4);
					deflateEnd((z_streamp) ((char*) stream + 0x100));
					if (*(unsigned int*) ((char*) stream + 0x110) >= 8) {
						write_cursor = *(char**) ((char*) stream + 0x10c);
						value = *(unsigned int*) ((char*) stream + 0x138);
						n = 4;
						do {
							*write_cursor = (char) value;
							value >>= 8;
							write_cursor++;
						} while (--n != 0);
						value = *(unsigned int*) ((char*) stream + 0x108);
						n = 4;
						do {
							*write_cursor = (char) value;
							value >>= 8;
							write_cursor++;
						} while (--n != 0);
						*(unsigned int*) ((char*) stream + 0x114) += 8;
						*(char**) ((char*) stream + 0x10c) += 8;
						*(unsigned int*) ((char*) stream + 0x110) -= 8;
					}
				}
			}
			if (!(*(unsigned char*) ((char*) stream + 0x13c) & 1)) {
				result = *(unsigned int*) ((char*) stream + 0x114);
			}
		}
		else {
			if (*(void**) ((char*) stream + 0x100) != 0) {
				if ((*(unsigned char*) ((char*) stream + 0x13c) & 1) &&
					(*(unsigned char*) ((char*) stream + 0x13c) & 0x10)) {
					unzCloseCurrentFile(*(void**) ((char*) stream + 0x100));
					unzClose(*(void**) ((char*) stream + 0x100));
				}
				else if (*(unsigned char*) ((char*) stream + 0x13c) & 8) {
					gzclose(*(void**) ((char*) stream + 0x100));
				}
				else {
					fclose(*(void**) ((char*) stream + 0x100));
				}
			}
		}
		vfs_OpenStreamCount--;
		m_pool_free((int*) &vfs_ServerStreamPool, stream);
	}
	return result;
}
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00430580 */
/* ADDRESS: GOLDDETL 0x00429d90 */
int CloseVfsStream(void* stream)
{
	int result;
	int n;
	unsigned int value;
	char* write_cursor;

	result = 0;
	if (stream != 0) {
		if (*(unsigned char*) ((char*) stream + 0x13c) & 0x20) {
			if (*(unsigned char*) ((char*) stream + 0x13c) & 8) {
				if (*(unsigned char*) ((char*) stream + 0x13c) & 1) {
					inflateEnd((z_streamp) ((char*) stream + 0x100));
				}
				else {
					deflate((z_streamp) ((char*) stream + 0x100), 4);
					deflateEnd((z_streamp) ((char*) stream + 0x100));
					if (*(unsigned int*) ((char*) stream + 0x110) >= 8) {
						write_cursor = *(char**) ((char*) stream + 0x10c);
						value = *(unsigned int*) ((char*) stream + 0x138);
						n = 4;
						do {
							*write_cursor = (char) value;
							value >>= 8;
							write_cursor++;
						} while (--n != 0);
						value = *(unsigned int*) ((char*) stream + 0x108);
						n = 4;
						do {
							*write_cursor = (char) value;
							value >>= 8;
							write_cursor++;
						} while (--n != 0);
						*(unsigned int*) ((char*) stream + 0x114) += 8;
						*(char**) ((char*) stream + 0x10c) += 8;
						*(unsigned int*) ((char*) stream + 0x110) -= 8;
					}
				}
			}
			if (!(*(unsigned char*) ((char*) stream + 0x13c) & 1)) {
				result = *(unsigned int*) ((char*) stream + 0x114);
			}
		}
		else {
			if (*(void**) ((char*) stream + 0x100) != 0) {
				if ((*(unsigned char*) ((char*) stream + 0x13c) & 1) &&
					(*(unsigned char*) ((char*) stream + 0x13c) & 0x10)) {
					unzCloseCurrentFile(*(void**) ((char*) stream + 0x100));
					unzClose(*(void**) ((char*) stream + 0x100));
				}
				else if (*(unsigned char*) ((char*) stream + 0x13c) & 8) {
					gzclose(*(void**) ((char*) stream + 0x100));
				}
				else {
					fclose(*(void**) ((char*) stream + 0x100));
				}
			}
		}
		vfs_OpenStreamCount--;
		m_pool_free((int*) vfs_ServerStreamPool, stream);
	}
	return result;
}
#endif
int vfs_ReadData(char* buf, int size, int count, char* stream);
#if defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
/* Native German reads extract bit 5 with shr/and rather than retain mask 0x20. */
#define vfs_READ_MEMORY_FLAG(flags) (((unsigned char) (flags) >> 5) & 1)
#else
#define vfs_READ_MEMORY_FLAG(flags) ((flags) & 0x20)
#endif

/* ADDRESS: SERVERDE 0x10008800 */
int vfs_ReadData(char* buf, int size, int count, char* stream)
{
	char name[0x100];
	int result;
	char* zstrm;
	/* The target homes the cursor pointer at [ebp-0xc] and the byte count
	 * at [ebp-8].  The count's home comes from the copy prelude, which
	 * names it as an asm operand; this local supplies the cursor's. */
	int zp;
	int total;
	char flags;
#if defined(REBREW_SERVERDE)
	char* src;
#endif

	result = -1;
	if (stream == 0) {
		goto done;
	}
	flags = *(unsigned char*) (stream + 0x13c);
	if (!(flags & 1)) {
		goto done;
	}
	zstrm = stream + 0x100;
	zp = (int) zstrm;
#if defined(REBREW_SERVERDE)
	/* Native 0x10008835 loads the source once and extracts the memory bit. */
	src = *(char**) zstrm;
#endif
	if (*(int*) zstrm == 0 && !(flags & 0x20)) {
		goto done;
	}
	total = size * count;
	if (vfs_READ_MEMORY_FLAG(flags) && !(flags & 8)) {
		unsigned int avail;

		avail = *(unsigned int*) (stream + 0x104);
		if (avail < (unsigned int) total) {
			total = (int) avail;
		}
	}
	if (total == 0) {
		result = total;
		goto done;
	}
	if (buf == 0) {
		goto done;
	}
	if (vfs_READ_MEMORY_FLAG(flags)) {
		if (flags & 8) {
			*(char**) (stream + 0x10c) = buf;
			*(int*) (stream + 0x110) = total;
			inflate((void*) zp, 2);
			result = total - *(int*) (stream + 0x110);
			goto done;
		}
		{
			char* fsrc;

#if defined(REBREW_SERVERDE)
			fsrc = src;
#else
			fsrc = *(char**) zp;
#endif
			/* The original's copy is the 24-byte hand-written alignment
			 * prelude (archived docs/msvc6-allocator.md Finding 19): dest-align,
			 * then dwords, then the remainder, with a short-count fallback.
			 * Recorded C probes did not emit it. */
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (buf);
				const char* copy_src_ = (const char*) (fsrc);
				int copy_len_ = (int) (total);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, buf         ; edi = destination
				mov esi, fsrc        ; esi = source
				mov ebx, total       ; ebx = byte count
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
		result = total;
		*(char**) zp += total;
		{
			int avail;
			int consumed;
			avail = *(int*) (stream + 0x104);
			consumed = *(int*) (stream + 0x108);
			avail -= total;
			consumed += total;
			*(int*) (stream + 0x104) = avail;
			*(int*) (stream + 0x108) = consumed;
		}
		goto done;
	}
	if (flags & 0x10) {
#if defined(REBREW_SERVERDE)
		result = unzReadCurrentFile((int) src, buf, (unsigned int) total);
#else
		result = unzReadCurrentFile(*(int*) zstrm, buf, (unsigned int) total);
#endif
		flags = *(unsigned char*) (stream + 0x13c);
		if (!(flags & 4)) {
			goto done;
		}
		if ((unsigned int) result < 2) {
			goto done;
		}
		*(unsigned char*) (stream + 0x13c) = (unsigned char) (flags & ~4);
		if ((unsigned int) *(unsigned char*) buf != *(unsigned int*) &g_gzip_magic_1f ||
			(unsigned int) *(unsigned char*) (buf + 1) != *(unsigned int*) &g_gzip_magic_8b) {
			goto done;
		}
		sprintf(name, "vfs: gz-compressed file (\"%s\") in zip found!", stream);
		LogMessageInternal("D:\\Develop\\Units\\vfs\\vfs.c", 0x5b4, name, 1);
		goto done;
	}
	if (flags & 8) {
#if defined(REBREW_SERVERDE)
		result = gzread(src, buf, total);
#else
		result = gzread(*(char**) zstrm, buf, total);
#endif
		goto done;
	}
#if defined(REBREW_SERVERDE)
	result = fread(buf, size, count, (FILE*) src);
#else
	result = fread(buf, size, count, *(FILE**) zstrm);
#endif
done:
	return result;
}
#undef vfs_READ_MEMORY_FLAG
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004306b0 */
/* ADDRESS: GOLDDETL 0x00429ec0 */
int vfs_ReadData(char* buf, int size, int count, char* stream)
{
	int result;
	int total;
	char* zstrm;
	char name[0x100];
	unsigned char flags, memory;
	char* src;

	result = -1;
	if (stream == 0) {
		goto done;
	}
	flags = (unsigned char) stream[0x13c];
	if (!(flags & 1)) {
		goto done;
	}
	zstrm = stream + 0x100;
	src = *(char**) zstrm;
	if (src == 0 && !(flags & 0x20)) {
		goto done;
	}
	total = size * count;
	memory = (flags >> 5) & 1;
	if (memory && !(flags & 8)) {
		unsigned int avail;

		avail = *(unsigned int*) (stream + 0x104);
		if (avail < (unsigned int) total) {
			total = (int) avail;
		}
	}
	if (total == 0) {
		result = total;
		goto done;
	}
	if (buf == 0) {
		goto done;
	}
	if (memory) {
		if (flags & 8) {
			*(char**) (stream + 0x10c) = buf;
			*(int*) (stream + 0x110) = total;
			inflate((z_streamp) zstrm, 2);
			result = total - *(int*) (stream + 0x110);
			goto done;
		}
		{
			count = (int) src;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (buf);
				const char* copy_src_ = (const char*) (count);
				int copy_len_ = (int) (total);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, buf         ; edi = destination
				mov esi, count       ; esi = source
				mov ebx, total       ; ebx = byte count
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short CopyDone   ; too short for the aligned path: do it all bytewise
				rep movsb            ; copy one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep movsd            ; copy four bytes at a time
			CopyDone:
				add ecx, ebx         ; ecx = remaining bytes
				rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
		}
		result = total;
		*(char**) zstrm += total;
		{
			int avail = *(int*) (stream + 0x104);
			int consumed = *(int*) (stream + 0x108);

			*(int*) (stream + 0x104) = avail - total;
			*(int*) (stream + 0x108) = consumed + total;
		}
		goto done;
	}
	if (flags & 0x10) {
		result = unzReadCurrentFile((int) src, buf, (unsigned int) total);
		flags = (unsigned char) stream[0x13c];
		if (!(flags & 4)) {
			goto done;
		}
		if ((unsigned int) result < 2) {
			goto done;
		}
		*(unsigned char*) (stream + 0x13c) = (unsigned char) (flags & ~4);
		if (*(unsigned char*) buf != *(int*) &g_gzip_magic_1f ||
			*((unsigned char*) buf + 1) != *(int*) &g_gzip_magic_8b) {
			goto done;
		}
		sprintf(name, "vfs: gz-compressed file (\"%s\") in zip found!", stream);
		goto done;
	}
	if (flags & 8) {
		result = gzread((void*) src, buf, (unsigned int) total);
		goto done;
	}
	result = fread(buf, size, count, (FILE*) src);
done:
	return result;
}
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00430bd0 */
/* ADDRESS: GOLDDE 0x00430bd0 */
int vfs_ReadData(char* buffer, int size, int count, char* file)
{
	unsigned int bytes;
	unsigned int result;
	unsigned char flags;
	unsigned char memory;
	void* copySrc;
	char text[0x100];

	result = (unsigned int) -1;
	if (!file) {
		goto done;
	}
	flags = (unsigned char) file[0x13c];
	if (!(flags & 1) || (!*(void**) (file + 0x100) && !(flags & 0x20))) {
		goto done;
	}
	bytes = (unsigned int) size * (unsigned int) count;
	memory = (flags >> 5) & 1;
	if (memory && !(flags & 8) && *(unsigned int*) (file + 0x104) < bytes) {
		bytes = *(unsigned int*) (file + 0x104);
	}
	if (!bytes) {
		result = bytes;
		goto done;
	}
	if (!buffer) {
		goto done;
	}
	if (memory) {
		if (flags & 8) {
			*(void**) (file + 0x10c) = buffer;
			*(unsigned int*) (file + 0x110) = bytes;
			inflate((z_streamp) (file + 0x100), 2);
			result = bytes - *(unsigned int*) (file + 0x110);
			goto done;
		}
		copySrc = *(void**) (file + 0x100);
		/* Reviewed original operand-homed copy core at 0x430c99..ba. */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (buffer);
			const char* copy_src_ = (const char*) (copySrc);
			int copy_len_ = (int) (bytes);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
            mov edi, buffer      ; edi = destination
            mov esi, copySrc     ; esi = source
            mov ebx, bytes       ; ebx = byte count
            lea ecx, [edi+edi*2] ; ecx = 3 * destination
            and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx         ; bytes left after the head
            jle short read_tail  ; too short for the aligned path: do it all bytewise
            rep movsb            ; copy one byte at a time
            mov ecx, ebx         ; ecx = bytes after the head
            and ebx, 3           ; ebx = tail bytes
            shr ecx, 2           ; ecx = whole dwords
            rep movsd            ; copy four bytes at a time
        read_tail:
            add ecx, ebx         ; ecx = remaining bytes
            rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
		result = bytes;
		*(char**) (file + 0x100) += bytes;
		{
			unsigned int avail;
			unsigned int consumed;
			avail = *(unsigned int*) (file + 0x104);
			consumed = *(unsigned int*) (file + 0x108);
			avail -= bytes;
			consumed += bytes;
			*(unsigned int*) (file + 0x104) = avail;
			*(unsigned int*) (file + 0x108) = consumed;
		}
		goto done;
	}
	if (flags & 0x10) {
		result = unzReadCurrentFile(*(int*) (file + 0x100), buffer, bytes);
		if ((file[0x13c] & 4) && result >= 2) {
			file[0x13c] &= 0xfb;
			if (((unsigned char*) buffer)[0] == vfs_GzipMagic1f && ((unsigned char*) buffer)[1] == vfs_GzipMagic8b) {
				sprintf(text, "vfs: gz-compressed file (\"%s\") in zip found!", file);
			}
		}
		goto done;
	}
	if (flags & 8) {
		result = gzread(*(gzFile*) (file + 0x100), buffer, bytes);
		goto done;
	}
	result = fread(buffer, (unsigned int) size, (unsigned int) count, *(FILE**) (file + 0x100));
done:
	return (int) result;
}
#endif

/* Client-only stream helpers (TL client 0x430870..0x430c50, between vfs_ReadData and vfs_OpenStream;
 * discarded). */

#if defined(REBREW_SERVER)
/* Reads one byte; -1 at the end or on error. */
int vfs_GetChar(char* stream)
{
	char c;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1431, "vfs_fgetc(): enter", 1);
	if (vfs_ReadData(&c, 1, 1, stream) == 1) {
		return c;
	}
	return -1;
}
#endif

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x00430d90 */
/* ADDRESS: GOLDTL 0x00430870 */
/* ADDRESS: GOLDDETL 0x0042a080 */
/* ADDRESS: GOLDDE 0x00430d90 */
int vfs_GetChar(void* stream)
{
	char c;

	if (vfs_ReadData(&c, 1, 1, stream) == 1) {
		return c;
	}
	return -1;
}
#endif

/* Reads one line of at most max characters into buf, dropping the line end. */
/* ADDRESS: GOLDDETL 0x0042a0b0 */
/* ADDRESS: GOLDDE 0x00430dc0 */
char* vfs_fgets(char* buf, int max, char* stream)
{
	int c;
	char* p;
	int i;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1446, "vfs_fgets(): enter", 1);
	c = vfs_GetChar(stream);
	if (c == -1) {
		return 0;
	}
	p = buf;
	i = 0;
	while (c != '\r' && c != '\n' && c != -1 && i < max) {
		*p++ = (char) c;
		i++;
		c = vfs_GetChar(stream);
	}
	*p = 0;
	if (c != -1) {
		while (c == '\r' || c == '\n') {
			c = vfs_GetChar(stream);
		}
	}
	return buf;
}

/* Writes count items of size bytes: into a memory stream (deflated when compressed), through gzwrite, or
 * through fwrite. Returns the bytes or items written, -1 on error. */
/* ADDRESS: GOLDDETL 0x0042a120 */
/* ADDRESS: GOLDDE 0x00430e30 */
unsigned int vfs_fwrite(void* buf, int size, int count, char* stream)
{
	int result;
	int total;
	void* h;
	unsigned char flags;
	char mem;

	result = -1;
	if (stream == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1480, "vfs_fwrite(): stream == NULL", 1);
		goto done;
	}
	flags = *(unsigned char*) (stream + 0x13c);
	if (flags & 1) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1486, "vfs_fwrite(): stream is read-only", 1);
		goto done;
	}
	h = *(void**) (stream + 0x100);
	if (h == 0 && !(flags & 0x20)) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1492, "vfs_fwrite(): no file handle", 1);
		goto done;
	}
	total = size * count;
	mem = (flags >> 5) & 1;
	if (mem && !(flags & 8) && *(unsigned int*) (stream + 0x110) < (unsigned int) total) {
		total = *(int*) (stream + 0x110);
	}
	if (total == 0) {
		result = total;
		goto done;
	}
	if (buf == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1506, "vfs_fwrite(): buf == NULL", 1);
		goto done;
	}
	if (mem) {
		if (flags & 8) {
			*(char**) (stream + 0x100) = buf;
			*(int*) (stream + 0x104) = total;
			deflate((z_streamp) (stream + 0x100), 0);
			*(unsigned int*) (stream + 0x138) = crc32(*(unsigned int*) (stream + 0x138), (unsigned char*) buf, total);
			result = total - *(int*) (stream + 0x104);
			goto done;
		}
		{
			char* fdest;

			fdest = *(char**) (stream + 0x10c);
			/* The same hand-written alignment copy as vfs_ReadData's. */
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (fdest);
				const char* copy_src_ = (const char*) (buf);
				int copy_len_ = (int) (total);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
			 * 4-byte destination boundary, then dwords, then the tail. Inputs:
			 * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
			 * esi and edi; the compiler saves the ebx, esi and edi it sees
			 * used. Asm because the original likely used an inline asm copy
			 * macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, fdest       ; edi = destination
				mov esi, buf         ; esi = source
				mov ebx, total       ; ebx = byte count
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
		*(char**) (stream + 0x10c) += total;
		*(int*) (stream + 0x110) -= total;
		*(int*) (stream + 0x114) += total;
		result = total;
		goto done;
	}
	if (flags & 8) {
		result = gzwrite(h, buf, total);
		goto done;
	}
	result = fwrite(buf, size, count, h);
done:
	return result;
}

/* Seeks a plain, gzip or zip-member stream opened for reading; a zip member seeks forward by reading. */
/* ADDRESS: GOLDDETL 0x0042a290 */
/* ADDRESS: GOLDDE 0x00430fa0 */
int vfs_fseek(char* s, int off, int whence)
{
	extern long unztell(void* file);
	extern int unzOpenCurrentFile(char* file);
	int r;
	int pos;
	void* buf;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1566, "vfs_fseek(): enter", 1);
	r = -1;
	if (s != 0 && *(void**) (s + 0x100) != 0 && (s[0x13c] & 0x20) == 0) {
		if (s[0x13c] & 1) {
			if (s[0x13c] & 0x10) {
				s[0x13c] &= ~4;
				if (whence == 0) {
					pos = unztell(*(void**) (s + 0x100));
					if (pos <= off) {
						if (pos == off) {
							r = 0;
						}
						else {
							off -= pos;
							buf = m_alloc(off, "vfs:fseek(inzip,SEEK_SET,skip)");
							if (unzReadCurrentFile(*(int*) (s + 0x100), (char*) buf, off) == off) {
								r = 0;
							}
							m_FreeTracked(buf);
						}
					}
					else {
						unzCloseCurrentFile(*(char**) (s + 0x100));
						if (unzOpenCurrentFile(*(char**) (s + 0x100)) == 0) {
							buf = m_alloc(off, "vfs:fseek(inzip,SEEK_SET,skip)");
							if (unzReadCurrentFile(*(int*) (s + 0x100), (char*) buf, off) == off) {
								r = 0;
							}
							m_FreeTracked(buf);
						}
					}
				}
				else if (whence == 1) {
					if (off >= 0) {
						if (off == 0) {
							r = 0;
						}
						else {
							buf = m_alloc(off, "vfs:fseek(inzip,SEEK_CUR,skip)");
							if (unzReadCurrentFile(*(int*) (s + 0x100), (char*) buf, off) == off) {
								r = 0;
							}
							m_FreeTracked(buf);
						}
					}
					else {
						ReportMessage("Unsupported vfs_fseek(inzip,SEEK_CUR)");
					}
				}
				else {
					ReportMessage("Unsupported vfs_fseek(inzip,SEEK_END)");
				}
			}
			else if (s[0x13c] & 8) {
				r = gzseek(*(void**) (s + 0x100), off, whence);
				r = r != -1 ? 0 : -1;
			}
			else {
				r = fseek(*(FILE**) (s + 0x100), off, whence);
				r = r != 0 ? -1 : 0;
			}
		}
		else {
			ReportMessage("Seeking only supported in read-only files");
		}
	}
	return r;
}

/* Position in a memory, zip-member, gzip or plain stream; -1 on error. */
long vfs_ftell(char* a)
{
	extern long unztell(void* file);
	void* h;
	long r;

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1634, "vfs_ftell(): enter", 1);
	r = -1;
	if (a != 0) {
		h = *(void**) (a + 0x100);
		if (h != 0 || ((vfs_mode_bits*) (a + 0x13c))->b5) {
			if (((vfs_mode_bits*) (a + 0x13c))->b5) {
				r = *(long*) (a + 0x108);
			}
			else if (((vfs_mode_bits*) (a + 0x13c))->read) {
				if (((vfs_mode_bits*) (a + 0x13c))->b4) {
					r = unztell(h);
				}
				else if (((vfs_mode_bits*) (a + 0x13c))->compressed) {
					r = gztell(h);
				}
				else {
					r = ftell(h);
				}
			}
			else if (((vfs_mode_bits*) (a + 0x13c))->compressed) {
				r = gztell(h);
			}
			else {
				r = ftell(h);
			}
		}
	}
	return r;
}
#if !defined(REBREW_SERVER)
typedef struct VfsFlags {
	unsigned char plain : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char gz : 1;
	unsigned char zip : 1;
	unsigned char mem : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} VfsFlags;
/* SIZE 0x1 */

long unztell(void* file);

/* ADDRESS: GOLDTL 0x00430c50 */
/* ADDRESS: GOLDDETL 0x0042a460 */
/* ADDRESS: GOLDDE 0x00431170 */
long vfs_TellStream(char* a)
{
	void* h;
	long r;

	r = -1;
	if (a != 0) {
		h = *(void**) (a + 0x100);
		if (h != 0 || ((VfsFlags*) (a + 0x13c))->mem) {
			if (((VfsFlags*) (a + 0x13c))->mem) {
				r = *(long*) (a + 0x108);
			}
			else if (((VfsFlags*) (a + 0x13c))->plain) {
				if (((VfsFlags*) (a + 0x13c))->zip) {
					r = unztell(h);
				}
				else if (((VfsFlags*) (a + 0x13c))->gz) {
					r = gztell(h);
				}
				else {
					r = ftell((FILE*) (h));
				}
			}
			else if (((VfsFlags*) (a + 0x13c))->gz) {
				r = gztell(h);
			}
			else {
				r = ftell((FILE*) (h));
			}
		}
	}
	return r;
}
#endif

#if defined(REBREW_SERVER)
/* ADDRESS: SERVERDE 0x100089c0 */
void* vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags)
{
	char* stream;
	char* path_cursor;
	void* result;
	int mode14;
	unsigned char mode13;
	unsigned char mode18;

	result = 0;
	*(unsigned char*) &mode14 = 1;
	mode18 = 1;
	mode13 = 1;
	if (buf == 0 || size <= 0) {
		goto done;
	}
	for (path_cursor = mode_flags; *path_cursor != 0; path_cursor++) {
		switch (toupper(*path_cursor)) {
		case 'N':
			mode18 = 0;
			mode13 = 0;
			break;
		case 'R':
			*(unsigned char*) &mode14 = 1;
			break;
		case 'W':
			*(unsigned char*) &mode14 = 0;
			break;
		case 'Z':
			mode18 = 1;
			mode13 = 0;
			break;
		default:
			break;
		}
	}
	stream = (char*) m_PoolAlloc((void*) &vfs_ServerStreamPool, 0x140, 0x10);
	*(unsigned char*) (stream + 0x13c) = (unsigned char) ((*(unsigned char*) (stream + 0x13c) & 0xeb) | 0x22);
	if (*(unsigned char*) &mode14 != 0) {
		if (mode13 != 0) {
			/* Preserve the native gzip header branch order. */
			if (size <= 10) { /* NOLINT(bugprone-branch-clone) */
				mode18 = 0;
			}
			else if (buf[0] == *(int*) &g_gzip_magic_1f && buf[1] == *(int*) &g_gzip_magic_8b) {
				mode18 = 1;
				goto inflate_setup;
			}
			else {
				mode18 = 0;
			}
		}
		else if (mode18 != 0) {
			goto inflate_setup;
		}
		*(char**) (stream + 0x100) = (char*) buf;
		*(unsigned int*) (stream + 0x104) = size;
		*(int*) (stream + 0x108) = 0;
		goto finalize;
	inflate_setup:
		*(char**) (stream + 0x100) = (char*) buf + 10;
		*(unsigned int*) (stream + 0x104) = size - 10;
		*(int*) (stream + 0x10c) = 0;
		*(int*) (stream + 0x110) = 0;
		*(int*) (stream + 0x120) = 0;
		*(int*) (stream + 0x124) = 0;
		if (inflateInit2_((void*) (stream + 0x100), -0xf, VFS_ZLIB_VERSION, 0x38) == 0) {
			goto finalize;
		}
		goto cleanup;
	}
	if (mode18 != 0) {
		if (size < 0x12) {
			goto cleanup;
		}
		buf[0] = *(unsigned char*) &g_gzip_magic_1f;
		buf[1] = *(unsigned char*) &g_gzip_magic_8b;
		buf[2] = 8;
		buf[8] = 0;
		buf[7] = 0;
		buf[6] = 0;
		buf[5] = 0;
		buf[4] = 0;
		buf[3] = 0;
		buf[9] = 0xb;
		*(char**) (stream + 0x100) = 0;
		*(unsigned int*) (stream + 0x104) = 0;
		*(char**) (stream + 0x10c) = (char*) buf + 10;
		*(unsigned int*) (stream + 0x110) = size - 10;
		*(int*) (stream + 0x120) = 0;
		*(int*) (stream + 0x124) = 0;
		*(int*) (stream + 0x138) = crc32(0, 0, 0);
		if (deflateInit2_((void*) (stream + 0x100), -1, 8, -0xf, 8, 0, VFS_ZLIB_VERSION, 0x38) != 0) {
			goto cleanup;
		}
		*(int*) (stream + 0x114) = 0xa;
	}
	else {
		*(char**) (stream + 0x10c) = (char*) buf;
		*(unsigned int*) (stream + 0x110) = size;
		*(int*) (stream + 0x114) = 0;
	}
finalize:
	if (stream != 0) {
		vfs_OpenStreamCount = vfs_OpenStreamCount + 1;
		((vfs_mode_bits*) (stream + 0x13c))->read = *(unsigned char*) &mode14;
		((vfs_mode_bits*) (stream + 0x13c))->compressed = mode18;
		sprintf(stream, "0x%08X -> length: %u, read: %u compressed: %u", buf, size, (unsigned char) mode14, mode18);
	}
	result = stream;
done:
	return result;
cleanup:
	m_pool_free((void*) &vfs_ServerStreamPool, stream);
	result = 0;
	goto done;
}
#endif
#if !defined(REBREW_SERVER)
typedef struct {
	unsigned char read : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char compressed : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} vfs_mode_bits_tl;

#if defined(REBREW_GOLDDETL)
#define VFS_CLIENT_GZIP_MAGIC_1F 0x624ac4
#define VFS_CLIENT_GZIP_MAGIC_8B 0x624ac8
#elif defined(REBREW_GOLD)
#define VFS_CLIENT_GZIP_MAGIC_1F ((int) &vfs_GzipMagic1f)
#define VFS_CLIENT_GZIP_MAGIC_8B ((int) &vfs_GzipMagic8b)
#else
#define VFS_CLIENT_GZIP_MAGIC_1F 0x679e60
#define VFS_CLIENT_GZIP_MAGIC_8B 0x679e64
#endif

/* ADDRESS: GOLDTL 0x00430cb0 */
/* ADDRESS: GOLDDETL 0x0042a4c0 */
/* ADDRESS: GOLD 0x004311d0 */
/* ADDRESS: GOLDDE 0x004311d0 */
void* vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags)
{
	char* stream;
	char* path_cursor;
	void* result;
	int mode14;
	unsigned char mode13;
	unsigned char mode18;

	result = 0;
	*(unsigned char*) &mode14 = 1;
	mode18 = 1;
	mode13 = 1;
	if (buf == 0 || size <= 0) {
		goto done;
	}
	for (path_cursor = mode_flags; *path_cursor != 0; path_cursor++) {
		switch (toupper(*path_cursor)) {
		case 'N':
			mode18 = 0;
			mode13 = 0;
			break;
		case 'R':
			*(unsigned char*) &mode14 = 1;
			break;
		case 'W':
			*(unsigned char*) &mode14 = 0;
			break;
		case 'Z':
			mode18 = 1;
			mode13 = 0;
			break;
		default:
			break;
		}
	}
	stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
	*(unsigned char*) (stream + 0x13c) = (unsigned char) ((*(unsigned char*) (stream + 0x13c) & 0xeb) | 0x22);
	if (*(unsigned char*) &mode14 != 0) {
		if (mode13 != 0) {
			/* Preserve the native gzip header branch order. */
			if (size <= 10) { /* NOLINT(bugprone-branch-clone) */
				mode18 = 0;
			}
			else if (buf[0] == *(int*) VFS_CLIENT_GZIP_MAGIC_1F && buf[1] == *(int*) VFS_CLIENT_GZIP_MAGIC_8B) {
				mode18 = 1;
				goto inflate_setup;
			}
			else {
				mode18 = 0;
			}
		}
		else if (mode18 != 0) {
			goto inflate_setup;
		}
		*(unsigned char**) (stream + 0x100) = buf;
		*(unsigned int*) (stream + 0x104) = size;
		*(int*) (stream + 0x108) = 0;
		goto finalize;
	inflate_setup:
		*(unsigned char**) (stream + 0x100) = buf + 10;
		*(unsigned int*) (stream + 0x104) = size - 10;
		*(int*) (stream + 0x10c) = 0;
		*(int*) (stream + 0x110) = 0;
		*(int*) (stream + 0x120) = 0;
		*(int*) (stream + 0x124) = 0;
		if (inflateInit2_((void*) (stream + 0x100), -0xf, "1.1.3", 0x38) == 0) {
			goto finalize;
		}
		goto cleanup;
	}
	if (mode18 != 0) {
		if (size < 0x12) {
			goto cleanup;
		}
		buf[0] = *(unsigned char*) VFS_CLIENT_GZIP_MAGIC_1F;
		buf[1] = *(unsigned char*) VFS_CLIENT_GZIP_MAGIC_8B;
		buf[2] = 8;
		buf[8] = 0;
		buf[7] = 0;
		buf[6] = 0;
		buf[5] = 0;
		buf[4] = 0;
		buf[3] = 0;
		buf[9] = 0xb;
		*(unsigned char**) (stream + 0x100) = 0;
		*(unsigned int*) (stream + 0x104) = 0;
		*(unsigned char**) (stream + 0x10c) = buf + 10;
		*(unsigned int*) (stream + 0x110) = size - 10;
		*(int*) (stream + 0x120) = 0;
		*(int*) (stream + 0x124) = 0;
		*(int*) (stream + 0x138) = crc32(0, 0, 0);
		if (deflateInit2_((void*) (stream + 0x100), -1, 8, -0xf, 8, 0, "1.1.3", 0x38) != 0) {
			goto cleanup;
		}
		*(int*) (stream + 0x114) = 0xa;
	}
	else {
		*(unsigned char**) (stream + 0x10c) = buf;
		*(unsigned int*) (stream + 0x110) = size;
		*(int*) (stream + 0x114) = 0;
	}
finalize:
	vfs_OpenStreamCount = vfs_OpenStreamCount + 1;
	((vfs_mode_bits_tl*) (stream + 0x13c))->read = *(unsigned char*) &mode14;
	((vfs_mode_bits_tl*) (stream + 0x13c))->compressed = mode18;
	sprintf(stream, "0x%08X -> length: %u, read: %u compressed: %u", buf, size, (unsigned char) mode14, mode18);
	result = stream;
done:
	return result;
cleanup:
	m_pool_free(vfs_StreamPool, stream);
	result = 0;
	goto done;
}
#endif
/* Client-only (TL client 0x430f70, discarded): calls cb for every file of dir and its subdirectories
 * (and dir's later siblings when siblings is set), optionally only for one extension; stops when cb
 * returns 0. dir 0 is the root. */
char vfs_ForEachFile(VFS_DIR* start, char siblings, char* ext, char (*cb)(VFS_FILE*, VFS_DIR*, void*), void* ctx)
{
	int i;
	VFS_FILE* f;
	char* dot;
	VFS_DIR* dir;

	dir = start;
	if (cb == 0) {
		/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1784, "vfs_ForEachFile(): callback == NULL", 1);
		return 0;
	}
	if (dir == 0) {
		dir = g_vfs_root;
		if (dir == 0) {
			return 1;
		}
	}
	do {
		if (dir->loaded == 0) {
			break;
		}
		if (ext == 0) {
			for (i = 0, f = dir->files; i < dir->count; i++, f++) {
				if (!cb(f, dir, ctx)) {
					return 0;
				}
			}
		}
		else {
			for (i = 0, f = dir->files; i < dir->count; i++, f++) {
				dot = strrchr(f->name, '.');
				if (dot != 0 && stricmp(dot + 1, ext) == 0) {
					if (!cb(f, dir, ctx)) {
						return 0;
					}
				}
			}
		}
		if (dir->child != 0) {
			vfs_ForEachFile(dir->child, 1, ext, cb, ctx);
		}
		if (!siblings) {
			break;
		}
		dir = dir->next;
	} while (dir != 0);
	return 1;
}

/* Mounts the file system rooted at name; flag selects case-insensitive compares. Returns whether the
 * root was found. TL client 0x431070; getcwd is called by its old name. */
/* ADDRESS: GOLDDETL 0x0042a780 */
/* ADDRESS: GOLDDE 0x00431490 */
int vfs_init(char* name, char flag)
{
	char cwd[0x100];
	char buf[0x100];

	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1832, "vfs_init(): enter", 1);
	vfs_OpenStreamCount = 0;
	g_vfs_case_sensitive = flag;
	g_vfs_root = vfs_MountPath(name, 0);
	getcwd(cwd, 0x100);
	sprintf(buf, "vfs_init: root -> \"%s\" relative to \"%s\"", name, cwd);
	/* placeholder: inferred server log call, see archived msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1839, buf, 1);
	*(int*) vfs_ServerItemPool = 0;
	return g_vfs_root != 0;
}
#include "../m_alloc/m_pool.h"
/* Inferred shutdown name; closes mounted directories and remaining streams.
 * The SERVER link discards this body. */
/* Existing client storage and native callees; these declarations allocate nothing. */
#ifndef REBREW_SERVER
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
#define VA_42F420 ((int) vfs_BuildDirPath)
#else
#define VA_42F420 ((int) vfs_BuildDirPath)
#endif

#endif
/* ADDRESS: GOLDDETL 0x0042a800 */
/* ADDRESS: GOLDDE 0x00431510 */
void vfs_exit(char verbose)
{

#ifndef __clang__
	extern void m_pool_free_all(void* head);
#endif
	int it[3];
	char buf[0x100];
	char* s;

	/* Placeholder: historical line 1856 preserves SERVER layout; native provenance is unproven. */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1856, "vfs_exit(): enter", 1);
	if (g_vfs_root != 0) {
		vfs_FreeDirs(g_vfs_root);
		g_vfs_root = 0;
	}
	if (vfs_OpenStreamCount != 0 && verbose != 0) {
		sprintf(buf, "%i vfs_file(s) were left open!", vfs_OpenStreamCount);
		ReportMessage(buf);
	}
	if (*(void**) vfs_ServerStreamPool != 0) {
		s = (char*) m_pool_first((struct M_POOL_BLOCK*) *(void**) vfs_ServerStreamPool, it);
		while (s != 0) {
			CloseVfsStream(s);
			s = (char*) m_pool_next(it);
		}
	}
	vfs_OpenStreamCount = 0;
	if (*(void**) vfs_ServerItemPool != 0) {
		m_pool_free_all((void*) vfs_ServerItemPool);
	}
	g_vfs_case_sensitive = 0;
}

#ifndef REBREW_SERVER
#undef ReportMessage
#endif

#undef REBREW_VFS_LAYOUT_LOG

#if defined(REBREW_SERVERDE)
#include "readonly_strings.c"
#endif
