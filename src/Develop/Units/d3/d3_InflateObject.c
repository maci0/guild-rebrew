/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
/* clang-format on */

typedef struct {
	char prefix[0x40];
	unsigned int diffuse;
	unsigned int specular;
	char* point;
	unsigned char flags;
	unsigned char mode;
	char tail[2];
} INFLATED_VERTEX;

typedef struct {
	INFLATED_VERTEX* vertex[3];
	int unknown0c;
	char* source;
	char* material;
	int field18;
	int field1c;
	int field20;
	unsigned char field24;
	unsigned char field25;
	unsigned char flags;
	unsigned char field27;
} INFLATED_FACE;

typedef struct {
	INFLATED_VERTEX* vertices;
	INFLATED_FACE* faces;
	int vertex_count;
	int face_count;
	char* source;
	char** materials;
} INFLATED_BANK;

typedef union {
	unsigned int u32;
	struct {
		unsigned char b;
		unsigned char g;
		unsigned char r;
		unsigned char a;
	} bgra;
} COLOR32;

/* ADDRESS: GOLD 0x0043dbc0 */
void d3_InflateObject(char* object)
{
	INFLATED_BANK* bank;
	INFLATED_FACE* face;
	char* source;
	SCENE_RESOURCE* material;
	int* mapping;
	int group;
	unsigned char fresh_faces;
	int count;
	int i;
	int j;
	int material_index;
	int next_material;
	COLOR32 color;
	int fill;
	int len;

	if (object == 0 || *(void**) (object + 0x1ec) == 0) {
		return;
	}
	object[0x210] |= 4;
	d3_ClearObjectOverlayCoords(object);
	for (group = 0; group <= 3; group++) {
		bank = (INFLATED_BANK*) (*(char**) (object + 0x1ec) + 0xf4 + group * 0x198);
		source = bank->source;
		if (source == 0) {
			continue;
		}
		fresh_faces = 0;
		if (bank->faces == 0 && (count = *(int*) (source + 0x4c)) > 0) {
			bank->face_count = count;
			bank->faces = m_alloc(count * 0x28, "d3:InflateObject(allpolys)");
			fresh_faces = 1;
		}
		if (bank->vertices == 0 && (count = *(int*) (source + 0x44)) > 0) {
			bank->vertex_count = count;
			bank->vertices = m_alloc((count + 8) * 0x50, "d3:InflateObject(allpoints)");
		}
		else if (!fresh_faces) {
			continue;
		}
		color.u32 = 0xffffffffU;
		if (*(int*) (source + 0x44) > 0) {
			for (i = 0; i < bank->vertex_count + 8; i++) {
				bank->vertices[i].point = *(char**) (source + 0x40) + i * 0x18;
				bank->vertices[i].diffuse = color.u32;
				bank->vertices[i].specular = color.u32;
			}
		}
		mapping = m_alloc(d3_TextureBankCount * 4, "d3:!InflateObject(mat)");
		fill = -1;
		len = d3_TextureBankCount * 4;
#ifdef NOASM
        {
        	char* fill_dst_ = (char*) (mapping);
        	int fill_len_ = (int) (len);

        	while (fill_len_-- > 0) {
        		*fill_dst_++ = (char) (fill);
        	}
        }
#else
        /* Block fill: zero (or, for the value variant, fill with the low byte
         * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
         * dwords, then the tail. Inputs: edi destination, ebx byte count.
         * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
         * it sees used. Asm because the original likely used an inline asm
         * fill macro, and no MSVC 6 memset spelling emits this sequence
         * (docs/handwritten-asm.md). */
        /* clang-format off */
        __asm {
            mov edi, mapping      ; edi = destination
            mov eax, fill         ; eax = fill value
            mov ebx, len          ; ebx = byte count
            mov ah, al            ; replicate the fill byte into ah
            shl eax, 0x10         ; move the two fill bytes to the high word
            mov ecx, eax          ; copy them
            shr ecx, 0x10         ; back down to the low word
            add eax, ecx          ; eax = fill byte in all four bytes
            lea ecx, [edi+edi*2]  ; ecx = 3 * destination
            and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
            sub ebx, ecx          ; bytes left after the head
            jle short FillMapTail ; too short for the aligned path: do it all bytewise
            rep stosb             ; fill one byte at a time
            mov ecx, ebx          ; ecx = bytes after the head
            and ebx, 3            ; ebx = tail bytes
            shr ecx, 2            ; ecx = whole dwords
            rep stosd             ; fill four bytes at a time
        FillMapTail:
            add ecx, ebx          ; ecx = remaining bytes
            rep stosb             ; fill one byte at a time
        }
        /* clang-format on */
#endif
		next_material = 0;
		face = bank->faces;
		for (i = 0; i < bank->face_count; i++, face++) {
			face->field20 = 0;
			face->flags &= 0xfe;
			face->field1c = 0;
			face->field18 = 0;
			face->source = *(char**) (source + 0x48) + i * 0x38;
			for (j = 0; j < 3; j++) {
				face->vertex[j] = bank->vertices + *(int*) (face->source + 0x18 + j * 4);
				face->vertex[j]->flags |= 0x80;
			}
			face->field24 = 0;
			if (*(int*) (face->source + 0x24) >= 0) {
				material_index = mapping[*(int*) (face->source + 0x24)];
				if (material_index < 0) {
					material_index = (SCENE_RESOURCE*) bank->materials[next_material++] - d3_TextureBank;
					mapping[*(int*) (face->source + 0x24)] = material_index;
				}
				face->material = (char*) (d3_TextureBank + material_index);
				material = (SCENE_RESOURCE*) face->material;
				if (material->alpha < 0xff || (material->color_flags & 3)) {
					color.bgra.a = material->alpha;
					if (material->color_flags & 1) {
						color.bgra.b = material->alpha;
						color.bgra.g = material->alpha;
						color.bgra.r = material->alpha;
					}
					else {
						color.bgra.b = 0xff;
						color.bgra.g = 0xff;
						color.bgra.r = 0xff;
					}
					for (j = 0; j < 3; j++) {
						face->vertex[j]->diffuse = color.u32;
						face->vertex[j]->specular = color.u32;
					}
				}
				face->flags = (face->flags & 0xf7) | ((material->flags & 1) << 3);
				for (j = 0; j < 3; j++) {
					face->vertex[j]->mode = material->flags & 1;
				}
			}
			else {
				face->material = 0;
			}
		}
		m_FreeTracked(mapping);
	}
}
