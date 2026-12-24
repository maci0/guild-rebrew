/* Resample a square byte image with Hermite interpolation.
 * The power-of-two image size is both the row stride and wrap modulus. */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(interpolated_height) MIN(255.0f, MAX(interpolated_height, 0.0f))

/* ADDRESS: GOLDTL 0x00441f90 */
void d3_ResampleHeightMapRegion(
	unsigned char* pixels,
	int image_size,
	int first_column,
	int first_row,
	int region_size,
	int sample_spacing
)
{
	int column_limit;
	int row_limit;
	int wrap_mask;
	int start_column;
	int start_row;
	int column;
	int next_column;
	int row;
	float parameter_step;

	if (sample_spacing == 1) {
		return;
	}
	column_limit = MIN(image_size, MAX(first_column + region_size, 0));
	row_limit = MIN(image_size, MAX(first_row + region_size, 0));
	parameter_step = 1.0f / (float) sample_spacing;
	wrap_mask = image_size - 1;
	start_column = first_column;
	while (start_column + sample_spacing <= 0) {
		start_column += sample_spacing;
	}
	start_row = first_row;
	while (start_row + sample_spacing <= 0) {
		start_row += sample_spacing;
	}
	for (column = start_column; column < column_limit; column += sample_spacing) {
		if (column >= 0) {
			for (row = start_row; row < row_limit; row += sample_spacing) {
				float parameter;
				float start_height;
				float end_height;
				float start_tangent;
				float end_tangent;
				int offset;
				int wrapped_row;
				int next_wrapped_row;

				wrapped_row = row & wrap_mask;
				next_wrapped_row = (row + sample_spacing) & wrap_mask;
				start_height = pixels[wrapped_row * image_size + column];
				end_height = pixels[next_wrapped_row * image_size + column];
				start_tangent = pixels[((wrapped_row + sample_spacing) & wrap_mask) * image_size + column] -
								pixels[((wrapped_row - sample_spacing) & wrap_mask) * image_size + column];
				end_tangent = pixels[((next_wrapped_row + sample_spacing) & wrap_mask) * image_size + column] -
							  pixels[((next_wrapped_row - sample_spacing) & wrap_mask) * image_size + column];
				for (offset = 1, parameter = parameter_step; offset < sample_spacing;
					 offset++, parameter += parameter_step) {
					if (row + offset >= image_size) {
						break;
					}
					if (row + offset >= 0) {
						pixels[(row + offset) * image_size + column] = (unsigned char) CLAMP(
							d3_EvalHermiteSpline(start_height, end_height, start_tangent, end_tangent, parameter)
						);
					}
				}
			}
		}
	}
	for (row = MAX(start_row, 0); row < row_limit; row++) {
		for (column = start_column; column < column_limit; column = next_column) {
			float parameter;
			float start_height;
			float end_height;
			float start_tangent;
			float end_tangent;
			int offset;
			int wrapped_column;
			int next_wrapped_column;

			wrapped_column = column & wrap_mask;
			next_column = column + sample_spacing;
			next_wrapped_column = next_column & wrap_mask;
			start_height = pixels[row * image_size + wrapped_column];
			end_height = pixels[row * image_size + (next_column & wrap_mask)];
			start_tangent = pixels[row * image_size + ((wrapped_column + sample_spacing) & wrap_mask)] -
							pixels[row * image_size + ((wrapped_column - sample_spacing) & wrap_mask)];
			end_tangent = pixels[row * image_size + ((next_wrapped_column + sample_spacing) & wrap_mask)] -
						  pixels[row * image_size + ((next_wrapped_column - sample_spacing) & wrap_mask)];
			for (offset = 1, parameter = parameter_step; offset < sample_spacing;
				 offset++, parameter += parameter_step) {
				if (column + offset >= image_size) {
					break;
				}
				if (column + offset >= 0) {
					pixels[row * image_size + column + offset] = (unsigned char) CLAMP(
						d3_EvalHermiteSpline(start_height, end_height, start_tangent, end_tangent, parameter)
					);
				}
			}
		}
	}
}
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#pragma data_seg(".text")
