void he_StartHandlungSearch(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00562800 */
/* ADDRESS: GOLDDE 0x005741d0 */
void he_HasActiveAction0xa0(char* entity)
{
	he_StartHandlungSearch(2, 0, 0xa0, 3, *(int*) (entity + 1));
}
