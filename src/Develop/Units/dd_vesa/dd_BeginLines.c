

typedef struct DD_LINE_VB DD_LINE_VB;
// SIZE 0x4
struct DD_LINE_VB {
	int (__stdcall** vt)(DD_LINE_VB*, int, int, void*, int);
};

extern int dd_LineVertexCount;
extern void* d3_LineVertexBuffer;
extern char dd_LineVertexData[];
#include "Develop/Units/Error/error_message.h"

/* ADDRESS: GOLDDE 0x00419250 */
void __cdecl dd_BeginLines(void)
{
	if (dd_LineVertexCount != -1) {
		ReportClientMessage("Missing dd_EndLines!");
	}
	dd_LineVertexCount = 0;
	((DD_LINE_VB*)d3_LineVertexBuffer)->vt[0x2c / 4]((d3_LineVertexBuffer), 0, 0, dd_LineVertexData, 0x2000);
}
