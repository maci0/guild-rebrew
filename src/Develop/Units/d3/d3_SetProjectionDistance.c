void __cdecl d3_UpdateViewFrustum(void);
void __cdecl d3_InvalidateSceneRenderCache(int a);

extern float d3_ProjectionDist;
extern double dbl_0_0;
/* ADDRESS: GOLDTL 0x00438fc0 */
void __cdecl d3_SetProjectionDistance(float v)
{
	register float t;

	if (!(v > dbl_0_0)) {
		return;
	}
	if (v == d3_ProjectionDist) {
		return;
	}
	t = *(float*) 0x1042a18;
	d3_ProjectionDist = v;
	t *= v;
	*(float*) 0x1042584 = t * *(float*) 0x662a94;
	d3_UpdateViewFrustum();
	d3_InvalidateSceneRenderCache(0);
}
