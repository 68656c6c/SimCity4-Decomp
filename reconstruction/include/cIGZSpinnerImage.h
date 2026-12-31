#ifndef SC4_CIGZSPINNERIMAGE_H
#define SC4_CIGZSPINNERIMAGE_H

#include "gzcom.h"

struct cRZRect;

class cIGZSpinnerImage : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual int32_t GetWidth() = 0;    // slot 9
	virtual int32_t GetHeight() = 0;   // slot 10
	virtual void GetRect(cRZRect *rect) = 0;   // slot 11
};

#endif
