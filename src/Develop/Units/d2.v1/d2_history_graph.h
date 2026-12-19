/* History-graph value, constants, and drawers.
 * client_dialog_helpers.h includes one part at the original declaration sites
 * so those translation units keep the same declaration order.
 */

#if !defined(REBREW_D2_GRAPH_PART)
#ifndef D2_HISTORY_GRAPH_H
#define D2_HISTORY_GRAPH_H
#define REBREW_D2_GRAPH_EMIT_ALL
#endif
#endif

#if defined(REBREW_D2_GRAPH_EMIT_ALL) || REBREW_D2_GRAPH_PART == 1
/* Graph value passed by value to the graph drawers, SIZE 0x28.
 * Matched siblings 0x005d3980, 0x005d3ad0 and 0x005d3c20. */
typedef struct {
	int id;
	float a;
	float b;
	float c;
	char pad10[0x18];
} GRAPH_VALUE;
#endif

#if defined(REBREW_D2_GRAPH_EMIT_ALL) || REBREW_D2_GRAPH_PART == 2
/* Lowest value drawn by the graph helpers, CLAMP0 bound.
 * Matched siblings 0x005d3ad0 and 0x005d3c20. */
extern double dbl_0_0;

/* Initial maximum for the graph scaling loop.
 * Matched sibling 0x005d3c20. */
extern float g_662a94;
#endif

#if defined(REBREW_D2_GRAPH_EMIT_ALL) || REBREW_D2_GRAPH_PART == 3
/* Graph and frame drawing. d2_DrawLine draws one line segment.
 * Matched sibling 0x005d3c20. */
void d2_DrawLine(int x0, int y0, int x1, int y1, int r, int g, int b);

/* Graph drawers, all matched RELOC. */
void d2_DrawYellowHistoryGraph(GRAPH_VALUE cur, int w, int h);
void d2_DrawMagentaHistoryGraph(GRAPH_VALUE cur, int w, int h);
void d2_DrawRedHistoryGraph(GRAPH_VALUE cur, int w, int h);
#endif

#if defined(REBREW_D2_GRAPH_EMIT_ALL)
#undef REBREW_D2_GRAPH_EMIT_ALL
#endif
