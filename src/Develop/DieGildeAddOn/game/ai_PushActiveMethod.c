#if defined(REBREW_GOLDDE)
#define ACTIVE_METHOD_COUNT 0xfb0064
#define ACTIVE_METHOD_STACK 0xfb2ac0
#else
#define ACTIVE_METHOD_COUNT 0x1008524
#define ACTIVE_METHOD_STACK 0x100af80
#endif

/* ADDRESS: GOLDTL 0x00495120 */
/* ADDRESS: GOLDDE 0x00483be0 */
void __cdecl ai_PushActiveMethod(int methodType)
{
	int i;

	i = *(int*) ACTIVE_METHOD_COUNT;
	((int*) ACTIVE_METHOD_STACK)[i] = methodType;
	*(int*) ACTIVE_METHOD_COUNT = i + 1;
}
