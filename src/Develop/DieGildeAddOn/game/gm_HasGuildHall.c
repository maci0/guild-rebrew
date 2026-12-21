/* gm_HasGuildHall -- boolean gm_GetGuildHall(arg). */

int gm_GetGuildHall(int);

/* ADDRESS: GOLDDETL 0x004f2b90 */
/* ADDRESS: GOLDDE 0x005049c0 */
int gm_HasGuildHall(int guild)
{
	return gm_GetGuildHall(guild) != 0;
}
