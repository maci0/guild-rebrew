#include <string.h>
extern char str_Could_not_allocate_symbol_out_of_memory[43];
extern char str_evt_EnterFunction_Callstack_overflow[41];
extern char str_evt_EnterFunction_Unknown_function[39];

void evt_LogScriptError(char* context, unsigned int depth, const char* message);
int evt_EvaluateExpression(char* pEnd);
char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name);
int evt_RequestScriptExit(char* context);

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

extern int* evt_CommandLineArgs;
extern char evt_StringArguments[];
/* ADDRESS: GOLDTL 0x00427c40 */
/* ADDRESS: GOLDDETL 0x004226a0 */
void evt_EnterFunction(EvtContext* context, EvtFunction* script_function)
{
	int frameIndex;
	int args[8];
	char storage[8][0x60];
	int argumentIndex;
	int expression;
	EvtSymbol* symbol;

	frameIndex = 0;
	if (script_function == 0) {
		evt_LogScriptError((char*) context, (unsigned int) context->depth, str_evt_EnterFunction_Unknown_function);
		return;
	}
	while (frameIndex < 16) {
		if (context->frames[frameIndex].code == 0) {
			break;
		}
		frameIndex++;
	}
	if (frameIndex >= 16) {
		evt_LogScriptError((char*) context, (unsigned int) context->depth, str_evt_EnterFunction_Callstack_overflow);
		return;
	}
	if (frameIndex > 0) {
		context->depth = context->depth + 1;
		for (argumentIndex = 0; argumentIndex < script_function->argc; argumentIndex++) {
			expression = evt_EvaluateExpression(0);
			if (script_function->types[argumentIndex] == 6) {
				strcpy(storage[argumentIndex], (char*) expression);
			}
			else {
				args[argumentIndex] = expression;
			}
		}
		if (script_function->argc == 0) {
			context->depth = context->depth + 1;
		}
		context->frame->depth = context->depth;
	}
	else {
		for (argumentIndex = 0; argumentIndex < script_function->argc; argumentIndex++) {
			if (script_function->types[argumentIndex] == 6) {
				strcpy(storage[argumentIndex], evt_StringArguments + argumentIndex * 0x60);
			}
			else {
				args[argumentIndex] = evt_CommandLineArgs[argumentIndex];
			}
		}
	}
	context->frame = &context->frames[frameIndex];
	context->frames[frameIndex].splice = context->splice;
	context->frames[frameIndex].code = (char*) script_function;
	for (argumentIndex = 0; argumentIndex < script_function->argc; argumentIndex++) {
		symbol = (EvtSymbol*) evt_AllocateLocalVariable(
			(char*) context,
			script_function->types[argumentIndex],
			1,
			(char*) script_function->params[argumentIndex]
		);
		if (symbol == 0) {
			evt_LogScriptError(
				(char*) context,
				(unsigned int) context->depth,
				str_Could_not_allocate_symbol_out_of_memory
			);
			evt_RequestScriptExit((char*) context);
			return;
		}
		switch (symbol->kind) {
		case 2:
			*(char*) (symbol->data) = (char) args[argumentIndex];
			break;
		case 1:
			*(int*) (symbol->data) = args[argumentIndex];
			break;
		case 7:
			*(float*) (symbol->data) = (float) args[argumentIndex];
			break;
		case 6:
			strcpy(symbol->data, storage[argumentIndex]);
			break;
		default:
			break;
		}
	}
	context->depth = script_function->stack_depth;
	context->frame->depth = script_function->stack_depth;
	context->frame->flags = 0;
}
