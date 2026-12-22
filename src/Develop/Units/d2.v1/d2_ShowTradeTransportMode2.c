/* Lua getupvalue-style forwarder: f(obj, 2). Callee at 0x005af320. */
void d2_RunTradeInventoryPanel(void* obj, int n);

/* ADDRESS: GOLDDE 0x005af1b0 */
void d2_OpenLagerTradeMode2(void* obj)
{
	d2_RunTradeInventoryPanel(obj, 2);
}
