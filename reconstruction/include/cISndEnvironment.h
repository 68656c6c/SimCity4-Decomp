#ifndef SC4_CISNDENVIRONMENT_H
#define SC4_CISNDENVIRONMENT_H

#include "gzcom.h"

class cISndEnvironment : public cIGZUnknown
{
public:
	virtual void GetVelocity(float *x, float *y, float *z) = 0;   // +0x0C
	virtual bool SetVelocity(float x, float y, float z) = 0;      // +0x10
	virtual void GetAll(float *a0, float *a1, float *a2, float *a3, float *a4, float *a5,
		float *a6, float *a7, float *a8, float *a9, float *a10, float *a11) = 0;   // +0x14
	virtual bool SetAll(float a0, float a1, float a2, float a3, float a4, float a5,
		float a6, float a7, float a8, float a9, float a10, float a11) = 0;         // +0x18
	virtual void GetDopplerFactor(float *v) = 0;   // +0x1C
	virtual bool SetDopplerFactor(float v) = 0;    // +0x20
	virtual void GetRolloffFactor(float *v) = 0;   // +0x24
	virtual bool SetRolloffFactor(float v) = 0;    // +0x28
	virtual void GetDistanceFactor(float *v) = 0;   // +0x2C
	virtual bool SetDistanceFactor(float v) = 0;    // +0x30
};

#endif
