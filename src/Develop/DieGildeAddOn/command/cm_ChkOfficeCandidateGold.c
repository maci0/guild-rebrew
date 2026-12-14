/* cm_ChkOfficeCandidateGold -- amt_ValidateOfficeCandidate(arg+0x10) == 0. */

/* Canonical signature: game_data.h declares amt_ValidateOfficeCandidate(int*). */
int amt_ValidateOfficeCandidate(int*);

/* ADDRESS: GOLD 0x004c6780 */
int cm_ChkOfficeCandidateGold(void* a)
{
	return amt_ValidateOfficeCandidate((int*) ((char*) a + 0x10)) == 0;
}
