extern char he_EventCreateHandlers[];
extern char he_EventDispatchHandlers[];

/* ADDRESS: GOLD 0x0053d860 */
/* ADDRESS: GOLDTL 0x00545580 */
/* ADDRESS: GOLDDETL 0x0052bc30 */
/* ADDRESS: GOLDDE 0x0053d600 */
int he_RegisterHandler(int index, int create_handler, int dispatch_handler)
{
	if (index < 0 || index >= 0xa7) {
		return 1;
	}
	((int*) he_EventCreateHandlers)[index] = create_handler;
	((int*) he_EventDispatchHandlers)[index] = dispatch_handler;
	return 0;
}
