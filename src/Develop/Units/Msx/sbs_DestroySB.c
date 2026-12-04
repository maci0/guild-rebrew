

void sbs_FreeSampleBank(int);
void sbs_UnloadSoundBanks(int);
void m_FreeTracked(int);

int sbs_DestroySB(void)
{
	int r = 0;

	if (*(int*) 0x6b7d68 != r) {
		sbs_FreeSampleBank(r);
		sbs_UnloadSoundBanks(r);
		m_FreeTracked(*(int*) 0x6b7d68);
		*(int*) 0x6b7d68 = r;
		*(int*) 0x6b7d6c = r;
	} else {
		r = -1;
	}
	return r;
}
