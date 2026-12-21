/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <string.h>
/* clang-format on */

extern void* vfs_RootDir;

void* vfs_Tfopen(char*, char*, void*);
void d3_LoadFlInfoChunks(void*, void*);
void CloseVfsStream(void*);
void* m_alloc(int, char*);
void m_FreeTracked(void*);
void d3_ComputeBoundsAndBox(char*);
int vfs_ReadData(char*, int, int, char*);
unsigned int vfs_fwrite(void*, int, int, char*);
int vfs_fseek(char*, int, int);
int vfs_ftell(char*);
void vfs_WriteByte(void*, unsigned char);
void vfs_WriteCString(void*, void*);
void vfs_WriteInt32(void*, int);
void vfs_WriteVec3(void*, void*);
void vfs_WriteInt(void*, int);

/* SIZE 0x18 */
typedef struct FL_POI {
	float pos[3];
	float unbekannt[3];
} FL_POI;

/* SIZE 0x38 */
typedef struct FL_POL {
	float ecke[3][2];
	int idx[3];
	int material_tmp;
	int material;
	float normal[3];
} FL_POL;

/* SIZE 0x58 */
typedef struct FL_BONE {
	char name[0x40];
	float a[3];
	float b[3];
} FL_BONE;

/* SIZE 0xe0 - material entry. The three name blocks and the packed flag
 * bytes at 0xc0 keep offset names; their original meanings are unidentified. */
typedef struct FL_MAT {
	char str00[0x40];
	char str40[0x40];
	char str80[0x40];
	unsigned char b_c0;
	unsigned char b_c1;
	unsigned char b_c2;
	unsigned char b_c3;
	unsigned char b_c4;
	unsigned char b_c5;
	unsigned char b_c6;
	unsigned char b_c7;
	unsigned char b_c8;
	unsigned char b_c9;
	char pad_ca[2];
	float f_cc;
	float f_d0;
	float f_d4;
	float f_d8;
	float winkel;
} FL_MAT;

/* SIZE 0x198 - chunk description decoded by d3_LoadFlInfoChunks (GOLDTL 0x0044e190) */
typedef struct FL_INFO {
	char pad00[1];
	char f01;
	char pad02[0xa];
	int anzahl_mat;
	FL_MAT* mat;
	char pad14[8];
	int anzahl_pol;
	FL_POL* pol;
	char pad24[8];
	int anzahl_poi;
	FL_POI* poi;
	int anzahl_bone;
	FL_BONE bone[4];
} FL_INFO;

/* SIZE 0x2a4 - chunk object: 0x40-byte header followed by the model arrays */
typedef struct FL_OBJ {
	char kopf[0x40];
	FL_POI* poi;
	int anzahl_poi;
	FL_POL* pol;
	int anzahl_pol;
	char pad50[0x184];
	float radius;
	char pad1d8[0xc];
	int anzahl_mat;
	int f1e8;
	char pad1ec[0xb8];
} FL_OBJ;

/* Attested by its allocator tags ("d3_io_fl:AddFLChunk"), which also name the
 * chunk sections: obj, poi, pol, TempMat[ReOrder], RemoveDoubleMaterials.
 * Reads a fast chunk, merges duplicate points when asked, rotates the point
 * and face-corner data through the material transforms, then writes the
 * chunk back through the 0x4012xx bit-stream helpers. */
#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0044fc70 */
/* ADDRESS: GOLDDETL 0x00445890 */
/* ADDRESS: GOLDDE 0x00451250 */
void d3_AddFLChunk(char* name, char flag)
{
	FL_INFO info;
	char pfad[0x110];
	FL_OBJ* obj;
	void* stream;
	unsigned char* marker;
	FL_MAT* tmpmat;
	FL_MAT* mat;
	FL_POL* pol;
	int i;
	int j;
	int k;
	int n;
	int material;
	int dstoff;
	int len;
	int newcount;
	char* buf;
	float sina;
	float cosa;
	float sinb;
	float cosb;
	float vx;
	float vy;
	float vz;
	float x1;
	float z1;
	float tmp[3];
	void* block_dst;
	void* block_src;
	int block_count;

	strcpy(pfad, name);
	block_dst = &info;
	block_count = sizeof(info);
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
        jle short L_tail_info ; too short for the aligned path: do it all bytewise
        rep stosb             ; fill one byte at a time
        mov ecx, ebx          ; ecx = bytes after the head
        and ebx, 3            ; ebx = tail bytes
        shr ecx, 2            ; ecx = whole dwords
        rep stosd             ; fill four bytes at a time
    L_tail_info:
        add ecx, ebx          ; ecx = remaining bytes
        rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	stream = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (stream == 0) {
		return;
	}
	d3_LoadFlInfoChunks(stream, &info);
	if (info.anzahl_pol <= 0 || info.anzahl_poi <= 0) {
		CloseVfsStream(stream);
		return;
	}
	obj = m_alloc(0x2a4, "d3_io_fl:AddFLChunk(obj)");
	if (info.f01 == 0 && flag != 0) {
		for (i = 0; i < info.anzahl_poi; i++) {
			for (j = 0; j < info.anzahl_poi; j++) {
				if (i == j) {
					continue;
				}
				if (!CompareVector3WithinTolerance(info.poi[i].pos, info.poi[j].pos, 0.001f)) {
					continue;
				}
				for (k = 0; k < info.anzahl_pol; k++) {
					for (n = 0; n < 3; n++) {
						material = info.pol[k].idx[n];
						if (material == j) {
							material = i;
						}
						else if (material > j) {
							material--;
						}
						info.pol[k].idx[n] = material;
					}
				}
				info.anzahl_poi--;
				memmove(&info.poi[j], &info.poi[j + 1], (info.anzahl_poi - j) * sizeof(FL_POI));
				j--;
			}
		}
	}
	obj->anzahl_poi = info.anzahl_poi;
	obj->poi = m_alloc((info.anzahl_poi * 3 + 0x18) * 8, "d3_io_fs:AddFLChunk(poi)");
	sina = sin(-1.5707963705062866);
	cosa = cos(-1.5707963705062866);
	sinb = sin(3.1415927410125732);
	cosb = cos(3.1415927410125732);
	for (i = 0; i < obj->anzahl_poi; i++) {
		vx = info.poi[i].pos[0];
		vy = cosa * info.poi[i].pos[1] - sina * info.poi[i].pos[2];
		vz = sina * info.poi[i].pos[1] + cosa * info.poi[i].pos[2];
		x1 = vx * cosb + vz * sinb;
		z1 = vz * cosb - vx * sinb;
		obj->poi[i].pos[0] = x1 * -1.0 * cosb + z1 * sinb;
		obj->poi[i].pos[1] = vy;
		obj->poi[i].pos[2] = z1 * cosb - x1 * sinb;
	}
	if (info.anzahl_mat > 0) {
		marker = m_alloc(info.anzahl_mat, "d3_io_fs:RemoveDoubleMaterials");
		for (j = 1; j < info.anzahl_mat; j++) {
			if (marker[j - 1] != 0) {
				continue;
			}
			marker[j - 1] = 1;
			for (i = j; i < info.anzahl_mat; i++) {
				if (memcmp(&info.mat[j - 1], &info.mat[i], sizeof(FL_MAT)) != 0) {
					continue;
				}
				for (n = 0; n < info.anzahl_pol; n++) {
					if (info.pol[n].material == i) {
						info.pol[n].material = j - 1;
					}
				}
				marker[i] = 1;
			}
		}
		block_dst = marker;
		block_count = info.anzahl_mat;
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
        mov edi, block_dst      ; edi = destination
        mov ebx, block_count    ; ebx = byte count
        xor eax, eax            ; fill value 0
        lea ecx, [edi+edi*2]    ; ecx = 3 * destination
        and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx            ; bytes left after the head
        jle short L_tail_marker ; too short for the aligned path: do it all bytewise
        rep stosb               ; fill one byte at a time
        mov ecx, ebx            ; ecx = bytes after the head
        and ebx, 3              ; ebx = tail bytes
        shr ecx, 2              ; ecx = whole dwords
        rep stosd               ; fill four bytes at a time
    L_tail_marker:
        add ecx, ebx            ; ecx = remaining bytes
        rep stosb               ; fill one byte at a time
	}
	/* clang-format on */
#endif
		for (i = 0; i < info.anzahl_pol; i++) {
			material = info.pol[i].material;
			if (material >= 0) {
				marker[material] = 1;
			}
		}
		i = 0;
		while (i < info.anzahl_mat) {
			if (marker[i] != 0) {
				i++;
				continue;
			}
			for (n = 0; n < info.anzahl_pol; n++) {
				if (info.pol[n].material > i) {
					info.pol[n].material--;
				}
			}
			info.anzahl_mat--;
			memmove(&info.mat[i], &info.mat[i + 1], (info.anzahl_mat - i) * sizeof(FL_MAT));
			memmove(&marker[i], &marker[i + 1], info.anzahl_mat - i);
		}
		m_FreeTracked(marker);
	}
	obj->anzahl_pol = info.anzahl_pol;
	obj->pol = m_alloc(info.anzahl_pol * 0x38, "d3_io_fs:AddFLChunk(pol)");
	block_dst = obj->pol;
	block_src = info.pol;
	block_count = info.anzahl_pol * sizeof(FL_POL);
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
	marker = m_alloc(info.anzahl_mat, "d3_io_fs:Materials(bool)");
	tmpmat = m_alloc(info.anzahl_mat * 0xe0, "d3_io_fs:TempMat[ReOrder]");
	block_dst = tmpmat;
	block_src = info.mat;
	block_count = info.anzahl_mat * sizeof(FL_MAT);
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
	dstoff = 0;
	newcount = 0;
	for (i = 0; i < obj->anzahl_pol; i++) {
		material = info.pol[i].material;
		if (material < 0) {
			continue;
		}
		if (marker[material] != 0) {
			continue;
		}
		marker[material] = 1;
		for (n = 0; n < obj->anzahl_pol; n++) {
			if (info.pol[n].material == material) {
				obj->pol[n].material = newcount;
			}
		}
		block_dst = (char*) info.mat + dstoff;
		block_src = &tmpmat[material];
		block_count = sizeof(FL_MAT);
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
		dstoff += sizeof(FL_MAT);
		newcount++;
	}
	m_FreeTracked(tmpmat);
	m_FreeTracked(marker);
	for (i = 0; i < obj->anzahl_pol; i++) {
		material = obj->pol[i].material;
		if (material < 0) {
			continue;
		}
		mat = &info.mat[material];
		for (n = 0; n < 3; n++) {
			pol = &obj->pol[i];
			x1 = pol->ecke[n][0] * mat->f_cc + 0.5f - mat->f_cc * 0.5f;
			z1 = pol->ecke[n][1] * mat->f_d0 + 0.5f - mat->f_d0 * 0.5f;
			pol->ecke[n][0] = (float) cos(mat->winkel) * x1 - (float) sin(mat->winkel) * z1 + mat->f_d4;
			pol->ecke[n][1] =
				(float) cos(mat->winkel + 3.1415927f) * z1 + (float) sin(mat->winkel + 3.1415927f) * x1 + mat->f_d8;
		}
	}
	obj->anzahl_mat = info.anzahl_mat;
	obj->f1e8 = 0;
	d3_ComputeBoundsAndBox((char*) obj);
	d3_CalculateMeshNormals((char*) obj);
	len = vfs_ftell(stream);
	vfs_fseek(stream, 0, 0);
	buf = m_alloc(len, "d3_io_fl:NotMyChunkBufferStart");
	vfs_ReadData(buf, len, 1, stream);
	CloseVfsStream(stream);
	stream = vfs_Tfopen(pfad, "wb", vfs_RootDir);
	vfs_fwrite(buf, len, 1, stream);
	m_FreeTracked(buf);
	vfs_WriteByte(stream, 0x2d);
	vfs_WriteInt(stream, d3_CalcMeshBinarySize((char*) obj, (char*) &info));
	vfs_WriteInt(stream, 0xfab50005);
	vfs_WriteInt(stream, obj->anzahl_mat);
	vfs_WriteInt(stream, obj->anzahl_poi);
	vfs_WriteInt(stream, obj->anzahl_pol);
	for (i = 0; i < obj->anzahl_poi + 8; i++) {
		vfs_WriteVec3(stream, obj->poi[i].pos);
		vfs_WriteVec3(stream, obj->poi[i].unbekannt);
	}
	vfs_WriteInt32(stream, *(int*) &obj->radius);
	for (i = 0; i < obj->anzahl_pol; i++) {
		pol = &obj->pol[i];
		vfs_WriteInt(stream, pol->idx[0]);
		vfs_WriteInt(stream, pol->idx[1]);
		vfs_WriteInt(stream, pol->idx[2]);
		tmp[0] = pol->ecke[0][0];
		tmp[1] = pol->ecke[1][0];
		tmp[2] = pol->ecke[2][0];
		vfs_WriteVec3(stream, tmp);
		tmp[0] = pol->ecke[0][1];
		tmp[1] = pol->ecke[1][1];
		tmp[2] = pol->ecke[2][1];
		vfs_WriteVec3(stream, tmp);
		vfs_WriteVec3(stream, pol->normal);
		if (obj->anzahl_mat > 0xfe) {
			vfs_WriteInt(stream, pol->material);
		}
		else {
			if (pol->material == -1) {
				vfs_WriteByte(stream, 0xff);
			}
			else {
				vfs_WriteByte(stream, pol->material);
			}
		}
	}
	for (i = 0; i < obj->anzahl_mat; i++) {
		mat = &info.mat[i];
		vfs_WriteCString(stream, mat->str00);
		vfs_WriteCString(stream, mat->str80);
		vfs_WriteCString(stream, mat->str40);
		vfs_WriteByte(stream, mat->b_c0);
		vfs_WriteByte(stream, mat->b_c1);
		vfs_WriteByte(stream, (((((mat->b_c3 << 4) | mat->b_c6) << 1) | mat->b_c5) << 1 | mat->b_c2));
		vfs_WriteByte(stream, ((mat->b_c7 & 0xfe) | mat->b_c4));
		vfs_WriteByte(stream, mat->b_c8);
		vfs_WriteByte(stream, mat->b_c9);
	}
	vfs_WriteInt(stream, info.anzahl_bone);
	for (i = 0; i < info.anzahl_bone; i++) {
		vfs_WriteCString(stream, info.bone[i].name);
		vfs_WriteVec3(stream, info.bone[i].a);
		vfs_WriteVec3(stream, info.bone[i].b);
	}
	vfs_WriteByte(stream, 0x2f);
	vfs_ftell(stream);
	CloseVfsStream(stream);
	if (info.anzahl_mat > 0 && info.mat != 0) {
		m_FreeTracked(info.mat);
		info.mat = 0;
	}
	if (obj->anzahl_pol > 0 && obj->pol != 0) {
		m_FreeTracked(obj->pol);
		obj->pol = 0;
	}
	if (info.anzahl_pol > 0 && info.pol != 0) {
		m_FreeTracked(info.pol);
		info.pol = 0;
	}
	if (obj->anzahl_poi > 0 && obj->poi != 0) {
		m_FreeTracked(obj->poi);
		obj->poi = 0;
	}
	if (info.anzahl_poi > 0 && info.poi != 0) {
		m_FreeTracked(info.poi);
		info.poi = 0;
	}
	m_FreeTracked(obj);
}
#pragma optimize("", on)
