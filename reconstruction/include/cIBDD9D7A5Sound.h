#ifndef SC4_CIBDD9D7A5SOUND_H
#define SC4_CIBDD9D7A5SOUND_H

#include "gzcom.h"

struct cBDD9D7A5Data;

class cIBDD9D7A5Sound : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Play(cBDD9D7A5Data *data, float volume) = 0;   // +0x10
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual bool IsDone() = 0;                                  // +0x1C
	virtual void Unused08() = 0;
	virtual bool CanPlay(cBDD9D7A5Data *data) = 0;              // +0x24
};

#endif
