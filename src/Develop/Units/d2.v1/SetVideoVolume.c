/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
typedef struct Snd Snd;

/* SIZE 0x20 */
typedef struct {
	void* m[7];
	long(__stdcall* SetVolume)(Snd* self, long vol);
} SndVtbl;

/* SIZE 0x4 */
struct Snd {
	SndVtbl* vtbl;
};

int SetVideoVolume(int id, float vol)
{
	char* o;
	Snd* s;

	o = FindVideoById(id);
	if (o != 0 && vol >= 0.0f && vol <= 1.0f) {
		s = *(Snd**) (o + 0x12c);
		if (s->vtbl->SetVolume(s, (vol * -10000.0f)) >= 0) {
			return 1;
		}
	}
	return 0;
}
