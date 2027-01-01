#ifndef SC4_CISNDLISTENER_H
#define SC4_CISNDLISTENER_H

#include "gzcom.h"

class cISndEnvironment;

class cISndListener : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual void CommitDeferredSettings() = 0;   // +0x14
	virtual void GetPosition(float *x, float *y, float *z) = 0;                                      // +0x18
	virtual bool SetPosition(float x, float y, float z) = 0;                                         // +0x1C
	virtual void GetOrientation(float *a, float *b, float *c, float *d, float *e, float *f) = 0;     // +0x20
	virtual bool SetOrientation(float a, float b, float c, float d, float e, float f) = 0;           // +0x24
	virtual cISndEnvironment *AsIGZSnd3DListenerEx() = 0;   // +0x28
};

#endif
