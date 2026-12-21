/* gm_PickRandomGedicht: repeat gm_RandomMod(0x33) until its low 16 bits differ from prev_id. */

int gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x0049a5b0 */
/* ADDRESS: GOLDDE 0x004ac150 */
void gm_PickRandomGedicht(unsigned short prev_id)
{
	int r;
	do {
		r = gm_RandomMod(0x33) & 0xffff;
	} while ((unsigned short) r == prev_id);
}
