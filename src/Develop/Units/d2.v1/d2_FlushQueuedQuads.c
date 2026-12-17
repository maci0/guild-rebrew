typedef struct Device Device;
typedef struct Snd Snd;

typedef struct {
	char p0[0x14];
	int(__stdcall* Draw)(Snd*, int, void*);
	int(__stdcall* Release)(Snd*);
} SndVtbl;

typedef struct {
	char p0[0x2c];
	int(__stdcall* Lock)(Device*, int, int, void*, int);
	int(__stdcall* Unlock)(Device*);
	char p34[0x88 - 0x34];
	int(__stdcall* Begin)(Device*);
	int(__stdcall* End)(Device*);
	char p90[0x38];
	int(__stdcall* SetRenderState)(Device*, int, int);
	char pcc[0x28];
	int(__stdcall* SelectBank)(Device*, int, int);
	char pf8[0x20];
	int(__stdcall* SelectSample)(Device*, int, int, int);
} DevVtbl;

struct Device {
	DevVtbl* vtbl;
};

struct Snd {
	SndVtbl* vtbl;
};

/* the 0xa8 byte prefix copied per entry */
typedef struct {
	char p0[0xa8];
} BankData;

/* sample descriptor filled for one draw call */
typedef struct {
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
} Sample;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern Device* tp_d2_QuadVertexBuffer;
extern Device* d3_Direct3DDevice8;
/* clang-format off */
#include "Develop/Units/d2.v1/render_quad.h"
/* clang-format on */

void d3_SetRenderMaterialState(int, int, int, int, int);

/* ADDRESS: GOLDTL 0x0047c560 */
/* ADDRESS: GOLDDETL 0x0046b530 */
int d2_FlushQueuedQuads(int idx, Snd* snd, char* src)
{
	int out;
	int count;
	int i;
	int id;
	RENDER_QUAD* first;
	RENDER_QUAD* rec;
	BankData* data;
	RENDER_QUAD* p;
	Sample s;
	Device* dev;

	dev = tp_d2_QuadVertexBuffer;
	i = d2_QueuedQuadCount * 0x18;
	id = idx * 0x18;
	if ((tp_d2_QuadVertexBuffer)->vtbl->Lock(dev, 0, i - id, &out, 0x2000) < 0) {
		return 0;
	}
	data = (BankData*) out;
	first = d2_QueuedQuads + idx;
	rec = first;
	for (i = idx; i < d2_QueuedQuadCount; i++) {
		*data = *(BankData*) rec;
		rec++;
		data++;
	}
	(tp_d2_QuadVertexBuffer)->vtbl->Unlock(tp_d2_QuadVertexBuffer);
	d2_BindQuadVertexBuffer();
	d3_Direct3DDevice8->vtbl->SetRenderState(d3_Direct3DDevice8, 7, 0);
	d3_Direct3DDevice8->vtbl->SetRenderState(d3_Direct3DDevice8, 0x88, 0);
	d3_SetRenderMaterialState(0xff, 0, 0, 1, 1);
	if (d2_QueuedQuadCount != 0) {
		if (snd != 0) {
			s.f0 = 0;
			s.f4 = 0;
			s.f14 = 0x3f800000;
			s.f8 = *(int*) (src + 0x54);
			s.fc = *(int*) (src + 0x58);
			s.f10 = 0;
			if (snd->vtbl->Draw(snd, *(int*) (src + 0x24), &s) < 0) {
				goto done;
			}
			d3_Direct3DDevice8->vtbl->SetRenderState(d3_Direct3DDevice8, 7, 0);
		}
		else {
			if (d3_Direct3DDevice8->vtbl->Begin(d3_Direct3DDevice8) < 0) {
				goto done;
			}
		}
		rec = first;
		for (i = idx; i < d2_QueuedQuadCount; i += count, rec += count) {
			id = rec->tex;
			p = rec;
			count = 0;
			do {
				if (i + count >= d2_QueuedQuadCount) {
					break;
				}
				p++;
				count++;
			} while (id == p->tex);
			d3_Direct3DDevice8->vtbl->SelectBank(d3_Direct3DDevice8, 0, id);
			d3_Direct3DDevice8->vtbl->SelectSample(d3_Direct3DDevice8, 4, i * 6, count * 2);
		}
		if (snd != 0) {
			snd->vtbl->Release(snd);
			d3_Direct3DDevice8->vtbl->SetRenderState(d3_Direct3DDevice8, 7, 1);
		}
		else {
			d3_Direct3DDevice8->vtbl->End(d3_Direct3DDevice8);
		}
	}
done:
	d2_QueuedQuadCount = idx;
	d3_Direct3DDevice8->vtbl->SetRenderState(d3_Direct3DDevice8, 7, 1);
	d3_Direct3DDevice8->vtbl->SetRenderState(d3_Direct3DDevice8, 0x88, 1);
	d2_ResetQuadDeviceState();
	return 1;
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_1552020[181252];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_1553020[177156];
#endif
