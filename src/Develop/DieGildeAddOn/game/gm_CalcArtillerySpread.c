
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);

/* ADDRESS: GOLDDETL 0x004dd430 */
/* ADDRESS: GOLDDE 0x004ef260 */
void gm_CalcArtillerySpread(char* p, float* o1, float* o2)
{
	float x;
	float y;

	x = 0.02f;
	y = 0.2f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25c)) {
		x = 0.02f - 0.003f;
		y = 0.17f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25f)) {
		x -= 0.003f;
		y -= 0.03f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x260)) {
		x -= 0.004f;
		y -= 0.04f;
	}
	*o1 = x;
	*o2 = y;
}
