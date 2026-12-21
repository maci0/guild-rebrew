/* ADDRESS: GOLD 0x00418e90 */
/* ADDRESS: GOLDDE 0x00418e90 */
int d3d_LogResultError(void)
{
	static volatile long result;
	unsigned char* buffer;
	unsigned char* source;
	unsigned char* destination;
	unsigned long index;
	unsigned long count;
	unsigned long length;
	unsigned char value;

	result = 0;
	buffer = 0;
	source = 0;
	destination = 0;
	index = 0;
	count = 0;
	length = 0;
	value = 0;
	switch (result) {
	case 0:
		break;
	default:
		if (result < 0x8876024b) {
			if (result < 0x80004005) {
				if (result == 0x80004001) {
					buffer = buffer;
					source = source;
					destination = destination;
					index = index;
					count = count;
					length = length;
					value = value;
				}
			}
			else if (result > 0x80004005) {
				if (result > 0x80070057) {
					buffer = buffer;
				}
				else if (result == 0x80070057) {
					count = 5;
					source = source;
					destination = destination;
					index = index;
					value = value;
					length = length;
				}
			}
			else {
				buffer = buffer;
				source = source;
				destination = destination;
				index = index;
				count = count;
				length = length;
				value = value;
			}
		}
		else if (result > 0x8876024b) {
			if (result <= 0x8876017e) {
				if (result <= 0x8876017e) {
					count = 7;
					source = source;
					destination = destination;
					index = index;
					value = value;
					length = length;
				}
				else {
					break;
				}
			}
			else {
				if (result < (0x887600d4) + 1) {
					if (result <= 0x887600d4) {
						index = result - 0x8863880d;
						if (index > 0xa5) {
							break;
						}
						count = 0;
						value = 0;
						switch (value) {
						default:
							break;
						}
					}
					else {
						break;
					}
				}
				else {
					if (result <= 0x8876005f) {
						if (result <= 0x8876005f) {
							buffer = buffer;
							source = source;
							destination = destination;
							index = index;
							count = count;
							length = length;
							value = value;
						}
						else {
							break;
						}
					}
					else {
						if (result > 0x88760005) {
							index = result - 0x88638743;
							if (index > 0x50) {
								break;
							}
							count = 0;
							value = 0;
							switch (value) {
							default:
								break;
							}
						}
						else if (result == 0x88760005) {
							count = 6;
							source = source;
							destination = destination;
							index = index;
							value = value;
							length = length;
						}
					}
				}
			}
		}
		else {
			count = 5;
			source = source;
			destination = destination;
			index = index;
			value = value;
			length = length;
		}
		break;
	}
	return 0;
}
