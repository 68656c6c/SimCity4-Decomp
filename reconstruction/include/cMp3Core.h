#ifndef SC4_CMP3CORE_H
#define SC4_CMP3CORE_H

#include "gzcom.h"

// the MP3 decoder (0x4A60 bytes; core constructor 0x00A667B4, destructor 0x00A66BBE)
class cMp3Core
{
public:
	cMp3Core();
	~cMp3Core();
	uint8_t data[0x4A60];
};

#endif
