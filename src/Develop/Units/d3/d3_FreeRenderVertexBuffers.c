int d3_ReleaseRenderVertexBuffers(void);

/* ADDRESS: GOLDDETL 0x00416940 */
int d3_FreeRenderVertexBuffers(void)
{
	return d3_ReleaseRenderVertexBuffers();
}
