int amt_ValidateOfficeRequest(char*);

/* ADDRESS: GOLDTL 0x004c7330 */
/* ADDRESS: GOLD 0x004c67a0 */
/* ADDRESS: GOLDDETL 0x004b4b20 */
int cm_ValidateGeneric(char* p)
{
	return amt_ValidateOfficeRequest(p + 0x10) == 0;
}
