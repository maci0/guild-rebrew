#include <string.h>

void evt_LogScriptError(void*, int, char*);
char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name);
void evt_RequestScriptExit(char*);
void* evt_EvaluateExpression(int);

/* Script call frame: one slot per nested function call. */
typedef struct EvtCallFrame {
	char* code; /* 0x00, function descriptor being entered */
	int depth;  /* 0x04 */
	int flags;  /* 0x08 */
	int splice; /* 0x0c */
	char pad_10[0xa0];
} EvtCallFrame; /* 0xb0 */

typedef struct EvtFunction {
	char pad_00[0x20];
	int stack_depth; /* 0x20 */
	char argc;       /* 0x24 */
	char pad_25[3];
	int types[8];     /* 0x28, parameter type codes */
	int params[8][8]; /* 0x48, per-parameter descriptors, stride 0x20 */
} EvtFunction;

typedef struct EvtContext {
	char pad_00[0x118];
	int depth; /* 0x118, call depth */
	char pad_11c[0x0c];
	EvtCallFrame frames[16]; /* 0x128, 0x128..0xc27 */
	EvtCallFrame* frame;     /* 0xc28, frame being filled */
	char pad_c2c[0x0c];
	int splice; /* 0xc38 */
} EvtContext;

typedef struct EvtSymbol {
	signed int kind : 4; /* 0x00, signed low nibble */
	unsigned int unknown_bits : 28;
	char pad_04[0x28];
	char* data; /* 0x2c */
} EvtSymbol;

/* Enters a script function: finds a free call frame, binds the arguments to
 * their parameters by type code (1 int, 2 byte, 6 string, 7 float) and resets
 * the interpreter's depth to the function's stack size. */

/* Native Gold argument storage, diagnostics and interpreter entries. */
#define ADDR_679518 0x5f8760
#define ADDR_6794EC 0x5f8734
#define evt_EvaluateExpression ((void* (*)(int) ) 0x429f30)
#define evt_AllocateLocalVariable ((void* (*)(void*, int, int, int*) ) 0x4276a0)

/* Inferred name: creates a call frame and binds its script arguments. */
void evt_BindScriptCallArguments(EvtContext* context, EvtFunction* script_function)
{
	EvtSymbol* sym;
	int args[8];
	char storage[8][0x60];
	int pos;
	int k;
	int* types;
	char* storage_ptr;
	char* params_ptr;
	int offset;

	pos = 0;
	if (script_function == 0) {
		evt_LogScriptError(context, context->depth, (char*) ADDR_679518);
		return;
	}
	while (pos < 0x10) {
		if (context->frames[pos].code == 0) {
			break;
		}
		pos++;
	}
	if (pos >= 0x10) {
		evt_LogScriptError(context, context->depth, (char*) ADDR_6794EC);
		return;
	}
	if (pos > 0) {
		context->depth++;
		types = script_function->types;
		storage_ptr = storage[0];
		for (k = 0; k < script_function->argc; k++) {
			sym = (EvtSymbol*) evt_EvaluateExpression(0);
			if (types[k] == 6) {
				strcpy(storage_ptr, (char*) sym);
			}
			else {
				args[k] = (int) sym;
			}
			storage_ptr += 0x60;
			types++;
		}
		if (script_function->argc == 0) {
			context->depth++;
		}
		context->frame->depth = context->depth;
	}
	else {
		types = script_function->types;
		offset = 0;
		for (k = 0; k < script_function->argc; k++) {
			if (types[k] == 6) {
				strcpy(storage[k], (char*) (0x1460400 + offset));
			}
			else {
				args[k] = (*(int**) 0x6332c0)[k];
			}
			offset += 0x60;
			types++;
		}
	}

	offset = context->splice;
	context->frame = &context->frames[pos];
	context->frames[pos].splice = offset;
	context->frames[pos].code = (char*) script_function;
	types = script_function->types;
	storage_ptr = storage[0];
	params_ptr = (char*) script_function->params;
	for (k = 0; k < script_function->argc; k++) {
		sym = (EvtSymbol*) evt_AllocateLocalVariable((char*) context, *types, 1, (int*) params_ptr);
		if (sym == 0) {
			evt_LogScriptError(context, context->depth, (char*) 0x5f8708);
			evt_RequestScriptExit((char*) context);
			return;
		}
		switch (sym->kind) {
		case 2:
			*sym->data = args[k];
			break;
		case 1:
			*(int*) sym->data = args[k];
			break;
		case 7:
			*(float*) sym->data = args[k];
			break;
		case 6:
			strcpy(sym->data, storage_ptr);
			break;
		default:
			break;
		}
		params_ptr += 0x20;
		types++;
		storage_ptr += 0x60;
	}
	context->depth = script_function->stack_depth;
	context->frame->depth = script_function->stack_depth;
	context->frame->flags = 0;
}
