#include "cISC4Advice.h"
#include "cRZMessage2Standard.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

class cIGZMessageServer2 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cRZMessage2Standard *msg) = 0;
	virtual bool MessagePost(cRZMessage2Standard *msg, bool pushFront) = 0;
	virtual bool AddNotification(cIGZMessageTarget2 *target, uint32_t msgType) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget2 *target, uint32_t msgType) = 0;
	virtual void GeneralMessagePostToTarget(cRZMessage2Standard *msg, cIGZMessageTarget2 *target) = 0;
};
extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

// ---- cSC4AdvisorSafety (vtable 0xA8237C); members +0xC0..+0xC3 (bytes)
class cSC4AdvisorSafety : public cSC4AdvisorBase
{
public:
	cSC4AdvisorSafety() : mC0(false), mC1(false), mC2(false), mC3(false) {}   // inline in the factory (0x00415B90)
	virtual ~cSC4AdvisorSafety() {}            // scalar deleting destructor at 0x00415BF0

	virtual bool Init(int32_t id);             // 0x00415C30
	virtual bool Shutdown();                   // 0x00415E40
	virtual uint32_t GetGZCLSID();             // 0x00415B80
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x004169E0
	virtual void update_variables();           // 0x004166B0
	void update_occupant_variables();          // 0x00416030
protected:
	bool mC0, mC1, mC2, mC3;                   // +0xC0..+0xC3
};

#pragma code_seg(".text$00415B80")
uint32_t cSC4AdvisorSafety::GetGZCLSID()
{
	return 0xEA19E825;
}

#pragma code_seg(".text$00415B90")
cISC4Advisor *CreateAdvisorSafety()
{
	return new cSC4AdvisorSafety;
}

#pragma code_seg(".text$00415C30")
bool cSC4AdvisorSafety::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mUpdateVariables = true;
		if (!mC0)
		{
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA1F0DCD);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF511);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF512);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614891);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614892);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA667CE2);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE1);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE2);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA1B1E64);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA1B2002);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC4);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC5);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD0);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD2);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA8DCDB4);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA552F77);
			mC0 = true;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00415E40")
bool cSC4AdvisorSafety::Shutdown()
{
	if (mC0)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA1F0DCD);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF511);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xA8DAF512);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614891);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x2A614892);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA667CE2);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE1);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x68F54CE2);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA1B1E64);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA1B2002);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC4);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x69247DC5);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD0);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x077ACCD2);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xCA8DCDB4);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xAA552F77);
		mC0 = false;
	}
	return cSC4AdvisorBase::Shutdown();
}
#pragma code_seg()
