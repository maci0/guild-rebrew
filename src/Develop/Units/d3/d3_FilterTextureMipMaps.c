

void __stdcall D3DXFilterTexture(void*, int, int, int);

/* ADDRESS: GOLDDE 0x004304d0 */
void d3_FilterTextureMipMaps(void* p)
{
	D3DXFilterTexture(p, 0, -1, -1);
}
