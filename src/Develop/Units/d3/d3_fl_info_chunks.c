/* SIZE 0xc */
typedef struct {
	int token;
	void* target; /* handler, or a table when count is not 0 */
	int count;
} D3_CHUNK_ENTRY;

void d3_ReadMatBaseMap(void*, char*);
void d3_ReadMatBumpMap(void*, int*);
void d3_ReadMatEnvMap(void*, void*);
void d3_ReadMatAlphaType(void*, void*);
int d3_ReadMatAlphaValue(void*, void*);
void d3_ReadMatProperties(void*, void*);
void d3_ReadMatFlags(void*, void*);
void d3_ReadMatScrollMode(void*, void*);
int d3_ReadMatScrollY(void*, void*);
int d3_ReadMatUTile(int, int*);
int d3_ReadMatVTile(void*, void*);
int d3_ReadMatUOffset(int, char*);
int d3_ReadMatVOffset(int, int*);
int d3_ReadMatUvwRotate(int, int*);
void d3_ReadNumMaterials(void*, char*);
void d3_ReadFaceIndices(void*, char*);
void d3_ReadFaceTexCoords(void*, char*);
void d3_SkipVector3(void*);
void d3_ReadFaceMaterialId(void*, void*);
void d3_ReadBinPointBufferHeader(void*, void*);
void d3_AllocBgiPolyBuffer(void*, char*);
void d3_ReadMeshVertices(void*, char*);
void vfs_SkipCString(void*);
void d3_SkipBinObjectInt(void*, void*);
void d3_ReadFlInfoFlags(void*, char*);
int vfs_SkipDword(void*);
void d3_ReadBinBones(void*, char*);
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
void* d3_ParseMatDone(void*, void*);
#endif
#if !defined(REBREW_GOLD)
void d3_SkipMatDword(void*);
void d3_ReadMeshTimeIndex(void*, char*);
#endif
#if defined(REBREW_GOLD)
void vfs_SkipInt(void*);
void d3_ReadBgiHeaderValue(void*, char*);
void d3_AccumulateMeshCounts(int, int*);
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_AdvanceMatSlot(void*, void*);
void d3_FinalizeBinMeshSection(int, void*);
void d3_SkipBinVersionChunk(void*);
#endif
#if defined(REBREW_GOLDDETL)
void d3_FinalizeMeshSection(int, void*);
#endif

/* Chunks of a binary object file, innermost table first. The entry for 0x28 runs at the end of a chunk. */
/* ADDRESS: GOLDTL 0x0067b668 */
/* ADDRESS: GOLDDETL 0x00625f20 */
/* ADDRESS: GOLD 0x005fc6f8 */
/* ADDRESS: GOLDDE 0x005fc6f8 */
D3_CHUNK_ENTRY d3_MaterialChunkTable[16] = {
#if defined(REBREW_GOLD)
	{0x06, (void*) vfs_SkipInt, 0},
#else
	{0x06, (void*) d3_SkipMatDword, 0},
#endif
	{0x07, (void*) d3_ReadMatBaseMap, 0},
	{0x09, (void*) d3_ReadMatBumpMap, 0},
	{0x08, (void*) d3_ReadMatEnvMap, 0},
	{0x0a, (void*) d3_ReadMatAlphaType, 0},
	{0x26, (void*) d3_ReadMatAlphaValue, 0},
	{0x0b, (void*) d3_ReadMatProperties, 0},
	{0x0c, (void*) d3_ReadMatFlags, 0},
	{0x0d, (void*) d3_ReadMatScrollMode, 0},
	{0x0e, (void*) d3_ReadMatScrollY, 0},
	{0x0f, (void*) d3_ReadMatUTile, 0},
	{0x10, (void*) d3_ReadMatVTile, 0},
	{0x11, (void*) d3_ReadMatUOffset, 0},
	{0x12, (void*) d3_ReadMatVOffset, 0},
	{0x13, (void*) d3_ReadMatUvwRotate, 0},
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	{0x28, (void*) d3_ParseMatDone, 0},
#else
	{0x28, (void*) d3_AdvanceMatSlot, 0},
#endif
};

/* ADDRESS: GOLDTL 0x0067b728 */
/* ADDRESS: GOLDDETL 0x00625fe0 */
/* ADDRESS: GOLD 0x005fc7b8 */
/* ADDRESS: GOLDDE 0x005fc7b8 */
D3_CHUNK_ENTRY d3_MaterialListChunkTable[3] = {
	{0x04, (void*) d3_ReadNumMaterials, 0},
	{0x05, d3_MaterialChunkTable, 16},
	{0x28, 0, 0},
};

/* ADDRESS: GOLDTL 0x0067b74c */
/* ADDRESS: GOLDDETL 0x00626004 */
/* ADDRESS: GOLD 0x005fc7dc */
/* ADDRESS: GOLDDE 0x005fc7dc */
D3_CHUNK_ENTRY d3_FaceChunkTable[5] = {
	{0x1d, (void*) d3_ReadFaceIndices, 0},
	{0x1e, (void*) d3_ReadFaceTexCoords, 0},
	{0x1f, (void*) d3_SkipVector3, 0},
	{0x20, (void*) d3_ReadFaceMaterialId, 0},
	{0x28, 0, 0},
};

/* ADDRESS: GOLDTL 0x0067b788 */
/* ADDRESS: GOLDDETL 0x00626040 */
/* ADDRESS: GOLD 0x005fc818 */
/* ADDRESS: GOLDDE 0x005fc818 */
D3_CHUNK_ENTRY d3_MeshChunkTable[6] = {
#if defined(REBREW_GOLD)
	{0x18, (void*) d3_ReadBgiHeaderValue, 0},
#else
	{0x18, (void*) d3_ReadMeshTimeIndex, 0},
#endif
	{0x19, (void*) d3_ReadBinPointBufferHeader, 0},
	{0x1a, (void*) d3_AllocBgiPolyBuffer, 0},
	{0x1b, (void*) d3_ReadMeshVertices, 0},
	{0x1c, d3_FaceChunkTable, 5},
#if defined(REBREW_GOLD)
	{0x28, (void*) d3_AccumulateMeshCounts, 0},
#elif defined(REBREW_GOLDDETL)
	{0x28, (void*) d3_FinalizeMeshSection, 0},
#else
	{0x28, (void*) d3_FinalizeBinMeshSection, 0},
#endif
};

/* ADDRESS: GOLDTL 0x0067b7d0 */
/* ADDRESS: GOLDDETL 0x00626088 */
/* ADDRESS: GOLD 0x005fc860 */
/* ADDRESS: GOLDDE 0x005fc860 */
D3_CHUNK_ENTRY d3_ObjectChunkTable[4] = {
	{0x15, (void*) vfs_SkipCString, 0},
	{0x16, (void*) d3_SkipBinObjectInt, 0},
	{0x17, d3_MeshChunkTable, 6},
	{0x28, 0, 0},
};

/* ADDRESS: GOLDTL 0x0067b800 */
/* ADDRESS: GOLDDETL 0x006260b8 */
/* ADDRESS: GOLD 0x005fc890 */
/* ADDRESS: GOLDDE 0x005fc890 */
D3_CHUNK_ENTRY d3_FlInfoChunkTable[7] = {
	{0x02, (void*) d3_ReadFlInfoFlags, 0},
#if defined(REBREW_GOLD)
	{0x01, (void*) vfs_SkipInt, 0},
#elif defined(REBREW_GOLDDETL)
	{0x01, (void*) d3_SkipMatDword, 0},
#else
	{0x01, (void*) d3_SkipBinVersionChunk, 0},
#endif
	{0x00, (void*) vfs_SkipDword, 0},
	{0x03, d3_MaterialListChunkTable, 3},
	{0x14, d3_ObjectChunkTable, 4},
	{0x37, (void*) d3_ReadBinBones, 0},
	{0x28, 0, 0},
};
