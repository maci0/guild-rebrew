


typedef struct
{
	float speed;
	int ticks;
	int handle;
	char* owner;
	int arg;
} Timer14;
// SIZE 0x14

extern Timer14 d3_ActionTimers[16];

#ifdef REBREW_GOLD
#define d2_DestroyElement d2_DestroyGuiElement
#endif
void __cdecl d2_DestroyElement(int);

/* ADDRESS: GOLDDE 0x004bd300 */
void __cdecl d3_ClearActionTimers(void)
{
	int i;

	for (i = 0; i < 16; i++) {
		if (d3_ActionTimers[i].handle != -1) {
			d2_DestroyElement(d3_ActionTimers[i].handle);
		}
		d3_ActionTimers[i].handle = -1;
		d3_ActionTimers[i].ticks = 0;
		d3_ActionTimers[i].owner = 0;
	}
}
