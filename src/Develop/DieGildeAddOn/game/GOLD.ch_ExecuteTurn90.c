/* ADDRESS: GOLD 0x00406e60 */
int __cdecl ch_ExecuteTurn90(void)
{
	typedef struct {
		float x;
		float y;
		float z;
	} Vec3;
	typedef struct {
		int f[32];
	} Order;
	char frame[172];
	char* self;
	char* obj;
	float angle;
	float f1;
	int i1;
	int i2;
	int i3;
	self = *(char**) (frame + 208);
	obj = *(char**) (self + 0x14);
	if (*(int*) (obj + 0x70) == 0 && *(int*) (obj + 0x7c) == 0) {
	}
	else if (*(unsigned char*) (self + 0xf0) == 0) {
		*(int*) (self + 0xc) = -1;
		return;
	}
	if (*(int*) (self + 0xc) == 0) {
		Vec3 vec;
		Vec3 diff;
		Order order;
		angle = (float) *(int*) (self + 0x30) * *(float*) 0x5eb7e0;
		if (*(int*) (self + 0x34) != 0) {
			((int(__cdecl*)(int, void*, Vec3*)) 0x519a0)(*(int*) (obj + 0x34), (void*) 0, &vec);
			angle = -((float(__cdecl*)(void*, Vec3*)) 0x4cb80)((void*) 0, &vec) - angle;
			if (angle > 3.14159265f) {
				angle -= 6.28318548f;
			}
			else if (angle < -3.14159265f) {
				angle += 6.28318548f;
			}
		}
		else {
			*(int*) (self + 0x18) = 0;
			*(float*) (self + 0x1c) = angle;
			*(int*) (self + 0x20) = 0;
			*(int*) (self + 0x18) = *(int*) (*(char**) (obj + 0x34) + 0x84);
			*(float*) (self + 0x1c) = angle + *(float*) (*(char**) (obj + 0x34) + 0x88);
			*(int*) (self + 0x20) = *(int*) (*(char**) (obj + 0x34) + 0x8c);
		}
		if (angle <= 0.2) {
			if (angle < -0.2) {
				*(int*) (obj + 0x70) = ((int(__cdecl*)(char*, char*, int)) 0xffffd640)(obj, (char*) 0x5f1a30, 1);
			}
		}
		else {
			*(int*) (obj + 0x70) = ((int(__cdecl*)(char*, char*, int)) 0xffffd640)(obj, (char*) 0x5f1a18, 1);
		}
		*(unsigned char*) (self + 0xf0) = 1;
		if (*(int*) (obj + 0x70) != 0) {
			int cnt;
			char* base;
			base = *(char**) (*(char**) (obj + 0x70) + 0x68);
			cnt = *(int*) (base + 0x148);
			base = (char*) ((int) *(char**) (base + 0x15c) + ((cnt + cnt * 2) << 6));
			i2 = *(int*) (base - 0x8c);
			i1 = *(int*) (base - 0x90);
			f1 = *(float*) (base - 0x94);
			i3 = *(int*) (base - 0xc0);
			order.f[0] = i3 - 30;
			diff.x = -*(float*) &i2;
			diff.y = angle - *(float*) &i1;
			diff.z = -f1;
			order.f[1] |= 0x1e02;
			*(int*) (obj + 0x78) = ((int(__cdecl*)(int, Vec3, int, Order*)
			) 0x2cf10)(*(int*) (*(char**) (self + 0x14) + 0x34), diff, 2, &order);
			return;
		}
		order.f[0] = 8;
		diff.x = 0.0f;
		diff.y = 0.0f;
		diff.z = 0.0f;
		order.f[1] |= 0x1e02;
		*(int*) (obj + 0x78) = ((int(__cdecl*)(int, Vec3, int, Order*)
		) 0x2cf10)(*(int*) (*(char**) (self + 0x14) + 0x34), diff, 2, &order);
		return;
	}
	else {
	cleanup:
		if (*(char**) (obj + 0x78) != 0 && (*(unsigned char*) (*(char**) (obj + 0x78) + 0x2d) & 0x20) != 0) {
			((int(__cdecl*)(int)) 0x2ccb0)(*(int*) (obj + 0x34));
			*(int*) (obj + 0x78) = 0;
			if (*(int*) (obj + 0x70) == 0) {
				((void(__cdecl*)(char*)) 0xffffd940)(self);
				self = 0;
			}
		}
		if (*(char**) (obj + 0x70) != 0 && (*(unsigned char*) (*(char**) (obj + 0x70) + 0x6d) & 0x20) != 0) {
			((int(__cdecl*)(int, int)) 0x2e8e0)(
				*(int*) (*(char**) (*(char**) (self + 0x14) + 0x34) + 0x1ec) + 0xf4,
				*(int*) (*(char**) (obj + 0x70) + 0x68)
			);
			((int(__cdecl*)(int, char*)) 0x34a00)(*(int*) (*(char**) (self + 0x14) + 0x34), self + 0x18);
			((int(__cdecl*)(int)) 0x2ccb0)(*(int*) (*(char**) (self + 0x14) + 0x34));
			*(int*) (obj + 0x78) = 0;
			((void(__cdecl*)(char*)) 0xffffd940)(self);
			return;
		}
		else if (*(int*) (obj + 0x70) == 0 && *(int*) (obj + 0x78) == 0 && self != 0) {
			((void(__cdecl*)(char*)) 0xffffd940)(self);
		}
		return;
	}
}
