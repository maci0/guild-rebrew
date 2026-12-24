/* clang-format off */
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_d3d.h"
#include "Develop/Units/d3/d3_object.h"
extern char d3d_UsedCard[824];
extern unsigned char g_633450;
/* clang-format on */

typedef union ResourceStyle {
	unsigned int value;
	struct {
		unsigned char alpha;
		unsigned char unused;
		unsigned char b0 : 1;
		unsigned char flag : 1;
		unsigned char rest : 6;
		unsigned char high;
	} bits;
} ResourceStyle;

float g_5f9430 = -1.0f;
float g_5f9434 = -1.0f;
float g_5f9438 = -1.0f;
float g_5f943c = -1.0f;
float g_5f9440 = -1.0f;
float g_5f9444 = -1.0f;
/* ADDRESS: GOLD 0x00448200 */
/* ADDRESS: GOLDDE 0x00448200 */
SCENE_RESOURCE* d3_CreateSceneResource(const char* name, unsigned char flag)
{
	ResourceStyle style;
	SCENE_RESOURCE* resource;

	style.value = 0;
	style.bits.alpha = 0x7f;
	style.bits.flag = flag;
	if (d3d_Device != 0 && (*(unsigned char*) ((char*) d3d_UsedCard + 0x30c) & 1)) {
		resource = d3_LoadOrReuseTexture(name, style.value, 0, 0);
		if (resource != 0) {
			d3_LoadTextureSurface(resource, 0);
		}
		return resource;
	}
	return 0;
}

/* clang-format off */
#include <math.h>
#include <string.h>
/* clang-format on */
typedef int(__stdcall* D3_QUAD_TEXTURE_METHOD)(void*, int, void*);
typedef int(__stdcall* D3_QUAD_DRAW_METHOD)(void*, int, unsigned int, void*, int, unsigned int);
typedef struct D3_TEXTURE_QUAD_VERTEX {
	float x, y, z, rhw;
	unsigned int diffuse, specular;
	float u, v;
} D3_TEXTURE_QUAD_VERTEX;

/* Inferred: draw a rotated texture quad and restore the caller's viewport. */
/* ADDRESS: GOLD 0x00448270 */
/* ADDRESS: GOLDDE 0x00448270 */
char d3_DrawRotatedTextureQuad(
	void* textureArg,
	int centerX,
	int centerY,
	int angleArg,
	float width,
	float height,
	float alpha
)
{
	SCENE_RESOURCE* texture = (SCENE_RESOURCE*) textureArg;
	D3_TEXTURE_QUAD_VERTEX vertices[4];
	float corners[4][4];
	float sine, cosine;
	unsigned int color;
	unsigned char opacity;
	float oldWidth, oldHeight, oldX, oldY, textureSize;
	int i;
	int zero;
	int vertexBytes;
	D3_TEXTURE_QUAD_VERTEX* vertexPointer;

	opacity = (int) (alpha * 255.0);
	if (!texture || texture->level <= 0 || !d3d_Device || !g_633450 || d3_SceneRenderLock > 0) {
		return 0;
	}

	++d3_SceneRenderLock;
	oldWidth = g_5f9430;
	oldHeight = g_5f9434;
	oldX = g_5f9438;
	oldY = g_5f943c;

	d3d_SetViewportProjection((float) d3_ScreenWidth, (float) d3_ScreenHeight, 0, 0, g_5f9440, g_5f9444);
	d3d_BeginScene(0, 0, 0);

	vertexBytes = sizeof vertices;
	vertexPointer = vertices;
	{
#ifdef NOASM
		{
			char* fill_dst_ = (char*) vertexPointer;
			int fill_len_ = (int) vertexBytes;

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
		 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
		 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, vertexPointer ; edi = destination
			mov ebx, vertexBytes ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
	}
	zero = 0;

	d3d_LastResult = ((D3_QUAD_TEXTURE_METHOD) (*(void***) d3d_Device)[38])(d3d_Device, zero, texture->com64);
	if (d3d_LastResult != zero) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_interface.c",
			0x3cd,
			"d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t->surftext)"
		);
	}

	((void (*)(unsigned char, unsigned char, unsigned char))
		 d3d_SetBlendAndAlphaState)(texture->alpha < 0xff, texture->color_flags & 1, (texture->color_flags >> 1) & 1);

	width *= 0.5f;
	height *= 0.5f;
	textureSize = (float) texture->shifted;

	corners[0][0] = textureSize * width;
	corners[0][1] = textureSize * height;
	corners[0][2] = 1;
	corners[0][3] = 1;
	corners[1][0] = -(textureSize * width);
	corners[1][1] = textureSize * height;
	corners[1][2] = 0;
	corners[1][3] = 1;
	corners[2][0] = -(textureSize * width);
	corners[2][1] = -(textureSize * height);
	corners[2][2] = 0;
	corners[2][3] = 0;
	corners[3][0] = textureSize * width;
	corners[3][1] = -(textureSize * height);
	corners[3][2] = 1;
	corners[3][3] = 0;

	color = ((unsigned int) opacity << 24) | 0xffffff;
	sine = sin((*(float*) &angleArg));
	cosine = cos((*(float*) &angleArg));

	for (i = 0; i < 4; ++i) {
		vertices[i].x = cosine * corners[i][0] - sine * corners[i][1] + centerX;
		vertices[i].y = sine * corners[i][0] + cosine * corners[i][1] + centerY;
		*(int*) &vertices[i].z = zero;
		vertices[i].rhw = 1;
		vertices[i].diffuse = color;
		vertices[i].u = corners[i][2];
		vertices[i].v = corners[i][3];
	}

	d3d_LastResult = ((D3_QUAD_DRAW_METHOD) (*(void***) d3d_Device)[28])(d3d_Device, 6, 0x1c4, vertices, 4, 1);
	if (d3d_LastResult != zero) {
		d3d_LogResultError(
			"D:\\develop\\Units\\d3\\d3_interface.c",
			0x3f0,
			"d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLEFAN, D3D_VERTEX_STRUCT, (void*) &TurboBuffer, "
			"4, D3DDP_WAIT)"
		);
	}

	d3d_EndScene();
	d3d_SetViewportProjection(oldWidth, oldHeight, oldX, oldY, g_5f9440, g_5f9444);
	--d3_SceneRenderLock;
	return 1;
}
