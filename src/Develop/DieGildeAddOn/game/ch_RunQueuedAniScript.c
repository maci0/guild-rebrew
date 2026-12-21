char* evt_LoadGfxScript(char*);
void evt_CallScriptFunction(char*, int, int);

/* ADDRESS: GOLDDETL 0x0040bf00 */
/* ADDRESS: GOLDDE 0x0040c1d0 */
void ch_RunQueuedAniScript(char* task)
{
	char* script;

	script = evt_LoadGfxScript(task + 0x90);
	if (script != 0) {
		evt_CallScriptFunction(script, 1, *(int*) (task + 0x180));
		*(int*) (script + 0x104) = *(int*) (task + 0x17c);
	}
}
