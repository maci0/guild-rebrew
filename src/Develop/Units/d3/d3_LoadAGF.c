#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>
#include <string.h>

extern char* d3_TextureBank;
extern void* vfs_RootDir;

/* Material record, SIZE 0xe0. */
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

/* Polygon record, SIZE 0x38. */
typedef struct BGF_POL {
	float uv[3][2];
	int ecken[3];
	int texture_bank_index;
	int material;
	char unbekannt_02c[0x0c];
} BGF_POL;

/* Point record, SIZE 0x18. */
typedef struct BGF_POI {
	float pos[3];
	char unbekannt_00c[0x0c];
} BGF_POI;

/* Named part record, SIZE 0x58. */
typedef struct BGF_TEIL {
	char name[0x40];
	int wert[6];
} BGF_TEIL;

/* Chunk description filled by d3_LoadFlInfoChunks, SIZE 0x198. */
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

/* Object built by this loader, SIZE 0x2a4 (Gold 0x20c). */
typedef struct BGF_OBJ {
	char name[0x40];
	BGF_POI* punkte;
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
	char (*texnamen)[0x40];
	char unbekannt_208[4];
#else
	char unbekannt_1d4[0x10];
	int anzahl_texnamen;
	int tex_stride;
	char unbekannt_1ec[0x14];
	char (*texnamen)[0x40];
	char unbekannt_204[0x9d];
	unsigned char flag_1 : 1;
	unsigned char recalculated : 1;
	char unbekannt_2a2[2];
#endif
} BGF_OBJ;

/* One slot of d3_TextureBank. */
typedef struct BGF_BANK_ENTRY {
#ifdef REBREW_GOLD
	char bytes[0x80];
#else
	char bytes[0x70];
#endif
} BGF_BANK_ENTRY;

typedef struct BGF_TEXTURE_STYLE {
	unsigned char alpha;
	unsigned char color;
	unsigned char tint_is_2 : 1;
	unsigned char force_full_resolution : 1;
	unsigned char rest : 6;
	unsigned char unbekannt_3;
} BGF_TEXTURE_STYLE;

/* SIZE 0x10 */
typedef struct BGF_VEC {
	float x;
	float y;
	float z;
	float w;
} BGF_VEC;

void* vfs_Tfopen(const char*, const char*, void*);
void CloseVfsStream(void*);
void d3_LoadFlInfoChunks(void*, void*);
char d3_CheckVfsHeaderFlag(char*);
BGF_OBJ* d3_LoadFastChunk(char* name, char* objectName, char* nametab, int namestep, int namecount);
void* d3_LoadOrReuseTexture(char* name, BGF_TEXTURE_STYLE style, unsigned char flags, unsigned char control);
#ifdef REBREW_GOLD
void d3_RecalculateAndSmoothMesh(BGF_OBJ*, char);
#define FINALIZE_MESH d3_RecalculateAndSmoothMesh
#else
void d3_FinalizeStockObjectMesh(BGF_OBJ*, char);
#define FINALIZE_MESH d3_FinalizeStockObjectMesh
#endif

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0044b480 */
/* ADDRESS: GOLD 0x0044d330 */
/* ADDRESS: GOLDDE 0x0044d330 */
/* ADDRESS: GOLDDETL 0x00441920 */
char* d3_LoadAGF(char* name, char* objectName, char* nametab, int namestep, int namecount)
{
	BGF_HEADER hdr;
	char buf[0x100];
	BGF_OBJ* obj;
	void* stream;
	char* seen;
	BGF_TEX* snapshot;
	int i;
	int j;
	int k;
	int n;
	int idx;
	/* Not i and j: sharing those changes the compiled operand order. */
	int m;
	int p;
	int next;
	float ca;
	float sa;
	float cb;
	float sb;
#ifndef REBREW_GOLD
	char ok;
#endif

	obj = 0;
	strcpy(buf, name);
	_strupr(buf);
	if (strstr(buf, ".BGF") == 0) {
		goto done;
	}
#ifdef REBREW_GOLD
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
	d3_AddFLChunk(buf, d3_CheckVfsHeaderFlag(buf));
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
#else
	ok = d3_CheckVfsHeaderFlag(buf);
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		obj->recalculated = ok == 0;
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
	d3_AddFLChunk(buf, ok);
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		obj->recalculated = ok == 0;
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
#endif
	{
		int block_count = sizeof(hdr);
		void* block_dst = &hdr;

#ifdef NOASM
		{
			char* fill_dst_ = (char*) (block_dst);
			int fill_len_ = (int) (block_count);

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
        mov edi, block_dst    ; edi = destination
        mov ebx, block_count  ; ebx = byte count
        xor eax, eax          ; fill value 0
        lea ecx, [edi+edi*2]  ; ecx = 3 * destination
        and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx          ; bytes left after the head
        jle short L_tail_hdr ; too short for the aligned path: do it all bytewise
        rep stosb             ; fill one byte at a time
        mov ecx, ebx          ; ecx = bytes after the head
        and ebx, 3            ; ebx = tail bytes
        shr ecx, 2            ; ecx = whole dwords
        rep stosd             ; fill four bytes at a time
    L_tail_hdr:
        add ecx, ebx          ; ecx = remaining bytes
        rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	}
	stream = vfs_Tfopen(buf, "rb", vfs_RootDir);
	if (stream == 0) {
		goto done;
	}
	d3_LoadFlInfoChunks(stream, &hdr);
	CloseVfsStream(stream);
	if (hdr.anzahl_pol > 0 && hdr.anzahl_poi > 0) {
		obj = m_alloc(sizeof(BGF_OBJ), "d3_io:LoadAGI(obj)");
		strncpy(obj->name, objectName, 0x3f);
		obj->name[0x3f] = 0;
#ifndef REBREW_GOLD
		obj->recalculated = hdr.flags;
#endif

		/* Drop duplicate points and renumber every polygon corner. */
		if (hdr.flags == 0) {
			for (i = 0; i < hdr.anzahl_poi; i++) {
				for (j = 0; j < hdr.anzahl_poi;) {
					if (i != j && CompareVector3WithinTolerance(hdr.poi[i].pos, hdr.poi[j].pos, 0.001f)) {
						for (k = 0; k < hdr.anzahl_pol; k++) {
							for (n = 0; n < 3; n++) {
								if (hdr.pol[k].ecken[n] == j) {
									hdr.pol[k].ecken[n] = i;
								}
								else if (hdr.pol[k].ecken[n] > j) {
									hdr.pol[k].ecken[n]--;
								}
							}
						}
						hdr.anzahl_poi--;
						memmove(&hdr.poi[j], &hdr.poi[j + 1], (hdr.anzahl_poi - j) * sizeof(BGF_POI));
					}
					else {
						j++;
					}
				}
			}
		}

		/* Turn every point into the axes of the renderer. */
		obj->anzahl_punkte = hdr.anzahl_poi;
		obj->punkte = m_alloc((hdr.anzahl_poi * 3 + 0x18) * 8, "d3_io:LoadAGF(poi)");
		sb = sin(-1.5707963705062866);
		cb = cos(-1.5707963705062866);
		sa = sin(3.1415927410125732);
		ca = cos(3.1415927410125732);
		for (m = 0; m < obj->anzahl_punkte; m++) {
			float p[4];
			BGF_VEC rot;

			p[0] = hdr.poi[m].pos[0];
			p[1] = cb * hdr.poi[m].pos[1] - sb * hdr.poi[m].pos[2];
			p[2] = cb * hdr.poi[m].pos[2] + sb * hdr.poi[m].pos[1];
			rot.x = p[2] * sa + p[0] * ca;
			rot.y = p[1];
			rot.z = p[2] * ca - p[0] * sa;
			rot.x = rot.x * -1.0f;
			obj->punkte[m].pos[0] = (float) (rot.x * ca) + rot.z * sa;
			obj->punkte[m].pos[1] = rot.y;
			obj->punkte[m].pos[2] = rot.z * ca - rot.x * sa;
		}

		if (hdr.anzahl_tex > 0) {
			int first;

			/* Point polygons with equal materials at the first of them. */
			seen = m_alloc(hdr.anzahl_tex, "d3_io:RemoveDoubleMaterials");
			for (first = 0; first < hdr.anzahl_tex; first++) {
				if (seen[first] == 0) {
					seen[first] = 1;
					for (i = first + 1; i < hdr.anzahl_tex; i++) {
						int poly;

						if (memcmp(&hdr.tex[first], &hdr.tex[i], sizeof(BGF_TEX)) == 0) {
							for (poly = 0; poly < hdr.anzahl_pol; poly++) {
								if (hdr.pol[poly].material == i) {
									hdr.pol[poly].material = first;
								}
							}
							seen[i] = 1;
						}
					}
				}
			}
			m_FreeTracked(seen);

			/* Drop materials no polygon refers to. */
			seen = m_alloc(hdr.anzahl_tex, "d3_io:RemoveUnusedMaterials");
			k = hdr.anzahl_tex;
			for (m = 0; m < hdr.anzahl_pol; m++) {
				if (hdr.pol[m].material >= 0) {
					seen[hdr.pol[m].material] = 1;
				}
			}
			for (m = 0; m < k;) {
				if (seen[m] == 0) {
					int poly;

					for (poly = 0; poly < hdr.anzahl_pol; poly++) {
						if (hdr.pol[poly].material > m) {
							hdr.pol[poly].material--;
						}
					}
					k--;
					memmove(&hdr.tex[m], &hdr.tex[m + 1], (k - m) * sizeof(BGF_TEX));
					memmove(&seen[m], &seen[m + 1], k - m);
				}
				else {
					m++;
				}
			}
			hdr.anzahl_tex = k;
			m_FreeTracked(seen);
		}

		obj->anzahl_polys = hdr.anzahl_pol;
		obj->polys = m_alloc(hdr.anzahl_pol * 0x38, "d3_io:LoadAGF(pol)");
		{
			int block_count = obj->anzahl_polys * sizeof(BGF_POL);
			void* block_dst = obj->polys;
#define block_src hdr.pol

#ifdef NOASM
			{
				char* copy_dst_ = (char*) (block_dst);
				const char* copy_src_ = (const char*) (block_src);
				int copy_len_ = (int) (block_count);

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
        mov edi, block_dst   ; edi = destination
        mov esi, block_src   ; esi = source
        mov ebx, block_count ; ebx = byte count
        lea ecx, [edi+edi*2] ; ecx = 3 * destination
        and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx         ; bytes left after the head
        jle short L_tail_pol ; too short for the aligned path: do it all bytewise
        rep movsb            ; copy one byte at a time
        mov ecx, ebx         ; ecx = bytes after the head
        and ebx, 3           ; ebx = tail bytes
        shr ecx, 2           ; ecx = whole dwords
        rep movsd            ; copy four bytes at a time
    L_tail_pol:
        add ecx, ebx         ; ecx = remaining bytes
        rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
#undef block_src
		}

		/* Bring the materials into the order the polygons use them in. */
		seen = m_alloc(hdr.anzahl_tex, "d3_io:Materials(bool)");
		snapshot = m_alloc(hdr.anzahl_tex * 0xe0, "d3_io:TempMat[ReOrder]");
		{
			int block_count = hdr.anzahl_tex * sizeof(BGF_TEX);
#define block_src hdr.tex
#define block_dst snapshot

#ifdef NOASM
			{
				char* copy_dst_ = (char*) (block_dst);
				const char* copy_src_ = (const char*) (block_src);
				int copy_len_ = (int) (block_count);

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
        mov edi, block_dst    ; edi = destination
        mov esi, block_src    ; esi = source
        mov ebx, block_count  ; ebx = byte count
        lea ecx, [edi+edi*2]  ; ecx = 3 * destination
        and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx          ; bytes left after the head
        jle short L_tail_temp ; too short for the aligned path: do it all bytewise
        rep movsb             ; copy one byte at a time
        mov ecx, ebx          ; ecx = bytes after the head
        and ebx, 3            ; ebx = tail bytes
        shr ecx, 2            ; ecx = whole dwords
        rep movsd             ; copy four bytes at a time
    L_tail_temp:
        add ecx, ebx          ; ecx = remaining bytes
        rep movsb             ; copy one byte at a time
	}
	/* clang-format on */
#endif
#undef block_src
#undef block_dst
		}
		next = 0;
		for (p = 0; p < obj->anzahl_polys; p++) {
			k = hdr.pol[p].material;
			if (k <= -1 || seen[k] != 0) {
				continue;
			}
			seen[k] = 1;
			for (n = 0; n < obj->anzahl_polys; n++) {
				if (hdr.pol[n].material == k) {
					obj->polys[n].material = next;
				}
			}
			{
				int block_count = sizeof(BGF_TEX);
				void* block_src = &snapshot[k];
				void* block_dst = &hdr.tex[next];

#ifdef NOASM
				{
					char* copy_dst_ = (char*) (block_dst);
					const char* copy_src_ = (const char*) (block_src);
					int copy_len_ = (int) (block_count);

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
        mov edi, block_dst        ; edi = destination
        mov esi, block_src        ; esi = source
        mov ebx, block_count      ; ebx = byte count
        lea ecx, [edi+edi*2]      ; ecx = 3 * destination
        and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx              ; bytes left after the head
        jle short L_tail_material ; too short for the aligned path: do it all bytewise
        rep movsb                 ; copy one byte at a time
        mov ecx, ebx              ; ecx = bytes after the head
        and ebx, 3                ; ebx = tail bytes
        shr ecx, 2                ; ecx = whole dwords
        rep movsd                 ; copy four bytes at a time
    L_tail_material:
        add ecx, ebx              ; ecx = remaining bytes
        rep movsb                 ; copy one byte at a time
	}
	/* clang-format on */
#endif
			}
			next++;
		}
		m_FreeTracked(snapshot);
		m_FreeTracked(seen);

		/* Scale, rotate and move the texture coordinates. */
		for (i = 0; i < obj->anzahl_polys; i++) {
			int corner;

			k = obj->polys[i].material;
			if (k < 0) {
				continue;
			}
			for (corner = 0; corner < 3; corner++) {
				float u;
				float v;
				float c;
				float s;
				float w;
				float c2;
				float s2;
				float tu;
				float tv;

				tu = obj->polys[i].uv[corner][0];
				u = tu * hdr.tex[k].u_scale + 0.5f - hdr.tex[k].u_scale * 0.5f;
				tv = obj->polys[i].uv[corner][1];
				v = tv * hdr.tex[k].v_scale + 0.5f - hdr.tex[k].v_scale * 0.5f;
				c = cos(hdr.tex[k].uv_rotation);
				s = sin(hdr.tex[k].uv_rotation);
				obj->polys[i].uv[corner][0] = c * u - s * v + hdr.tex[k].u_offset;
				w = hdr.tex[k].uv_rotation + 3.1415927f;
				c2 = cos(w);
				s2 = sin(w);
				obj->polys[i].uv[corner][1] = c2 * v + s2 * u + hdr.tex[k].v_offset;
			}
		}

		/* The caller's name table wins only if it has one name per material. */
		if (nametab != 0 && namestep > 0 && namecount == hdr.anzahl_tex) {
			obj->anzahl_texnamen = namecount;
			obj->tex_stride = namestep;
			obj->texnamen = (char (*)[0x40]) nametab;
		}
		else {
			obj->anzahl_texnamen = hdr.anzahl_tex;
			obj->tex_stride = 1;
			obj->texnamen = m_alloc(obj->anzahl_texnamen * 0x40, "d3_io:LoadAGF(texset)");
			for (p = 0; p < hdr.anzahl_tex; p++) {
				if (hdr.tex[p].preferred_name[0] != 0) {
					strcpy(obj->texnamen[p], hdr.tex[p].preferred_name);
				}
				else if (hdr.tex[p].primary_name[0] != 0) {
					strcpy(obj->texnamen[p], hdr.tex[p].primary_name);
				}
				else if (hdr.tex[p].fallback_name[0] != 0) {
					strcpy(obj->texnamen[p], hdr.tex[p].fallback_name);
				}
			}
		}

		seen = m_alloc(obj->anzahl_polys, "d3_io:LoadAGF(texref)");
		for (i = 0; i < obj->anzahl_texnamen; i++) {
			void* loaded_texture;
			BGF_TEXTURE_STYLE style;

			*(unsigned int*) &style = 0;
			style.alpha = 0xff;
			if (hdr.tex[i].tint_mode > 0) {
				style.alpha = hdr.tex[i].tint_alpha;
				if (hdr.tex[i].tint_mode == 2) {
					style.tint_is_2 = 1;
				}
			}
			style.color = hdr.tex[i].color_byte;
			style.force_full_resolution = hdr.tex[i].full_resolution_flags;
			if (hdr.tex[i].preferred_name[0] == 0) {
				loaded_texture = d3_LoadOrReuseTexture(
					obj->texnamen[i],
					style,
					(unsigned char) (((hdr.tex[i].load_flag_bit_6_source << 4 | hdr.tex[i].load_flag_bits_2_to_5_source)
										  << 1 |
									  hdr.tex[i].load_flag_bit_1_source)
									 << 1),
					(unsigned char) (hdr.tex[i].control_high_source << 4 | hdr.tex[i].control_low_source)
				);
			}
			else {
				loaded_texture = d3_LoadOrReuseTexture(
					obj->texnamen[i],
					style,
					(unsigned char) ((((hdr.tex[i].load_flag_bit_6_source << 4 |
										hdr.tex[i].load_flag_bits_2_to_5_source)
										   << 1 |
									   hdr.tex[i].load_flag_bit_1_source)
									  << 1) |
									 1),
					(unsigned char) (hdr.tex[i].control_high_source << 4 | hdr.tex[i].control_low_source)
				);
			}
			if (loaded_texture != 0) {
				idx = (BGF_BANK_ENTRY*) loaded_texture - (BGF_BANK_ENTRY*) d3_TextureBank;
			}
			else {
				idx = -1;
			}
			for (n = 0; n < obj->anzahl_polys; n++) {
				if (seen[n] == 0 && obj->polys[n].material == i) {
					obj->polys[n].texture_bank_index = idx;
					seen[n] = 1;
				}
			}
		}
		m_FreeTracked(seen);

		for (i = 0; i < hdr.anzahl_teil; i++) {
			strncpy(obj->teile[i].name, hdr.teil[i].name, 0x3f);
			obj->teile[i].name[0x3f] = 0;
			obj->teile[i].wert[0] = hdr.teil[i].wert[0];
			obj->teile[i].wert[1] = hdr.teil[i].wert[1];
			obj->teile[i].wert[2] = hdr.teil[i].wert[2];
			obj->teile[i].wert[3] = hdr.teil[i].wert[3];
			obj->teile[i].wert[4] = hdr.teil[i].wert[4];
			obj->teile[i].wert[5] = hdr.teil[i].wert[5];
		}
		FINALIZE_MESH(obj, 1);
	}
	if (hdr.anzahl_tex > 0 && hdr.tex != 0) {
		m_FreeTracked(hdr.tex);
		hdr.tex = 0;
	}
	if (hdr.anzahl_pol > 0 && hdr.pol != 0) {
		m_FreeTracked(hdr.pol);
		hdr.pol = 0;
	}
	if (hdr.anzahl_poi > 0 && hdr.poi != 0) {
		m_FreeTracked(hdr.poi);
		hdr.poi = 0;
	}
done:
	return (char*) obj;
}
#pragma optimize("", on)
