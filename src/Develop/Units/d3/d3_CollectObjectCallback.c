/* ADDRESS: GOLD 0x0056b9f0 */
/* ADDRESS: GOLDTL 0x00573de0 */
/* ADDRESS: GOLDDETL 0x00559d60 */
/* ADDRESS: GOLDDE 0x0056b750 */
char d3_CollectObjectCallback(int v, int* list)
{
	list[list[0x41] + 1] = v;
	return ++list[0x41] < 0x40;
}
