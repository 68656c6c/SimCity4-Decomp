#ifndef SC4_CIGZWINKEYACCELERATOR_H
#define SC4_CIGZWINKEYACCELERATOR_H
// cIGZWinKeyAccelerator (IID 0xE2C1B3C4): the keyboard shortcuts of a window. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll).
// An overload group is written in reverse, see cIGZBuffer.h.
#include "gzcom.h"

struct cGZMessage;

class cIGZWinKeyAccelerator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool RegisterAccelerator(uint32_t keyCode, uint32_t messageID) = 0;   // slot 6
	virtual bool RegisterAccelerator(uint32_t keyCode, const cGZMessage &msg) = 0;   // slot 5
	virtual bool UnregisterAccelerator(uint32_t keyCode) = 0;
	virtual bool IsAcceleratorPresent(uint32_t keyCode, bool includeModifiers, bool includeKeyUp) = 0;
	virtual bool TestForAccelerator(const cGZMessage &input, uint32_t &messageID) = 0;   // slot 12
	virtual bool TestForAccelerator(const cGZMessage &input, cGZMessage &msg) = 0;   // slot 11
	virtual bool TestForAccelerator(uint32_t keyCode, uint32_t modifiers, bool keyDown, uint32_t &messageID) = 0;   // slot 10
	virtual bool TestForAccelerator(uint32_t keyCode, uint32_t modifiers, bool keyDown, cGZMessage &msg) = 0;   // slot 9
	virtual uint32_t GetKeysForAccelerator(uint32_t keyCode, uint32_t *keys, uint32_t &keyCount) = 0;   // slot 13; 0x009D5EDE returns the number of keys, gzcom-dll has bool
	virtual bool ProcessAccelerator(const cGZMessage &msg) = 0;
};

#endif
