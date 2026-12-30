#include "gzcom.h"

class cRZSocketAddress
{
public:
	cRZSocketAddress();

private:
	uint16_t family;
};

#pragma code_seg(".text$0081E6C0")
cRZSocketAddress::cRZSocketAddress()
	: family(0)
{
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/cRZSocketAddress/L_0081E6C0.cpp
// replaces-volatile: constructor with a member initialiser, compiled with the game flags
