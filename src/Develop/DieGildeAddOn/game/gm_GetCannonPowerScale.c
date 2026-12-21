int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);

/* ADDRESS: GOLDDETL 0x004dd500 */
/* ADDRESS: GOLDDE 0x004ef330 */
float gm_GetCannonPowerScale(char* p)
{
	float v;

	v = 1.0f;
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x259)) {
		v = 1.05f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x25b)) {
		v = v + 0.05f;
	}
	if (gm_QueryEntities(*(int*) (p + 0x5d), 2, 6, 0, 0x261)) {
		return v + 0.05f;
	}
	return v;
}
