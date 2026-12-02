
// cm_ChkOfficeCandidateGold — amt_ValidateOfficeCandidate(arg+0x10) == 0.

int __cdecl amt_ValidateOfficeCandidate(void*);

int __cdecl cm_ChkOfficeCandidateGold(void* a)
{
	return amt_ValidateOfficeCandidate((char*) a + 0x10) == 0;
}
