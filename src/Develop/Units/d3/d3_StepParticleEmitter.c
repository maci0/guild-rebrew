#include <math.h>
#include <stdlib.h>

#include "Develop/Units/d3/d3_particle_emitter.h"
#define STRIDE_453D80 0x54
#define RAND_UNIT_453D80 0.000030518f
#define TWO_PI_F_453D80 6.2831855f
#define TWO_PI_D_453D80 6.283185307179586
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Emitter update: integrate every particle slot by the elapsed time, retire
   expired slots, replenish the pool up to the wanted count and write the
   transformed positions. Returns 0 once the slot budget is filled. */
/* ADDRESS: GOLDTL 0x00453d80 */
/* ADDRESS: GOLDDE 0x00449630 */
unsigned char __cdecl d3_StepParticleEmitter(void* emitterArg, unsigned int tick)
{
	D3_PARTICLE_EMITTER* emitter;
	char* particle;
	int i;
	int cnt;
	int n;
	int wanted;
	int age;
	float dt;
	float fade;
	float r;
	float s1;
	float s2;
	float s3;
	float s4;
	float s[4];
	float t;
	float u;
	float v;
	float w;
	float x;
	float y;
	float z;

	emitter = emitterArg;
	cnt = 1;
	if (emitter->f_24.s32 == tick) {
		return 1;
	}
	if (emitter->f_d4 & 0x80) {
		wanted = (int) ((float) emitter->f_d8 * emitter->f_b4);
	} else {
		wanted = emitter->f_d8;
	}
	if (emitter->f_dc != 0 &&
		*(unsigned char*) (emitter->f_dc + 0x5c) > 0) {
		cnt = *(unsigned char*) (emitter->f_dc + 0x5c);
	}
	emitter->f_38 = 1.0f / (float) emitter->f_c4;
	emitter->f_3c = 1.0f /
		(float) (emitter->f_cc - emitter->f_c8);
	particle = emitter->f_28.p;
	n = 0;
	i = 0;
	while (i < emitter->f_d8) {
		if (!(*(unsigned char*) (particle + 0x51) & 1)) {
			if (n < wanted &&
				(!(emitter->f_d4 & 0x80) ||
					emitter->f_d5 & 2)) {
				n++;
				*(float*) (particle + 0x10) = TWO_PI_F_453D80 *
					((float) rand() * RAND_UNIT_453D80);
				*(float*) (particle + 0x14) = TWO_PI_F_453D80 *
					((float) rand() * RAND_UNIT_453D80);
				*(float*) (particle + 0x18) = TWO_PI_F_453D80 *
					((float) rand() * RAND_UNIT_453D80);
				*(float*) (particle + 0x1c) = TWO_PI_F_453D80 *
					((float) rand() * RAND_UNIT_453D80);
				*(float*) (particle + 0x0c) = TWO_PI_F_453D80 *
					((float) rand() * RAND_UNIT_453D80);
				*(unsigned char*) (particle + 0x50) = (unsigned char) (i % cnt);
				*(unsigned char*) (particle + 0x4e) = (unsigned char) (rand() &
					emitter->f_d0.u8[3]) +
					emitter->f_d0.u8[2];
				*(unsigned char*) (particle + 0x4d) = (unsigned char) (rand() &
					emitter->f_d0.u8[3]) +
					emitter->f_d0.u8[1];
				*(unsigned char*) (particle + 0x4c) = (unsigned char) (rand() &
					emitter->f_d0.u8[3]) +
					emitter->f_d0.u8[0];
				*(unsigned char*) (particle + 0x4f) = 0;
				*(unsigned int*) (particle + 0x30) = tick;
				s[0] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				s[1] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				s[2] = 2.0f * ((float) rand() * RAND_UNIT_453D80) - 1.0f;
				*(float*) (particle + 0x20) = s[0] * emitter->f_68;
				*(float*) (particle + 0x24) = s[1] * emitter->f_6c;
				*(float*) (particle + 0x28) = s[2] * emitter->f_70;
				if (emitter->f_d4 & 0x40) {
					r = (float) rand() * RAND_UNIT_453D80;
					*(int*) (particle + 0x34) = (int) (
						(float) (unsigned int) tick -
						r * (float) emitter->f_cc);
				} else {
					*(unsigned int*) (particle + 0x34) = tick;
				}
				*(float*) (particle) = (float) rand() * RAND_UNIT_453D80;
				*(float*) (particle + 4) = (float) rand() * RAND_UNIT_453D80;
				*(float*) (particle + 8) = (float) rand() * RAND_UNIT_453D80;
				*(float*) (particle) *= emitter->f_8c;
				*(float*) (particle + 4) *= emitter->f_90;
				*(float*) (particle + 8) *= emitter->f_94;
				*(unsigned char*) (particle + 0x51) |= 1;
			}
		} else {
			dt = (float) (unsigned int) (tick - *(unsigned int*) (particle + 0x30));
			if (dt > 150.0f) {
				*(unsigned int*) (particle + 0x34) +=
					tick - *(unsigned int*) (particle + 0x30);
				dt = 0.0f;
			}
			*(unsigned int*) (particle + 0x30) = tick;
			if (emitter->f_d4 & 0x1f) {
				*(unsigned char*) (particle + 0x50) = (unsigned char) (
					(int) (tick - *(unsigned int*) (particle + 0x34)) /
					(emitter->f_d4 & 0x1f) % cnt);
			}
			*(float*) (particle + 0x10) += dt * emitter->f_58;
			*(float*) (particle + 0x14) += dt * emitter->f_5c;
			*(float*) (particle + 0x18) += dt * emitter->f_60;
			*(float*) (particle + 0x1c) += dt * emitter->f_64;
			t = *(float*) (particle + 0x10) = (float) fmod(*(float*) (particle + 0x10),
				TWO_PI_D_453D80);
			u = *(float*) (particle + 0x14) = (float) fmod(*(float*) (particle + 0x14),
				TWO_PI_D_453D80);
			v = *(float*) (particle + 0x18) = (float) fmod(*(float*) (particle + 0x18),
				TWO_PI_D_453D80);
			w = *(float*) (particle + 0x1c) = (float) fmod(*(float*) (particle + 0x1c),
				TWO_PI_D_453D80);
			*(float*) (particle + 0x0c) = (float) fmod(
				*(float*) (particle + 0x0c) + dt * emitter->f_bc,
				TWO_PI_D_453D80);
			*(float*) (particle) += dt * emitter->f_98;
			*(float*) (particle + 4) += dt * emitter->f_9c;
			*(float*) (particle + 8) += dt * emitter->f_a0;
			s[0] = emitter->f_80 + *(float*) (particle);
			s[1] = emitter->f_84 + *(float*) (particle + 4);
			s[2] = emitter->f_88 + *(float*) (particle + 8);
			*(float*) (particle + 0x20) += dt * s[0];
			*(float*) (particle + 0x24) += dt * s[1];
			*(float*) (particle + 0x28) += dt * s[2];
			s[0] = (float) sin(t);
			s[1] = (float) sin(u);
			s[2] = (float) sin(v);
			s[3] = (float) sin(w);
			*(float*) (particle + 0x38) = emitter->f_48 * s[0] +
				*(float*) (particle + 0x20);
			*(float*) (particle + 0x3c) = emitter->f_4c * s[1] +
				*(float*) (particle + 0x24);
			*(float*) (particle + 0x40) = emitter->f_50 * s[2] +
				*(float*) (particle + 0x28);
			*(float*) (particle + 0x48) = emitter->f_54 * s[3] +
				emitter->f_e4.f32;
			*(float*) (particle + 0x44) = emitter->f_b8 *
				(float) sin(*(float*) (particle + 0x0c)) + emitter->f_c0;
			if ((emitter->f_b0.f32 < 0.0f &&
					*(float*) (particle + 0x40) < emitter->f_b0.f32) ||
				(emitter->f_b0.f32 > 0.0f &&
					*(float*) (particle + 0x40) > emitter->f_b0.f32)) {
				*(int*) (particle + 0x40) = emitter->f_b0.s32;
				*(float*) (particle) *= emitter->f_a4;
				*(float*) (particle + 4) *= emitter->f_a8;
				*(float*) (particle + 8) *= emitter->f_ac;
			}
			age = (int) (tick - *(unsigned int*) (particle + 0x34));
			if (age < emitter->f_c4) {
				fade = 1.0f - (float) (emitter->f_c4 - age) *
					emitter->f_38;
				*(char*) (particle + 0x4f) = (char) MAX(0.0f, MIN(255.0f,
					fade * *(float*) (particle + 0x44)));
			} else if (age < emitter->f_c8) {
				*(char*) (particle + 0x4f) = (char) MAX(0.0f, MIN(255.0f,
					*(float*) (particle + 0x44)));
			} else if (age < emitter->f_cc) {
				fade = (float) (emitter->f_cc - age) *
					emitter->f_3c;
				*(char*) (particle + 0x4f) = (char) MAX(0.0f, MIN(255.0f,
					fade * *(float*) (particle + 0x44)));
			} else {
				*(unsigned char*) (particle + 0x51) &= 0xfe;
				(emitter->f_20.s32)++;
			}
		}
		i++;
		particle += STRIDE_453D80;
	}
	if (emitter->f_d4 & 0x20) {
		emitter->f_d4 &= 0xdf;
	}
	if (emitter->f_d5 & 2) {
		emitter->f_d5 &= 0xfd;
	}
	emitter->f_24.u32 = tick;
	return (emitter->f_d5 & 1) &&
		emitter->f_20.s32 >= wanted ? 0 : 1;
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")

