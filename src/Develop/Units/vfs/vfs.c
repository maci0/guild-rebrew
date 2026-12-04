#include "Develop/Units/vfs/vfs_stream_record.h"
#ifndef REBREW_SERVER
#define g_vfs_root vfs_RootDir
#define g_vfs_item_pool vfs_ItemPool
#define g_vfs_case_sensitive vfs_CaseSensitive
#define g_stream_pool vfs_StreamPool
#define vfs_OpenStreamCount g_6b7fec
#endif
#include "vfs.h"
extern char g_zlib_version[];
#include "../Error/error.h"
#include "../m_alloc/m_alloc.h"
#include "zlib.h"

#include <stdio.h>
#include <stdlib.h>

int __cdecl unzCloseCurrentFile(char*);
int __cdecl unzClose(char*);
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
// SIZE 0x6c
extern unsigned int __cdecl crc32(unsigned int crc, unsigned char* buf, unsigned int len);
extern int __cdecl inflate(void* zstrm, int flush); 

#include "../../DieGildeAddOn/game/entity.h"

int __cdecl unzCloseCurrentFile(char*);
int __cdecl unzClose(char*);
int __cdecl gzclose(int);

extern char g_stream_pool[];
#include <string.h>

extern void __cdecl LogMessageInternal(char* file, unsigned int line, char* msg, int level);

/* shortcut: unproven historical logs preserve SERVER layout; remove after source recovery. */
#if defined(REBREW_SERVER) && defined(REBREW_LEGACY_SERVER_LAYOUT)
#define REBREW_VFS_LAYOUT_LOG(file, line, msg, level) LogMessageInternal(file, line, msg, level)
#else
#define REBREW_VFS_LAYOUT_LOG(file, line, msg, level) ((void) 0)
#endif
extern int __cdecl unzReadCurrentFile(int zstrm, char* buf, unsigned int total);
extern int __cdecl gzread(void* handle, char* buf, unsigned int total);

#include <ctype.h>

extern void* __cdecl m_PoolAlloc(void* head, int size, int max_items);
extern void __cdecl m_pool_free(void* pool, void* item);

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
char s_gzip_mode_rb[4] = { 'r', 'b', 0, 0 };
unsigned int g_gzip_magic_1f = 0x1f;

unsigned int g_gzip_magic_8b = 0x8b;

/* The client's directory tree (TL client 0x42e4d0..0x42fe60, in its order). The server never calls these
 * functions and /OPT:REF discards them. Their references still count: the file search calls KERNEL32's
 * FindFirstFileA, FindNextFileA, FindClose, FileTimeToLocalFileTime and FileTimeToSystemTime directly (the
 * reference's game library pass loads them between Error.c's and server.c's imports), remove loads
 * unlink.obj, bsearch and qsort their members, and mkdir and stricmp are old names that OLDNAMES resolves
 * after LIBCMT's first pass. The tree root and the pending-item pool are the two dwords before the stream
 * pool, as in the client (0x6b7fdc, 0x6b7fe0 below 0x6b7fe4). */
#include <io.h>
#include <direct.h>

extern char g_vfs_case_sensitive;
extern const char g_file_extension_names[];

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

extern VFS_DIR* g_vfs_root;
extern char g_vfs_item_pool[];

extern void __cdecl m_FreeTracked(void* ptr);
VFS_FILE* __cdecl vfs_FindFile(const char* name, VFS_DIR* dir, VFS_DIR** found_dir, char recurse);
char* __cdecl vfs_GetDirPath(VFS_DIR* dir, VFS_DIR* stop, char* out);
void __cdecl vfs_ScanArchive(char* path, VFS_DIR* parent, unsigned int archive);

/* Compares two VFS names: case-insensitively when g_vfs_case_sensitive is set. */
/* ADDRESS: GOLDDE 0x00427f90 */
int __cdecl vfs_CompareNames(const char* a, const char* b)
{
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 139, "vfs_CompareNames(): enter", 1);
	if (g_vfs_case_sensitive != 0) {
		return stricmp(a, b);
	}
	return strcmp(a, b);
}

/* Upper-cases a name unless the file system is case-sensitive. */
/* ADDRESS: GOLDDE 0x00427fe0 */
char* __cdecl vfs_NormalizeCase(char* name)
{
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 150, "vfs_NormalizeCase(): enter", 1);
	if (g_vfs_case_sensitive != 0) {
		return name;
	}
	return _strupr(name);
}

/* Turns backslashes into slashes. */
/* ADDRESS: GOLDDE 0x00428000 */
void __cdecl vfs_ToSlashes(char* p)
{
	int n;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
/* ADDRESS: GOLDDE 0x00428030 */
void __cdecl vfs_ToBackslashes(char* p)
{
	int n;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
/* ADDRESS: GOLDDE 0x00428060 */
VFS_DIR* __cdecl vfs_GetSubDir(char* name, VFS_DIR* parent)
{
	VFS_DIR* p;
	VFS_DIR* n;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
		} else {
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
int __cdecl vfs_CompareKey(const char* key, const char** file)
{
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 240, "vfs_CompareKey(): enter", 1);
	return strcmp(key, *file);
}

/* bsearch comparator: a name against a file entry, ignoring case. */
int __cdecl vfs_CompareKeyNoCase(const char* key, const char** file)
{
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 248, "vfs_CompareKeyNoCase(): enter", 1);
	return stricmp(key, *file);
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x0042e640 */
/* ADDRESS: GOLD 0x0042ee10 */
/* ADDRESS: GOLDDE 0x00428100 */
int __cdecl vfs_CompareFileKey(const char* a, const char** b)
{
	return strcmp(a, *b);
}
#endif

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x0042e680 */
/* ADDRESS: GOLDDE 0x00428140 */
int __cdecl fcn_0042e680(int a1, int* a2)
{
	return strcmpi(a1, *a2);
}
#endif

/* Binary-searches dir's sorted files for name, optionally recursing into subdirectories; stores the
 * owning directory in *found_dir. */
/* ADDRESS: GOLDDE 0x00428150 */
VFS_FILE* __cdecl vfs_FindFile(const char* name, VFS_DIR* dir, VFS_DIR** found_dir, char recurse)
{
	VFS_FILE* f;

	if (name == 0 || *name == 0 || dir == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 260, "vfs_FindFile(): invalid parameter", 1);
		return 0;
	}
	if (dir->count > 0 && dir->loaded != 0) {
		f = (VFS_FILE*) bsearch(name, dir->files, dir->count, sizeof(VFS_FILE),
			g_vfs_case_sensitive != 0 ? vfs_CompareKeyNoCase : vfs_CompareKey);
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
/* ADDRESS: GOLDDE 0x00428200 */
void __cdecl vfs_AddFile(char* name, VFS_DIR* dir, VFS_DIR* source, int stamp, int packed, unsigned int archive, unsigned int offset)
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

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
				mem = (VFS_FILE*) m_alloc(len + (dir->count + 1) * sizeof(VFS_FILE), "vfs:AddFile(sorted, insert)");
				dst = (char*) mem;
				names = (char*) (mem + dir->count + 1);
				for (i = 0; i < dir->count; i++) {
					strcpy(names, dir->files[i].name);
					dir->files[i].name = names;
					names += strlen(dir->files[i].name) + 1;
				}
				off = mid * sizeof(VFS_FILE);
				src = (char*) dir->files;
				__asm {
					mov edi, dst
					mov esi, src
					mov ebx, off
					lea ecx, [edi+edi*2]
					and ecx, 3
					sub ebx, ecx
					jle short L1
					rep movsb
					mov ecx, ebx
					and ebx, 3
					shr ecx, 2
					rep movsd
				L1:
					add ecx, ebx
					rep movsb
				}
				dst = (char*) (mem + mid + 1);
				src = (char*) dir->files + off;
				cnt = dir->count * sizeof(VFS_FILE) - off;
				__asm {
					mov edi, dst
					mov esi, src
					mov ebx, cnt
					lea ecx, [edi+edi*2]
					and ecx, 3
					sub ebx, ecx
					jle short L2
					rep movsb
					mov ecx, ebx
					and ebx, 3
					shr ecx, 2
					rep movsd
				L2:
					add ecx, ebx
					rep movsb
				}
				m_FreeTracked(dir->files);
				dir->files = mem;
				f = (VFS_FILE*) ((char*) mem + off);
			} else {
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
			/* placeholder: inferred server log call, see msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 432, msg, 1);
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

/* Adds a file path below parent: creates the directories of its path, then the file. */
void __cdecl vfs_AddPath(char* path, VFS_DIR* parent, VFS_DIR* source, int stamp, int packed, unsigned int archive, unsigned int offset)
{
	char buf[0x100];
	char part[0x100];
	char* s;
	char* p;
	VFS_DIR* node;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x0042f4d0 */
/* ADDRESS: GOLDTL 0x0042ed00 */
/* ADDRESS: GOLDDE 0x004287c0 */
void __cdecl vfs_AddFilePath(char* path, void* parent, int a3, int a4, int a5, int a6, int a7)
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
		vfs_AddFile(s, (VFS_DIR*) node, (VFS_DIR*) a3, a4, a5, a6, a7);
	}
}
#endif

/* qsort comparator: orders two file entries by name. */
/* ADDRESS: GOLDDE 0x004288b0 */
int __cdecl vfs_CompareFiles(const char** a, const char** b)
{
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 496, "vfs_CompareFiles(): enter", 1);
	return strcmp(*a, *b);
}

/* qsort comparator: orders two file entries by name, ignoring case. */
/* ADDRESS: GOLDDE 0x004288f0 */
int __cdecl vfs_CompareFilesNoCase(const void* a, const void* b)
{
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 504, "vfs_CompareFilesNoCase(): enter", 1);
	return stricmp(*(const char**) a, *(const char**) b);
}

/* Turns a directory's pending items into its sorted file array, then does the same for its
 * subdirectories and following siblings when recurse is set. */
/* ADDRESS: GOLDDE 0x00428910 */
void __cdecl vfs_FinishFiles(VFS_DIR* dir, char recurse)
{
	VFS_ITEM* e;
	VFS_ITEM* next;
	char* names;
	int n;
	int len;
	int i;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
			m_pool_free(g_vfs_item_pool, e);
		}
		dir->items = 0;
		if (g_vfs_case_sensitive != 0) {
			qsort(dir->files, dir->count, sizeof(VFS_FILE), vfs_CompareFilesNoCase);
		} else {
			qsort(dir->files, dir->count, sizeof(VFS_FILE), vfs_CompareFiles);
		}
	} else if (dir->items == 0) {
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

/* Walks the '/'-separated directory path from dir down its children;
 * returns the matching node, dir for an empty path, or 0 when path is 0
 * or a component is missing. */
VFS_DIR* __cdecl vfs_FindDir(char* path, VFS_DIR* dir)
{
	char buf[0x100];
	char name[0x100];
	char* p;
	VFS_DIR* cur;
	VFS_DIR* c;

	cur = dir;
	if (path == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x0042f7e0 */
/* ADDRESS: GOLDTL 0x0042f010 */
/* ADDRESS: GOLDDE 0x00428ad0 */
VFS_DIR* __cdecl vfs_FindPathNode(char* path, VFS_DIR* dir)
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
/* ADDRESS: GOLDDE 0x00428be0 */
VFS_FILE* __cdecl vfs_LookupPath(char* path, VFS_DIR* root, VFS_DIR** found_dir)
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
		dir = vfs_FindDir(buf, dir);
		if (dir == 0) {
			/* placeholder: inferred server log call, see msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 635, "vfs_LookupPath(): directory not found", 1);
			return 0;
		}
	}
	if (name[0] == '*') {
		f = vfs_FindFile(name + 1, dir, &dir, 1);
	} else {
		f = vfs_FindFile(name, dir, &dir, 0);
	}
	if (f != 0) {
		*found_dir = dir;
	}
	return f;
}

/* Writes the path of file (or of dir itself, without its trailing '/', when
 * file is 0) relative to dir's ancestor stop into out; returns out, or 0
 * when dir is 0. */
char* __cdecl vfs_GetFilePath(VFS_FILE* file, VFS_DIR* dir, VFS_DIR* stop, char* out)
{
	char tmp[0x100];
	VFS_DIR* p;

	if (dir == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
		} else {
			out[strlen(out) - 1] = 0;
			p = dir;
			while (p->parent != 0 && p->parent != stop) {
				p = p->parent;
				strcpy(tmp, p->name);
				strcat(tmp, out);
				strcpy(out, tmp);
			}
		}
	} else {
		strcpy(out, file->name);
	}
	return out;
}

#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0042f240 */
/* ADDRESS: GOLDDE 0x00428d00 */
char* __cdecl fcn_0042f240(VFS_FILE* file, VFS_DIR* dir, VFS_DIR* stop, char* out)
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
		} else {
			out[strlen(out) - 1] = 0;
			p = dir;
			while (p->parent != 0 && p->parent != stop) {
				p = p->parent;
				strcpy(tmp, p->name);
				strcat(tmp, out);
				strcpy(out, tmp);
			}
		}
	} else {
		strcpy(out, file->name);
	}
	return out;
}
#endif

/* Writes the path of dir relative to its ancestor stop into out. */
char* __cdecl vfs_GetDirPath(VFS_DIR* dir, VFS_DIR* stop, char* out)
{
	char tmp[0x100];
	VFS_DIR* p;

	p = dir;
	if (p == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
/* ADDRESS: GOLDDE 0x00428ee0 */
char* __cdecl vfs_BuildDirPath(Node* n, Node* stop, char* out)
{
	char tmp[0x100];
	Node* p;

	p = n;
	if (p == 0) {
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

/* Strips the directory path of dir (root first) from the front of path and
 * writes the remainder into out; returns 0 when path is not below dir. */
char* __cdecl vfs_GetRelativePath(const char* path, VFS_DIR* dir, char* out)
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
		} else {
			for (i = 0; i < len; i++) {
				if (i >= nlen || cur->name[i] != buf[i]) {
					break;
				}
			}
		}
		if (i != nlen) {
			/* placeholder: inferred server log call, see msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 750, "vfs_GetRelativePath(): path is outside the root", 1);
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
char* __cdecl vfs_GetDirPathOf(char* path, VFS_DIR* root, VFS_DIR* stop, char* out)
{
	VFS_DIR* dir;

	dir = vfs_FindDir(path, root);
	if (dir != 0) {
		if (dir != stop) {
			vfs_GetDirPath(dir, stop, out);
		} else {
			strcpy(out, "");
		}
		return out;
	}
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 778, "vfs_GetDirPathOf(): directory not found", 1);
	return 0;
}

/* Writes the path of the file path names below stop into out; returns out, or 0 when it is missing. */
char* __cdecl vfs_GetFilePathOf(char* path, VFS_DIR* root, VFS_DIR* stop, char* out)
{
	VFS_FILE* f;

	f = vfs_LookupPath(path, root, &root);
	if (f != 0) {
		vfs_GetFilePath(f, root, stop, out);
		return out;
	}
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 793, "vfs_GetFilePathOf(): file not found", 1);
	return 0;
}

#if !defined(REBREW_SERVER)
#if defined(REBREW_GOLD)
char* __cdecl fcn_0042f240(unsigned int*, char*, char*, char*);
#endif

/* ADDRESS: GOLDTL 0x0042f690 */
/* ADDRESS: GOLD 0x0042fca0 */
/* ADDRESS: GOLDDE 0x00428f90 */
int __cdecl vfs_ResolvePath(int path, int root, int a3, int a4)
{
	VFS_FILE* file;

	file = vfs_LookupPath((char*) path, (VFS_DIR*) root, (VFS_DIR**) &root);
	if (file != 0) {
		fcn_0042f240((unsigned int*) file, (char*) root, (char*) a3, (char*) a4);
		return a4;
	}
	return 0;
}
#endif

/* Mounts path below parent: a .BIN archive directly, or a directory tree
 * whose files and .BIN archives are added recursively; returns the new
 * directory node (sorted when parent is 0). */
VFS_DIR* __cdecl vfs_ScanDir(char* path, VFS_DIR* parent)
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

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
			if (vfs_CompareNames(ext, g_file_extension_names + i * 6) == 0) {
				vfs_ScanArchive(dirpath, parent, i);
			}
		}
	} else {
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
				} else {
					strcpy(name, "");
				}
			} else {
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
					vfs_ScanDir(buf, dir);
					continue;
				}
				found = 0;
				strcpy(buf, fd.cFileName);
				vfs_NormalizeCase(buf);
				ext = strrchr(buf, '.');
				if (ext != 0) {
					for (i = 0; i <= 6; i++) {
						if (vfs_CompareNames(ext, g_file_extension_names + i * 6) == 0) {
							strcpy(sub, dirpath);
							strcat(sub, buf);
							vfs_ScanDir(sub, dir);
							found = 1;
						}
					}
					if (found) {
						continue;
					}
				}
				FileTimeToLocalFileTime(&fd.ftLastWriteTime, &ft);
				FileTimeToSystemTime(&ft, &st);
				vfs_AddFile(buf, dir, 0, 0, 0, 0,
					((unsigned long) (st.wYear - 1980) << 25) | ((unsigned long) st.wMonth << 21)
					 | ((unsigned long) st.wDay << 16) | ((unsigned long) st.wHour << 11)
					 | ((unsigned long) st.wMinute << 5) | (st.wSecond >> 1));
			} while (FindNextFileA(h, &fd));
			FindClose(h);
		}
	}
	if (parent == 0 && dir != 0) {
		vfs_FinishFiles(dir, 1);
	}
	return dir;
}


#if !defined(REBREW_SERVER)
/* Mounts path below parent: a .BIN archive directly, or a directory tree whose
 * files and .BIN archives are added recursively; returns the new directory
 * node (sorted when parent is 0). */
/* ADDRESS: GOLDTL 0x0042f6d0 */
/* ADDRESS: GOLD 0x0042fce0 */
/* ADDRESS: GOLDDE 0x00428fd0 */
VFS_DIR* __cdecl vfs_MountPath(char* path, VFS_DIR* parent)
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
			if (vfs_CompareNames(ext, g_file_extension_names + i * 6) == 0) {
				vfs_ScanArchive(dirpath, parent, i);
			}
		}
	} else {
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
				} else {
					strcpy(name, "");
				}
			} else {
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
						if (vfs_CompareNames(ext, g_file_extension_names + i * 6) == 0) {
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
				vfs_AddFile(buf, dir, 0, 0, 0, 0,
					((unsigned long) (st.wYear - 1980) << 25) | ((unsigned long) st.wMonth << 21)
					 | ((unsigned long) st.wDay << 16) | ((unsigned long) st.wHour << 11)
					 | ((unsigned long) st.wMinute << 5) | (st.wSecond >> 1));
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

char* __cdecl unzOpen(const char* path);
int __cdecl unzGetCurrentFileInfo(char* file, unsigned long* info, char* name, unsigned long name_size, void* extra, unsigned long extra_size, char* comment, unsigned long comment_size);
int __cdecl unzGetFilePos(char* file, unsigned long* pos, unsigned long* num);
int __cdecl unzGoToNextFile(char* file);

/* Mounts every entry of a zip archive under a directory named after the archive. */
/* ADDRESS: GOLDDE 0x00429420 */
void __cdecl vfs_ScanArchive(char* path, VFS_DIR* parent, unsigned int archive)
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
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 923, "vfs_ScanArchive(): Can't open archive", 1);
		return;
	}
	strcpy(buf, path);
	*strrchr(buf, '.') = 0;
	name = strrchr(buf, '/');
	if (name == 0) {
		name = buf;
	} else {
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
				vfs_AddPath(buf, dir, dir, pos, num, archive, info[4]);
			}
		}
	} while (unzGoToNextFile(zip) == 0);
	unzClose(zip);
}

/* Frees dir, its siblings and their subtrees with their files and pending items. */
#ifndef REBREW_SERVER
extern char vfs_ItemPool[];
#endif
/* ADDRESS: GOLDDE 0x00429550 */
void __cdecl vfs_FreeDirs(VFS_DIR* n)
{
	VFS_DIR* next;
	VFS_ITEM* it;
	VFS_ITEM* nx;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 957, "vfs_FreeDirs(): enter", 1);
	while (n != 0) {
		it = n->items;
		next = n->next;
		while (it != 0) {
			nx = it->next;
			m_pool_free(g_vfs_item_pool, it);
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

#ifndef REBREW_SERVER
#endif

/* Creates every missing directory of path below dir. */
/* ADDRESS: GOLDDE 0x004295d0 */
/* ADDRESS: GOLD 0x004302e0 */
char __cdecl vfs_MakeDirs(char* path, VFS_DIR* dir)
{
	char* s;
	long h;
	char p[0x100];
	char rest[0x100];
	char cur[0x100];
	char base[0x100];
	struct _finddata_t fd;

	if (path == 0 || *path == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 991, "vfs_MakeDirs(): empty path", 1);
		return 0;
	}
	strcpy(p, path);
	s = strrchr(p, '/');
	if (s != 0) {
		vfs_GetDirPath(dir, 0, base);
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
					/* placeholder: inferred server log call, see msvc6-link-layout 5f */
					REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1015, "vfs_MakeDirs(): Can't create directory", 1);
					return 0;
				}
			} else {
				_findclose(h);
			}
			strcpy(rest, p);
			s = strchr(rest, '/');
		}
	}
	return 1;
}

/* Deletes a loose file (one not inside an archive) from disk and from its directory's file array. */
char __cdecl vfs_RemoveFile(char* path, VFS_DIR* root)
{
	VFS_DIR* dir;
	char buf[0x100];
	VFS_FILE* e;
	VFS_DIR* d;

	e = vfs_LookupPath(path, root, &dir);
	if (e != 0 && e->source == 0) {
		d = dir;
		if (d != 0 && d->loaded != 0) {
			vfs_GetFilePath(e, d, 0, buf);
			vfs_ToBackslashes(buf);
			if (--d->count == 0) {
				m_FreeTracked(d->files);
				d->files = 0;
			} else {
				memmove(e, e + 1, (d->count - (e - d->files)) * sizeof(VFS_FILE));
			}
			return remove(buf) == 0;
		}
	}
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1052, "vfs_RemoveFile(): file not found", 1);
	return 0;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
/* Opens path below root (TL client 0x42ff50; its messages name it vfs:Open and vfs_Tfopen). mode letters:
 * R or W read or write, B or T binary or text, Z or N gzip or plain. A file inside a zip archive opens as
 * the archive member; a loose or new file through gzopen or fopen. */
/* Opens path below root (TL client 0x42ff50; its messages name it vfs:Open and vfs_Tfopen). mode letters:
 * R or W read or write, B or T binary or text, Z or N gzip or plain. A file inside a zip archive opens as
 * the archive member; a loose or new file through gzopen or fopen. */
/* Opens path below root (TL client 0x42ff50; its messages name it vfs:Open and vfs_Tfopen). mode letters:
 * R or W read or write, B or T binary or text, Z or N gzip or plain. A file inside a zip archive opens as
 * the archive member; a loose or new file through gzopen or fopen. */
void* __cdecl vfs_Tfopen(char* path, char* mode, VFS_DIR* root)
{
	extern int __cdecl unzGoToFilePos(char* file, unsigned long pos, unsigned long num);
	extern int __cdecl unzOpenCurrentFile(char* file);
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
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1088, "vfs_Tfopen(): invalid parameter", 1);
		goto done;
	}
	read = 1;
	binary = 1;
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
			vfs_GetFilePath(0, file->source, 0, arch);
			strcat(arch, g_file_extension_names + file->archive * 6);
			vfs_ToBackslashes(arch);
			zip = unzOpen(arch);
			if (zip == 0) {
				goto not_found;
			}
			vfs_GetFilePath(file, dir, file->source, entry);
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
				stream = (char*) m_PoolAlloc(g_stream_pool, 0x140, 0x10);
				((vfs_mode_bits*) (stream + 0x13c))->b2 = 1;
				((vfs_mode_bits*) (stream + 0x13c))->b4 = 1;
				((VFS_STREAM_RECORD*) stream)->f_100.p = zip;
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
			/* placeholder: inferred server log call, see msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1169, entry, 1);
			return stream;
		}
		modes[0] = "rt";
		modes[1] = "rb";
		vfs_GetFilePath(file, dir, 0, arch);
		vfs_ToBackslashes(arch);
		if (packed) {
			h = gzopen(arch, modes[binary]);
		} else {
			h = fopen(arch, modes[binary]);
		}
		if (h == 0) {
			goto not_found;
		}
		stream = (char*) m_PoolAlloc(g_stream_pool, 0x140, 0x10);
		((VFS_STREAM_RECORD*) stream)->f_100.vp = h;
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
			/* placeholder: inferred server log call, see msvc6-link-layout 5f */
			REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1207, "vfs_Tfopen(): Can't create directories", 1);
			return 0;
		}
		if (file == 0) {
			vfs_AddPath(name, root, 0, 0, 0, 0, -1);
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
	vfs_GetFilePath(file, dir, 0, arch);
	vfs_ToBackslashes(arch);
	if (packed) {
		h = gzopen(arch, modes[binary]);
	} else {
		h = fopen(arch, modes[binary]);
	}
	if (h == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1234, "vfs_Tfopen(): Can't open file for writing", 1);
		goto done;
	}
	stream = (char*) m_PoolAlloc(g_stream_pool, 0x140, 0x10);
	((VFS_STREAM_RECORD*) stream)->f_100.vp = h;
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

int __cdecl unzGoToFilePos(char* file, unsigned long pos, unsigned long num);
int __cdecl unzOpenCurrentFile(char* file);
void __cdecl ReportClientMessage(char*);

/* ADDRESS: GOLDTL 0x0042ff50 */
/* ADDRESS: GOLDDE 0x00429760 */
void* __cdecl vfs_Tfopen(char* path, char* mode, struct VFS_DIR* root)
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
	if (!path || !*path || !mode || !root)
		return stream;
	read = 1;
	binary = 1;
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
		if (!file)
			goto not_found;
		if (file->source) {
			if (!binary) {
				ReportClientMessage("Unsupported Read-Mode in vfs:Open (textfile inside zip)");
				return 0;
			}
			fcn_0042f240(0, (char*) file->source, 0, arch);
			strcat(arch, g_file_extension_names + file->archive * 6);
			vfs_ToBackslashes(arch);
			zip = unzOpen(arch);
			if (!zip)
				goto not_found;
			fcn_0042f240((unsigned int*) file, (char*) dir, (char*) file->source, entry);
			strupr(entry);
			if ((unsigned long) file->stamp > 0) {
				err = unzGoToFilePos(zip, file->stamp, file->packed);
				if (unzGetCurrentFileInfo(zip, info, name, 0x100, 0, 0, 0, 0) == 0) {
					strupr(name);
					vfs_ToSlashes(name);
					if (info[8] > 0 && strcmp(entry, name) == 0) {
						if (unzOpenCurrentFile(zip) != 0)
							goto close_zip;
allocate_member:
						stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
						((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b2 = 1;
						((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b4 = 1;
						((VFS_STREAM_RECORD*) stream)->f_100.p = zip;
						goto opened;
					}
				} else {
					goto close_zip;
				}
				if (err != 0)
					goto close_zip;
				goto allocate_member;
			}
			do {
				if (unzGetCurrentFileInfo(zip, info, name, 0x100, 0, 0, 0, 0) == 0) {
					strupr(name);
					vfs_ToSlashes(name);
					if (info[8] > 0 && strcmp(entry, name) == 0) {
						if (unzOpenCurrentFile(zip) == 0)
							goto allocate_member;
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
		fcn_0042f240((unsigned int*) file, (char*) dir, 0, arch);
		vfs_ToBackslashes(arch);
		if (packed) {
			h = gzopen(arch, modes[binary]);
		} else {
			h = fopen(arch, modes[binary]);
		}
		if (h == 0)
			goto not_found;
		stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
		((VFS_STREAM_RECORD*) stream)->f_100.vp = h;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b4 = 0;
opened:
		strcpy(stream, path);
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b5 = 0;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->read = 1;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b1 = binary;
		((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->compressed = packed;
		g_6b7fec = g_6b7fec + 1;
		return stream;
	} else {
		for (p = path; *p && (*p == '\\' || *p == '/'); p++) {
		}
		strcpy(name, p);
		vfs_ToSlashes(name);
		strcpy(entry, name);
		vfs_NormalizeCase(name);
		file = (VFS_FILE_42ff50*) vfs_LookupPath(name, root, &dir);
		if (!file || file->source) {
			if (!vfs_MakeDirs(entry, root))
				return 0;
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
			fcn_0042f240((unsigned int*) file, (char*) dir, 0, arch);
			vfs_ToBackslashes(arch);
			if (packed) {
				h = gzopen(arch, modes[binary]);
			} else {
				h = fopen(arch, modes[binary]);
			}
			if (h == 0)
				return stream;
			stream = (char*) m_PoolAlloc(vfs_StreamPool, 0x140, 0x10);
			((VFS_STREAM_RECORD*) stream)->f_100.vp = h;
			strcpy(stream, path);
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->read = 0;
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b5 = 0;
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->b1 = binary;
			((VFS_MODE_BITS_42ff50*) (stream + 0x13c))->compressed = packed;
			g_6b7fec = g_6b7fec + 1;
			return stream;
		}
		sprintf(entry, "vfs_Tfopen: Could write to \"%s\"!!", path);
		ReportClientMessage(entry);
		return stream;
	}
}
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
int __cdecl CloseVfsStream(void* stream)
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
					inflateEnd((char*) stream + 0x100);
				} else {
					deflate((char*) stream + 0x100, 4);
					deflateEnd((char*) stream + 0x100);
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
		} else {
				if (*(void**) ((char*) stream + 0x100) != 0) {
					if ((*(unsigned char*) ((char*) stream + 0x13c) & 1) && (*(unsigned char*) ((char*) stream + 0x13c) & 0x10)) {
						unzCloseCurrentFile(*(void**) ((char*) stream + 0x100));
						unzClose(*(void**) ((char*) stream + 0x100));
					} else if (*(unsigned char*) ((char*) stream + 0x13c) & 8) {
						gzclose((int) *(void**) ((char*) stream + 0x100));
					} else {
						fclose(*(void**) ((char*) stream + 0x100));
					}
				}
		}
		vfs_OpenStreamCount--;
		m_pool_free((int*) &g_stream_pool, stream);
	}
	return result;
}
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
int __cdecl vfs_FlushAndClose(int);

/* ADDRESS: GOLDTL 0x00430580 */
/* ADDRESS: GOLDDE 0x00429d90 */
int __cdecl CloseVfsStream(void* stream)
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
					inflateEnd((char*) stream + 0x100);
				} else {
					deflate((char*) stream + 0x100, 4);
					deflateEnd((char*) stream + 0x100);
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
		} else {
				if (*(void**) ((char*) stream + 0x100) != 0) {
					if ((*(unsigned char*) ((char*) stream + 0x13c) & 1) && (*(unsigned char*) ((char*) stream + 0x13c) & 0x10)) {
						unzCloseCurrentFile(*(void**) ((char*) stream + 0x100));
						unzClose(*(void**) ((char*) stream + 0x100));
					} else if (*(unsigned char*) ((char*) stream + 0x13c) & 8) {
						vfs_FlushAndClose((int) *(void**) ((char*) stream + 0x100));
					} else {
						fclose(*(void**) ((char*) stream + 0x100));
					}
				}
		}
		vfs_OpenStreamCount--;
		m_pool_free((int*) g_stream_pool, stream);
	}
	return result;
}
#endif
int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream);
#if defined(REBREW_SERVER)
#if defined(REBREW_SERVERDE)
/* Native German reads extract bit 5 with shr/and rather than retain mask 0x20. */
#define vfs_READ_MEMORY_FLAG(flags) (((unsigned char) (flags) >> 5) & 1)
#else
#define vfs_READ_MEMORY_FLAG(flags) ((flags) & 0x20)
#endif

/* ADDRESS: SERVERDE 0x10008800 */
int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream)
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
			__asm {
				mov edi, buf
				mov esi, fsrc
				mov ebx, total
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L1
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			L1:
				add ecx, ebx
				rep movsb
			}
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
	result = fread(buf, size, count, src);
#else
	result = fread(buf, size, count, *(char**) zstrm);
#endif
done:
	return result;
}
#undef vfs_READ_MEMORY_FLAG
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
struct z_stream_s;
extern int __cdecl vfs_InflateClientStream(struct z_stream_s* zstrm, int flush);

/* ADDRESS: GOLDTL 0x004306b0 */
/* ADDRESS: GOLDDE 0x00429ec0 */
int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream)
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
			vfs_InflateClientStream((struct z_stream_s*) zstrm, 2);
			result = total - *(int*) (stream + 0x110);
			goto done;
		}
		{
			count = (int) src;
			__asm {
				mov edi, buf
				mov esi, count
				mov ebx, total
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short CopyDone
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			CopyDone:
				add ecx, ebx
				rep movsb
			}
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
		*(unsigned char*) (stream + 0x13c) =
		    (unsigned char) (flags & ~4);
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
int __cdecl vfs_InflateClientStream(z_streamp, int);

/* ADDRESS: GOLD 0x00430bd0 */
int __cdecl vfs_ReadData(char* buffer, int size, int count, char* file)
{
    unsigned int bytes;
    unsigned int result;
    unsigned char flags;
    unsigned char memory;
    void* copySrc;
    char text[0x100];

    result = (unsigned int) -1;
    if (!file)
        goto done;
    flags = (unsigned char) file[0x13c];
    if (!(flags & 1) || (!*(void**) (file + 0x100) && !(flags & 0x20)))
        goto done;
    bytes = (unsigned int) size * (unsigned int) count;
    memory = (flags >> 5) & 1;
    if (memory && !(flags & 8) && *(unsigned int*) (file + 0x104) < bytes)
        bytes = *(unsigned int*) (file + 0x104);
    if (!bytes) {
        result = bytes;
        goto done;
    }
    if (!buffer)
        goto done;
    if (memory) {
        if (flags & 8) {
            *(void**) (file + 0x10c) = buffer;
            *(unsigned int*) (file + 0x110) = bytes;
            vfs_InflateClientStream((z_streamp) (file + 0x100), 2);
            result = bytes - *(unsigned int*) (file + 0x110);
            goto done;
        }
        copySrc = *(void**) (file + 0x100);
        /* Reviewed original operand-homed copy core at 0x430c99..ba. */
        __asm {
            mov edi, buffer
            mov esi, copySrc
            mov ebx, bytes
            lea ecx, [edi+edi*2]
            and ecx, 3
            sub ebx, ecx
            jle short read_tail
            rep movsb
            mov ecx, ebx
            and ebx, 3
            shr ecx, 2
            rep movsd
        read_tail:
            add ecx, ebx
            rep movsb
        }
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
            if (((unsigned char*) buffer)[0] == *(int*) 0x5f9004 &&
                ((unsigned char*) buffer)[1] == *(int*) 0x5f9008)
                sprintf(text, "vfs: gz-compressed file (\"%s\") in zip found!", file);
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

/* Reads one byte; -1 at the end or on error. */
int __cdecl vfs_fgetc(char* stream)
{
	char c;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1431, "vfs_fgetc(): enter", 1);
	if (vfs_ReadData(&c, 1, 1, stream) == 1) {
		return c;
	}
	return -1;
}

#if !defined(REBREW_SERVER)
/* ADDRESS: GOLD 0x00430d90 */
/* ADDRESS: GOLDTL 0x00430870 */
/* ADDRESS: GOLDDE 0x0042a080 */
int __cdecl vfs_GetChar(void* stream)
{
	char c;

	if (vfs_ReadData(&c, 1, 1, stream) == 1) {
		return c;
	}
	return -1;
}
#endif

/* Reads one line of at most max characters into buf, dropping the line end. */
/* ADDRESS: GOLDDE 0x0042a0b0 */
char* __cdecl vfs_fgets(char* buf, int max, char* stream)
{
	int c;
	char* p;
	int i;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1446, "vfs_fgets(): enter", 1);
	c = vfs_fgetc(stream);
	if (c == -1) {
		return 0;
	}
	p = buf;
	i = 0;
	while (c != '\r' && c != '\n' && c != -1 && i < max) {
		*p++ = (char) c;
		i++;
		c = vfs_fgetc(stream);
	}
	*p = 0;
	if (c != -1) {
		while (c == '\r' || c == '\n') {
			c = vfs_fgetc(stream);
		}
	}
	return buf;
}

/* Writes count items of size bytes: into a memory stream (deflated when compressed), through gzwrite, or
 * through fwrite. Returns the bytes or items written, -1 on error. */
/* ADDRESS: GOLDDE 0x0042a120 */
unsigned int __cdecl vfs_fwrite(void* buf, int size, int count, char* stream)
{
	int result;
	int total;
	void* h;
	unsigned char flags;
	char mem;

	result = -1;
	if (stream == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1480, "vfs_fwrite(): stream == NULL", 1);
		goto done;
	}
	flags = *(unsigned char*) (stream + 0x13c);
	if (flags & 1) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
		REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1486, "vfs_fwrite(): stream is read-only", 1);
		goto done;
	}
	h = *(void**) (stream + 0x100);
	if (h == 0 && !(flags & 0x20)) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
			__asm {
				mov edi, fdest
				mov esi, buf
				mov ebx, total
				lea ecx, [edi+edi*2]
				and ecx, 3
				sub ebx, ecx
				jle short L1
				rep movsb
				mov ecx, ebx
				and ebx, 3
				shr ecx, 2
				rep movsd
			L1:
				add ecx, ebx
				rep movsb
			}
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
/* ADDRESS: GOLDDE 0x0042a290 */
int __cdecl vfs_fseek(char* s, int off, int whence)
{
	extern long __cdecl unztell(void* file);
	extern int __cdecl unzOpenCurrentFile(char* file);
	int r;
	int pos;
	void* buf;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
						} else {
							off -= pos;
							buf = m_alloc(off, "vfs:fseek(inzip,SEEK_SET,skip)");
							if (unzReadCurrentFile(*(int*) (s + 0x100), (char*) buf, off) == off) {
								r = 0;
							}
							m_FreeTracked(buf);
						}
					} else {
						unzCloseCurrentFile(*(char**) (s + 0x100));
						if (unzOpenCurrentFile(*(char**) (s + 0x100)) == 0) {
							buf = m_alloc(off, "vfs:fseek(inzip,SEEK_SET,skip)");
							if (unzReadCurrentFile(*(int*) (s + 0x100), (char*) buf, off) == off) {
								r = 0;
							}
							m_FreeTracked(buf);
						}
					}
				} else if (whence == 1) {
					if (off >= 0) {
						if (off == 0) {
							r = 0;
						} else {
							buf = m_alloc(off, "vfs:fseek(inzip,SEEK_CUR,skip)");
							if (unzReadCurrentFile(*(int*) (s + 0x100), (char*) buf, off) == off) {
								r = 0;
							}
							m_FreeTracked(buf);
						}
					} else {
						ReportMessage("Unsupported vfs_fseek(inzip,SEEK_CUR)");
					}
				} else {
					ReportMessage("Unsupported vfs_fseek(inzip,SEEK_END)");
				}
			} else if (s[0x13c] & 8) {
				r = gzseek(*(void**) (s + 0x100), off, whence);
				r = r != -1 ? 0 : -1;
			} else {
				r = fseek(*(FILE**) (s + 0x100), off, whence);
				r = r != 0 ? -1 : 0;
			}
		} else {
			ReportMessage("Seeking only supported in read-only files");
		}
	}
	return r;
}

/* Position in a memory, zip-member, gzip or plain stream; -1 on error. */
long __cdecl vfs_ftell(char* a)
{
	extern long __cdecl unztell(void* file);
	void* h;
	long r;

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1634, "vfs_ftell(): enter", 1);
	r = -1;
	if (a != 0) {
		h = ((VFS_STREAM_RECORD*) a)->f_100.vp;
		if (h != 0 || ((vfs_mode_bits*) (a + 0x13c))->b5) {
			if (((vfs_mode_bits*) (a + 0x13c))->b5) {
				r = ((VFS_STREAM_RECORD*) a)->f_108.l32;
			} else if (((vfs_mode_bits*) (a + 0x13c))->read) {
				if (((vfs_mode_bits*) (a + 0x13c))->b4) {
					r = unztell(h);
				} else if (((vfs_mode_bits*) (a + 0x13c))->compressed) {
					r = gztell(h);
				} else {
					r = ftell(h);
				}
			} else if (((vfs_mode_bits*) (a + 0x13c))->compressed) {
				r = gztell(h);
			} else {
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

long __cdecl unztell(void* file);
#if defined(REBREW_GOLD)
#define fcn_0045fa50(h) gztell(h)
#define fcn_0064e30c(h) ftell((FILE*) (h))
#else
long __cdecl fcn_0045fa50(void* h);
long __cdecl fcn_0064e30c(void* h);
#endif

/* ADDRESS: GOLDTL 0x00430c50 */
/* ADDRESS: GOLDDE 0x0042a460 */
long __cdecl fcn_00430c50(char* a)
{
	void* h;
	long r;

	r = -1;
	if (a != 0) {
		h = ((VFS_STREAM_RECORD*) a)->f_100.vp;
		if (h != 0 || ((VfsFlags*) (a + 0x13c))->mem) {
			if (((VfsFlags*) (a + 0x13c))->mem) {
				r = ((VFS_STREAM_RECORD*) a)->f_108.l32;
			} else if (((VfsFlags*) (a + 0x13c))->plain) {
				if (((VfsFlags*) (a + 0x13c))->zip) {
					r = unztell(h);
				} else if (((VfsFlags*) (a + 0x13c))->gz) {
					r = fcn_0045fa50(h);
				} else {
					r = fcn_0064e30c(h);
				}
			} else if (((VfsFlags*) (a + 0x13c))->gz) {
				r = fcn_0045fa50(h);
			} else {
				r = fcn_0064e30c(h);
			}
		}
	}
	return r;
}
#if defined(REBREW_GOLD)
#undef fcn_0045fa50
#undef fcn_0064e30c
#endif
#endif

#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
/* ADDRESS: SERVERDE 0x100089c0 */
void* __cdecl vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags)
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
	stream = (char*) m_PoolAlloc((void*) &g_stream_pool, 0x140, 0x10);
	((VFS_STREAM_RECORD*) stream)->f_13c = (unsigned char) ((((VFS_STREAM_RECORD*) stream)->f_13c & 0xeb) | 0x22);
	if (*(unsigned char*) &mode14 != 0) {
		if (mode13 != 0) {
			if (size <= 10) {
				mode18 = 0;
			} else if (buf[0] == *(int*) &g_gzip_magic_1f && buf[1] == *(int*) &g_gzip_magic_8b) {
				mode18 = 1;
				goto inflate_setup;
			} else {
				mode18 = 0;
			}
		} else if (mode18 != 0) {
			goto inflate_setup;
		}
		((VFS_STREAM_RECORD*) stream)->f_100.p = (char*) buf;
		((VFS_STREAM_RECORD*) stream)->f_104 = size;
		((VFS_STREAM_RECORD*) stream)->f_108.s32 = 0;
		goto finalize;
	inflate_setup:
		((VFS_STREAM_RECORD*) stream)->f_100.p = (char*) buf + 10;
		((VFS_STREAM_RECORD*) stream)->f_104 = size - 10;
		((VFS_STREAM_RECORD*) stream)->f_10c.s32 = 0;
		((VFS_STREAM_RECORD*) stream)->f_110.s32 = 0;
		((VFS_STREAM_RECORD*) stream)->f_120 = 0;
		((VFS_STREAM_RECORD*) stream)->f_124 = 0;
		if (inflateInit2_((void*) (stream + 0x100), -0xf, (char*) &g_zlib_version, 0x38) == 0) {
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
		((VFS_STREAM_RECORD*) stream)->f_100.p = 0;
		((VFS_STREAM_RECORD*) stream)->f_104 = 0;
		*(char**) (stream + 0x10c) = (char*) buf + 10;
		((VFS_STREAM_RECORD*) stream)->f_110.u32 = size - 10;
		((VFS_STREAM_RECORD*) stream)->f_120 = 0;
		((VFS_STREAM_RECORD*) stream)->f_124 = 0;
		((VFS_STREAM_RECORD*) stream)->f_138 = crc32(0, 0, 0);
		if (deflateInit2_((void*) (stream + 0x100), -1, 8, -0xf, 8, 0, (char*) &g_zlib_version, 0x38) != 0) {
			goto cleanup;
		}
		((VFS_STREAM_RECORD*) stream)->f_114 = 0xa;
	} else {
		*(char**) (stream + 0x10c) = (char*) buf;
		((VFS_STREAM_RECORD*) stream)->f_110.u32 = size;
		((VFS_STREAM_RECORD*) stream)->f_114 = 0;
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
	m_pool_free((void*) &g_stream_pool, stream);
	result = 0;
	goto done;
}
#endif
#if !defined(REBREW_SERVER) && !defined(REBREW_GOLD)
extern int __cdecl crt_toupper(int current_char);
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

#if defined(REBREW_GOLDDE)
#define VFS_CLIENT_GZIP_MAGIC_1F 0x624ac4
#define VFS_CLIENT_GZIP_MAGIC_8B 0x624ac8
#else
#define VFS_CLIENT_GZIP_MAGIC_1F 0x679e60
#define VFS_CLIENT_GZIP_MAGIC_8B 0x679e64
#endif

/* ADDRESS: GOLDTL 0x00430cb0 */
/* ADDRESS: GOLDDE 0x0042a4c0 */
void* __cdecl vfs_OpenStream(unsigned char* buf, unsigned int size, char* mode_flags)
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
		switch (crt_toupper(*path_cursor)) {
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
	((VFS_STREAM_RECORD*) stream)->f_13c = (unsigned char) ((((VFS_STREAM_RECORD*) stream)->f_13c & 0xeb) | 0x22);
	if (*(unsigned char*) &mode14 != 0) {
		if (mode13 != 0) {
			if (size <= 10) {
				mode18 = 0;
			} else if (buf[0] == *(int*) VFS_CLIENT_GZIP_MAGIC_1F && buf[1] == *(int*) VFS_CLIENT_GZIP_MAGIC_8B) {
				mode18 = 1;
				goto inflate_setup;
			} else {
				mode18 = 0;
			}
		} else if (mode18 != 0) {
			goto inflate_setup;
		}
		((VFS_STREAM_RECORD*) stream)->f_100.up = buf;
		((VFS_STREAM_RECORD*) stream)->f_104 = size;
		((VFS_STREAM_RECORD*) stream)->f_108.s32 = 0;
		goto finalize;
	inflate_setup:
		((VFS_STREAM_RECORD*) stream)->f_100.up = buf + 10;
		((VFS_STREAM_RECORD*) stream)->f_104 = size - 10;
		((VFS_STREAM_RECORD*) stream)->f_10c.s32 = 0;
		((VFS_STREAM_RECORD*) stream)->f_110.s32 = 0;
		((VFS_STREAM_RECORD*) stream)->f_120 = 0;
		((VFS_STREAM_RECORD*) stream)->f_124 = 0;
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
		((VFS_STREAM_RECORD*) stream)->f_100.up = 0;
		((VFS_STREAM_RECORD*) stream)->f_104 = 0;
		((VFS_STREAM_RECORD*) stream)->f_10c.up = buf + 10;
		((VFS_STREAM_RECORD*) stream)->f_110.u32 = size - 10;
		((VFS_STREAM_RECORD*) stream)->f_120 = 0;
		((VFS_STREAM_RECORD*) stream)->f_124 = 0;
		((VFS_STREAM_RECORD*) stream)->f_138 = crc32(0, 0, 0);
		if (deflateInit2_((void*) (stream + 0x100), -1, 8, -0xf, 8, 0, "1.1.3", 0x38) != 0) {
			goto cleanup;
		}
		((VFS_STREAM_RECORD*) stream)->f_114 = 0xa;
	} else {
		((VFS_STREAM_RECORD*) stream)->f_10c.up = buf;
		((VFS_STREAM_RECORD*) stream)->f_110.u32 = size;
		((VFS_STREAM_RECORD*) stream)->f_114 = 0;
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
char __cdecl vfs_ForEachFile(VFS_DIR* start, char siblings, char* ext, char (__cdecl* cb)(VFS_FILE*, VFS_DIR*, void*), void* ctx)
{
	int i;
	VFS_FILE* f;
	char* dot;
	VFS_DIR* dir;

	dir = start;
	if (cb == 0) {
		/* placeholder: inferred server log call, see msvc6-link-layout 5f */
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
		} else {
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
/* ADDRESS: GOLDDE 0x0042a780 */
int __cdecl vfs_init(char* name, char flag)
{
	char cwd[0x100];
	char buf[0x100];

	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1832, "vfs_init(): enter", 1);
	vfs_OpenStreamCount = 0;
	g_vfs_case_sensitive = flag;
	g_vfs_root = vfs_ScanDir(name, 0);
	getcwd(cwd, 0x100);
	sprintf(buf, "vfs_init: root -> \"%s\" relative to \"%s\"", name, cwd);
	/* placeholder: inferred server log call, see msvc6-link-layout 5f */
	REBREW_VFS_LAYOUT_LOG("D:\\Develop\\Units\\vfs\\vfs.c", 1839, buf, 1);
	*(int*) g_vfs_item_pool = 0;
	return g_vfs_root != 0;
}
#include "../m_alloc/m_pool.h"
/* Inferred shutdown name; closes mounted directories and remaining streams.
 * The SERVER link discards this body. */
/* Existing client storage and native callees; these declarations allocate nothing. */
#ifndef REBREW_SERVER
extern VFS_DIR* vfs_RootDir;
extern int g_6b7fec;
extern char vfs_StreamPool[];
extern char vfs_CaseSensitive;
#include "Develop/Units/Error/error_message.h"

#ifdef REBREW_GOLD
#define VA_42F420 0x42fbf0
#else
#define VA_42F420 0x42f420
#endif

#define ReportMessage ReportClientMessage
#endif
/* ADDRESS: GOLDDE 0x0042a800 */
void __cdecl vfs_exit(char verbose)
{


	extern void __cdecl m_pool_free_all(void* head);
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
	if (*(void**) g_stream_pool != 0) {
		s = (char*) m_pool_first((struct M_POOL_BLOCK*) *(void**) g_stream_pool, it);
		while (s != 0) {
			CloseVfsStream(s);
			s = (char*) m_pool_next(it);
		}
	}
	vfs_OpenStreamCount = 0;
	if (*(void**) g_vfs_item_pool != 0) {
		m_pool_free_all((void*) g_vfs_item_pool);
	}
	g_vfs_case_sensitive = 0;
}

#ifndef REBREW_SERVER
#undef ReportMessage
#endif

#undef REBREW_VFS_LAYOUT_LOG
