#ifndef SC4_CRZINETSOCKETADDRESS_H
#define SC4_CRZINETSOCKETADDRESS_H
// cRZINetSocketAddress, from src/game/_unsorted/GM1719_00814F60_MU.cpp.
// mAddress is a socket address: +0 family, +2 port (in network order), +4 address, 16 bytes.
#include "gzcom.h"

class cRZINetSocketAddress
{
public:
	cRZINetSocketAddress(uint16_t port, uint32_t address);   // 0x0081E7D0
	uint8_t GetAddressByte(int index) const;                 // 0x0081E740
	uint8_t GetPortByte(int index) const;                    // 0x0081E770
	uint16_t GetPort() const;                                // 0x0081E760
	void SetPort(uint16_t port);                             // 0x0081E790
	uint32_t GetAddress() const;                             // 0x0060CE80
	void SetAddress(uint32_t address);                       // 0x0081E7A0
	void SetAddress(const char *text);                       // 0x0081E7B0
	static bool IsAddressNumeric(const char *text);          // 0x0081E720
private:
	char mAddress[0x10];
};

#endif
