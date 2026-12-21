#include "Develop/Units/d2.v1/d2_gui.h"
typedef struct Events Events;

/* SIZE 0x34 */
typedef struct {
	void* m[8];
	long(__stdcall*
			 GetEvent)(Events* self, long* event_code, long* event_parameter_1, long* event_parameter_2, long timeout);
	void* m9[3];
	long(__stdcall* FreeEventParams)(Events* self, long event_code, long event_parameter_1, long event_parameter_2);
} EventsVtbl;

/* SIZE 0x4 */
struct Events {
	EventsVtbl* vtbl;
};

/* ADDRESS: GOLDDETL 0x0041c790 */
/* ADDRESS: GOLDDE 0x004234a0 */
long PollVideoEvents(int id, long* event_parameter_1, long* event_parameter_2)
{
	char* video;
	long event_code;
	Events* ev;

	video = FindVideoById(id);
	event_code = 0;
	if (video != 0) {
		ev = *(Events**) (video + 0x124);
		while (ev->vtbl->GetEvent(ev, &event_code, event_parameter_1, event_parameter_2, 0) >= 0) {
			ev = *(Events**) (video + 0x124);
			ev->vtbl->FreeEventParams(ev, event_code, *event_parameter_1, *event_parameter_2);
			if (event_code == 1 || event_code == 0xe) {
				break;
			}
			ev = *(Events**) (video + 0x124);
		}
	}
	return event_code;
}
