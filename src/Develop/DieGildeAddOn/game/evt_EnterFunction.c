#include <string.h>

void evt_LogScriptError(char* s, unsigned int pos, const char* msg);
int evt_EvaluateExpression(char* pEnd);
char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name);
int evt_RequestScriptExit(char* c);

extern int* g_6b7ea0;
extern char g_14cb540[];
/* ADDRESS: GOLDTL 0x00427c40 */
/* ADDRESS: GOLDDE 0x004226a0 */
void evt_EnterFunction(char* ctx, char* fn)
{
	int pos;
	int args[8];
	char storage[8][0x60];
	int k;
	int e;
	char* sym;

	pos = 0;
	if (fn == 0) {
		evt_LogScriptError(ctx, *(unsigned int*)(ctx + 0x118), "evt_EnterFunction: Unknown function...");
		return;
	}
	while (pos < 16) {
		if (*(int*)(ctx + 0x128 + pos * 0xb0) == 0) {
			break;
		}
		pos++;
	}
	if (pos >= 16) {
		evt_LogScriptError(ctx, *(unsigned int*)(ctx + 0x118), "evt_EnterFunction: Callstack overflow...");
		return;
	}
	if (pos > 0) {
		*(int*)(ctx + 0x118) = *(int*)(ctx + 0x118) + 1;
		for (k = 0; k < *(char*)(fn + 0x24); k++) {
			e = evt_EvaluateExpression(0);
			if (*(int*)(fn + 0x28 + k * 4) == 6) {
				strcpy(storage[k], (char*)e);
			}
			else {
				args[k] = e;
			}
		}
		if (*(char*)(fn + 0x24) == 0) {
			*(int*)(ctx + 0x118) = *(int*)(ctx + 0x118) + 1;
		}
		*(int*)(*(char**)(ctx + 0xc28) + 4) = *(int*)(ctx + 0x118);
	}
	else {
		for (k = 0; k < *(char*)(fn + 0x24); k++) {
			if (*(int*)(fn + 0x28 + k * 4) == 6) {
				strcpy(storage[k], g_14cb540 + k * 0x60);
			}
			else {
				args[k] = g_6b7ea0[k];
			}
		}
	}
	*(char**)(ctx + 0xc28) = ctx + pos * 0xb0 + 0x128;
	*(int*)(ctx + pos * 0xb0 + 0x134) = *(int*)(ctx + 0xc38);
	*(char**)(ctx + pos * 0xb0 + 0x128) = fn;
	for (k = 0; k < *(char*)(fn + 0x24); k++) {
		sym = evt_AllocateLocalVariable(
			ctx,
			*(int*)(fn + 0x28 + k * 4),
			1,
			(char*)(fn + 0x48 + k * 0x20)
		);
		if (sym == 0) {
			evt_LogScriptError(ctx, *(unsigned int*)(ctx + 0x118), "Could not allocate symbol...out of memory!");
			evt_RequestScriptExit(ctx);
			return;
		}
		switch (((*(int*)sym << 0x1c) >> 0x1c)) {
		case 2:
			*(char*)(*(char**)(sym + 0x2c)) = (char)args[k];
			break;
		case 1:
			*(int*)(*(char**)(sym + 0x2c)) = args[k];
			break;
		case 7:
			*(float*)(*(char**)(sym + 0x2c)) = (float)args[k];
			break;
		case 6:
			strcpy(*(char**)(sym + 0x2c), storage[k]);
			break;
		default:
			break;
		}
	}
	*(int*)(ctx + 0x118) = *(int*)(fn + 0x20);
	*(int*)(*(char**)(ctx + 0xc28) + 4) = *(int*)(fn + 0x20);
	*(int*)(*(char**)(ctx + 0xc28) + 8) = 0;
}
