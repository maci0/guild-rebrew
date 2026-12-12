#include <string.h>
extern char str_Could_not_allocate_symbol_out_of_memory[43];
extern char str_evt_EnterFunction_Callstack_overflow[41];
extern char str_evt_EnterFunction_Unknown_function[39];

void evt_LogScriptError(void*, int, char*);
char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name);
void evt_RequestScriptExit(char*);
void* evt_EvaluateExpression(int);

extern void* evt_CommandLineArgs;

/* Script call frame: one slot per nested function call. */
typedef struct EvtCallFrame {
	char* code;                 /* 0x00, function descriptor being entered */
	int depth;                  /* 0x04 */
	int flags;                  /* 0x08 */
	int splice;                 /* 0x0c */
	char pad_10[0xa0];
} EvtCallFrame;                 /* 0xb0 */

typedef struct EvtFunction {
	char pad_00[0x20];
	int stack_depth;            /* 0x20 */
	char argc;                  /* 0x24 */
	char pad_25[3];
	int types[8];               /* 0x28, parameter type codes */
	int params[8][8];           /* 0x48, per-parameter descriptors, stride 0x20 */
} EvtFunction;

typedef struct EvtContext {
	char pad_00[0x118];
	int depth;                  /* 0x118, call depth */
	char pad_11c[0x0c];
	EvtCallFrame frames[16];    /* 0x128, 0x128..0xc27 */
	EvtCallFrame* frame;        /* 0xc28, frame being filled */
	char pad_c2c[0x0c];
	int splice;                 /* 0xc38 */
} EvtContext;

typedef struct EvtSymbol {
	signed int kind : 4;         /* 0x00, signed low nibble */
	unsigned int unknown_bits : 28;
	char pad_04[0x28];
	char* data;                 /* 0x2c */
} EvtSymbol;

/* Enters a script function: finds a free call frame, binds the arguments to
 * their parameters by type code (1 int, 2 byte, 6 string, 7 float) and resets
 * the interpreter's depth to the function's stack size. */

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x4226a0: paired native operands (D18) */
#define ADDR_14CB540 0x14704c0
#else
#define ADDR_14CB540 0x14cb540
#endif
/* ADDRESS: GOLDTL 0x00427c40 */
/* ADDRESS: GOLDDE 0x004226a0 */
void evt_EnterFunction(EvtContext* ip, EvtFunction* fn)
{
	EvtSymbol* sym;
	EvtCallFrame* slot;
	int args[8];
	char storage[8][0x60];
	int pos;
	int n;
	int k;
	int* incoming;
	int (*param)[8];
	int* type;

	pos = 0;
	if (fn == 0) {
		evt_LogScriptError(ip, ip->depth, str_evt_EnterFunction_Unknown_function);
		return;
	}
	while (pos < 0x10) {
		if (ip->frames[pos].code == 0) {
			break;
		}
		pos++;
	}
	if (pos >= 0x10) {
		evt_LogScriptError(ip, ip->depth, str_evt_EnterFunction_Callstack_overflow);
		return;
	}
	if (pos > 0) {
		ip->depth++;
		for (k = 0; k < fn->argc; k++) {
			sym = evt_EvaluateExpression(0);
			if (fn->types[k] == 6) {
				strcpy(storage[k], (char*) sym);
			} else {
				args[k] = (int) sym;
			}
		}
		if (fn->argc == 0) {
			ip->depth++;
		}
		ip->frame->depth = ip->depth;
	} else {
		n = fn->argc;
		incoming = evt_CommandLineArgs;
		for (k = 0; k < n; k++) {
			if (fn->types[k] == 6) {
				strcpy(storage[k], (char*) ADDR_14CB540 + k * 0x60);
			} else {
				args[k] = incoming[k];
			}
		}
	}

	slot = &ip->frames[pos];
	ip->frame = slot;
	slot->splice = ip->splice;
	slot->code = (char*) fn;
	for (k = 0, param = fn->params, type = fn->types; k < fn->argc; k++, param++, type++) {
		sym = (EvtSymbol*) evt_AllocateLocalVariable((char*) ip, *type, 1, (char*) *param);
		if (sym == 0) {
			evt_LogScriptError(ip, ip->depth, str_Could_not_allocate_symbol_out_of_memory);
			evt_RequestScriptExit((char*) ip);
			return;
		}
		switch (sym->kind) {
		case 1:
            *(int*) sym->data = args[k];
            break;
        case 2:
            *sym->data = args[k];
            break;
		case 7:
			*(float*) sym->data = args[k];
			break;
		case 6:
			strcpy(sym->data, storage[k]);
			break;
		default:
			break;
		}
	}
	ip->depth = fn->stack_depth;
	ip->frame->depth = fn->stack_depth;
	ip->frame->flags = 0;
}
