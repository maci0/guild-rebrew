extern char str_GetObjectHandle_not_found[];

int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int matchName);
int sprintf(char*, const char*, ...);
extern char* evt_CurrentScript;
void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDE 0x0040d3b0 */
int GetObjectHandle(int* id)
{
	char buf[0x200];
	int r;

	r = d3_FindSceneObject(0, 0x140, 0, *id);
	if (r == 0) {
		sprintf(buf, str_GetObjectHandle_not_found, *id);
		evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), buf);
		return 0;
	}
	return r;
}
