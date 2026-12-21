extern char* evt_CurrentScript;
extern char str_ecmd_SetPos_Could_not_find[];

void d3_SetNodePosition(char*, char*);
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDETL 0x0040d760 */
/* ADDRESS: GOLDDE 0x0040da50 */
int ecmd_SetPos(char** objectRef, int* posX, int* posY, int* posZ)
{
	if (*objectRef != 0) {
		*(int*) (*objectRef + 0x4c) = *posX;
		*(int*) (*objectRef + 0x50) = *posY;
		*(int*) (*objectRef + 0x54) = *posZ;
		d3_SetNodePosition(*objectRef, *objectRef + 0x4c);
		return 0;
	}
	evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), str_ecmd_SetPos_Could_not_find);
	return 0;
}
