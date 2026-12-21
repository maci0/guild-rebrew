extern int d3snd_WorkerOrderSampleBank;
extern int d3snd_ObjectClickSampleBank;
extern int d3snd_WorkerClickNoiseBank;
extern int d3snd_ShopGreetingSampleBank;

void sb_ReleaseSampleBank(int);

/* ADDRESS: GOLDDETL 0x004b0f80 */
/* ADDRESS: GOLDDE 0x004c2c00 */
void d3snd_FreeObjectSoundBanks(void)
{
	if (d3snd_WorkerOrderSampleBank != 0) {
		sb_ReleaseSampleBank(d3snd_WorkerOrderSampleBank);
		d3snd_WorkerOrderSampleBank = 0;
	}
	if (d3snd_ObjectClickSampleBank != 0) {
		sb_ReleaseSampleBank(d3snd_ObjectClickSampleBank);
		d3snd_ObjectClickSampleBank = 0;
	}
	if (d3snd_WorkerClickNoiseBank != 0) {
		sb_ReleaseSampleBank(d3snd_WorkerClickNoiseBank);
		d3snd_WorkerClickNoiseBank = 0;
	}
	if (d3snd_ShopGreetingSampleBank != 0) {
		sb_ReleaseSampleBank(d3snd_ShopGreetingSampleBank);
		d3snd_ShopGreetingSampleBank = 0;
	}
}
