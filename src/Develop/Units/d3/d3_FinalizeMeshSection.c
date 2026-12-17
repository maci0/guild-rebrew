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
/* SIZE 0x30 */

/* ADDRESS: GOLDDETL 0x004432e0 */
void d3_FinalizeMeshSection(int unused, D3_MESH_BUILD_CTX* ctx)
{
	ctx->accumulatedSectionValueA += ctx->pendingSectionValueA;
	ctx->pendingSectionValueA = 0;
	ctx->accumulatedSectionValueB += ctx->pendingSectionValueB;
	ctx->pendingSectionValueB = 0;
}
