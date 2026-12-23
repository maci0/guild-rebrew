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
long vfs_TellStream(char*);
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

/* SIZE 0x2a4 (GOLD: 0x20c) - chunk object: 0x40-byte header followed by the
 * model arrays. In GOLD the material count sits 4 bytes earlier. */
typedef struct FL_OBJ {
	char kopf[0x40];
	FL_POI* poi;
	int anzahl_poi;
	FL_POL* pol;
	int anzahl_pol;
	char pad50[0x184];
	float radius;
#ifdef REBREW_GOLD
	char pad1d8[0x8];
	int anzahl_mat;
	int f1e8;
	char pad1e8[0x24];
#else
	char pad1d8[0xc];
	int anzahl_mat;
	int f1e8;
	char pad1ec[0xb8];
#endif
} FL_OBJ;

/* SIZE 0x10 */
typedef struct FL_VEC {
	float x;
	float y;
	float z;
	float w;
} FL_VEC;

/* Attested by its allocator tags ("d3_io_fl:AddFLChunk"), which also name the
 * chunk sections: obj, poi, pol, TempMat[ReOrder], RemoveDoubleMaterials.
 * Reads a fast chunk, merges duplicate points when asked, rotates the point
 * and face-corner data through the material transforms, then writes the
 * chunk back through the 0x4012xx bit-stream helpers. */
#pragma optimize("y", off)
/* ADDRESS: GOLD 0x00451240 */
/* ADDRESS: GOLDTL 0x0044fc70 */
/* ADDRESS: GOLDDETL 0x00445890 */
/* ADDRESS: GOLDDE 0x00451250 */
void d3_AddFLChunk(char* name, char flag)
{
	FL_INFO info;
	char pfad[0x100];
	FL_OBJ* obj;
	void* stream;
	char* marker;
	FL_MAT* tmpmat;
	int i;
	int j;
	int k;
	int n;
	int material;
	int len;
	char* buf;
	float cosa;
	float sina;
	float cosb;
	float sinb;
	float x1;
	float z1;

	strcpy(pfad, name);
	{
		int block_count = sizeof(info);
		void* block_dst = &info;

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
	}
	stream = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (stream == 0) {
		return;
	}
	d3_LoadFlInfoChunks(stream, &info);
	if (info.anzahl_pol > 0 && info.anzahl_poi > 0) {
		obj = m_alloc(sizeof(FL_OBJ), "d3_io_fl:AddFLChunk(obj)");
		if (info.f01 == 0 && flag != 0) {
			for (i = 0; i < info.anzahl_poi; i++) {
				for (j = 0; j < info.anzahl_poi;) {
					if (i != j && CompareVector3WithinTolerance(info.poi[i].pos, info.poi[j].pos, 0.001f)) {
						for (k = 0; k < info.anzahl_pol; k++) {
							for (n = 0; n < 3; n++) {
								if (info.pol[k].idx[n] == j) {
									info.pol[k].idx[n] = i;
								}
								else if (info.pol[k].idx[n] > j) {
									info.pol[k].idx[n]--;
								}
							}
						}
						info.anzahl_poi--;
						memmove(&info.poi[j], &info.poi[j + 1], (info.anzahl_poi - j) * sizeof(FL_POI));
					}
					else {
						j++;
					}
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
			float v[4];
			FL_VEC rot;

			v[0] = info.poi[i].pos[0];
			v[1] = cosa * info.poi[i].pos[1] - sina * info.poi[i].pos[2];
			v[2] = cosa * info.poi[i].pos[2] + sina * info.poi[i].pos[1];
			rot.x = v[0] * cosb + v[2] * sinb;
			rot.y = v[1];
			rot.z = v[2] * cosb - v[0] * sinb;
			rot.x = rot.x * -1.0;
			obj->poi[i].pos[0] = (float) (rot.x * cosb) + rot.z * sinb;
			obj->poi[i].pos[1] = rot.y;
			obj->poi[i].pos[2] = rot.z * cosb - rot.x * sinb;
		}
		if (info.anzahl_mat > 0) {
			marker = m_alloc(info.anzahl_mat, "d3_io_fs:RemoveDoubleMaterials");
			for (j = 0; j < info.anzahl_mat; j++) {
				if (marker[j] == 0) {
					marker[j] = 1;
					for (i = j + 1; i < info.anzahl_mat; i++) {
						if (memcmp(&info.mat[j], &info.mat[i], sizeof(FL_MAT)) == 0) {
							for (n = 0; n < info.anzahl_pol; n++) {
								if (info.pol[n].material == i) {
									info.pol[n].material = j;
								}
							}
							marker[i] = 1;
						}
					}
				}
			}
#define block_dst marker
#define block_count info.anzahl_mat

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
#undef block_dst
#undef block_count
			k = info.anzahl_mat;
			for (i = 0; i < info.anzahl_pol; i++) {
				if (info.pol[i].material >= 0) {
					marker[info.pol[i].material] = 1;
				}
			}
			for (i = 0; i < k;) {
				if (marker[i] == 0) {
					for (n = 0; n < info.anzahl_pol; n++) {
						if (info.pol[n].material > i) {
							info.pol[n].material--;
						}
					}
					k--;
					memmove(&info.mat[i], &info.mat[i + 1], (k - i) * sizeof(FL_MAT));
					memmove(&marker[i], &marker[i + 1], k - i);
				}
				else {
					i++;
				}
			}
			info.anzahl_mat = k;
			m_FreeTracked(marker);
		}
		obj->anzahl_pol = info.anzahl_pol;
		obj->pol = m_alloc(info.anzahl_pol * 0x38, "d3_io_fs:AddFLChunk(pol)");
		{
			int block_count = obj->anzahl_pol * sizeof(FL_POL);
			void* block_dst = obj->pol;
#define block_src info.pol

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
		marker = m_alloc(info.anzahl_mat, "d3_io_fs:Materials(bool)");
		tmpmat = m_alloc(info.anzahl_mat * 0xe0, "d3_io_fs:TempMat[ReOrder]");
		{
			int block_count = info.anzahl_mat * sizeof(FL_MAT);
#define block_src info.mat
#define block_dst tmpmat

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
		j = 0;
		for (i = 0; i < obj->anzahl_pol; i++) {
			k = info.pol[i].material;
			if (k <= -1 || marker[k] != 0) {
				continue;
			}
			marker[k] = 1;
			for (n = 0; n < obj->anzahl_pol; n++) {
				if (info.pol[n].material == k) {
					obj->pol[n].material = j;
				}
			}
			{
				int block_count = sizeof(FL_MAT);
				void* block_src = &tmpmat[k];
				void* block_dst = &info.mat[j];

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
			j++;
		}
		m_FreeTracked(tmpmat);
		m_FreeTracked(marker);
		for (i = 0; i < obj->anzahl_pol; i++) {
			material = obj->pol[i].material;
			if (material < 0) {
				continue;
			}
			for (n = 0; n < 3; n++) {
				float c;
				float s;
				float w;
				float c2;
				float s2;
				float u;
				float v;

				u = obj->pol[i].ecke[n][0];
				x1 = u * info.mat[material].f_cc + 0.5f - info.mat[material].f_cc * 0.5f;
				v = obj->pol[i].ecke[n][1];
				z1 = v * info.mat[material].f_d0 + 0.5f - info.mat[material].f_d0 * 0.5f;
				c = cos(info.mat[material].winkel);
				s = sin(info.mat[material].winkel);
				obj->pol[i].ecke[n][0] = c * x1 - s * z1 + info.mat[material].f_d4;
				w = info.mat[material].winkel + 3.1415927f;
				c2 = cos(w);
				s2 = sin(w);
				obj->pol[i].ecke[n][1] = c2 * z1 + s2 * x1 + info.mat[material].f_d8;
			}
		}
		obj->anzahl_mat = info.anzahl_mat;
		obj->f1e8 = 0;
		d3_ComputeBoundsAndBox((char*) obj);
		d3_CalculateMeshNormals((char*) obj);
		len = 1;
	}
	else {
		CloseVfsStream(stream);
		len = 0;
	}
	if (len == 0) {
		return;
	}
	len = vfs_TellStream(stream);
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
	if (obj->anzahl_poi > 0) {
		for (i = 0; i < obj->anzahl_poi + 8; i++) {
			vfs_WriteVec3(stream, obj->poi[i].pos);
			vfs_WriteVec3(stream, obj->poi[i].unbekannt);
		}
	}
	vfs_WriteInt32(stream, *(int*) &obj->radius);
	for (i = 0; i < obj->anzahl_pol; i++) {
		FL_VEC tmp;

		vfs_WriteInt(stream, obj->pol[i].idx[0]);
		vfs_WriteInt(stream, obj->pol[i].idx[1]);
		vfs_WriteInt(stream, obj->pol[i].idx[2]);
		tmp.x = obj->pol[i].ecke[0][0];
		tmp.y = obj->pol[i].ecke[1][0];
		tmp.z = obj->pol[i].ecke[2][0];
		vfs_WriteVec3(stream, &tmp);
		tmp.x = obj->pol[i].ecke[0][1];
		tmp.y = obj->pol[i].ecke[1][1];
		tmp.z = obj->pol[i].ecke[2][1];
		vfs_WriteVec3(stream, &tmp);
		vfs_WriteVec3(stream, obj->pol[i].normal);
		if (obj->anzahl_mat > 0xfe) {
			vfs_WriteInt(stream, obj->pol[i].material);
		}
		else {
			if (obj->pol[i].material == -1) {
				vfs_WriteByte(stream, 0xff);
			}
			else {
				vfs_WriteByte(stream, obj->pol[i].material);
			}
		}
	}
	for (i = 0; i < obj->anzahl_mat; i++) {
		vfs_WriteCString(stream, info.mat[i].str00);
		vfs_WriteCString(stream, info.mat[i].str80);
		vfs_WriteCString(stream, info.mat[i].str40);
		vfs_WriteByte(stream, info.mat[i].b_c0);
		vfs_WriteByte(stream, info.mat[i].b_c1);
		vfs_WriteByte(
			stream,
			(((((info.mat[i].b_c3 << 4) | info.mat[i].b_c6) << 1) | info.mat[i].b_c5) << 1 | info.mat[i].b_c2)
		);
		vfs_WriteByte(stream, ((info.mat[i].b_c7 & 0xfe) | info.mat[i].b_c4));
		vfs_WriteByte(stream, info.mat[i].b_c8);
		vfs_WriteByte(stream, info.mat[i].b_c9);
	}
	vfs_WriteInt(stream, info.anzahl_bone);
	for (i = 0; i < info.anzahl_bone; i++) {
		vfs_WriteCString(stream, info.bone[i].name);
		vfs_WriteVec3(stream, info.bone[i].a);
		vfs_WriteVec3(stream, info.bone[i].b);
	}
	vfs_WriteByte(stream, 0x2f);
	vfs_TellStream(stream);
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
