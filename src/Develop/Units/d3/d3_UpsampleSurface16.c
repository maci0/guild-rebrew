/* ADDRESS: GOLD 0x0041f2b0 */
void d3_UpsampleSurface16(unsigned int* destination, unsigned int* source)
{
	unsigned int bits;
	unsigned int rs;
	unsigned int gs;
	unsigned int bs;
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
	unsigned short* input;
	unsigned short* output;
	unsigned short a;
	unsigned short b;
	unsigned short c;
	unsigned short d;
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
	height = end_y - first_y;
	input = (unsigned short*) (source[9] + source[4] * row);
	first_x = 0;
	column = 0;
	if (source[3] <= 0) {
		goto L_52c;
	}
L_e6:
	end_x = destination[3] * (column + 1) / source[3];
	width = end_x - first_x;
	if (column + 1 < source[3]) {
		next_row = (int) source[4] >> 1;
	}
	else {
		next_row = 0;
	}
	next_column = column + (column + 1 < source[3]);
	a = input[column];
	b = input[next_column];
	c = input[next_row + column];
	d = input[next_row + next_column];
	ar = (a & source[0x16]) >> rs;
	ag = (a & source[0x17]) >> gs;
	ab = (a & source[0x18]) >> bs;
	br = (b & source[0x16]) >> rs;
	bg = (b & source[0x17]) >> gs;
	bb = (b & source[0x18]) >> bs;
	cr = (c & source[0x16]) >> rs;
	cg = (c & source[0x17]) >> gs;
	cb = (c & source[0x18]) >> bs;
	dr = (d & source[0x16]) >> rs;
	dg = (d & source[0x17]) >> gs;
	db = (d & source[0x18]) >> bs;
	dlr = cr - ar;
	dlg = cg - ag;
	dlb = cb - ab;
	drr = dr - br;
	drg = dg - bg;
	drb = db - bb;
	lr = 0;
	lg = 0;
	lb = 0;
	rr = 0;
	rg = 0;
	rb = 0;
	y = 0;
	if (height <= 0) {
		goto L_503;
	}
L_330:
	left_r = ar + lr / height;
	left_g = ag + lg / height;
	left_b = ab + lb / height;
	right_r = br + rr / height;
	right_g = bg + rg / height;
	right_b = bb + rb / height;
	dxr = right_r - left_r;
	dxg = right_g - left_g;
	dxb = right_b - left_b;
	xr = 0;
	xg = 0;
	xb = 0;
	output = (unsigned short*) (destination[9] + destination[4] * (first_y + y)) + first_x;
	x = width;
	if (width <= 0) {
		goto L_495;
	}
L_400:
	*output++ = (unsigned short) (((left_b + xb / width) << bs) | ((left_g + xg / width) << gs) |
								  ((left_r + xr / width) << rs));
	xr += dxr;
	xg += dxg;
	xb += dxb;
	x--;
	if (x != 0) {
		goto L_400;
	}
L_495:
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
L_503:
	first_x = end_x;
	column++;
	if (column < source[3]) {
		goto L_e6;
	}
L_52c:
	row++;
	if (row < source[2]) {
		goto L_82;
	}
L_53b:;
L_82:
	first_y = end_y;
}

/* Inferred: interpolation of 24-bit surface pixels. */
/* ADDRESS: GOLD 0x0041f800 */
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
	row = 0;
	if (source[2] <= 0) {
		goto L_3f2;
	}
L_29:
	end_y = destination[2] * (row + 1) / source[2];
	height = end_y - first_y;
	input = (unsigned char*) (source[9] + source[4] * row);
	first_x = 0;
	column = 0;
	if (source[3] <= 0) {
		goto L_3e5;
	}
L_8a:
	end_x = destination[3] * (column + 1) / source[3];
	width = end_x - first_x;
	if (column + 1 < source[3]) {
		next_row = (int) source[4] >> 1;
	}
	else {
		next_row = 0;
	}
	next_column = column + (column + 1 < source[3]);
	ar = input[3 * column + 0];
	ag = input[3 * column + 1];
	ab = input[3 * column + 2];
	br = input[3 * next_column + 0];
	bg = input[3 * next_column + 1];
	bb = input[3 * next_column + 2];
	cr = input[next_row + 3 * column + 0];
	cg = input[next_row + 3 * column + 1];
	cb = input[next_row + 3 * column + 2];
	dr = input[next_row + 3 * next_column + 0];
	dg = input[next_row + 3 * next_column + 1];
	db = input[next_row + 3 * next_column + 2];
	dlr = cr - ar;
	dlg = cg - ag;
	dlb = cb - ab;
	drr = dr - br;
	drg = dg - bg;
	drb = db - bb;
	lr = 0;
	lg = 0;
	lb = 0;
	rr = 0;
	rg = 0;
	rb = 0;
	y = 0;
	if (height <= 0) {
		goto L_334;
	}
L_1f9:
	left_r = ar + lr / height;
	left_g = ag + lg / height;
	left_b = ab + lb / height;
	right_r = br + rr / height;
	right_g = bg + rg / height;
	right_b = bb + rb / height;
	dxr = right_r - left_r;
	dxg = right_g - left_g;
	dxb = right_b - left_b;
	xr = 0;
	xg = 0;
	xb = 0;
	output = (unsigned char*) (destination[9] + destination[4] * (first_y + y)) + 3 * first_x;
	x = width;
	if (width <= 0) {
		goto L_334;
	}
L_2ce:
	output += 3;
	output[-3] = (unsigned char) (left_r + xr / width);
	output[-2] = (unsigned char) (left_g + xg / width);
	output[-1] = (unsigned char) (left_b + xb / width);
	xr += dxr;
	xg += dxg;
	xb += dxb;
	x--;
	if (x != 0) {
		goto L_2ce;
	}
L_334:
	lr += dlr;
	lg += dlg;
	lb += dlb;
	rr += drr;
	rg += drg;
	rb += drb;
	y++;
	if (y < height) {
		goto L_1f9;
	}
L_3b3:
	first_x = end_x;
	column++;
	if (column < source[3]) {
		goto L_83;
	}
L_3e5:
	row++;
	if (row < source[2]) {
		goto L_22;
	}
L_3f2:
	first_y = end_y;
	return;
L_22:
	first_y = end_y;
	goto L_29;
L_83:
	goto L_8a;
}

/* Inferred: interpolation of masked 32-bit surface pixels. */
/* ADDRESS: GOLD 0x0041fc00 */
void d3_UpsampleSurface32(unsigned int* destination, unsigned int* source)
{
	unsigned int bits;
	unsigned int rs;
	unsigned int gs;
	unsigned int bs;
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
	unsigned int* input;
	unsigned int* output;
	unsigned int a;
	unsigned int b;
	unsigned int c;
	unsigned int d;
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
	height = end_y - first_y;
	input = (unsigned int*) (source[9] + source[4] * row);
	first_x = 0;
	column = 0;
	if (source[3] <= 0) {
		goto L_52c;
	}
L_e6:
	end_x = destination[3] * (column + 1) / source[3];
	width = end_x - first_x;
	if (column + 1 < source[3]) {
		next_row = (int) source[4] >> 1;
	}
	else {
		next_row = 0;
	}
	next_column = column + (column + 1 < source[3]);
	a = input[column];
	b = input[next_column];
	c = input[next_row + column];
	d = input[next_row + next_column];
	ar = (a & source[0x16]) >> rs;
	ag = (a & source[0x17]) >> gs;
	ab = (a & source[0x18]) >> bs;
	br = (b & source[0x16]) >> rs;
	bg = (b & source[0x17]) >> gs;
	bb = (b & source[0x18]) >> bs;
	cr = (c & source[0x16]) >> rs;
	cg = (c & source[0x17]) >> gs;
	cb = (c & source[0x18]) >> bs;
	dr = (d & source[0x16]) >> rs;
	dg = (d & source[0x17]) >> gs;
	db = (d & source[0x18]) >> bs;
	dlr = cr - ar;
	dlg = cg - ag;
	dlb = cb - ab;
	drr = dr - br;
	drg = dg - bg;
	drb = db - bb;
	lr = 0;
	lg = 0;
	lb = 0;
	rr = 0;
	rg = 0;
	rb = 0;
	y = 0;
	if (height <= 0) {
		goto L_503;
	}
L_330:
	left_r = ar + lr / height;
	left_g = ag + lg / height;
	left_b = ab + lb / height;
	right_r = br + rr / height;
	right_g = bg + rg / height;
	right_b = bb + rb / height;
	dxr = right_r - left_r;
	dxg = right_g - left_g;
	dxb = right_b - left_b;
	xr = 0;
	xg = 0;
	xb = 0;
	output = (unsigned int*) (destination[9] + destination[4] * (first_y + y)) + first_x;
	x = width;
	if (width <= 0) {
		goto L_495;
	}
L_400:
	*output++ =
		(unsigned int) (((left_b + xb / width) << bs) | ((left_g + xg / width) << gs) | ((left_r + xr / width) << rs));
	xr += dxr;
	xg += dxg;
	xb += dxb;
	x--;
	if (x != 0) {
		goto L_400;
	}
L_495:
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
L_503:
	first_x = end_x;
	column++;
	if (column < source[3]) {
		goto L_e6;
	}
L_52c:
	row++;
	if (row < source[2]) {
		goto L_82;
	}
L_53b:;
L_82:
	first_y = end_y;
}
