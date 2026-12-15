typedef struct D3_BIN_MESH_BUILD_CTX {
	int pad0[5];
	int pendingSectionValueA;
	int pad18;
	int accumulatedSectionValueA;
	int pad20;
	int pendingSectionValueB;
	int pad28;
	int accumulatedSectionValueB;
} D3_BIN_MESH_BUILD_CTX;
/* SIZE 0x30 */

void d3_FinalizeBinMeshSection(int unused, D3_BIN_MESH_BUILD_CTX* ctx)
{
	ctx->accumulatedSectionValueA += ctx->pendingSectionValueA;
	ctx->pendingSectionValueA = 0;
	ctx->accumulatedSectionValueB += ctx->pendingSectionValueB;
	ctx->pendingSectionValueB = 0;
}
