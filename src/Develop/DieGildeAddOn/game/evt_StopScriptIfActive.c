extern int cut_SkipMode;

int evt_FindScriptById(int);
void evt_RequestScriptExit(void*);

/* ADDRESS: GOLDDETL 0x004d1000 */
/* ADDRESS: GOLDDE 0x004e2d90 */
void evt_StopScriptIfActive(int scriptId)
{
	void* p;

	if (*(int*) ((char*) &cut_SkipMode) != 0) {
		return;
	}
	p = (void*) evt_FindScriptById(scriptId);
	if (p != 0) {
		evt_RequestScriptExit(p);
	}
}
