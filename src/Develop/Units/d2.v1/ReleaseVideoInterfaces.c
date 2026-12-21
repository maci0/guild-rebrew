struct VIDEO_COM;

/* SIZE 0xc */
struct VIDEO_COM_VTBL {
	long(__stdcall* QueryInterface)(struct VIDEO_COM*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct VIDEO_COM*);
	unsigned long(__stdcall* Release)(struct VIDEO_COM*);
};

/* SIZE 0x4 */
struct VIDEO_COM {
	struct VIDEO_COM_VTBL* vtbl;
};

/* Releases a video's DirectShow interfaces. */
/* ADDRESS: GOLDTL 0x0041f7f0 */
/* ADDRESS: GOLDDETL 0x0041c850 */
/* ADDRESS: GOLDDE 0x00423560 */
void ReleaseVideoInterfaces(char* video)
{
	if (*(struct VIDEO_COM**) (video + 0x140) != 0) {
		(*(struct VIDEO_COM**) (video + 0x140))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x140));
		*(struct VIDEO_COM**) (video + 0x140) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x144) != 0) {
		(*(struct VIDEO_COM**) (video + 0x144))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x144));
		*(struct VIDEO_COM**) (video + 0x144) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x13c) != 0) {
		(*(struct VIDEO_COM**) (video + 0x13c))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x13c));
		*(struct VIDEO_COM**) (video + 0x13c) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x138) != 0) {
		(*(struct VIDEO_COM**) (video + 0x138))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x138));
		*(struct VIDEO_COM**) (video + 0x138) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x134) != 0) {
		(*(struct VIDEO_COM**) (video + 0x134))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x134));
		*(struct VIDEO_COM**) (video + 0x134) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x128) != 0) {
		(*(struct VIDEO_COM**) (video + 0x128))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x128));
		*(struct VIDEO_COM**) (video + 0x128) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x12c) != 0) {
		(*(struct VIDEO_COM**) (video + 0x12c))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x12c));
		*(struct VIDEO_COM**) (video + 0x12c) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x130) != 0) {
		(*(struct VIDEO_COM**) (video + 0x130))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x130));
		*(struct VIDEO_COM**) (video + 0x130) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x120) != 0) {
		(*(struct VIDEO_COM**) (video + 0x120))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x120));
		*(struct VIDEO_COM**) (video + 0x120) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x124) != 0) {
		(*(struct VIDEO_COM**) (video + 0x124))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x124));
		*(struct VIDEO_COM**) (video + 0x124) = 0;
	}
	if (*(struct VIDEO_COM**) (video + 0x11c) != 0) {
		(*(struct VIDEO_COM**) (video + 0x11c))->vtbl->Release(*(struct VIDEO_COM**) (video + 0x11c));
		*(struct VIDEO_COM**) (video + 0x11c) = 0;
	}
}
