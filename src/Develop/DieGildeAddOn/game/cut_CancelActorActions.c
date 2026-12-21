extern int cut_CombatCancelledEntity;

int gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, int);
void d2_ShowStatusBanner(char* a);

/* ADDRESS: GOLDDETL 0x004c54a0 */
/* ADDRESS: GOLDDE 0x004d7150 */
void cut_CancelActorActions(void* request)
{
	char buf[0x100];

	cut_CombatCancelledEntity = gm_LookupEntityRecordById(*(int*) request);
	io_FormatTextBuffer(buf, 0x11b7, *(unsigned short*) cut_CombatCancelledEntity);
	d2_ShowStatusBanner(buf);
}
