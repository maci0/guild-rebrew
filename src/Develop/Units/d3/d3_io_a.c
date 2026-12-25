/* clang-format off */

#if !defined(REBREW_GOLD)
#define d3_ParseTextBlock d3_ParseTextBlock_in_header
#endif
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdlib.h>
#include "Develop/Units/vfs/vfs.h"
#include <string.h>

#if !defined(REBREW_GOLD)
#include "Develop/Units/d3/client_scene_loader.h"
#endif

#if !defined(REBREW_GOLD)
#undef d3_ParseTextBlock
#endif
/* clang-format on */

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
typedef struct Ent {
	char* name;
	int a;
	int b;
} Ent;

typedef void (*Handler)(void*, int);

/* SIZE 0xc */
typedef struct {
	const char* name;
	int fn;
	int sub;
} Entry;

#endif
typedef struct {
	char pad00[0x80];
	char name[0x40];
	char pad0c0[0xe0 - 0xc0];
} D3_AGI_MATERIAL;

/* SIZE 0xe0 */
typedef struct {
	int pad00[2];
	int n;
	int pad0c;
	D3_AGI_MATERIAL* recs;
} D3_MAT_PARSER_CTX;

typedef struct {
	char pad00[0x18];
	int a;
	int b;
	int c;
	char pad24[0x38 - 0x24];
} D3_MESH_FACE_REC;

/* SIZE 0x38 */
typedef struct {
	char pad00[0x18];
	int n;
	int pad1c;
	D3_MESH_FACE_REC* recs;
	char pad24[0x2c - 0x24];
	int base;
} D3_MESH_FACE_CTX;

typedef struct {
	float x;
	float y;
} PAIR;

typedef struct D3_MATERIAL_REFERENCE_RECORD {
	char pad0[0x24];
	int a;
	int materialReferenceIndex;
	char pad2c[0xc];
} D3_MATERIAL_REFERENCE_RECORD;

#if !defined(REBREW_GOLD)
/* Each zero store follows its own add; writing both adds first lets msvc6 */
/* drop the esi temporary the reference keeps. */
typedef struct D3_MESH_BUILD_CTX {
	int pad0[5];
	int pendingSectionValueA;
	int pad18;
	int accumulatedSectionValueA;
	int pad20;
	int pendingSectionValueB;
	int pad28;
	int accumulatedSectionValueB;
} D3_MESH_BUILD_CTX;

#endif
typedef int (*D3_EVENT_HANDLER_FN)(char*, int, char*);

/* SIZE 0x18 */
typedef struct Vert {
	float x;
	float y;
	float z;
	float rest[3];
} Vert;

#if !defined(REBREW_GOLD)
/* One keyword of the text scene format: its handler, or its nested table and
 * the number of entries. Every table starts with *INIT* and *DONE*. */
typedef struct {
	const char* name;
	void* handler;
	int count;
} D3_TEXT_TOKEN;

#endif

char* d3_ResolveTexturePath(int tex);

#if !defined(REBREW_GOLD)
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
void d3_SetNodePosition(char*, float*);
extern char str_d3_io_a_AGIPointBuffer[];

#if !defined(REBREW_GOLD)
void* d3_ParseMatDone(void* stream, void* context);
void d3_InitMeshFaces(void);
void d3_ParseMeshFaceNormal(void);
void d3_ParseObjectName(void);
void d3_ParseHasShadow(void);
#endif
void* d3_ParseMatDone(void* parserContext, void* materialRecord);
void d3_ParseMatBaseMap(int unused, int* o);
void d3_ParseMatBumpMap(int unused, int* o);
void d3_ParseMatEnvMap(void* stream, D3_MAT_PARSER_CTX* ctx);
void d3_ParseMatBlendMode(int unused, int* material_context);
void d3_ParseMatAlphaValue(int unused, char* p);
void d3_ParseMatColorKeying(int unused, char* ctx);
void d3_ParseMatNoMipMap(int unused, char* ctx);

#if !defined(REBREW_GOLD)
void d3_ParseMatScrollX(int unused, char* ctx);
void d3_ParseMatScrollY(int unused, char* ctx);
#endif
void d3_ParseMatUTile(int unused, char* ctx);
void d3_ParseMatVTile(int unused, int ctx);
void d3_ParseMatUOffset(int unused, int ctx);
void d3_ParseMatVOffset(int unused, int ctx);
void d3_ParseMatUvwRotate(int unused, int ctx);
void d3_io_a_AllocateMaterialBuffer(int unused, char* s);
void d3_ParseMeshFaceIndex(void* stream, D3_MESH_FACE_CTX* ctx);
void d3_ParseMeshCoords(int unused, char* obj);
void d3_ParseMeshMaterialRef(int unused, char* ctx);

#if !defined(REBREW_GOLD)
void d3_FinalizeMeshSection(int unused, D3_MESH_BUILD_CTX* ctx);
#endif
void d3_ParseMeshTimeIndex(int unused, char* out);
void d3_InitAGIPointBuffer(int unused, char* s);
void d3_InitAGIPolyBuffer(int unused, char* s);
void d3_ParseMeshVertices(void* r, char* o);
void d3_ParseSpaceType(int unused, char* out);

#if !defined(REBREW_GOLD)
D3_TEXT_TOKEN d3_TextMaterialTokens[16] = {
	{"*INIT*", 0, 0},
	{"*DONE*", (void*) d3_ParseMatDone, 0},
	{"BASE_MAP", (void*) d3_ParseMatBaseMap, 0},
	{"BUMP_MAP", (void*) d3_ParseMatBumpMap, 0},
	{"ENVIRONMENT_MAP", (void*) d3_ParseMatEnvMap, 0},
	{"ALPHA_TYPE", (void*) d3_ParseMatBlendMode, 0},
	{"ALPHA_VALUE", (void*) d3_ParseMatAlphaValue, 0},
	{"COLORKEYING", (void*) d3_ParseMatColorKeying, 0},
	{"NO_MIPMAP", (void*) d3_ParseMatNoMipMap, 0},
	{"SCROLL_X", (void*) d3_ParseMatScrollX, 0},
	{"SCROLL_Y", (void*) d3_ParseMatScrollY, 0},
	{"U_TILE", (void*) d3_ParseMatUTile, 0},
	{"V_TILE", (void*) d3_ParseMatVTile, 0},
	{"U_OFFSET", (void*) d3_ParseMatUOffset, 0},
	{"V_OFFSET", (void*) d3_ParseMatVOffset, 0},
	{"UVW_ROTATE", (void*) d3_ParseMatUvwRotate, 0},
};
D3_TEXT_TOKEN d3_TextMaterialListTokens[4] = {
	{"*INIT*", 0, 0},
	{"*DONE*", 0, 0},
	{"NUM_MATERIALS", (void*) d3_io_a_AllocateMaterialBuffer, 0},
	{"MATERIAL", (void*) d3_TextMaterialTokens, 16},
};
D3_TEXT_TOKEN d3_TextFaceTokens[6] = {
	{"*INIT*", (void*) d3_InitMeshFaces, 0},
	{"*DONE*", 0, 0},
	{"INDEX", (void*) d3_ParseMeshFaceIndex, 0},
	{"UUUVVVWWW", (void*) d3_ParseMeshCoords, 0},
	{"NORMAL", (void*) d3_ParseMeshFaceNormal, 0},
	{"MATERIAL_REF", (void*) d3_ParseMeshMaterialRef, 0},
};
D3_TEXT_TOKEN d3_TextMeshTokens[7] = {
	{"*INIT*", 0, 0},
	{"*DONE*", (void*) d3_FinalizeMeshSection, 0},
	{"TIME_INDEX", (void*) d3_ParseMeshTimeIndex, 0},
	{"NUM_VERTICES", (void*) d3_InitAGIPointBuffer, 0},
	{"NUM_FACES", (void*) d3_InitAGIPolyBuffer, 0},
	{"VERTICES", (void*) d3_ParseMeshVertices, 0},
	{"FACES", (void*) d3_TextFaceTokens, 6},
};
D3_TEXT_TOKEN d3_TextObjectTokens[5] = {
	{"*INIT*", 0, 0},
	{"*DONE*", 0, 0},
	{"NAME", (void*) d3_ParseObjectName, 0},
	{"HAS_SHADOW", (void*) d3_ParseHasShadow, 0},
	{"MESH", (void*) d3_TextMeshTokens, 7},
};
D3_TEXT_TOKEN d3_TextSceneTokens[5] = {
	{"*INIT*", 0, 0},
	{"*DONE*", 0, 0},
	{"SPACE", (void*) d3_ParseSpaceType, 0},
	{"MATERIALS", (void*) d3_TextMaterialListTokens, 4},
	{"OBJECT", (void*) d3_TextObjectTokens, 5},
};
#endif
const char str_space[] = " ";
const char str_dquote[] = "\"";

/* d3_IsPowerOfTwo: popcount32(value) == 1. */
/* ADDRESS: GOLDTL 0x0044cba0 */
/* ADDRESS: GOLDDETL 0x00442b90 */
/* ADDRESS: GOLDDE 0x0044e570 */
unsigned char d3_IsPowerOfTwo(int value)
{
	int i;
	int n;
	n = 0;
	for (i = 0; i < 0x20; i++) {
		n += value & 1;
		value >>= 1;
	}
	return n == 1;
}

/* ADDRESS: GOLDDETL 0x00442bc0 */
/* ADDRESS: GOLDDE 0x0044e5a0 */
int d3_ValidateTextureDimensions(int tex, char verbose)
{
	char* name;
	int h;
	int w;
	int ok;
	char msg[256];

	name = d3_ResolveTexturePath(tex);
	if (name != 0) {
		ok = ((unsigned char (*)(char*, int*, int*, int)) vfs_ReadBmpInfo)(name, &w, &h, 0);
	}
	if (name == 0 || ok == 0) {
		if (verbose) {
			h = -1;
			w = -1;
			strcpy(msg, name);
			strcat(msg, " is an unknown Bitmap-Type!");
			return 0;
		}
	}
	if (w != h && verbose) {
		strcpy(msg, name);
		strcat(msg, " is not square!");
		return -2;
	}
	if (!d3_IsPowerOfTwo(w) || !d3_IsPowerOfTwo(h)) {
		if (verbose) {
			strcpy(msg, name);
			strcat(msg, " does not have power of 2 dimensions!");
			return 0;
		}
	}
	return 1;
}

#if !defined(REBREW_GOLD)
int d3_LookupParserToken(char* name, Ent* tbl, int n)
{
	int i;

	if (name != 0 && tbl != 0 && n > 2) {
		for (i = 2; i < n; i++) {
			if (name[0] == tbl[i].name[0] && name[1] == tbl[i].name[1] && strcmp(name, tbl[i].name) == 0) {
				return i;
			}
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x0044cdb0 */
void d3_ParseTextBlock(void* stream, Entry* tbl, int count, int user)
{
	char line[0x100];
	char tmp[0x100];
	char* p;
	char* tok;
	int k;
	int depth;

	if (tbl[0].fn != 0) {
		((Handler) tbl[0].fn)(stream, user);
	}
	p = vfs_ReadConfigLine(stream);
	while (p != 0) {
		if (p[0] == '}') {
			if (tbl[1].fn != 0) {
				((Handler) tbl[1].fn)(stream, user);
			}
			return;
		}
		strcpy(line, p);
		strcpy(tmp, p);
		tok = strtok(tmp, str_space);
		k = d3_LookupParserToken(tok, tbl, count);
		if (k != -1) {
			if (tbl[k].fn != 0 && tbl[k].sub == 0) {
				((Handler) tbl[k].fn)(stream, user);
			}
			else if (tbl[k].sub == 0) {
				d3_ParseTextBlock(stream, tbl, count, user);
			}
			else {
				d3_ParseTextBlock(stream, (Entry*) tbl[k].fn, tbl[k].sub, user);
			}
		}
		else if (line[strlen(line) - 1] == '{') {
			depth = 1;
			do {
				p = vfs_ReadConfigLine(stream);
				switch (p[strlen(p) - 1]) {
				case '{':
					depth++;
					break;
				case '}':
					depth--;
					break;
				}
			} while (depth > 0);
		}
		p = vfs_ReadConfigLine(stream);
	}
}

#endif
/* ADDRESS: GOLDTL 0x0044cf20 */
/* ADDRESS: GOLDDETL 0x00442d10 */
/* ADDRESS: GOLDDE 0x0044f000 */
void* d3_ParseMatDone(void* parserContext, void* materialRecord)
{
	(void) parserContext;
	*(int*) ((char*) materialRecord + 8) += 1;
	return materialRecord;
}

/* ADDRESS: GOLDDETL 0x00442d20 */
/* ADDRESS: GOLDDE 0x0044e6f0 */
void d3_ParseMatBaseMap(int unused, int* o)
{
	char* s;
	char* p;
	char* d;
	char c;
	char* q;

	s = strtok(0, str_dquote);
	p = strrchr(s, '.');
	if (p != 0) {
		*p = 0;
	}
	q = s;
	d = (char*) o[4] + o[2] * 0xe0;
	do {
		c = *q++;
		*d++ = c;
	} while (c != 0);
	((void (*)(char*, int)) d3_ValidateTextureDimensions)((char*) o[4] + o[2] * 0xe0, 1);
}

/* ADDRESS: GOLDDETL 0x00442d90 */
/* ADDRESS: GOLDDE 0x0044e760 */
void d3_ParseMatBumpMap(int unused, int* o)
{
	char* s;
	char* p;
	char* d;
	char c;
	char* q;

	s = strtok(0, str_dquote);
	p = strrchr(s, '.');
	if (p != 0) {
		*p = 0;
	}
	q = s;
	d = (char*) o[4] + o[2] * 0xe0 + 0x40;
	do {
		c = *q++;
		*d++ = c;
	} while (c != 0);
	((void (*)(char*, int)) d3_ValidateTextureDimensions)((char*) o[4] + o[2] * 0xe0 + 0x40, 1);
}

/* ADDRESS: GOLD 0x0044e7e0 */
/* ADDRESS: GOLDTL 0x0044d010 */
/* ADDRESS: GOLDDETL 0x00442e00 */
/* ADDRESS: GOLDDE 0x0044e7d0 */
void d3_ParseMatEnvMap(void* stream, D3_MAT_PARSER_CTX* ctx)
{
	char* tok;
	char* dot;

	tok = strtok(0, str_dquote);
	dot = strrchr(tok, '.');
	if (dot != 0) {
		*dot = 0;
	}
	strcpy(ctx->recs[ctx->n].name, tok);
	((void (*)(char*, int)) d3_ValidateTextureDimensions)(ctx->recs[ctx->n].name, 1);
}

/* ADDRESS: GOLDTL 0x0044d080 */
/* ADDRESS: GOLDDETL 0x00442e70 */
/* ADDRESS: GOLDDE 0x0044e840 */
/* ADDRESS: GOLD 0x0044e850 */
void d3_ParseMatBlendMode(int unused, int* material_context)
{
	char* blend_mode;

	blend_mode = strtok(0, str_dquote);
	*((char*) material_context[4] + material_context[2] * 0xe0 + 0xc0) = 0;
	if (strcmp(blend_mode, "MIX") == 0) {
		*((char*) material_context[4] + material_context[2] * 0xe0 + 0xc0) = 1;
		return;
	}
	if (strcmp(blend_mode, "ADD") == 0) {
		*((char*) material_context[4] + material_context[2] * 0xe0 + 0xc0) = 2;
	}
}

/* ADDRESS: GOLDTL 0x0044d110 */
/* ADDRESS: GOLDDETL 0x00442f00 */
/* ADDRESS: GOLDDE 0x0044e8d0 */
/* ADDRESS: GOLD 0x0044e8e0 */
void d3_ParseMatAlphaValue(int unused, char* p)
{
	unsigned char v;

	(void) unused;
	v = atoi(strtok(0, str_space));
	((char*) *(int*) (p + 0x10))[*(int*) (p + 8) * 0xe0 + 0xc1] = v;
}

/* ADDRESS: GOLDDETL 0x00442f40 */
/* ADDRESS: GOLD 0x0044e920 */
/* ADDRESS: GOLDDE 0x0044e910 */
void d3_ParseMatColorKeying(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc2) = v;
}

/* ADDRESS: GOLDDETL 0x00442f80 */
/* ADDRESS: GOLD 0x0044e960 */
/* ADDRESS: GOLDDE 0x0044e950 */
void d3_ParseMatNoMipMap(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc4) = v;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044e9a0 */
/* ADDRESS: GOLDDE 0x0044e990 */
void d3_ParseMeshRecordByte(int unused, int obj)
{
	char v;
	int idx;
	int base;

	(void) unused;
	v = atoi(strtok(0, str_space));
	idx = *(int*) (obj + 8);
	base = *(int*) (obj + 0x10);
	*(unsigned char*) (base + idx * 224 + 0xc8) = v;
}

#endif

#if !defined(REBREW_GOLD)
void d3_ParseMatScrollX(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc8) = v;
}

/* ADDRESS: GOLDDETL 0x00442fc0 */
void d3_ParseMatScrollY(int unused, char* ctx)
{
	char v;

	v = atoi(strtok(0, str_space));
	*(char*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xc8) = v;
}

#endif
/* ADDRESS: GOLDDETL 0x00443000 */
/* ADDRESS: GOLD 0x0044e9e0 */
/* ADDRESS: GOLDDE 0x0044e9d0 */
void d3_ParseMatUTile(int unused, char* ctx)
{
	*(float*) (*(int*) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0 + 0xcc) = (float) atof(strtok(0, str_space));
}

/* ADDRESS: GOLD 0x0044ea20 */
/* ADDRESS: GOLDTL 0x0044d290 */
/* ADDRESS: GOLDDETL 0x00443040 */
/* ADDRESS: GOLDDE 0x0044ea10 */
void d3_ParseMatVTile(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd0) = value;
}

/* ADDRESS: GOLD 0x0044ea60 */
/* ADDRESS: GOLDTL 0x0044d2d0 */
/* ADDRESS: GOLDDETL 0x00443080 */
/* ADDRESS: GOLDDE 0x0044ea50 */
void d3_ParseMatUOffset(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd4) = value;
}

/* ADDRESS: GOLD 0x0044eaa0 */
/* ADDRESS: GOLDTL 0x0044d310 */
/* ADDRESS: GOLDDETL 0x004430c0 */
/* ADDRESS: GOLDDE 0x0044ea90 */
void d3_ParseMatVOffset(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xd8) = value;
}

/* ADDRESS: GOLD 0x0044eae0 */
/* ADDRESS: GOLDTL 0x0044d350 */
/* ADDRESS: GOLDDETL 0x00443100 */
/* ADDRESS: GOLDDE 0x0044ead0 */
void d3_ParseMatUvwRotate(int unused, int ctx)
{
	char* base;
	float value;

	value = (float) atof(strtok(0, str_space));
	base = *(char**) (ctx + 0x10);
	*(float*) (base + *(int*) (ctx + 8) * 0xe0 + 0xdc) = value;
}

char str_d3_io_a_AGIMaterialBuffer[] = "d3_io_a:AGIMaterialBuffer";

/* ADDRESS: GOLD 0x0044eb20 */
/* ADDRESS: GOLDTL 0x0044d390 */
/* ADDRESS: GOLDDETL 0x00443140 */
/* ADDRESS: GOLDDE 0x0044eb10 */
void d3_io_a_AllocateMaterialBuffer(int unused, char* s)
{
	int n;

	n = atoi(strtok(0, str_space));
	*(int*) (s + 0xc) = n;
	*(int*) (s + 8) = 0;
	if (n > 0) {
		*(void**) (s + 0x10) = m_alloc(n * 0xe0, str_d3_io_a_AGIMaterialBuffer);
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044d3e0 */
void d3_InitMeshFaces(void)
{
}

#endif
/* ADDRESS: GOLD 0x0044eb70 */
/* ADDRESS: GOLDTL 0x0044d3f0 */
/* ADDRESS: GOLDDETL 0x00443190 */
/* ADDRESS: GOLDDE 0x0044eb60 */
void d3_ParseMeshFaceIndex(void* stream, D3_MESH_FACE_CTX* ctx)
{
	char* tok;

	tok = strtok(0, str_space);
	ctx->recs[ctx->n].a = atoi(tok) + ctx->base;
	tok = strtok(0, str_space);
	ctx->recs[ctx->n].b = atoi(tok) + ctx->base;
	tok = strtok(0, str_space);
	ctx->recs[ctx->n].c = atoi(tok) + ctx->base;
}

/* ADDRESS: GOLDTL 0x0044d480 */
/* ADDRESS: GOLDDETL 0x00443220 */
/* ADDRESS: GOLDDE 0x0044ebf0 */
/* ADDRESS: GOLD 0x0044ec00 */
void d3_ParseMeshCoords(int unused, char* obj)
{
	int i;

	for (i = 0; i < 3; i++) {
		((PAIR*) (*(char**) (obj + 0x20)))[*(int*) (obj + 0x18) * 7 + i].x = atof(strtok(0, str_space));
	}
	for (i = 0; i < 3; i++) {
		((PAIR*) (*(char**) (obj + 0x20)))[*(int*) (obj + 0x18) * 7 + i].y = atof(strtok(0, str_space));
	}
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044d4f0 */
void d3_ParseMeshFaceNormal(void)
{
}

#endif
/* ADDRESS: GOLD 0x0044ec70 */
/* ADDRESS: GOLDTL 0x0044d500 */
/* ADDRESS: GOLDDETL 0x00443290 */
/* ADDRESS: GOLDDE 0x0044ec60 */
void d3_ParseMeshMaterialRef(int unused, char* ctx)
{
	char* tok;

	tok = strtok(0, str_space);
	(*(D3_MATERIAL_REFERENCE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].a = -1;
	(*(D3_MATERIAL_REFERENCE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].materialReferenceIndex = atoi(tok);
	*(int*) (ctx + 0x18) += 1;
}

#if !defined(REBREW_GOLD)
/* SIZE 0x30 */
/* ADDRESS: GOLDDETL 0x004432e0 */
void d3_FinalizeMeshSection(int unused, D3_MESH_BUILD_CTX* ctx)
{
	ctx->accumulatedSectionValueA += ctx->pendingSectionValueA;
	ctx->pendingSectionValueA = 0;
	ctx->accumulatedSectionValueB += ctx->pendingSectionValueB;
	ctx->pendingSectionValueB = 0;
}

#endif
/* ADDRESS: GOLDDETL 0x00443310 */
/* ADDRESS: GOLDDE 0x0044ece0 */
void d3_ParseMeshTimeIndex(int unused, char* out)
{
	char* p;

	p = strtok(0, str_space);
	*(int*) (out + 4) = atoi(p);
}

/* ADDRESS: GOLD 0x0044ece0 */
/* ADDRESS: GOLDTL 0x0044d5a0 */
/* ADDRESS: GOLDDETL 0x00443330 */
/* ADDRESS: GOLDDE 0x0044ed00 */
void d3_InitAGIPointBuffer(int unused, char* s)
{
	int n;

	n = atoi(strtok(0, str_space));
	*(int*) (s + 0x24) = n;
	if (n > 0 && *(void**) (s + 0x30) == 0) {
		*(int*) (s + 0x28) = 0;
		*(int*) (s + 0x2c) = 0;
		*(void**) (s + 0x30) = m_alloc(0x60000, str_d3_io_a_AGIPointBuffer);
	}
}

char d3_AgiPolyBufferTag[] = "d3_io_a:AGIPolyBuffer";

/* ADDRESS: GOLD 0x0044ed30 */
/* ADDRESS: GOLDTL 0x0044d5f0 */
/* ADDRESS: GOLDDETL 0x00443380 */
/* ADDRESS: GOLDDE 0x0044ed50 */
void d3_InitAGIPolyBuffer(int unused, char* s)
{
	int n;

	n = atoi(strtok(0, str_space));
	*(int*) (s + 0x14) = n;
	if (n > 0 && *(void**) (s + 0x20) == 0) {
		*(int*) (s + 0x18) = 0;
		*(int*) (s + 0x1c) = 0;
		*(void**) (s + 0x20) = m_alloc(0xe0000, d3_AgiPolyBufferTag);
	}
}

/* ADDRESS: GOLDDETL 0x004433d0 */
/* ADDRESS: GOLDDE 0x0044eda0 */
void d3_ParseMeshVertices(void* r, char* o)
{
	int i;
	char* line;

	for (i = 0; i < *(int*) (o + 0x24); i++) {
		line = vfs_ReadConfigLine(r);
		(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].x = atof(strtok(line, str_space));
		(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].y = atof(strtok(0, str_space));
		(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].z = atof(strtok(0, str_space));
		(*(int*) (o + 0x28))++;
	}
	vfs_ReadConfigLine(r);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044d6e0 */
void d3_ParseObjectName(void)
{
}

/* ADDRESS: GOLDTL 0x0044d6f0 */
void d3_ParseHasShadow(void)
{
}

#endif
/* ADDRESS: GOLD 0x0044ee20 */
/* ADDRESS: GOLDTL 0x0044d700 */
/* ADDRESS: GOLDDETL 0x00443470 */
/* ADDRESS: GOLDDE 0x0044ee50 */
void d3_ParseSpaceType(int unused, char* out)
{
	char* t;

	t = strtok(0, str_space);
	*out = 0;
	if (strcmp(t, "LOCAL") == 0) {
		*out = 1;
		return;
	}
	if (strcmp(t, "ANIM") == 0) {
		*out = 2;
	}
}

#if !defined(REBREW_GOLD)
void d3_ParseTextObjectStream(void* stream, int ctx)
{
	d3_ParseTextBlock(stream, d3_TextSceneTokens, 5, ctx);
}

#endif
/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")

/* Layout filler only (0x90), not reconstruction: shifts the next source object to its reference VA. */
#pragma data_seg(".text")
