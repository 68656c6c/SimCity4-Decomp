#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4DBSegment.h"
#include "cSC4App.h"

class cSC4DBSegment : public cISC4DBSegment   // 0x1DC bytes; only the constructor and AsIGZPersistDBSegment are used here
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

extern cIGZPersistResourceManager *DAT_00b43ca8_00454B20;

#pragma code_seg(".text$00454B20")
void cSC4App::RegisterCityDBSegment(const cRZString &path)
{
	cSC4DBSegment *citySegment = new cSC4DBSegment;
	cIGZPersistDBSegment *segment = citySegment->AsIGZPersistDBSegment();
	segment->AddRef();
	segment->Init();
	segment->SetPath(path);
	if (segment->Open(true, false))
	{
		mCitySegment = segment;
		segment->AddRef();
		DAT_00b43ca8_00454B20->RegisterDBSegmentBack(*segment);
	}
	else
		segment->Shutdown();
	segment->Release();
}
#pragma code_seg()
