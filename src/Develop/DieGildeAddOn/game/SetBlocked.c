extern char evt_CurrentScript[];

/* SIZE 0x217 */
typedef struct {
	char pad[0x216];
	unsigned char b0 : 2;
	unsigned char b2 : 1;
} S40fe00;

void evt_LogScriptError(void*, int, char*);

/* ADDRESS: GOLDDETL 0x0040ec00 */
int SetBlocked(S40fe00** a1, char* blocked)
{
	S40fe00* p;

	p = *a1;
	if (p == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) ((char*) *(void**) &evt_CurrentScript + 0x118),
			"SetBlocked: Illegal object..."
		);
		return 0;
	}
	p->b2 = *blocked;
	return 1;
}
