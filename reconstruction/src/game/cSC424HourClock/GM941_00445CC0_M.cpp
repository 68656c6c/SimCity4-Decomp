//@@block 00445CC0
// near miss for cSC424HourClock::DoMessage (see w26_clock1.cpp for the class)
#include <algorithm>
#include <stdlib.h>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cIGZSystemService.h"
#include "cISC424HourClock.h"
#include "cRZSystemService.h"
#include "cSC424HourClock.h"

class cIGZMessage2;
class cRZMessage2Standard : public cIGZUnknown
{
public:
	cRZMessage2Standard();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cRZMessage2Standard &other) const;
	virtual bool OpLess(const cRZMessage2Standard &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);                // +0x54
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown(cIGZUnknown *unknown);    // +0x84
};

class cIGZCmdLineX : public cIGZUnknown
{
public:
	virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
	virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
	virtual const cRZString &operator[](int index) const;   // +0x40
};
class cLocalCmdLine : public cIGZCmdLineX
{
public:
	cLocalCmdLine(const char *text);   // 0x00914E14 (cRZCmdLine::cRZCmdLine(const char *))
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	~cLocalCmdLine();                  // 0x00419490
	int argc() const;                  // 0x00913E8A
	char data[0x38];
};

#pragma code_seg(".text$00445CC0")
bool cSC424HourClock::DoMessage(cIGZMessage2 *pMsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pMsg;
	if (msg->GetType() == 0x230E27AC)
	{
		uint32_t command = msg->GetData1();
		if (command == 0x281F7858)
		{
			cLocalCmdLine cmdLine(((cIGZString *)msg->GetVoid2())->ToChar());
			cIGZCmdLineX &args = cmdLine;
			if (cmdLine.argc() >= 2)
			{
				int hour = atoi(cmdLine[1].c_str());
				SetHour(hour);
				return true;
			}
		}
		else if (command == 0xC9B73FBB)
		{
			cLocalCmdLine cmdLine(((cIGZString *)msg->GetVoid2())->ToChar());
			cIGZCmdLineX &args = cmdLine;
			if (cmdLine.argc() >= 2)
			{
				cRZString arg(args[1], 0, (uint32_t)-1);
				arg.MakeLower();
				if (arg == "pause")
					Pause(true);
				else if (arg == "resume")
					Pause(false);
				else if (arg == "magnify")
				{
					if (cmdLine.argc() > 2)
						{
							float magnification = (float)atoi(args[2].c_str());
							SetTimeMagnification(magnification);
						}
				}
			}
		}
	}
	return true;
}
#pragma code_seg()




