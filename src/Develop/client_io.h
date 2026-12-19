/* Client text formatting used by the dialog helpers.
 * client_dialog_helpers.h includes one part at the original declaration sites.
 */

#if !defined(REBREW_CLIENT_IO_PART)
#ifndef CLIENT_IO_H
#define CLIENT_IO_H
#define REBREW_CLIENT_IO_EMIT_ALL
#endif
#endif

#if defined(REBREW_CLIENT_IO_EMIT_ALL) || REBREW_CLIENT_IO_PART == 1
int io_AppendText(char*, ...);
#endif

#if defined(REBREW_CLIENT_IO_EMIT_ALL) || REBREW_CLIENT_IO_PART == 2
/* Dialog text output. Variadic at every TL call site. */
void io_FormatTextBuffer(char* out, int id, ...);
#endif

#if defined(REBREW_CLIENT_IO_EMIT_ALL)
#undef REBREW_CLIENT_IO_EMIT_ALL
#endif
