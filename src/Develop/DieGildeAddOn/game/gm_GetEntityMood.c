/* gm_GetEntityMood -- signed byte read at arg+0x5c. */

/* ADDRESS: GOLDTL 0x0050bfe0 */
/* ADDRESS: GOLDDETL 0x004f6f40 */
/* ADDRESS: GOLDDE 0x00508d70 */
int gm_GetEntityMood(char* entity)
{
	return (signed char) entity[0x5c];
}
