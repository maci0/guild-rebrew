#include <string.h>
#include "Develop/Units/d3/d3_animation.h"

/* Native keyframe stride is0x58; this builder leaves the tail fields zero. */
typedef struct D3_FLIGHT_KEYFRAME {
    int duration;
    float position[3];
    float unknown_10;
    float rotation[3];
    unsigned char unknown_20[0x38];
} D3_FLIGHT_KEYFRAME;

void __cdecl d3_TransformPoint(char*, const float*, float*);
int __cdecl d3_CreateObjectAnimation(char*, D3_ANIMATION_OPTIONS, int, D3_FLIGHT_KEYFRAME*);

/* Gold C recovery; the other editions retain their separate assembly body. */
/* ADDRESS: GOLD 0x00413960 */
int __cdecl d3_CreateFlightAnimation(int* object, int duration, int count, void** waypoints)
{
    D3_FLIGHT_KEYFRAME frames[64];
    D3_ANIMATION_OPTIONS options;
    int stepTicks;
    int i;
    int used;
    char* waypoint;
    char* obj;

    obj = (char*)object;
    memset(frames, 0, sizeof(frames));
    memset(&options, 0, sizeof(options));
    options.layer = 0x1c;
    options.queue = 1;
    stepTicks = duration / count;
    frames[0].duration = stepTicks;
    used = 1;
    for (i = 0; i < count; i++) {
        waypoint = (char*)waypoints[i];
        if (waypoint != 0) {
            d3_TransformPoint(waypoint, (float*)(waypoint + 0x4c), frames[used].position);
            frames[used].rotation[0] -= *(float*)(obj + 0x84);
            frames[used].rotation[1] -= *(float*)(obj + 0x88);
            frames[used].rotation[2] -= *(float*)(obj + 0x8c);
            frames[used].position[0] -= *(float*)(obj + 0x4c);
            frames[used].position[1] -= *(float*)(obj + 0x50);
            frames[used].position[2] -= *(float*)(obj + 0x54);
            /* Native413a54 skips the output advance when a waypoint is null. */
            frames[used - 1].duration = stepTicks;
            used++;
        }
    }
    frames[used].duration = 0;
    return d3_CreateObjectAnimation(obj, options, count + 1, frames);
}
