/* ADDRESS: GOLDTL 0x00408270 */
/* ADDRESS: GOLDDETL 0x00407410 */
/* ADDRESS: GOLDDE 0x004076e0 */
int ch_WorldToGridCoordinates(float* grid_origin, float* world_position, int* out_grid_x, int* out_grid_z)
{
	float position_delta[4];
	float inverse_cell_size;

	position_delta[0] = world_position[0] - grid_origin[0];
	position_delta[2] = world_position[2] - grid_origin[2];
	inverse_cell_size = 1.0f / grid_origin[4];
	position_delta[0] = inverse_cell_size * position_delta[0];
	position_delta[2] = inverse_cell_size * position_delta[2];
	*out_grid_x = (position_delta[0] + 0.5);
	*out_grid_z = (position_delta[2] + 0.5);
	return 1;
}
