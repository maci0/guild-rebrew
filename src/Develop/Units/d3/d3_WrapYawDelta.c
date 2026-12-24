/* d3_WrapYawDelta -- add the fixed offset unless the helper's value is at or below the base. */

float d3_SignedPlanarAngle(int, int);

extern const char d3_TwoPi[];
/* ADDRESS: GOLD 0x00453b30 */
/* ADDRESS: GOLDTL 0x004514d0 */
/* ADDRESS: GOLDDETL 0x004470b0 */
/* ADDRESS: GOLDDE 0x00453b40 */
float d3_WrapYawDelta(int left, int right)
{
	float value;

	value = d3_SignedPlanarAngle(left, right);
	if (value < -3.1415927f) {
		value = value + *(float*) d3_TwoPi;
	}
	return value;
}
