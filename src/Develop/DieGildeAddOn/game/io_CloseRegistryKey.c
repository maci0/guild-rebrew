/* Import-thunk forwarder: pushes its arg straight into the IAT slot
 * at 0x005eb008 (GOLD), 0x00615010 (GOLDDETL), or 0x00662010 (GOLDTL).
 * Declared via function pointer
 * so the call emits `call dword [0x...]` rather than a direct rel32. */
typedef void(__stdcall* REGISTRY_CLOSE_FN)(int);

#if defined(REBREW_GOLDDETL)
#define REGISTRY_CLOSE_IAT 0x615010
#else
#define REGISTRY_CLOSE_IAT 0x662010
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00410430 */
/* ADDRESS: GOLDDE 0x00410430 */
void io_CloseRegistryKey(int value)
{
	((REGISTRY_CLOSE_FN) * (void**) 0x005eb008)(value);
}
#else
/* ADDRESS: GOLDTL 0x00411340 */
/* ADDRESS: GOLDDETL 0x00410140 */
void io_CloseRegistryKey(int value)
{
	((REGISTRY_CLOSE_FN) * (void**) REGISTRY_CLOSE_IAT)(value);
}
#endif
