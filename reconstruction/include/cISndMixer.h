#ifndef SC4_CISNDMIXER_H
#define SC4_CISNDMIXER_H

#include "gzcom.h"

class cISndMixer : public cIGZUnknown
{
public:
	virtual bool Mixer03(uint32_t a, float b, uint32_t c, uint32_t d, uint32_t e) = 0;   // +0x0C
	virtual bool Mixer04(uint32_t a, float b) = 0;                                       // +0x10
};

#endif
