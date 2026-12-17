/* ADDRESS: GOLDTL 0x0044cf20 */
/* ADDRESS: GOLDDETL 0x00442d10 */
void* d3_ParseMatDone(void* parserContext, void* materialRecord)
{
	(void) parserContext;
	*(int*) ((char*) materialRecord + 8) += 1;
	return materialRecord;
}
