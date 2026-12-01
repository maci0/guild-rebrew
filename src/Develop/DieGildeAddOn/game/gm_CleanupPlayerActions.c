


void __cdecl he_AssignActionSlot(int, int, int, int);
void __cdecl he_ClearEntityActions(unsigned short*);
void __cdecl he_CancelEntityActions0x23(unsigned short*);
void __cdecl gm_PlayerActionCleanupNoop(unsigned short*);
void __cdecl amt_ClearEntityOffices(unsigned short*);

/* ADDRESS: GOLDDE 0x004f1df0 */
void __cdecl gm_CleanupPlayerActions(unsigned short* e)
{
	if (e != 0 && *e != 0xffff) {
		he_AssignActionSlot(0, 0, *e, 0);
		he_ClearEntityActions(e);
		he_CancelEntityActions0x23(e);
		gm_PlayerActionCleanupNoop(e);
		amt_ClearEntityOffices(e);
	}
}
