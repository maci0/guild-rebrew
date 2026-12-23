extern char d3_SceneRenderListTailSentinel[];
typedef int(__stdcall* D3_VB_RELEASE_FN)(void*);

extern unsigned long d3_LastReleaseRefCount;
#define VERTEX_BUFFER ((int) d3_SceneRenderListTailSentinel + 0x31c)

/* ADDRESS: GOLDDETL 0x00447bf0 */
void d3_ReleaseVertexBufferPtr(void)
{
	void* p;

	p = *(void**) VERTEX_BUFFER;
	*(int*) &d3_LastReleaseRefCount = ((D3_VB_RELEASE_FN) ((int*) *(int*) p)[2])(p);
	*(int*) VERTEX_BUFFER = 0;
}
