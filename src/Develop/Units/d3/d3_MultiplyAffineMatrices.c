/* ADDRESS: GOLD 0x00453ed0 */
/* ADDRESS: GOLDDE 0x00453ee0 */
void d3_MultiplyAffineMatrices(float* a, float* b, float* out)
{
	out[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8];
	out[1] = a[1] * b[5] + b[1] * a[0] + b[9] * a[2];
	out[2] = a[1] * b[6] + b[2] * a[0] + b[10] * a[2];
	out[3] = 0.0f;
	out[4] = a[4] * b[0] + a[6] * b[8] + a[5] * b[4];
	out[5] = b[9] * a[6] + b[5] * a[5] + b[1] * a[4];
	out[6] = b[10] * a[6] + b[6] * a[5] + b[2] * a[4];
	out[7] = 0.0f;
	out[8] = a[8] * b[0] + a[10] * b[8] + a[9] * b[4];
	out[9] = b[9] * a[10] + b[5] * a[9] + b[1] * a[8];
	out[10] = b[10] * a[10] + b[6] * a[9] + b[2] * a[8];
	out[11] = 0.0f;
	out[12] = a[12] * b[0] + a[14] * b[8] + a[13] * b[4] + b[12];
	out[13] = b[9] * a[14] + b[5] * a[13] + b[1] * a[12] + b[13];
	out[14] = b[10] * a[14] + b[6] * a[13] + b[2] * a[12] + b[14];
	out[15] = 1.0f;
}
