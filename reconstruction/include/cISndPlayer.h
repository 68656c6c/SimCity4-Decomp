#ifndef SC4_CISNDPLAYER_H
#define SC4_CISNDPLAYER_H

#include "gzcom.h"

class cISndPlayer : public cIGZUnknown
{
public:
	virtual void Reset() = 0;   // +0x0C
	virtual void Disconnect() = 0;   // +0x10
	virtual void Unused05() = 0;
	virtual void Set06(uint32_t a, bool b, uint32_t c) = 0;   // +0x18
	virtual bool IsDone() = 0;                      // +0x1C
	virtual void Unused08() = 0;
	virtual void Stop() = 0;                        // +0x24
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual uint32_t GetState() = 0;                // +0x30
	virtual void SetState(uint32_t state) = 0;      // +0x34
	virtual bool Query14() = 0;   // +0x38
	virtual void Pause() = 0;                       // +0x3C
	virtual bool IsPaused() = 0;                    // +0x40
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Set21(uint32_t v) = 0;   // +0x54
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Set25(uint32_t v) = 0;   // +0x64
	virtual uint32_t Get26() = 0;   // +0x68
	virtual bool Set27(uint32_t v) = 0;   // +0x6C
	virtual uint32_t GetPosition() = 0;             // +0x70
};

#endif
