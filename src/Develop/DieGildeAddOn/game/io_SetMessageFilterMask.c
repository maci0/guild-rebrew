

extern int main_MessageFilterMask;

void io_SetMessageFilterMask(int mask, int on)
{
	if (on) {
		main_MessageFilterMask |= mask;
	} else {
		main_MessageFilterMask &= ~mask;
	}
}
