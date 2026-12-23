#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>
#include <string.h>
extern char* d3_TextureBank;
extern int vfs_RootDir;
#ifdef REBREW_GOLD
#define str_rb "rb"
#define str_d3_io_LoadAGI_obj "d3_io:LoadAGI(obj)"
#define str_d3_io_LoadAGF_poi "d3_io:LoadAGF(poi)"
#define str_d3_io_RemoveDoubleMaterials "d3_io:RemoveDoubleMaterials"
#define str_d3_io_RemoveUnusedMaterials "d3_io:RemoveUnusedMaterials"
#define str_d3_io_LoadAGF_pol "d3_io:LoadAGF(pol)"
#define str_d3_io_Materials_bool "d3_io:Materials(bool)"
#define str_d3_io_TempMat_ReOrder "d3_io:TempMat[ReOrder]"
#define str_d3_io_LoadAGF_texset "d3_io:LoadAGF(texset)"
#define str_d3_io_LoadAGF_texref "d3_io:LoadAGF(texref)"
#define str_BGF ".BGF"
#else
extern char str_rb[3];
extern char str_d3_io_LoadAGI_obj[19];
extern char str_d3_io_LoadAGF_poi[19];
extern char str_d3_io_RemoveDoubleMaterials[28];
extern char str_d3_io_RemoveUnusedMaterials[28];
extern char str_d3_io_LoadAGF_pol[19];
extern char str_d3_io_Materials_bool[22];
extern char str_d3_io_TempMat_ReOrder[23];
extern char str_d3_io_LoadAGF_texset[22];
extern char str_d3_io_LoadAGF_texref[22];
extern char str_BGF[5];
#endif

void* vfs_Tfopen(const char*, const char*, void*);
void CloseVfsStream(void*);
void d3_FinalizeStockObjectMesh(void*, int);
void d3_LoadFlInfoChunks(void*, void*);
char d3_CheckVfsHeaderFlag(char*);
int d3_LoadOrReuseTexture(char* name, int style, int flags, int control);
/* Texture record of the .BGF chunk block, native stride 0xe0. */
typedef struct BGF_TEX {
	char primary_name[0x40];
	char fallback_name[0x40];
	char preferred_name[0x40];
	unsigned char tint_mode;
	unsigned char tint_alpha;
	unsigned char full_resolution_flags;
	unsigned char load_flag_bit_6_source;
	unsigned char f_0c4;
	unsigned char load_flag_bit_1_source;
	unsigned char load_flag_bits_2_to_5_source;
	unsigned char color_byte;
	unsigned char control_high_source;
	unsigned char control_low_source;
	char unbekannt_0ca[2];
	float u_scale;
	float v_scale;
	float u_offset;
	float v_offset;
	float uv_rotation;
} BGF_TEX;

/* Polygon record, native stride 0x38. */
typedef struct BGF_POL {
	float uv[6];
	int ecken[3];
	int texture_bank_index;
	int material;
	char unbekannt_02c[0x0c];
} BGF_POL;

/* Point record, native stride 0x18. */
typedef struct BGF_POI {
	float x;
	float y;
	float z;
	char unbekannt_00c[0x0c];
} BGF_POI;

/* Named part record, native stride 0x58. */
typedef struct BGF_TEIL {
	char name[0x40];
	int wert[6];
} BGF_TEIL;

/* Chunk header block filled by the .BGF chunk table reader. */
typedef struct BGF_HEADER {
	unsigned char typ;
	unsigned char flags;
	char unbekannt_002[0x0a];
	int anzahl_tex;
	BGF_TEX* tex;
	char unbekannt_014[0x08];
	int anzahl_pol;
	BGF_POL* pol;
	char unbekannt_024[0x08];
	int anzahl_poi;
	BGF_POI* poi;
	int anzahl_teil;
	BGF_TEIL teil[4];
} BGF_HEADER;

/* Object built by this loader, native size 0x2a4 (Gold 0x20c). */
typedef struct BGF_OBJ {
	char name[0x40];
	float* punkte;
	int anzahl_punkte;
	BGF_POL* polys;
	int anzahl_polys;
	char unbekannt_050[0x24];
	BGF_TEIL teile[4];
#ifdef REBREW_GOLD
	char unbekannt_1d4[0x0c];
	int anzahl_texnamen;
	int tex_stride;
	char unbekannt_1e8[0x1c];
	char* texnamen;
	char unbekannt_208[4];
#else
	char unbekannt_1d4[0x10];
	int anzahl_texnamen;
	int tex_stride;
	char unbekannt_1ec[0x14];
	char* texnamen;
	char unbekannt_204[0x9d];
	unsigned char flags;
	char unbekannt_2a2[2];
#endif
} BGF_OBJ;

int d3_LoadFastChunk();

#if defined(REBREW_GOLD)
void d3_RecalculateAndSmoothMesh(int, char);
#define AGF_STREAM ((int) &vfs_RootDir)
#define AGF_SIN_B sin(-1.5707963705062866)
#define AGF_COS_B cos(-1.5707963705062866)
#define AGF_SIN_A sin(3.1415927410125732)
#define AGF_COS_A cos(3.1415927410125732)
#define AGF_TEXTURES ((int) &d3_TextureBank)
#define FINALIZE_MESH(mesh, flag) d3_RecalculateAndSmoothMesh((int) (mesh), (flag))
#define TEXTURE_RECORD_SIZE 0x80
#elif defined(REBREW_GOLDDETL)
#define AGF_STREAM ((int) &vfs_RootDir)
#define AGF_ANGLE_B 0x615c08
#define AGF_ANGLE_A 0x615bc8
#define AGF_TEXTURES ((int) &d3_TextureBank)
#else
#define AGF_STREAM ((int) &vfs_RootDir)
#define AGF_ANGLE_B 0x662d08
#define AGF_ANGLE_A 0x662cc8
#define AGF_TEXTURES ((int) &d3_TextureBank)
#endif

#ifndef REBREW_GOLD
#define AGF_SIN_B sin(*(double*) AGF_ANGLE_B)
#define AGF_COS_B cos(*(double*) AGF_ANGLE_B)
#define AGF_SIN_A sin(*(double*) AGF_ANGLE_A)
#define AGF_COS_A cos(*(double*) AGF_ANGLE_A)
#define FINALIZE_MESH d3_FinalizeStockObjectMesh
#define TEXTURE_RECORD_SIZE 0x70
#endif

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0044b480 */
/* ADDRESS: GOLD 0x0044d330 */
/* ADDRESS: GOLDDE 0x0044d330 */
/* ADDRESS: GOLDDETL 0x00441920 */
char* d3_LoadAGF(char* name, char* objectName, char* nametab, int namestep, int namecount)
{
#ifdef REBREW_GOLD
	char buf[0x100];
#else
	char buf[0x120];
#endif
	BGF_HEADER hdr;
	BGF_OBJ* obj;
	BGF_TEX* tex;
	void* stream;
	void* loaded_texture;
	char* seen;
	char* snapshot;
	char* list;
	char* dst;
	char* p;
#ifndef REBREW_GOLD
	char ok;
#endif
	int res;
	int i;
	int j;
	int k;
	int m;
	int n;
	int off;
	int off2;
	int newn;
	int copyoff;
	int idx;
	int texture_style;
	int texture_load_flags;
	int texture_control;
	float ax;
	float ay;
	float az;
	float ca;
	float sa;
	float cb;
	float sb;
	float fu;
	float fv;
	float fw;
	float ft;
	double fk;
	double uv_v;
	void* copy_dst;
	const void* copy_src;
	int copy_size;

	res = 0;
	strcpy(buf, name);
	_strupr(buf);
	if (!strstr(buf, str_BGF)) {
		goto done;
	}
#ifdef REBREW_GOLD
	obj = (BGF_OBJ*) d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
	d3_AddFLChunk(buf, d3_CheckVfsHeaderFlag(buf));
	obj = (BGF_OBJ*) d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	res = (int) obj;
	if (obj != 0) {
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
#else
	ok = d3_CheckVfsHeaderFlag(buf);
	obj = (BGF_OBJ*) d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj == 0) {
		d3_AddFLChunk(buf, ok);
		obj = (BGF_OBJ*) d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
		res = (int) obj;
	}
	if (obj != 0) {
		obj->flags ^= (obj->flags ^ ((ok == 0) << 1)) & 2;
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
#endif
	copy_dst = &hdr;
	copy_size = sizeof(hdr);
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (copy_dst);
		int fill_len_ = (int) (copy_size);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
	    mov edi, copy_dst     ; edi = destination
	    mov ebx, copy_size    ; ebx = byte count
	    xor eax, eax          ; fill value 0
	    lea ecx, [edi+edi*2]  ; ecx = 3 * destination
	    and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
	    sub ebx, ecx          ; bytes left after the head
	    jle short L44b480fill ; too short for the aligned path: do it all bytewise
	    rep stosb             ; fill one byte at a time
	    mov ecx, ebx          ; ecx = bytes after the head
	    and ebx, 3            ; ebx = tail bytes
	    shr ecx, 2            ; ecx = whole dwords
	    rep stosd             ; fill four bytes at a time
	L44b480fill:
	    add ecx, ebx          ; ecx = remaining bytes
	    rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	stream = vfs_Tfopen(buf, str_rb, *(void**) AGF_STREAM);
	if (stream == 0) {
		goto done;
	}
	d3_LoadFlInfoChunks(stream, &hdr);
	CloseVfsStream(stream);
	if (hdr.anzahl_pol <= 0 || hdr.anzahl_poi <= 0) {
		goto cleanup;
	}
	obj = m_alloc(sizeof(BGF_OBJ), str_d3_io_LoadAGI_obj);
	res = (int) obj;
	strncpy(obj->name, objectName, 0x3f);
	obj->name[0x3f] = 0;
#ifndef REBREW_GOLD
	obj->flags = (obj->flags & 0xfd) | ((hdr.flags & 1) << 1);
#endif

	/* Drop duplicate points and renumber every polygon corner. */
	if (hdr.flags == 0) {
		off = 0;
		i = 0;
		while (i < hdr.anzahl_poi) {
			j = 0;
			off2 = 0;
			while (hdr.anzahl_poi > j) {
				if (i != j && CompareVector3WithinTolerance(
								  (float*) ((char*) hdr.poi + off),
								  (float*) ((char*) hdr.poi + off2),
								  0.001f
							  )) {
					for (k = 0; k < hdr.anzahl_pol; k++) {
						for (m = 0; m < 3; m++) {
							n = hdr.pol[k].ecken[m];
							if (n == j) {
								hdr.pol[k].ecken[m] = i;
							}
							else if (n > j) {
								hdr.pol[k].ecken[m] = n - 1;
							}
						}
					}
					hdr.anzahl_poi--;
					memcpy((char*) hdr.poi + off2, (char*) hdr.poi + off2 + 0x18, (hdr.anzahl_poi - j) * 0x18);
				}
				else {
					j++;
					off2 += 0x18;
				}
			}
			i++;
			off += 0x18;
		}
	}

	/* Build the transformed point array, three floats per point. */
	obj->anzahl_punkte = hdr.anzahl_poi;
	obj->punkte = m_alloc((hdr.anzahl_poi * 3 + 0x18) * 8, str_d3_io_LoadAGF_poi);
	sb = AGF_SIN_B;
	cb = AGF_COS_B;
	sa = AGF_SIN_A;
	ca = AGF_COS_A;
	for (i = 0; i < obj->anzahl_punkte; i++) {
		off = i * 0x18;
		ay = *(float*) ((char*) hdr.poi + off + 4);
		ax = *(float*) ((char*) hdr.poi + off);
		az = *(float*) ((char*) hdr.poi + off + 8);
		fu = cb * ay - sb * az;
		fv = cb * az + sb * ay;
		fw = ca * fv - ax * sa;
		ft = (sa * fv + ca * ax) * (-1.0f);
		obj->punkte[i * 6] = ca * ft + fw * sa;
		obj->punkte[i * 6 + 1] = fu;
		obj->punkte[i * 6 + 2] = fw * ca - ft * sa;
	}

	/* Drop duplicate texture records, remapping polygon materials. */
	if (hdr.anzahl_tex > 0) {
		seen = m_alloc(hdr.anzahl_tex, str_d3_io_RemoveDoubleMaterials);
		if (hdr.anzahl_tex > 0) {
			off = 0;
			for (n = 0; n < hdr.anzahl_tex; n++) {
				if (seen[n] == 0) {
					seen[n] = 1;
					if (n + 1 < hdr.anzahl_tex) {
						off2 = off + 0xe0;
						for (j = n + 1; j < hdr.anzahl_tex; j++) {
							if (memcmp((char*) hdr.tex + off, (char*) hdr.tex + off2, 0xe0) == 0) {
								for (k = 0; k < hdr.anzahl_pol; k++) {
									if (hdr.pol[k].material == j) {
										hdr.pol[k].material = n;
									}
								}
								seen[j] = 1;
							}
							off2 += 0xe0;
						}
					}
				}
				off += 0xe0;
			}
		}
		m_FreeTracked(seen);

		/* Drop texture records no polygon refers to. */
		list = m_alloc(hdr.anzahl_tex, str_d3_io_RemoveUnusedMaterials);
		n = hdr.anzahl_tex;
		for (k = 0; k < hdr.anzahl_pol; k++) {
			idx = hdr.pol[k].material;
			if (idx >= 0) {
				list[idx] = 1;
			}
		}
		i = 0;
		off = 0;
		while (i < n) {
			if (list[i] == 0) {
				for (k = 0; k < hdr.anzahl_pol; k++) {
					if (i < hdr.pol[k].material) {
						hdr.pol[k].material--;
					}
				}
				n--;
				memcpy((char*) hdr.tex + off, (char*) hdr.tex + off + 0xe0, (n - i) * 0xe0);
				memcpy(list + i, list + i + 1, n - i);
			}
			else {
				i++;
				off += 0xe0;
			}
		}
		hdr.anzahl_tex = n;
		m_FreeTracked(list);
	}

	obj->anzahl_polys = hdr.anzahl_pol;
	obj->polys = m_alloc(hdr.anzahl_pol * 0x38, str_d3_io_LoadAGF_pol);
	copy_src = hdr.pol;
	copy_size = hdr.anzahl_pol * 0x38;
	copy_dst = obj->polys;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (copy_dst);
		const char* copy_src_ = (const char*) (copy_src);
		int copy_len_ = (int) (copy_size);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
	    mov edi, copy_dst    ; edi = destination
	    mov esi, copy_src    ; esi = source
	    mov ebx, copy_size   ; ebx = byte count
	    lea ecx, [edi+edi*2] ; ecx = 3 * destination
	    and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
	    sub ebx, ecx         ; bytes left after the head
	    jle short L44b480pol ; too short for the aligned path: do it all bytewise
	    rep movsb            ; copy one byte at a time
	    mov ecx, ebx         ; ecx = bytes after the head
	    and ebx, 3           ; ebx = tail bytes
	    shr ecx, 2           ; ecx = whole dwords
	    rep movsd            ; copy four bytes at a time
	L44b480pol:
	    add ecx, ebx         ; ecx = remaining bytes
	    rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif

	/* Compact the used texture records to the front of the header block. */
	seen = m_alloc(hdr.anzahl_tex, str_d3_io_Materials_bool);
	snapshot = m_alloc(hdr.anzahl_tex * 0xe0, str_d3_io_TempMat_ReOrder);
	copy_src = hdr.tex;
	copy_size = hdr.anzahl_tex * 0xe0;
	copy_dst = snapshot;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (copy_dst);
		const char* copy_src_ = (const char*) (copy_src);
		int copy_len_ = (int) (copy_size);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
	 * destination boundary, then dwords, then the tail. Inputs: edi
	 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and edi;
	 * the compiler saves the ebx, esi and edi it sees used. Asm because the
	 * original likely used an inline asm copy macro, and no MSVC 6 memcpy
	 * spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
	    mov edi, copy_dst     ; edi = destination
	    mov esi, copy_src     ; esi = source
	    mov ebx, copy_size    ; ebx = byte count
	    lea ecx, [edi+edi*2]  ; ecx = 3 * destination
	    and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
	    sub ebx, ecx          ; bytes left after the head
	    jle short L44b480snap ; too short for the aligned path: do it all bytewise
	    rep movsb             ; copy one byte at a time
	    mov ecx, ebx          ; ecx = bytes after the head
	    and ebx, 3            ; ebx = tail bytes
	    shr ecx, 2            ; ecx = whole dwords
	    rep movsd             ; copy four bytes at a time
	L44b480snap:
	    add ecx, ebx          ; ecx = remaining bytes
	    rep movsb             ; copy one byte at a time
	}
	/* clang-format on */
#endif
	newn = 0;
	copyoff = 0;
	for (k = 0; k < obj->anzahl_polys; k++) {
		idx = hdr.pol[k].material;
		if (idx > -1 && seen[idx] == 0) {
			seen[idx] = 1;
			for (m = 0; m < obj->anzahl_polys; m++) {
				if (hdr.pol[m].material == idx) {
					obj->polys[m].material = newn;
				}
			}
			copy_size = 0xe0;
			copy_src = snapshot + idx * 0xe0;
			copy_dst = (char*) hdr.tex + copyoff;
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (copy_dst);
				const char* copy_src_ = (const char*) (copy_src);
				int copy_len_ = (int) (copy_size);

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
			    mov edi, copy_dst    ; edi = destination
			    mov esi, copy_src    ; esi = source
			    mov ebx, copy_size   ; ebx = byte count
			    lea ecx, [edi+edi*2] ; ecx = 3 * destination
			    and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			    sub ebx, ecx         ; bytes left after the head
			    jle short L44b480tex ; too short for the aligned path: do it all bytewise
			    rep movsb            ; copy one byte at a time
			    mov ecx, ebx         ; ecx = bytes after the head
			    and ebx, 3           ; ebx = tail bytes
			    shr ecx, 2           ; ecx = whole dwords
			    rep movsd            ; copy four bytes at a time
			L44b480tex:
			    add ecx, ebx         ; ecx = remaining bytes
			    rep movsb            ; copy one byte at a time
			}
			/* clang-format on */
#endif
			newn++;
			copyoff += 0xe0;
		}
	}
	m_FreeTracked(snapshot);
	m_FreeTracked(seen);

	/* Rotate the two components of every polygon corner pair. */
	for (i = 0; i < obj->anzahl_polys; i++) {
		idx = obj->polys[i].material;
		if (idx < 0) {
			continue;
		}
		tex = hdr.tex + idx;
		for (m = 0; m < 3; m++) {
			ax = obj->polys[i].uv[m * 2];
			ay = obj->polys[i].uv[m * 2 + 1];
			uv_v = (double) ay * tex->v_scale + 0.5f - tex->v_scale * 0.5f;
			fu = ax * tex->u_scale + 0.5f - tex->u_scale * 0.5f;
			fw = tex->uv_rotation;
			obj->polys[i].uv[m * 2] = cos(fw) * fu - sin(fw) * uv_v + tex->u_offset;
			fk = (double) tex->uv_rotation + 3.1415927f;
			obj->polys[i].uv[m * 2 + 1] = cos(fk) * uv_v + sin(fk) * fu + tex->v_offset;
		}
	}

	/* Name table: caller supplied one wins only when the counts agree. */
	if (nametab != 0 && namestep > 0 && namecount == hdr.anzahl_tex) {
		obj->anzahl_texnamen = namecount;
		obj->tex_stride = namestep;
		obj->texnamen = nametab;
	}
	else {
		obj->anzahl_texnamen = hdr.anzahl_tex;
		obj->tex_stride = 1;
		i = 0;
		obj->texnamen = m_alloc(hdr.anzahl_tex << 6, str_d3_io_LoadAGF_texset);
		dst = obj->texnamen;
		for (; i < hdr.anzahl_tex; i++) {
			p = (char*) hdr.tex + i * 0xe0;
			if (p[0x80]) {
				strcpy(dst, p + 0x80);
			}
			else if (p[0]) {
				strcpy(dst, p);
			}
			else if (p[0x40]) {
				strcpy(dst, p + 0x40);
			}
			dst += 0x40;
		}
	}

	i = 0;
	list = m_alloc(obj->anzahl_polys, str_d3_io_LoadAGF_texref);
	for (; i < obj->anzahl_texnamen; i++) {
		texture_style = 0;
		((unsigned char*) &texture_style)[0] = 0xff;
		tex = hdr.tex + i;
		if (tex->tint_mode != 0) {
			((unsigned char*) &texture_style)[0] = tex->tint_alpha;
			if (tex->tint_mode == 2) {
				((unsigned char*) &texture_style)[2] |= 1;
			}
		}
		((unsigned char*) &texture_style)[1] = tex->color_byte;
		((unsigned char*) &texture_style)[2] =
			(((unsigned char*) &texture_style)[2] & 0xfd) | ((tex->full_resolution_flags & 1) << 1);
		texture_control = (tex->control_high_source << 4) | tex->control_low_source;
		texture_load_flags = (((tex->load_flag_bit_6_source << 4) | tex->load_flag_bits_2_to_5_source) << 1) |
							 tex->load_flag_bit_1_source;
		texture_load_flags <<= 1;
		if (tex->preferred_name[0] != 0) {
			texture_load_flags |= 1;
		}
		loaded_texture =
			(void*) d3_LoadOrReuseTexture(obj->texnamen + i * 0x40, texture_style, texture_load_flags, texture_control);
		if (loaded_texture != 0) {
			idx = ((int) loaded_texture - *(int*) AGF_TEXTURES) / TEXTURE_RECORD_SIZE;
		}
		else {
			idx = -1;
		}
		for (k = 0; k < obj->anzahl_polys; k++) {
			if (list[k] == 0 && obj->polys[k].material == i) {
				list[k] = 1;
				obj->polys[k].texture_bank_index = idx;
			}
		}
	}
	m_FreeTracked(list);

	for (i = 0; i < hdr.anzahl_teil; i++) {
		strncpy(obj->teile[i].name, hdr.teil[i].name, 0x3f);
		obj->teile[i].name[0x3f] = 0;
		obj->teile[i].wert[0] = hdr.teil[i].wert[0];
		obj->teile[i].wert[1] = hdr.teil[i].wert[1];
		obj->teile[i].wert[2] = hdr.teil[i].wert[2];
		obj->teile[i].wert[3] = hdr.teil[i].wert[3];
		obj->teile[i].wert[5] = hdr.teil[i].wert[5];
		obj->teile[i].wert[4] = hdr.teil[i].wert[4];
	}
	FINALIZE_MESH(obj, 1);

cleanup:
	if (hdr.anzahl_tex > 0 && hdr.tex != 0) {
		m_FreeTracked(hdr.tex);
	}
	if (hdr.anzahl_pol > 0 && hdr.pol != 0) {
		m_FreeTracked(hdr.pol);
	}
	if (hdr.anzahl_poi > 0 && hdr.poi != 0) {
		m_FreeTracked(hdr.poi);
	}
done:
	return (char*) res;
}
#pragma optimize("", on)
