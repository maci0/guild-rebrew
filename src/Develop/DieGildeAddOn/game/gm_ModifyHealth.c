void cm_RequestModifyHealth(int, int);

/* ADDRESS: GOLDTL 0x005100f0 */
/* ADDRESS: GOLDDE 0x004fadc0 */
void gm_ModifyHealth(int id, int amount)
{
	cm_RequestModifyHealth(id, amount);
}
