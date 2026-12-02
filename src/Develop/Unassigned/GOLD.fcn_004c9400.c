int __cdecl cut_FindCutsceneById(int);
int __cdecl cut_RemoveParticipant(int, int);

/* ADDRESS: GOLD 0x004c9400 */
int __cdecl fcn_004c9400(int *s, unsigned char *flag)
{
	if (cut_FindCutsceneById(s[4]) == 0)
		return 1;
	if (cut_RemoveParticipant(s[4], s[5]) == 0)
		return 1;
	if (flag != 0)
		*flag = 1;
	return 0;
}
