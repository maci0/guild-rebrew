extern float d3_ReflectionPlaneNormalX;
extern float d3_ReflectionPlaneNormalZ;
extern float d3_ReflectionPlaneNormalY;
extern float d3_ReflectionPlaneOffset;
extern float d3_ReflectionDistanceScale;
extern float flt_1;
extern float d3_ProjectionDist;
extern float d3_ViewportCenterX;
extern float d3_ProjectionScaleY;
extern float d3_ViewportCenterY;
/* ADDRESS: GOLD 0x00454eb0 */
/* ADDRESS: GOLDDE 0x00454ec0 */
void d3_ProjectPointsToScreen(float* points, int count)
{
	float reflectionDistance;
	float inverseDepth;

	if (count <= 0) {
		return;
	}

	do {
		reflectionDistance = (d3_ReflectionPlaneNormalY * points[1] + d3_ReflectionPlaneNormalZ * points[2] +
							  d3_ReflectionPlaneNormalX * points[0] - d3_ReflectionPlaneOffset) *
							 d3_ReflectionDistanceScale;
		points[0] = d3_ReflectionPlaneNormalX * reflectionDistance + points[0];
		points[1] = d3_ReflectionPlaneNormalY * reflectionDistance + points[1];
		points[2] = d3_ReflectionPlaneNormalZ * reflectionDistance + points[2];
		points[7] = reflectionDistance;
		inverseDepth = flt_1 / points[2];
		points[4] = d3_ProjectionDist * points[0] * inverseDepth + d3_ViewportCenterX;
		points[5] = d3_ProjectionScaleY * points[1] * inverseDepth + d3_ViewportCenterY;
		points += 20;
		count--;
	} while (count != 0);
}
