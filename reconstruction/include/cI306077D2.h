#ifndef SC4_CI306077D2_H
#define SC4_CI306077D2_H

#include "gzcom.h"

class cI206077D2;

// +8 interface
class cI306077D2 : public cIGZUnknown
{
public:
	virtual cI206077D2 *AsPrimary() = 0;
	virtual void GetPosition(float *x, float *y, float *z) = 0;
	virtual bool SetPosition(float x, float y, float z) = 0;
	virtual void Pos06(float *x, float *y, float *z) = 0;
	virtual bool Pos07(float x, float y, float z) = 0;
	virtual void Pos08(float *ax, float *ay, float *az, float *bx, float *by, float *bz) = 0;
	virtual bool Pos09(float ax, float ay, float az, float bx, float by, float bz) = 0;
	virtual void Pos10(uint32_t) = 0;
	virtual uint32_t GetValueAB623(uint32_t) = 0;
	virtual bool SetValueAB623(float value) = 0;
	virtual uint32_t GetValueA6A614(uint32_t) = 0;
	virtual bool SetValueA6A614(float value) = 0;
	virtual bool SetFlagCAA344(bool flag) = 0;
	virtual bool GetFlagCAA344() = 0;
};

#endif
