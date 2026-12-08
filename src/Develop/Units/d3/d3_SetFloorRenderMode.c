void d3_ReleaseFloorGeometryBuffers(int);
void d3_InitFloorGeometryBuffers(int);
void d3_RebuildFloorLightMask(int);

/* ADDRESS: GOLD 0x00446dc0 */
void d3_SetFloorRenderMode(int obj, unsigned char tag, unsigned char flag)
{
	unsigned char cur;

	cur = *(unsigned char *)(obj + 0x1c71);
	if ((cur & 0xf) != tag) {
		d3_ReleaseFloorGeometryBuffers(obj);
		cur = *(unsigned char *)(obj + 0x1c71);
		*(unsigned char *)(obj + 0x1c71) = ((cur & ~0xf) | (tag & 0xf));
		d3_InitFloorGeometryBuffers(obj);
		if (flag)
			d3_RebuildFloorLightMask(obj);
	}
}
