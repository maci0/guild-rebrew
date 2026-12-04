


extern unsigned int cm_SecondaryPacketBytes;
extern unsigned char g_aed2a4;
extern unsigned char g_aed2a5[];

/* ADDRESS: GOLDDE 0x004b2230 */
int __cdecl cm_AppendDesireDelta(unsigned char kind, int value)
{
	unsigned char* p;

	if (cm_SecondaryPacketBytes + 5 >= 0x77) {
		return 1;
	}
	p = &g_aed2a5[cm_SecondaryPacketBytes];
	cm_SecondaryPacketBytes += 5;
	g_aed2a4++;
	p[0] = kind;
	*(int*) (p + 1) = value;
	return 0;
}
