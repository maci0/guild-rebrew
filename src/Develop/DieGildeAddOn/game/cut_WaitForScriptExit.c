extern int cut_SkipMode;

int main_RunFrameLoop(int, int);
int evt_FindScriptById(int);

/* ADDRESS: GOLDDETL 0x004d0fb0 */
/* ADDRESS: GOLDDE 0x004e2d40 */
void cut_WaitForScriptExit(int script_id)
{
	if (cut_SkipMode == 0 && main_RunFrameLoop(0, 0x79706) != 0) {
		while (evt_FindScriptById(script_id) != 0 && main_RunFrameLoop(0, 0x79706) != 0) {
		}
	}
}
