/* ADDRESS: GOLD 0x0041f2b0 */
/* ADDRESS: GOLDDE 0x0041f2b0 */
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source)
{
	unsigned int bits;
	unsigned int gs;
	unsigned int bs;
	unsigned int rs;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int row;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned short* input;
	unsigned short* output;
	unsigned int ar, ag, ab, br, bg, bb, cr, cg, cb, dr, dg, db;
	unsigned int lr, lg, lb, rr, rg, rb;
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int xr, xg, xb;
	unsigned int dlr, dlg, dlb, drr, drg, drb;
	unsigned int dxr, dxg, dxb;
	unsigned int y;
	unsigned int x;
	rs = 0;
	bits = source[0x16];
	if (bits & 1) {
		goto L_25;
	}
	do {
		bits >>= 1;
		rs++;
	} while (!(bits & 1));
L_25:
	if (bits) {
		do {
			bits >>= 1;
		} while (bits);
	}
L_2d:
	gs = 0;
	bits = source[0x17];
	if (bits & 1) {
		goto L_45;
	}
	do {
		bits >>= 1;
		gs++;
	} while (!(bits & 1));
L_45:
	if (bits) {
		do {
			bits >>= 1;
		} while (bits);
	}
L_4d:
	bs = 0;
	bits = source[0x18];
	if (bits & 1) {
		goto L_65;
	}
	do {
		bits >>= 1;
		bs++;
	} while (!(bits & 1));
L_65:
	if (bits) {
		do {
			bits >>= 1;
		} while (bits);
	}
	row = 0;
	first_y = 0;
	for (; row < source[2]; row++) {
		end_y = destination[2] * (row + 1) / source[2];
		first_x = 0;
		input = (unsigned short*) (source[9] + source[4] * row);
		end_y = destination[2] * (row + 1) / source[2];
		height = end_y - first_y;
		for (column = 0; column < source[3]; column++) {
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			next_column = (column + 1 < source[3]);
			if (row + 1 < source[2]) {
				next_row = (int) source[4] >> 1;
			}
			else {
				next_row = 0;
			}
			ar = (input[column] & source[0x16]) >> rs;
			ag = (input[column] & source[0x17]) >> gs;
			ab = (input[column] & source[0x18]) >> bs;
			br = (input[next_column + column] & source[0x16]) >> rs;
			bg = (input[next_column + column] & source[0x17]) >> gs;
			bb = (input[next_column + column] & source[0x18]) >> bs;
			cr = (input[next_row + column] & source[0x16]) >> rs;
			cg = (input[next_row + column] & source[0x17]) >> gs;
			cb = (input[next_row + column] & source[0x18]) >> bs;
			dr = (input[next_row + next_column + column] & source[0x16]) >> rs;
			dg = (input[next_row + next_column + column] & source[0x17]) >> gs;
			db = (input[next_row + next_column + column] & source[0x18]) >> bs;
			y = 0;
			if (height <= 0) {
				goto L_503;
			}
			drb = db - bb;
			drg = dg - bg;
			rb = 0;
			lb = 0;
			rg = 0;
			rr = 0;
			drr = dr - br;
			dlg = cg - ag;
			dlb = cb - ab;
			dlr = cr - ar;
			lr = 0;
			lg = 0;
		L_330:
			if (y >= height) {
				goto L_503;
			}
			{
				left_r = ar + lr / height;
				left_g = ag + lg / height;
				left_b = ab + lb / height;
				right_r = br + rr / height;
				right_g = bg + rg / height;
				right_b = bb + rb / height;
				output = (unsigned short*) (destination[9] + destination[4] * (first_y + y));
				dxr = right_r - left_r;
				dxg = right_g - left_g;
				dxb = right_b - left_b;
				x = width;
				if (width > 0) {
					xb = 0;
					xg = 0;
					xr = 0;
					output += first_x;
				L_400:
					*output++ = (unsigned short) (((left_b + xb / width) << bs) | ((left_g + xg / width) << gs) |
												  ((left_r + xr / width) << rs));
					xb += dxb;
					xg += dxg;
					xr += dxr;
					x--;
					if (x != 0) {
						goto L_400;
					}
				}
				lr += dlr;
				lg += dlg;
				lb += dlb;
				rr += drr;
				rg += drg;
				rb += drb;
				y++;
				if (y < height) {
					goto L_330;
				}
			}
		L_503:
			first_x = end_x;
		}
		first_y = end_y;
	}
}

/* Inferred: interpolation of 24-bit surface pixels. */
/* ADDRESS: GOLD 0x0041f800 */
/* ADDRESS: GOLDDE 0x0041f800 */
void d3_UpsampleSurface24(unsigned int* destination, unsigned int* source)
{
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int first_x;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned char* input;
	unsigned char* output;
	unsigned int ar, ag, ab, br, bg, bb, cr, cg, cb, dr, dg, db;
	unsigned int lr, lg, lb, rr, rg, rb;
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int xr, xg, xb;
	unsigned int dlr, dlg, dlb, drr, drg, drb;
	unsigned int dxr, dxg, dxb;
	unsigned int y;
	unsigned int x;
	first_y = 0;
	for (row = 0; row < source[2]; row++) {
		end_y = destination[2] * (row + 1) / source[2];
		height = end_y - first_y;
		input = (unsigned char*) (source[9] + source[4] * row);
		first_x = 0;
		for (column = 0; column < source[3]; column++) {
			end_x = destination[3] * (column + 1) / source[3];
			width = end_x - first_x;
			next_column = (column + 1 < source[3]);
			if (row + 1 < source[2]) {
				next_row = (int) source[4] >> 1;
			}
			else {
				next_row = 0;
			}
			ar = input[3 * column + 0];
			ag = input[3 * column + 1];
			ab = input[3 * column + 2];
			br = input[3 * (column + next_column) + 0];
			bg = input[3 * (column + next_column) + 1];
			bb = input[3 * (column + next_column) + 2];
			cr = input[next_row + 3 * column + 0];
			cg = input[next_row + 3 * column + 1];
			cb = input[next_row + 3 * column + 2];
			dr = input[next_row + 3 * (column + next_column) + 0];
			dg = input[next_row + 3 * (column + next_column) + 1];
			db = input[next_row + 3 * (column + next_column) + 2];
			y = 0;
			if (height <= 0) {
				goto L_503;
			}
			drr = dr - br;
			drg = dg - bg;
			drb = db - bb;
			dlb = cb - ab;
			dlg = cg - ag;
			lb = 0;
			rr = 0;
			rg = 0;
			rr = 0;
			rb = 0;
			lg = 0;
			dlr = cr - ar;
			lr = 0;
			for (; y < height; y++) {
				left_b = ab + lb / height;
				left_g = ag + lg / height;
				left_r = ar + lr / height;
				right_r = br + rr / height;
				right_g = bg + rg / height;
				right_b = bb + rb / height;
				output = (unsigned char*) (destination[9] + destination[4] * (first_y + y)) + 3 * first_x + 2;
				if (width > 0) {
					xb = 0;
					dxb = right_b - left_b;
					dxr = right_r - left_r;
					dxg = right_g - left_g;
					xr = 0;
					xg = 0;
					x = width;
					do {
						output[-2] = (unsigned char) (left_r + xr / width);
						output[-1] = (unsigned char) (left_g + xg / width);
						output[0] = (unsigned char) (left_b + xb / width);
						xr += dxr;
						output += 3;
						xb += dxb;
						xg += dxg;
						x--;
					} while (x != 0);
				}
				lr += dlr;
				lb += dlb;
				lg += dlg;
				rr += drr;
				rb += drb;
				rg += drg;
			}
		L_503:
			first_x = end_x;
		}
		first_y = end_y;
	}
	return;
}

/* Inferred: interpolation of masked 32-bit surface pixels. */
/* ADDRESS: GOLD 0x0041fc00 */
/* ADDRESS: GOLDDE 0x0041fc00 */
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source)
{
	unsigned int bits;
	unsigned int gs;
	unsigned int bs;
	unsigned int row;
	unsigned int column;
	unsigned int first_y;
	unsigned int end_y;
	unsigned int rs = 0;
	unsigned int first_x = 0;
	unsigned int end_x;
	unsigned int width;
	unsigned int height;
	unsigned int next_row;
	unsigned int next_column;
	unsigned int* input;
	unsigned int* output;
	unsigned int ar, ag, ab, br, bg, bb, cr, cg, cb, dr, dg, db;
	unsigned int lr, lg, lb, rr, rg, rb;
	unsigned int left_r, left_g, left_b, right_r, right_g, right_b;
	unsigned int xr, xg, xb;
	unsigned int dlr, dlg, dlb, drr, drg, drb;
	unsigned int dxr, dxg, dxb;
	unsigned int y;
	unsigned int x;
	rs = 0;
	bits = source[0x16];
	if (bits & 1) {
		goto L_25;
	}
	do {
		bits >>= 1;
		rs++;
	} while (!(bits & 1));
L_25:
	if (bits) {
		do {
			bits >>= 1;
		} while (bits);
	}
L_2d:
	gs = 0;
	bits = source[0x17];
	if (bits & 1) {
		goto L_45;
	}
	do {
		bits >>= 1;
		gs++;
	} while (!(bits & 1));
L_45:
	if (bits) {
		do {
			bits >>= 1;
		} while (bits);
	}
L_4d:
	bs = 0;
	bits = source[0x18];
	if (bits & 1) {
		goto L_65;
	}
	do {
		bits >>= 1;
		bs++;
	} while (!(bits & 1));
L_65:
	if (bits) {
		do {
			bits >>= 1;
		} while (bits);
	}
	first_y = 0;
	row = 0;
	if (source[2] <= 0) {
		goto L_53b;
	}
L_86:
	end_y = destination[2] * (row + 1) / source[2];
	input = (unsigned int*) (source[9] + source[4] * row);
	height = end_y - first_y;
	first_x = 0;
	column = 0;
	if (source[3] <= 0) {
		goto L_52c;
	}
L_e6:
	end_x = destination[3] * (column + 1) / source[3];
	width = end_x - first_x;
	next_column = (column + 1 < source[3]);
	if (row + 1 < source[2]) {
		next_row = (int) source[4] >> 1;
	}
	else {
		next_row = 0;
	}
	ar = (input[column] & source[0x16]) >> rs;
	ag = (input[column] & source[0x17]) >> gs;
	ab = (input[column] & source[0x18]) >> bs;
	br = (input[next_column + column] & source[0x16]) >> rs;
	bg = (input[next_column + column] & source[0x17]) >> gs;
	bb = (input[next_column + column] & source[0x18]) >> bs;
	cr = (input[next_row + column] & source[0x16]) >> rs;
	cg = (input[next_row + column] & source[0x17]) >> gs;
	cb = (input[next_row + column] & source[0x18]) >> bs;
	dr = (input[next_row + next_column + column] & source[0x16]) >> rs;
	dg = (input[next_row + next_column + column] & source[0x17]) >> gs;
	db = (input[next_row + next_column + column] & source[0x18]) >> bs;
	y = 0;
	if (height <= 0) {
		goto L_503;
	}
	drg = dg - bg;
	rb = 0;
	drb = db - bb;
	drr = dr - br;
	dlb = cb - ab;
	rr = 0;
	dlr = cr - ar;
	rg = 0;
	dlg = cg - ag;
	lg = 0;
	lr = 0;
	lb = 0;
L_330:
	left_r = ar + lr / height;
	left_g = ag + lg / height;
	left_b = ab + lb / height;
	left_g = ag + lg / height;
	right_r = br + rr / height;
	right_g = bg + rg / height;
	right_b = bb + rb / height;
	output = (unsigned int*) (destination[9] + destination[4] * (first_y + y));
	x = width;
	dxg = right_g - left_g;
	dxb = right_b - left_b;
	dxr = right_r - left_r;
	if (width <= 0) {
		goto L_495;
	}
	xr = 0;
	xg = 0;
	xb = 0;
	output += first_x;
L_400:
	*output++ =
		(unsigned int) (((left_b + xb / width) << bs) | ((left_g + xg / width) << gs) | ((left_r + xr / width) << rs));
	xb += dxb;
	xg += dxg;
	xr += dxr;
	x--;
	if (x != 0) {
		goto L_400;
	}
L_495:
	lg += dlg;
	rr += drr;
	lb += dlb;
	y++;
	rg += drg;
	rb += drb;
	lr += dlr;
	if (y < height) {
		goto L_330;
	}
L_503:
	column++;
	first_x = end_x;
	if (column < source[3]) {
		goto L_d6;
	}
L_52c:
	row++;
	if (row < source[2]) {
		goto L_82;
	}
	goto L_53b;
L_82:
	first_y = end_y;
	goto L_86;
L_53b:
	return;
L_d6:
	goto L_e6;
}
