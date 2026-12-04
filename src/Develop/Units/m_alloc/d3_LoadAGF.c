#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
#include <math.h>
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

void* __cdecl vfs_Tfopen(const char*, const char*, void*);
void __cdecl CloseVfsStream(void*);
void __cdecl d3_FinalizeStockObjectMesh(void*, int);
void __cdecl d3_LoadFlInfoChunks(void*, void*);
char __cdecl d3_CheckVfsHeaderFlag(char*);
int __cdecl d3_LoadOrReuseTexture(char*, int, int, int);
/* Texture record of the .BGF chunk block, native stride 0xe0. */
typedef struct BGF_TEX {
	char name_000[0x40];
	char name_040[0x40];
	char name_080[0x40];
	unsigned char typ_0c0;
	unsigned char idx_0c1;
	unsigned char f_0c2;
	unsigned char f_0c3;
	unsigned char f_0c4;
	unsigned char f_0c5;
	unsigned char f_0c6;
	unsigned char f_0c7;
	unsigned char f_0c8;
	unsigned char f_0c9;
	char unbekannt_0ca[2];
	float f_0cc;
	float f_0d0;
	float f_0d4;
	float f_0d8;
	float f_0dc;
} BGF_TEX;

/* Polygon record, native stride 0x38. */
typedef struct BGF_POL {
	float uv[6];
	int ecken[3];
	int idx_024;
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

/* Object built by this loader, native size 0x2a4. */
typedef struct BGF_OBJ {
	char name[0x40];
	float* punkte;
	int anzahl_punkte;
	BGF_POL* polys;
	int anzahl_polys;
	char unbekannt_050[0x24];
	BGF_TEIL teile[4];
	char unbekannt_1d4[0x10];
	int anzahl_texnamen;
	int tex_stride;
	char unbekannt_1ec[0x14];
	char* texnamen;
	char unbekannt_204[0x9d];
	unsigned char flags;
	char unbekannt_2a2[2];
} BGF_OBJ;

BGF_OBJ* __cdecl d3_LoadFastChunk(char*, char*, char*, int, int);

#if defined(REBREW_GOLDDE)
#define AGF_STREAM 0x6612fc
#define AGF_ANGLE_B 0x615c08
#define AGF_ANGLE_A 0x615bc8
#define AGF_TEXTURES 0xfe58f8
#else
#define AGF_STREAM 0x6b7fdc
#define AGF_ANGLE_B 0x662d08
#define AGF_ANGLE_A 0x662cc8
#define AGF_TEXTURES 0x104049c
#endif

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0044b480 */
/* ADDRESS: GOLDDE 0x00441920 */
BGF_OBJ* __cdecl d3_LoadAGF(char* name, char* objectName, char* nametab, int namestep,
	int namecount)
{
	char buf[0x120];
	BGF_HEADER hdr;
	BGF_OBJ* obj;
	BGF_TEX* tex;
	void* stream;
	void* r;
	char* seen;
	char* snapshot;
	char* list;
	char* dst;
	char* p;
	char ok;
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
	int info;
	int c1;
	int c2;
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
	ok = d3_CheckVfsHeaderFlag(buf);
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj == 0) {
		d3_AddFLChunk(buf, ok);
		obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
		res = (int) obj;
	}
	if (obj != 0) {
		obj->flags ^= (obj->flags ^ ((ok == 0) << 1)) & 2;
		d3_FinalizeStockObjectMesh(obj, 0);
		return obj;
	}
	copy_dst = &hdr;
	copy_size = sizeof(hdr);
	__asm {
	    mov edi, copy_dst
	    mov ebx, copy_size
	    xor eax, eax
	    lea ecx, [edi+edi*2]
	    and ecx, 3
	    sub ebx, ecx
	    jle short L44b480fill
	    rep stosb
	    mov ecx, ebx
	    and ebx, 3
	    shr ecx, 2
	    rep stosd
	L44b480fill:
	    add ecx, ebx
	    rep stosb
	}
	stream = vfs_Tfopen(buf, str_rb, *(void**) AGF_STREAM);
	if (stream == 0) {
		goto done;
	}
	d3_LoadFlInfoChunks(stream, &hdr);
	CloseVfsStream(stream);
	if (hdr.anzahl_pol <= 0 || hdr.anzahl_poi <= 0) {
		goto cleanup;
	}
	obj = m_alloc(0x2a4, str_d3_io_LoadAGI_obj);
	res = (int) obj;
	strncpy(obj->name, objectName, 0x3f);
	obj->name[0x3f] = 0;
	obj->flags = (obj->flags & 0xfd) | ((hdr.flags & 1) << 1);

	/* Drop duplicate points and renumber every polygon corner. */
	if (hdr.flags == 0) {
		i = 0;
		off = 0;
		while (i < hdr.anzahl_poi) {
			j = 0;
			off2 = 0;
			while (j < hdr.anzahl_poi) {
				if (i != j && CompareVector3WithinTolerance((float*) ((char*) hdr.poi + off),
					(float*) ((char*) hdr.poi + off2), 0.001f)) {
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
					memcpy((char*) hdr.poi + off2,
						(char*) hdr.poi + off2 + 0x18,
						(hdr.anzahl_poi - j) * 0x18);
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
	sb = sin(*(double*) AGF_ANGLE_B);
	cb = cos(*(double*) AGF_ANGLE_B);
	sa = sin(*(double*) AGF_ANGLE_A);
	ca = cos(*(double*) AGF_ANGLE_A);
	for (i = 0; i < obj->anzahl_punkte; i++) {
		off = i * 0x18;
		ay = *(float*) ((char*) hdr.poi + off + 4);
		ax = *(float*) ((char*) hdr.poi + off);
		az = *(float*) ((char*) hdr.poi + off + 8);
		fu = cb * ay - sb * az;
		fv = cb * az + sb * ay;
		fw = ca * fv - ax * sa;
		ft = (sa * fv + ca * ax) * *(float*) 0x662a94;
		obj->punkte[i * 6] = ca * ft + fw * sa;
		obj->punkte[i * 6 + 1] = fu;
		obj->punkte[i * 6 + 2] = fw * ca - ft * sa;
	}

	/* Drop duplicate texture records, remapping polygon materials. */
	if (hdr.anzahl_tex > 0) {
		seen = m_alloc(hdr.anzahl_tex, str_d3_io_RemoveDoubleMaterials);
		if (hdr.anzahl_tex > 0) {
			n = 1;
			off = 0;
			do {
				if (seen[n - 1] == 0) {
					seen[n - 1] = 1;
					if (n < hdr.anzahl_tex) {
						off2 = off + 0xe0;
						for (j = n; j < hdr.anzahl_tex; j++) {
							if (memcmp((char*) hdr.tex + off,
								(char*) hdr.tex + off2, 0xe0) == 0) {
								for (k = 0; k < hdr.anzahl_pol; k++) {
									if (hdr.pol[k].material == j) {
										hdr.pol[k].material = n - 1;
									}
								}
								seen[j] = 1;
							}
							off2 += 0xe0;
						}
					}
				}
				n++;
				off += 0xe0;
			} while (n - 1 < hdr.anzahl_tex);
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
					if (hdr.pol[k].material > i) {
						hdr.pol[k].material--;
					}
				}
				n--;
				memcpy((char*) hdr.tex + off,
					(char*) hdr.tex + off + 0xe0, (n - i) * 0xe0);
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
	copy_dst = obj->polys;
	copy_src = hdr.pol;
	copy_size = hdr.anzahl_pol * 0x38;
	__asm {
	    mov edi, copy_dst
	    mov esi, copy_src
	    mov ebx, copy_size
	    lea ecx, [edi+edi*2]
	    and ecx, 3
	    sub ebx, ecx
	    jle short L44b480pol
	    rep movsb
	    mov ecx, ebx
	    and ebx, 3
	    shr ecx, 2
	    rep movsd
	L44b480pol:
	    add ecx, ebx
	    rep movsb
	}

	/* Compact the used texture records to the front of the header block. */
	seen = m_alloc(hdr.anzahl_tex, str_d3_io_Materials_bool);
	snapshot = m_alloc(hdr.anzahl_tex * 0xe0, str_d3_io_TempMat_ReOrder);
	copy_dst = snapshot;
	copy_src = hdr.tex;
	copy_size = hdr.anzahl_tex * 0xe0;
	__asm {
	    mov edi, copy_dst
	    mov esi, copy_src
	    mov ebx, copy_size
	    lea ecx, [edi+edi*2]
	    and ecx, 3
	    sub ebx, ecx
	    jle short L44b480snap
	    rep movsb
	    mov ecx, ebx
	    and ebx, 3
	    shr ecx, 2
	    rep movsd
	L44b480snap:
	    add ecx, ebx
	    rep movsb
	}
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
			copy_dst = (char*) hdr.tex + copyoff;
			copy_src = snapshot + idx * 0xe0;
			copy_size = 0xe0;
			__asm {
			    mov edi, copy_dst
			    mov esi, copy_src
			    mov ebx, copy_size
			    lea ecx, [edi+edi*2]
			    and ecx, 3
			    sub ebx, ecx
			    jle short L44b480tex
			    rep movsb
			    mov ecx, ebx
			    and ebx, 3
			    shr ecx, 2
			    rep movsd
			L44b480tex:
			    add ecx, ebx
			    rep movsb
			}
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
			fu = ax * tex->f_0cc + *(float*) 0x6628cc
				- tex->f_0cc * *(float*) 0x6628cc;
			uv_v = (double) ay * tex->f_0d0 + *(float*) 0x6628cc
				- tex->f_0d0 * *(float*) 0x6628cc;
			fw = tex->f_0dc;
			obj->polys[i].uv[m * 2] = cos(fw) * fu
				- sin(fw) * uv_v + tex->f_0d4;
			fk = (double) tex->f_0dc + *(float*) 0x6628fc;
			obj->polys[i].uv[m * 2 + 1] = cos(fk) * uv_v
				+ sin(fk) * fu + tex->f_0d8;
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
		obj->texnamen = m_alloc(hdr.anzahl_tex << 6, str_d3_io_LoadAGF_texset);
		dst = obj->texnamen;
		for (i = 0; i < hdr.anzahl_tex; i++) {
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

	list = m_alloc(obj->anzahl_polys, str_d3_io_LoadAGF_texref);
	for (i = 0; i < obj->anzahl_texnamen; i++) {
		info = 0;
		((unsigned char*) &info)[0] = 0xff;
		tex = hdr.tex + i;
		if (tex->typ_0c0 != 0) {
			((unsigned char*) &info)[0] = tex->idx_0c1;
			if (tex->typ_0c0 == 2) {
				((unsigned char*) &info)[2] |= 1;
			}
		}
		((unsigned char*) &info)[1] = tex->f_0c7;
		((unsigned char*) &info)[2] = (((unsigned char*) &info)[2] & 0xfd)
			| ((tex->f_0c2 & 1) << 1);
		c2 = (tex->f_0c8 << 4) | tex->f_0c9;
		c1 = (((tex->f_0c3 << 4) | tex->f_0c6) << 1) | tex->f_0c5;
		c1 <<= 1;
		if (tex->name_080[0] != 0) {
			c1 |= 1;
		}
		r = (void*) d3_LoadOrReuseTexture(obj->texnamen + i * 0x40, info, c1, c2);
		if (r != 0) {
			idx = ((int) r - *(int*) AGF_TEXTURES) / 0x70;
		}
		else {
			idx = -1;
		}
		for (k = 0; k < obj->anzahl_polys; k++) {
			if (list[k] == 0 && obj->polys[k].material == i) {
				obj->polys[k].idx_024 = idx;
				list[k] = 1;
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
		obj->teile[i].wert[4] = hdr.teil[i].wert[4];
		obj->teile[i].wert[5] = hdr.teil[i].wert[5];
	}
	d3_FinalizeStockObjectMesh(obj, 1);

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
	return (BGF_OBJ*) res;
}
#pragma optimize("", on)
