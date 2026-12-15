#ifndef CM_MARKET_SLOT_DELTA_H
#define CM_MARKET_SLOT_DELTA_H

typedef struct CM_MARKET_SLOT {
	unsigned short slot_id;
	char pad2[0xe];
	int unknown_10;
	int unknown_14;
	int unknown_18;
	int unknown_1c;
	float basis_stock;
	float price_factor;
	float unknown_28;
	float unknown_2c;
	int unknown_30;
	int unknown_34;
	float market_price;
	char pad3c[0x44];
} CM_MARKET_SLOT;

typedef char CM_MARKET_SLOT_size_check[(sizeof(CM_MARKET_SLOT) == 0x80) ? 1 : -1];

#pragma pack(push, 1)
typedef struct CM_MARKET_SLOT_DELTA_PACKET {
	char command_type;
	char pad1[0xf];
	unsigned char town_index;
	unsigned short slot_id;
	int unknown_10_delta;
	int unknown_14_delta;
	int unknown_18_delta;
	float basis_stock_delta;
	float price_factor_delta;
	float unknown_2c_delta;
	float market_price_delta;
	char pad2f[0x6d];
} CM_MARKET_SLOT_DELTA_PACKET;
#pragma pack(pop)

typedef char CM_MARKET_SLOT_DELTA_PACKET_size_check[(sizeof(CM_MARKET_SLOT_DELTA_PACKET) == 0x9c) ? 1 : -1];

#endif
