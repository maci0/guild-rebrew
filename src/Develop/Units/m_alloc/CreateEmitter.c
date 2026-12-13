

typedef struct EMITTER_CONFIG EMITTER_CONFIG;

/* 0xa4 bytes at g_14cfb60. */
/* SIZE 0xa4 */
struct EMITTER_CONFIG {
	int head;
	char pad4[0x30];
	float f10;
	float f50;
	float f30;
	float v60;
	float v64;
	float v68;
	char pad4c[0x34];
	float one;
	char pad84[8];
	float f255;
	int n14;
	int na0;
	int nb4;
	unsigned char b9c;
	unsigned char b9d;
	unsigned char b9e;
	unsigned char b9f;
	unsigned char flags;
	unsigned char pada1[3];
};

extern EMITTER_CONFIG evt_DefaultEmitterConfig;
extern float d3_BasisUpX;
extern float d3_BasisUpY;
extern float d3_BasisUpZ;
extern float d3_ZeroVec4[4];

void d3_CreateParticleEmitter(int a, float* b, int c, int d, int tag, float e, EMITTER_CONFIG* buf);

/* The 24-byte fill is the hand-written alignment prelude (lea ecx,[edi+edi*2]
 * / and 3 / sub ebx,ecx / jle / rep stosb / rep stosd / rep stosb). A plain
 * memset emits only two reps. Same block as m_init. */
union word4 {
	int* p;
	unsigned char b[4];
	int bits;
};

#pragma optimize("y", off)
/* ADDRESS: GOLD 0x0040ef90 */
/* ADDRESS: GOLDTL 0x0040fea0 */
/* ADDRESS: GOLDDE 0x0040eca0 */
void CreateEmitter(union word4 u, int* emitterKind, int* count, int* scale, int* parentNode, unsigned char* tagLow, unsigned char* tagFlag)
{
	int len;

	len = 0xa4;
	__asm {
		mov edi, offset evt_DefaultEmitterConfig
		mov ebx, len
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short fea0_aligned
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	fea0_aligned:
		add ecx, ebx
		rep stosb
	}
	evt_DefaultEmitterConfig.head = *u.p;
	evt_DefaultEmitterConfig.f10 = 10.0f;
	evt_DefaultEmitterConfig.f50 = 50.0f;
	evt_DefaultEmitterConfig.f30 = 30.0f;
	evt_DefaultEmitterConfig.v60 = d3_BasisUpX;
	evt_DefaultEmitterConfig.v64 = d3_BasisUpY;
	evt_DefaultEmitterConfig.v68 = d3_BasisUpZ;
	evt_DefaultEmitterConfig.one = 1.0f;
	evt_DefaultEmitterConfig.f255 = 255.0f;
	evt_DefaultEmitterConfig.n14 = 0x14;
	evt_DefaultEmitterConfig.na0 = 0xa0;
	evt_DefaultEmitterConfig.nb4 = 0xb4;
	evt_DefaultEmitterConfig.b9e = 0xff;
	evt_DefaultEmitterConfig.b9d = 0xff;
	evt_DefaultEmitterConfig.b9c = 0xff;
	evt_DefaultEmitterConfig.b9f = 0;
	evt_DefaultEmitterConfig.flags |= 0x20;
	/* Blend bit 0 of byte 2 with *tagFlag, then set bit 1. The xor form keeps
	 * the old byte in al so it cannot rise above the 0xff stores. */
	u.b[2] = (((u.b[2] ^ *tagFlag) & 1) ^ u.b[2]);
	u.b[2] = (u.b[2] | 2);
	u.b[0] = *tagLow;
	d3_CreateParticleEmitter(*emitterKind, d3_ZeroVec4, *count, *parentNode, u.bits, *scale, &evt_DefaultEmitterConfig);
}
#pragma optimize("", on)
