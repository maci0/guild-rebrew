extern const char str_space[];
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
/* SIZE 0x30 */

char* strtok(char* s, const char* delim);
int atoi(char* s);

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
