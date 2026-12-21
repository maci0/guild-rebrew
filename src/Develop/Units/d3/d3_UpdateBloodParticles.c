extern int rand(void);

typedef struct {
	float velocity_x;
	float velocity_y;
	float velocity_z;
	int pad0c;
	float position_x;
	float position_y;
	float position_z;
	int pad1c;
	int pad20;
	int pad24;
	int pad28;
	int pad2c;
	int spawn_time;
	int pad34;
	float next_position_x;
	float next_position_y;
	float next_position_z;
	int pad44;
	float point_size;
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
	unsigned char unknown50[4];
} PARTICLE;

typedef struct {
	unsigned char pad00[0x28];
	PARTICLE* items;
#if defined(REBREW_GOLD)
	unsigned char pad2c[0xd0 - 0x2c];
	int count;
	unsigned char padd4[0xe4 - 0xd4];
#else
	unsigned char pad2c[0xd8 - 0x2c];
	int count;
	unsigned char pade0[0xe4 - 0xdc];
#endif
	int initial_point_size;
} PARTICLE_CTX;

/* ADDRESS: GOLDTL 0x0040f9d0 */
/* ADDRESS: GOLDDETL 0x0040e7d0 */
/* ADDRESS: GOLD 0x0040eac0 */
/* ADDRESS: GOLDDE 0x0040eac0 */
void d3_UpdateBloodParticles(PARTICLE_CTX* ctx, int current_time)
{
	int particle_index;

	double elapsed_seconds;

	for (particle_index = 0; particle_index < ctx->count; particle_index++) {

		elapsed_seconds = (unsigned int) (current_time - ctx->items[particle_index].spawn_time) * 0.001;
		ctx->items[particle_index].next_position_x =
			ctx->items[particle_index].position_x + ctx->items[particle_index].velocity_x;
		ctx->items[particle_index].next_position_y =
			ctx->items[particle_index].position_y + ctx->items[particle_index].velocity_y;
		ctx->items[particle_index].next_position_z =
			ctx->items[particle_index].position_z + ctx->items[particle_index].velocity_z;
		ctx->items[particle_index].point_size =
			(elapsed_seconds + elapsed_seconds + ctx->items[particle_index].point_size);
		ctx->items[particle_index].velocity_y = (ctx->items[particle_index].velocity_y - elapsed_seconds);
		if (ctx->items[particle_index].next_position_y < 0.0) {
			ctx->items[particle_index].next_position_x = 0.0f;
			ctx->items[particle_index].next_position_y = 100.0f;
			ctx->items[particle_index].next_position_z = 0.0f;
			ctx->items[particle_index].velocity_x = (rand() * 3.051851e-05f * 0.2 - 0.1);
			ctx->items[particle_index].velocity_y = (0.1 - (rand() * 3.051851e-05f + 1.0) * 0.2);
			ctx->items[particle_index].velocity_z = (-0.5 - ctx->items[particle_index].velocity_y);
			ctx->items[particle_index].spawn_time = current_time;
			ctx->items[particle_index].point_size = *(float*) &ctx->initial_point_size;
		}
		ctx->items[particle_index].position_x = ctx->items[particle_index].next_position_x;
		ctx->items[particle_index].position_y = ctx->items[particle_index].next_position_y;
		ctx->items[particle_index].position_z = ctx->items[particle_index].next_position_z;
		ctx->items[particle_index].alpha =
			(0.0 > ctx->items[particle_index].next_position_y * 1.5 - 20.0
				 ? 0.0
				 : ctx->items[particle_index].next_position_y * 1.5 - 20.0);
	}
}
