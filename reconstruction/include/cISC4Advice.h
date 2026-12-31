#ifndef SC4_CISC4ADVICE_H
#define SC4_CISC4ADVICE_H
// cISC4Advice: 29 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables (const after the Mac names).
// The result of slots 8, 9, 12, 18, 20 and 23 is not the one of gzcom-dll: the program returns something else, or nothing.
// Slots 9, 18 and 20 return a string object: 0x00407BB0 returns the address of the member at +0x50, 0x00762F20 calls ToChar on it.
#include "gzcom.h"

class cIGZString;
class cISC4AdviceSubject;

class cISC4Advice : public cIGZUnknown
{
public:
	virtual bool Init(int32_t dwUnknown) = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool Clone(cISC4Advice **ppAdvice) = 0;
	virtual int32_t GetMood() const = 0;
	virtual int32_t GetPriority() const = 0;
	virtual bool GetTrigger() const = 0;
	virtual cIGZString *GetTriggerString() = 0;
	virtual uint32_t GetGUID() const = 0;   // slot 10
	virtual int32_t GetAdvisorID() const = 0;
	virtual void SetAdvisorID(int32_t dwAdvisorID) = 0;
	virtual int32_t GetSessionID() const = 0;
	virtual bool SetFlags(int32_t dwFlags, bool bStatus) = 0;
	virtual bool CheckFlags(int32_t dwFlags) const = 0;
	virtual int32_t GetFrequencyInDays() const = 0;
	virtual int32_t GetTimeOutInDays() const = 0;
	virtual cIGZString *GetTextTitle() const = 0;
	virtual int32_t GetTextTitleGUID() const = 0;
	virtual cIGZString *GetTextMessage() const = 0;   // slot 20
	virtual int32_t GetTextMessageGUID() const = 0;
	virtual bool DoLink(const cIGZString &szLinkName) = 0;
	virtual void NotifyGlobalEffectTriggerChanged() = 0;
	virtual bool SetEventSubject(cISC4AdviceSubject *pSubject) = 0;
	virtual cISC4AdviceSubject *GetEventSubject() = 0;
	virtual int32_t GetEventID() = 0;
	virtual int32_t GetCommandID() = 0;
	virtual bool UpdateText() = 0;
};

#endif
