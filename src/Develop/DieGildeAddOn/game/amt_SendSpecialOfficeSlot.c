void cm_RequestSysMessage(char, char*);

/* ADDRESS: GOLDDETL 0x0049b810 */
/* ADDRESS: GOLDDE 0x004ad3b0 */
void amt_SendSpecialOfficeSlot(int slot)
{
	char buf[0x7c];

	*(int*) buf = slot;
	cm_RequestSysMessage(0x14, buf);
}
