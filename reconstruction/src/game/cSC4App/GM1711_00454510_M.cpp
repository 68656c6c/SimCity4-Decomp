#include "cIGZPersistDBSegment.h"
#include "cISC4City.h"
#include "cISC4DBSegment.h"
#include "cSC4App.h"

// TODO(layout): 0x20 bytes, only its constructor and destructor are used here
class cSC4AutoFlushInputMessageQueue
{
public:
	cSC4AutoFlushInputMessageQueue(uint32_t interval);   // 0x005F8630
	~cSC4AutoFlushInputMessageQueue();                   // 0x005F90D0
	char unknown_0x00[0x20];
};

// pauses the game while it lives
class cSC4AutoGamePause
{
public:
	cSC4AutoGamePause(bool option0, bool option1, bool option2, bool option3);   // 0x005F9320
	~cSC4AutoGamePause();                                                        // 0x005F9360
	bool options[4];
};

class cSC4DBSegment : public cISC4DBSegment   // TODO(layout): 0x1DC bytes, only the constructor is used here
{
public:
	cSC4DBSegment();   // 0x005D3740
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZPersistDBSegment *AsIGZPersistDBSegment();
	virtual cISC4COMSerializer *GetCOMSerializer();
	virtual bool OpenIStream(const cGZPersistResourceKey &key, cISC4DBSegmentIStream **ppStream);
	virtual void CloseIStream(cISC4DBSegmentIStream *pStream);
	virtual bool LoadClassObjects();
	virtual bool OpenOStream(const cGZPersistResourceKey &key, cISC4DBSegmentOStream **ppStream, bool bUnknown);
	virtual void CloseOStream(cISC4DBSegmentOStream *pStream);
	virtual bool SaveClassObjects();
	virtual uint32_t GetLastError();
	virtual float GetPercentageCompletion();
	virtual void SetPercentageCompletion(float percentage);
	char unknown_0x04[0x1D8];
};

#pragma code_seg(".text$00454510")
bool cSC4App::SaveCityForObliteration(const cRZString &path)
{
	cSC4AutoFlushInputMessageQueue autoFlush(1000);
	cSC4AutoGamePause pause(false, true, true, true);
	cIGZPersistDBSegment *segment = (new cSC4DBSegment)->AsIGZPersistDBSegment();
	segment->AddRef();
	if (segment->Init())
	{
		segment->SetPath(path);
		if (segment->Open(false, true))
		{
			mCity->SaveObliterated(segment);
			segment->Close();
		}
		segment->Shutdown();
	}
	segment->Release();
	return true;
}
#pragma code_seg()
