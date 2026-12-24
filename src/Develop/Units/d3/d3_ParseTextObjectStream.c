/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
/* clang-format on */

/* One keyword of the text scene format: its handler, or its nested table and
 * the number of entries. Every table starts with *INIT* and *DONE*. */
typedef struct {
	const char* name;
	void* handler;
	int count;
} D3_TEXT_TOKEN;

void* d3_ParseMatDone(void* stream, void* context);
void d3_ParseMatBaseMap(void* stream, void* context);
void d3_ParseMatBumpMap(void* stream, void* context);
void d3_ParseMatEnvMap(void* stream, void* context);
void d3_ParseMatBlendMode(void* stream, void* context);
void d3_ParseMatAlphaValue(void* stream, void* context);
void d3_ParseMatColorKeying(void* stream, void* context);
void d3_ParseMatNoMipMap(void* stream, void* context);
void d3_ParseMatScrollX(void* stream, void* context);
void d3_ParseMatScrollY(void* stream, void* context);
void d3_ParseMatUTile(void* stream, void* context);
void d3_ParseMatVTile(void* stream, void* context);
void d3_ParseMatUOffset(void* stream, void* context);
void d3_ParseMatVOffset(void* stream, void* context);
void d3_ParseMatUvwRotate(void* stream, void* context);
void d3_io_a_AllocateMaterialBuffer(void* stream, void* context);
void d3_InitMeshFaces(void);
void d3_ParseMeshFaceIndex(void* stream, void* context);
void d3_ParseMeshCoords(void* stream, void* context);
void d3_ParseMeshFaceNormal(void);
void d3_ParseMeshMaterialRef(void* stream, void* context);
void d3_FinalizeMeshSection(void* stream, void* context);
void d3_ParseMeshTimeIndex(void* stream, void* context);
void d3_InitAGIPointBuffer(void* stream, void* context);
void d3_InitAGIPolyBuffer(void* stream, void* context);
void d3_ParseMeshVertices(void* stream, void* context);
void d3_ParseObjectName(void);
void d3_ParseHasShadow(void);
void d3_ParseSpaceType(void* stream, void* context);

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

void d3_ParseTextObjectStream(void* stream, int ctx)
{
	d3_ParseTextBlock(stream, d3_TextSceneTokens, 5, ctx);
}
