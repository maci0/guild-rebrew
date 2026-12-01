#ifdef REBREW_GOLD
#define VA_1008524 0xf83ea4
#define VA_100AF80 0xf86900
#else
#define VA_1008524 0x1008524
#define VA_100AF80 0x100af80
#endif

#if defined(REBREW_GOLDDE)
#define ACTIVE_METHOD_COUNT 0xfb0064
#define ACTIVE_METHOD_STACK 0xfb2ac0
#else
#define ACTIVE_METHOD_COUNT VA_1008524
#define ACTIVE_METHOD_STACK VA_100AF80
#endif

/* ADDRESS: GOLD 0x00495760 */
/* ADDRESS: GOLDTL 0x00495120 */
/* ADDRESS: GOLDDE 0x00483be0 */
void __cdecl ai_PushActiveMethod(int methodType)
{
	int i;

	i = *(int*) ACTIVE_METHOD_COUNT;
	((int*) ACTIVE_METHOD_STACK)[i] = methodType;
	*(int*) ACTIVE_METHOD_COUNT = i + 1;
}
