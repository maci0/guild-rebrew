float gm_RandomFloat01(void);

typedef struct
{
	char pad0[0xc];
	void* link0;
	unsigned char f10;
	char pad11[3];
	int f14;
	unsigned char arr0[0x10];
	int f28;
	char pad2c[4];
	void* link1;
	unsigned char f34;
	char pad35[3];
	int f38;
	unsigned char arr1[0x10];
	int f4c;
} BLACKJACK_STATE;
/* SIZE 0x50 */

/* ADDRESS: GOLDTL 0x00492e50 */
/* ADDRESS: GOLDDE 0x00481d00 */
int ai_EvalBlackjackAction(BLACKJACK_STATE* a, char* b)
{
	int sum;
	int count;
	unsigned char* p;
	int sw;
	unsigned char selfCardCount;
	unsigned char otherCardCount;
	volatile int extra;
	int i;
	int n;
	float v;
	float t;

	if (*(unsigned char*) (b + 2) != '\n') {
		return 0;
	}
	if ((void*) b == a->link0) {
		sum = 0;
		sw = a->f28;
		count = a->f14;
		selfCardCount = a->f10;
		p = a->arr0;
		otherCardCount = a->f34;
		extra = 0;
	}
	else if ((void*) b == a->link1) {
		sum = 0;
		sw = a->f4c;
		count = a->f38;
		selfCardCount = a->f34;
		p = a->arr1;
		otherCardCount = a->f10;
		extra = 1;
	}
	else {
		return 0;
	}
	count &= 0xff;
	for (i = 0; (int) selfCardCount > i; i++) {
		sum += p[i];
	}
	switch (sw) {
	case 0:
		return 1;
	case 1:
	case 2:
		n = 0x11 - sum;
		if (n >= 6) {
			return 2;
		}
		if (n == 0) {
			return 3;
		}
		t = ((1.0f - (float) count * 0.2f) * 0.25f + 1.0f) * ((float) n * 0.16666667f);
		if (t > gm_RandomFloat01()) {
			return 2;
		}
		return 3;
	case 3:
		v = (float) (sum + extra) * 0.05882353f;
		if (v >= 1.0f) {
			return 3;
		}
		n = 6 - count;
		if ((float) n >= v - (float) otherCardCount * 3.5f) {
			return 3;
		}
		return 4;
	}
	return 0;
}
