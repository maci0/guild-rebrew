void ch_SetVisible(int, int);

/* ADDRESS: GOLDDETL 0x004c1e10 */
/* ADDRESS: GOLDDE 0x004d3ac0 */
void ch_HideAttachedCharacter(char* entity)
{
	ch_SetVisible(*(int*) (*(int*) (entity + 0x17c) + 0x184), 0);
}
