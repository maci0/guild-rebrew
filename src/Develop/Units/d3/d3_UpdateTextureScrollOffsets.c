extern int d3_TextureScrollLastTick;
extern const float d3_TextureScrollSpeeds[15];
extern float g_1040544[15];
extern float g_10404c4[15];
extern float g_1040584[15];
extern float g_1040504[15];

/* ADDRESS: GOLDTL 0x0045ccf0 */
/* ADDRESS: GOLDDETL 0x00451ca0 */
/* ADDRESS: GOLDDE 0x00460cb0 */
void d3_UpdateTextureScrollOffsets(unsigned int now)
{
	float dt;
	float d;
	int i;

	if (now - (*(unsigned int*) &d3_TextureScrollLastTick) == 0) {
		return;
	}
	dt = (now - (*(unsigned int*) &d3_TextureScrollLastTick));
	(*(unsigned int*) &d3_TextureScrollLastTick) = now;
	for (i = 0; i < 15; i++) {
		d = dt * d3_TextureScrollSpeeds[i];
		g_1040544[i] += d;
		if (g_1040544[i] > 1.0f) {
			g_1040544[i] -= 1.0f;
		}
		g_10404c4[i] += d;
		if (g_10404c4[i] > 1.0f) {
			g_10404c4[i] -= 1.0f;
		}
	}
	for (i = 0; i < 15; i++) {
		d = dt * d3_TextureScrollSpeeds[i];
		g_1040584[i] -= d;
		if (g_1040584[i] < 0.0f) {
			g_1040584[i] += 1.0f;
		}
		g_1040504[i] -= d;
		if (g_1040504[i] < 0.0f) {
			g_1040504[i] += 1.0f;
		}
	}
}
