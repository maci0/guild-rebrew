/* The handlers read both arguments through views of their own. */
typedef int (*GM_PRIVILEGE_FN)();

int gm_HandleCourtshipCommand(int, int*);
int gm_HandleRankBelow3Privilege(char*, int*);
int he_HandleMedicusRequest(void*, void*);
int he_HandleBeweiseSichtenRequest(void*, void*);
int he_HandleErpressungRequest(void*, void*);
int gm_CheckPrivRank3Building(unsigned char*, int*);
int gm_HandleChooseProfessionCommand(void*, void*);
int gm_HandleIntimidationPrivilege(void*, void*);
int gm_HandleDuelChallengeCommand(void*, void*);
int gm_HandleResidence3Privilege(unsigned char*, int*);
int gm_HandleSkill3Rank4Privilege(void*, void*);
int gm_CheckPrivRank4Credit(void*, void*);
int gm_HandleRank5DomizilPrivilege(unsigned char*, int*);
int gm_HandleSkill3Rank5Privilege(unsigned char*, int*);
int he_HandleDivorceRequest(unsigned char*, int*);
int gm_HandleLoanCapRank6Privilege(void*, void*);
int gm_CheckPrivRank6Courtship(void*, void*);
int gm_HandleOfficeIncomePrivilege(unsigned char*, int*);
int gm_HandleAbsetzenPrivilege(char*, int*);
int gm_HandlePrimaryLawPrivilege(char*, int*);
int gm_HandleSecondaryLawPrivilege(char*, int*);
int gm_HandleOffice0x0bPrivilege(char*, int*);
int gm_HandleTrialImmunityPrivilege(char*, int*);
int gm_HandlePrivilegeSlot23(char*, int*);
int gm_HandlePrivilege24(char*, int*);
int gm_HandlePrivilege25(char*, int*);
int gm_HandleImperialRankPrivilege(unsigned char*, int*);
int gm_HandleOfficeAppealPrivilege(unsigned char*, int*);
int gm_HandleBecircenPrivilege(char*, int*);
int gm_HandleGegenspionagePrivilege(char*, int*);
int gm_HandleKerkermeisterPrivilege(unsigned char*, int*);
int gm_HandleKerkermeisterSecondaryPrivilege(char*, int*);
int gm_HandlePrivilegeSlot32(char*, int*);
int gm_HandleUnterschlagungPrivilege(char*, int*);
int gm_HandleBaumeisterPrivilege(unsigned char*, int*);
int gm_HandleBuergermeisterPrivilege(unsigned char*, int*);
int gm_HandleSeniorGegenspionagePrivilege(char*, int*);
int gm_HandleIncitingHatredPrivilege(unsigned int*, unsigned char*);
int gm_HandleSpionageDurationPrivilege(unsigned char*, int*);
int gm_HandleDrainTargetApPrivilege(char*, int*);
int gm_ObjExpelWorker(char*, int*);
int gm_DispatchBekehrenAction(char*, int*);
int gm_HandleFriedenStiftenPrivilege(char*, int*);
int gm_HandleAbbittePrivilege(char*, int*);
int gm_DispatchCourtTrialAction(char*, int*);
int gm_HandleWunderPrivilege(char*, int*);
int gm_CheckPriv46Rank7(unsigned char*, int*);
int gm_HandleRank8Privilege(unsigned char*, int*);
int gm_HandleRank9Privilege(unsigned char*, int*);
int gm_HandleOfficeSupportPrivilege(char*, int*);
int gm_DispatchVerhoerAction(int, int);
int gm_HandlePrivilege51(char*, int*);
int gm_HandlePrivilege52(void*, void*);
int gm_HandleVerhoerPrivilege(void*, void*);
int gm_HandleHighRolePrivilege(void*, void*);
int gm_HandleVerhoerMode2Privilege(void*, void*);
int gm_HandlePrivilegeSlot56(void*, void*);
int he_HandleExpelWorkersRequest(unsigned char*, int*);

/* ADDRESS: GOLDTL 0x00690478 */
/* ADDRESS: GOLDDETL 0x0063a9f8 */
/* ADDRESS: GOLD 0x00611748 */
/* ADDRESS: GOLDDE 0x00611768 */
GM_PRIVILEGE_FN gm_PrivilegeHandlers[58] = {
	gm_HandleCourtshipCommand,
	gm_HandleRankBelow3Privilege,
	he_HandleMedicusRequest,
	he_HandleBeweiseSichtenRequest,
	he_HandleErpressungRequest,
	gm_CheckPrivRank3Building,
	gm_HandleChooseProfessionCommand,
	gm_HandleIntimidationPrivilege,
	gm_HandleDuelChallengeCommand,
	gm_HandleResidence3Privilege,
	gm_HandleSkill3Rank4Privilege,
	gm_CheckPrivRank4Credit,
	gm_HandleRank5DomizilPrivilege,
	gm_HandleSkill3Rank5Privilege,
	he_HandleDivorceRequest,
	gm_HandleLoanCapRank6Privilege,
	gm_CheckPrivRank6Courtship,
	gm_HandleOfficeIncomePrivilege,
	gm_HandleAbsetzenPrivilege,
	gm_HandlePrimaryLawPrivilege,
	gm_HandleSecondaryLawPrivilege,
	gm_HandleOffice0x0bPrivilege,
	gm_HandleTrialImmunityPrivilege,
	gm_HandlePrivilegeSlot23,
	gm_HandlePrivilege24,
	gm_HandlePrivilege25,
	gm_HandleImperialRankPrivilege,
	gm_HandleOfficeAppealPrivilege,
	gm_HandleBecircenPrivilege,
	gm_HandleGegenspionagePrivilege,
	gm_HandleKerkermeisterPrivilege,
	gm_HandleKerkermeisterSecondaryPrivilege,
	gm_HandlePrivilegeSlot32,
	gm_HandleUnterschlagungPrivilege,
	gm_HandleBaumeisterPrivilege,
	gm_HandleBuergermeisterPrivilege,
	gm_HandleSeniorGegenspionagePrivilege,
	gm_HandleIncitingHatredPrivilege,
	gm_HandleSpionageDurationPrivilege,
	gm_HandleDrainTargetApPrivilege,
	gm_ObjExpelWorker,
	gm_DispatchBekehrenAction,
	gm_HandleFriedenStiftenPrivilege,
	gm_HandleAbbittePrivilege,
	gm_DispatchCourtTrialAction,
	gm_HandleWunderPrivilege,
	gm_CheckPriv46Rank7,
	gm_HandleRank8Privilege,
	gm_HandleRank9Privilege,
	gm_HandleOfficeSupportPrivilege,
	gm_DispatchVerhoerAction,
	gm_HandlePrivilege51,
	gm_HandlePrivilege52,
	gm_HandleVerhoerPrivilege,
	gm_HandleHighRolePrivilege,
	gm_HandleVerhoerMode2Privilege,
	gm_HandlePrivilegeSlot56,
	he_HandleExpelWorkersRequest,
};

/* ADDRESS: GOLDDETL 0x004e6390 */
/* ADDRESS: GOLDDE 0x004f81c0 */
int gm_CheckPrivilege(int index, char* a2, int a3)
{
	if (index >= 0x3a) {
		return 0x40;
	}
	if (a2 == 0) {
		return 0x40;
	}
	if (*(unsigned char*) (a2 + 2) >= 0xa) {
		return 1;
	}
	return gm_PrivilegeHandlers[index](a2, a3);
}
