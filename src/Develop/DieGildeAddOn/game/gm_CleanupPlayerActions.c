


void he_AssignActionSlot(int, int, int, int);
void he_ClearEntityActions(unsigned short*);
void he_CancelEntityActions0x23(unsigned short*);
void gm_PlayerActionCleanupNoop(unsigned short*);
void amt_ClearEntityOffices(unsigned short*);

/* ADDRESS: GOLDDE 0x004f1df0 */
void gm_CleanupPlayerActions(unsigned short* e)
{
	if (e != 0 && *e != 0xffff) {
		he_AssignActionSlot(0, 0, *e, 0);
		he_ClearEntityActions(e);
		he_CancelEntityActions0x23(e);
		gm_PlayerActionCleanupNoop(e);
		amt_ClearEntityOffices(e);
	}
}
