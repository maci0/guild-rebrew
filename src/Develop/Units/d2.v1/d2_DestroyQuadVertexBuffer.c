int __cdecl d2_ReleaseQuadVertexBuffer(void);


/* ADDRESS: GOLDTL 0x0047c4b0 */
/* ADDRESS: GOLDDE 0x0046b4a0 */
int __cdecl d2_DestroyQuadVertexBuffer(void)
{
	return d2_ReleaseQuadVertexBuffer();
}
