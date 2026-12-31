#ifndef SC4_CEMBEDDEDSOUND_H
#define SC4_CEMBEDDEDSOUND_H

#include "gzcom.h"

// the sound object embedded at +0xC8 (cHitChannel in w3_snd206077d2.cpp, constructor 0x0093FE12)
class cEmbeddedSound
{
public:
	cEmbeddedSound();
	~cEmbeddedSound();
	uint32_t data[14];
};

#endif
