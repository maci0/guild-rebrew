#include "Develop/Units/d3/d3_object.h"
#include <math.h>
extern float flt_0_0254;
extern float flt_2_5;
extern float flt_9_81;
extern float flt_neg_2_5;
extern float d3_UnitAxisVectors[3];
extern float d3_BasisUpX;
extern float d3_BasisUpY;
extern float d3_BasisUpZ;
/* ADDRESS: GOLDTL 0x005ea4d0 */
/* ADDRESS: GOLD 0x005dd250 */
/* ADDRESS: GOLDDETL 0x005caff0 */
/* ADDRESS: GOLDDE 0x005dd100 */
int gm_SolveBallisticTrajectory(float *origin, float *target, float *bounds, float *angle, float *bearing, float *speed, float *g, float *h, float *i)
{
    float *velocity;
    float *direction;
    float vector[4];
    float horizontal[4];
    float distance;
    float height;
    float gravity;
    float dt;
    float da;
    float current_speed;
    float current_angle;
    float sn;
    float cs;
    float apex;
    float time;
    float delta;
    int sign;
    int count;

    velocity = g;
    direction = h;
    gravity = flt_9_81;
    dt = (float)((float)(bounds[1] - bounds[0]) * 0.5f);
    da = (bounds[3] - bounds[2]) * 0.5f;
    sign = 0;
    vector[0] = target[0] - origin[0];
    vector[1] = target[1] - origin[1];
    vector[2] = target[2] - origin[2];
    horizontal[0] = vector[0];
    horizontal[1] = 0.0f;
    horizontal[2] = vector[2];
    distance = sqrt(vector[2] * vector[2] + vector[0] * vector[0]);
    d3_NormalizeVector(vector);
    d3_NormalizeVector(horizontal);
    *bearing = d3_WrapYawDelta((int) d3_UnitAxisVectors, (int) vector);
    height = (float)fabs(target[1] - origin[1]) * flt_0_0254;
    distance *= flt_0_0254;
    if (origin[1] > target[1]) sign = 1;
    else if (origin[1] < target[1]) sign = -1;
    current_angle = bounds[3];
    current_speed = bounds[0];
    for (count = 0; count < 16; count++) {
        sn = sin(current_angle);
        cs = cos(current_angle);
        apex = sn * sn * current_speed * current_speed / (gravity + gravity);
        time = (1.0f / gravity) * sn * current_speed;
        if (sign == 1) time += (float)sqrt((apex + height) * (1.0f / gravity) * 2.0f);
        else if (sign == -1) time += (float)sqrt((apex - height) * (1.0f / gravity) * 2.0f);
        delta = time * cs * current_speed - distance;
        if (delta > flt_2_5) {
            if (current_speed > bounds[0]) {
                current_speed -= dt;
                dt *= 0.5f;
            } else if (current_angle > bounds[2]) {
                current_angle -= da;
                da *= 0.5f;
            } else {
                return -1;
            }
        } else if (delta < flt_neg_2_5) {
            if (current_angle < bounds[3]) {
                current_angle += da;
                da *= 0.5f;
            } else if (current_speed < bounds[1]) {
                current_speed += dt;
                dt *= 0.5f;
            } else {
                return -1;
            }
        } else {
            *speed = current_speed;
            *angle = current_angle;
            velocity[0] = horizontal[0];
            velocity[1] = cs * horizontal[1] - sn * horizontal[2];
            velocity[2] = cs * horizontal[2] + sn * horizontal[1];
            direction[0] = d3_BasisUpX;
            direction[1] = cs * d3_BasisUpY - sn * d3_BasisUpZ;
            direction[2] = cs * d3_BasisUpZ + sn * d3_BasisUpY;
            i[0] = direction[2] * velocity[1] - h[1] * velocity[2];
            i[1] = velocity[2] * direction[0] - direction[2] * velocity[0];
            i[2] = h[1] * velocity[0] - velocity[1] * direction[0];
            return 0;
        }
    }
    return -1;
}
