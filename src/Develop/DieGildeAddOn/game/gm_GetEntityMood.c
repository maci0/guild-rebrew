
// gm_GetEntityMood — signed byte read at arg+0x5c.

/* ADDRESS: GOLDTL 0x0050bfe0 */
/* ADDRESS: GOLDDE 0x004f6f40 */
int __cdecl gm_GetEntityMood(char* entity)
{
	return (signed char) entity[0x5c];
}

