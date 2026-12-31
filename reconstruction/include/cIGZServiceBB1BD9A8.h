#ifndef SC4_CIGZSERVICEBB1BD9A8_H
#define SC4_CIGZSERVICEBB1BD9A8_H

#include "gzcom.h"

class cI206077D2;
class cIResBlock;
class cISndInfoA;
class cISndSync;

// the service with the log call at +0x74 (as in w2_services.cpp)
class cIGZServiceBB1BD9A8 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual bool GetResource(uint32_t id, cIResBlock **outObject, uint32_t *outOffset) = 0;   // +0x34
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual bool CreateInto(uint32_t id, uint32_t iid, void **out) = 0;   // +0x40
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual cISndSync *GetSync(uint32_t id) = 0;   // +0x58
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual int Random(int low, int high) = 0;   // +0x68
	virtual void Unused27() = 0;
	virtual void Unused28() = 0;
	virtual void Log(void *source, const char *message) = 0;   // +0x74
	virtual void Unused30() = 0;
	virtual void Unused31() = 0;
	virtual void Unused32() = 0;
	virtual void Unused33() = 0;
	virtual void Unused34() = 0;
	virtual cISndInfoA *Lookup(uint32_t id) = 0;   // +0x8C
	virtual void Unused36() = 0;
	virtual void Unused37() = 0;
	virtual void Unused38() = 0;
	virtual void Slot39(cI206077D2 *object, uint32_t) = 0;   // +0x9C
};

#endif
