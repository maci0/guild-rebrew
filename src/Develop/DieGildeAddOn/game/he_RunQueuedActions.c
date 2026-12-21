extern int he_MaxActiveEventIndex;
extern unsigned char* he_ActiveActions[];
extern void (*he_EventDispatchHandlers[])(unsigned char*);

void he_CancelInvalidBuildingAction(unsigned char*);

/* ADDRESS: GOLDDETL 0x0052d410 */
/* ADDRESS: GOLDDE 0x0053edf0 */
void he_RunQueuedActions(void)
{
	int i;
	unsigned char* action;

	for (i = 0; i <= he_MaxActiveEventIndex && i < 0x100; i++) {
		action = he_ActiveActions[i];
		if (action != 0 && *action < 0xa7) {
			he_CancelInvalidBuildingAction(action);
			he_EventDispatchHandlers[*action](action);
		}
	}
}
