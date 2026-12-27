// cSC4LotDeveloper_006CB9A0::Init: gets the simulators and managers it works with, creates the lot filter and the scanning
// iterator over the city's 4 x 4 cell blocks, and registers for the clock and occupant messages.
#include <stddef.h>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct cIGZUnknown
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct cIGZMessageTarget2_006CB9A0 : public cIGZUnknown
{
	virtual bool DoMessage(void *message);
};
struct cIGZSerializable_006CB9A0 : public cIGZUnknown
{
	virtual bool Write(void *stream);
	virtual bool Read(void *stream);
	virtual uint32_t GetGZCLSID();
};
class cRZString
{
public:
	cRZString(const char *text);   // 0x00408480
	virtual ~cRZString();          // 0x00414250
private:
	char pad_0x04[0x10];
};
struct cRect_006CB9A0
{
	cRect_006CB9A0(int x1, int z1, int x2, int z2) : left(x1), top(z1), right(x2), bottom(z2) {}
	int left, top, right, bottom;
};

class cIGZMessageServer2_006CB9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006CB9A0();
	virtual void vfn_0x10_006CB9A0();
	virtual bool AddNotification(cIGZMessageTarget2_006CB9A0 *target, uint32_t messageType);   // 0x14
};
class cISC4City_006CB9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006CB9A0();
	virtual void vfn_0x10_006CB9A0();
	virtual void vfn_0x14_006CB9A0();
	virtual void vfn_0x18_006CB9A0();
	virtual void vfn_0x1c_006CB9A0();
	virtual void vfn_0x20_006CB9A0();
	virtual void vfn_0x24_006CB9A0();
	virtual void vfn_0x28_006CB9A0();
	virtual void vfn_0x2c_006CB9A0();
	virtual void vfn_0x30_006CB9A0();
	virtual void vfn_0x34_006CB9A0();
	virtual void vfn_0x38_006CB9A0();
	virtual void vfn_0x3c_006CB9A0();
	virtual void vfn_0x40_006CB9A0();
	virtual void vfn_0x44_006CB9A0();
	virtual void vfn_0x48_006CB9A0();
	virtual void vfn_0x4c_006CB9A0();
	virtual void vfn_0x50_006CB9A0();
	virtual void vfn_0x54_006CB9A0();
	virtual void vfn_0x58_006CB9A0();
	virtual void vfn_0x5c_006CB9A0();
	virtual void vfn_0x60_006CB9A0();
	virtual void vfn_0x64_006CB9A0();
	virtual void vfn_0x68_006CB9A0();
	virtual void vfn_0x6c_006CB9A0();
	virtual void vfn_0x70_006CB9A0();
	virtual void vfn_0x74_006CB9A0();
	virtual void vfn_0x78_006CB9A0();
	virtual void vfn_0x7c_006CB9A0();
	virtual void vfn_0x80_006CB9A0();
	virtual void vfn_0x84_006CB9A0();
	virtual void vfn_0x88_006CB9A0();
	virtual void vfn_0x8c_006CB9A0();
	virtual void vfn_0x90_006CB9A0();
	virtual void vfn_0x94_006CB9A0();
	virtual void vfn_0x98_006CB9A0();
	virtual void vfn_0x9c_006CB9A0();
	virtual void vfn_0xa0_006CB9A0();
	virtual void vfn_0xa4_006CB9A0();
	virtual void vfn_0xa8_006CB9A0();
	virtual void vfn_0xac_006CB9A0();
	virtual void vfn_0xb0_006CB9A0();
	virtual void vfn_0xb4_006CB9A0();
	virtual void vfn_0xb8_006CB9A0();
	virtual void vfn_0xbc_006CB9A0();
	virtual void vfn_0xc0_006CB9A0();
	virtual void vfn_0xc4_006CB9A0();
	virtual void vfn_0xc8_006CB9A0();
	virtual void vfn_0xcc_006CB9A0();
	virtual void vfn_0xd0_006CB9A0();
	virtual void vfn_0xd4_006CB9A0();
	virtual void vfn_0xd8_006CB9A0();
	virtual void vfn_0xdc_006CB9A0();
	virtual void vfn_0xe0_006CB9A0();
	virtual void vfn_0xe4_006CB9A0();
	virtual void vfn_0xe8_006CB9A0();
	virtual void vfn_0xec_006CB9A0();
	virtual void vfn_0xf0_006CB9A0();
	virtual void vfn_0xf4_006CB9A0();
	virtual void vfn_0xf8_006CB9A0();
	virtual void vfn_0xfc_006CB9A0();
	virtual void vfn_0x100_006CB9A0();
	virtual void vfn_0x104_006CB9A0();
	virtual void vfn_0x108_006CB9A0();
	virtual void vfn_0x10c_006CB9A0();
	virtual void vfn_0x110_006CB9A0();
	virtual void vfn_0x114_006CB9A0();
	virtual void vfn_0x118_006CB9A0();
	virtual void vfn_0x11c_006CB9A0();
	virtual void vfn_0x120_006CB9A0();
	virtual void vfn_0x124_006CB9A0();
	virtual void vfn_0x128_006CB9A0();
	virtual void vfn_0x12c_006CB9A0();
	virtual void vfn_0x130_006CB9A0();
	virtual void vfn_0x134_006CB9A0();
	virtual void vfn_0x138_006CB9A0();
	virtual void vfn_0x13c_006CB9A0();
	virtual void vfn_0x140_006CB9A0();
	virtual void vfn_0x144_006CB9A0();
	virtual void vfn_0x148_006CB9A0();
	virtual void vfn_0x14c_006CB9A0();
	virtual void vfn_0x150_006CB9A0();
	virtual void vfn_0x154_006CB9A0();
	virtual void vfn_0x158_006CB9A0();
	virtual void vfn_0x15c_006CB9A0();
	virtual void vfn_0x160_006CB9A0();
	virtual void vfn_0x164_006CB9A0();
	virtual void vfn_0x168_006CB9A0();
	virtual void vfn_0x16c_006CB9A0();
	virtual void vfn_0x170_006CB9A0();
	virtual int CellCountX();   // 0x174
	virtual int CellCountZ();   // 0x178
};
class cISTETerrain_006CB9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006CB9A0();
	virtual void vfn_0x10_006CB9A0();
	virtual void vfn_0x14_006CB9A0();
	virtual float CellWidth();   // 0x18
	virtual int CellCountX();   // 0x1c
	virtual int CellCountZ();   // 0x20
};
class cISC4Simulator_006CB9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006CB9A0();
	virtual void vfn_0x10_006CB9A0();
	virtual void vfn_0x14_006CB9A0();
	virtual void vfn_0x18_006CB9A0();
	virtual void vfn_0x1c_006CB9A0();
	virtual void vfn_0x20_006CB9A0();
	virtual void vfn_0x24_006CB9A0();
	virtual void vfn_0x28_006CB9A0();
	virtual void vfn_0x2c_006CB9A0();
	virtual void vfn_0x30_006CB9A0();
	virtual void vfn_0x34_006CB9A0();
	virtual void vfn_0x38_006CB9A0();
	virtual void vfn_0x3c_006CB9A0();
	virtual void vfn_0x40_006CB9A0();
	virtual void vfn_0x44_006CB9A0();
	virtual void vfn_0x48_006CB9A0();
	virtual bool AddAgent(cIGZMessageTarget2_006CB9A0 *target, int phase, const cRZString &name, int priority);   // 0x4c
};
class cISC4AnimationTimer_006CB9A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_006CB9A0();
	virtual void vfn_0x10_006CB9A0();
	virtual bool AddTickNotification(cIGZMessageTarget2_006CB9A0 *target, uint32_t interval);   // 0x14
};
cISC4AnimationTimer_006CB9A0 *GetAnimationTimer_006CB9A0();   // 0x00602600

class cSC4BlockingLotOccupantFilter_006CB9A0 : public cIGZUnknown
{
public:
	static void *operator new(size_t size);   // 0x005E55E0
	cSC4BlockingLotOccupantFilter_006CB9A0();          // 0x006C3C00
	char pad_0x04[8];
};
// walks the cells of an area row by row; class as in the matched 0x0072E080
class cScanningIterator_006CB9A0
{
public:
	static void *operator new(size_t size);   // 0x005E55E0
	cScanningIterator_006CB9A0();                      // 0x0060CE90
	void SetArea(const cRect_006CB9A0 &newArea);       // 0x0060C890
	char state;               // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	cRect_006CB9A0 area;               // +0x10
};
// codegen-only: visible body of 0x0060C890 (integrated), as in the matched 0x0072E080: the binary stores the two zeros of the
// area before the last city call; with only the declaration they are stored after it
inline __declspec(noinline) void cScanningIterator_006CB9A0::SetArea(const cRect_006CB9A0 &newArea)
{
	area = newArea;
	if (area.right < area.left)
		area.right = area.left;
	if (area.bottom < area.top)
		area.bottom = area.top;
}

extern cISC4City_006CB9A0 *DAT_00b43cec_006CB9A0;
extern cIGZUnknown *DAT_00b43d08_006CB9A0;
extern cIGZUnknown *DAT_00b43d0c_006CB9A0;
extern cIGZUnknown *DAT_00b43d10_006CB9A0;
extern cIGZUnknown *DAT_00b43d68_006CB9A0;
extern cIGZUnknown *DAT_00b43da0_006CB9A0;
extern cIGZUnknown *DAT_00b43d94_006CB9A0;
extern cIGZUnknown *DAT_00b43d80_006CB9A0;
extern cISTETerrain_006CB9A0 *DAT_00b43cf4_006CB9A0;
extern cIGZUnknown *DAT_00b43da8_006CB9A0;
extern cIGZUnknown *DAT_00b43d00_006CB9A0;
extern cISC4Simulator_006CB9A0 *DAT_00b43d5c_006CB9A0;
extern cIGZMessageServer2_006CB9A0 *DAT_00b43ccc_006CB9A0;
extern bool DAT_00b49ae8_006CB9A0;

class cISC4LotDeveloper_006CB9A0
{
public:
	virtual void vfn_0x00_006CB9A0();
	virtual void vfn_0x04_006CB9A0();
	virtual void vfn_0x08_006CB9A0();
	virtual bool Init();   // 0x0c
	virtual void vfn_0x10_006CB9A0();
	virtual void vfn_0x14_006CB9A0();
	virtual void vfn_0x18_006CB9A0();
	virtual void vfn_0x1c_006CB9A0();
	virtual void vfn_0x20_006CB9A0();
	virtual void vfn_0x24_006CB9A0();
	virtual void vfn_0x28_006CB9A0();
	virtual void vfn_0x2c_006CB9A0();
	virtual void vfn_0x30_006CB9A0();
	virtual void vfn_0x34_006CB9A0();
	virtual void vfn_0x38_006CB9A0();
	virtual void vfn_0x3c_006CB9A0();
	virtual void vfn_0x40_006CB9A0();
	virtual void vfn_0x44_006CB9A0();
	virtual void vfn_0x48_006CB9A0();
	virtual void vfn_0x4c_006CB9A0();
	virtual void vfn_0x50_006CB9A0();
	virtual void vfn_0x54_006CB9A0();
	virtual void vfn_0x58_006CB9A0();
	virtual void vfn_0x5c_006CB9A0();
	virtual void vfn_0x60_006CB9A0();
	virtual void vfn_0x64_006CB9A0();
	virtual void vfn_0x68_006CB9A0();
	virtual void vfn_0x6c_006CB9A0();
	virtual void vfn_0x70_006CB9A0();
	virtual void vfn_0x74_006CB9A0();
	virtual void vfn_0x78_006CB9A0();
	virtual void vfn_0x7c_006CB9A0();
	virtual void vfn_0x80_006CB9A0();
	virtual void vfn_0x84_006CB9A0();
	virtual void vfn_0x88_006CB9A0();
	virtual void vfn_0x8c_006CB9A0();
	virtual void vfn_0x90_006CB9A0();
	virtual void vfn_0x94_006CB9A0();
	virtual void vfn_0x98_006CB9A0();
	virtual void vfn_0x9c_006CB9A0();
	virtual void vfn_0xa0_006CB9A0();
	virtual void vfn_0xa4_006CB9A0();
	virtual void vfn_0xa8_006CB9A0();
	virtual void vfn_0xac_006CB9A0();
	virtual void vfn_0xb0_006CB9A0();
	virtual void vfn_0xb4_006CB9A0();
	virtual void vfn_0xb8_006CB9A0();
	virtual void SetForceEmptyLotBaseTextures_006CB9A0(bool force);   // 0xbc
	virtual void vfn_0xc0_006CB9A0();
	virtual void vfn_0xc4_006CB9A0();
	virtual void vfn_0xc8_006CB9A0();
	virtual void vfn_0xcc_006CB9A0();
	virtual void vfn_0xd0_006CB9A0();
	virtual void vfn_0xd4_006CB9A0();
	virtual void vfn_0xd8_006CB9A0();
	virtual void vfn_0xdc_006CB9A0();
	virtual void vfn_0xe0_006CB9A0();
	virtual void vfn_0xe4_006CB9A0();
	virtual void vfn_0xe8_006CB9A0();
	virtual void vfn_0xec_006CB9A0();
	virtual void vfn_0xf0_006CB9A0();
	virtual void vfn_0xf4_006CB9A0();
	virtual void vfn_0xf8_006CB9A0();
	virtual void vfn_0xfc_006CB9A0();
	virtual void vfn_0x100_006CB9A0();
	virtual void vfn_0x104_006CB9A0();   // 0x104
};

class cSC4LotDeveloper_006CB9A0 : public cISC4LotDeveloper_006CB9A0, public cIGZMessageTarget2_006CB9A0, public cIGZSerializable_006CB9A0
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
private:
	void InitTuning_006CB9A0();          // 0x006C4A20
	void InitBoundaryRules_006CB9A0();   // 0x006CA160

	bool mInitialized;                          // +0x0c
	char pad_0x10[4];
	cIGZMessageServer2_006CB9A0 *mMessageServer;         // +0x14
	cIGZUnknown *field_0x18;
	cISC4City_006CB9A0 *mCity;                           // +0x1c
	cIGZUnknown *field_0x20;
	cIGZUnknown *mLotManager;                   // +0x24
	cIGZUnknown *mOccupantManager;              // +0x28
	cIGZUnknown *field_0x2c;
	cIGZUnknown *field_0x30;
	cIGZUnknown *field_0x34;
	cIGZUnknown *field_0x38;
	cISTETerrain_006CB9A0 *mTerrain;                     // +0x3c
	int mVertexCountX;                          // +0x40
	float mCitySizeX;                           // +0x44
	float mCitySizeZ;                           // +0x48
	int mCellCountZ;                            // +0x4c
	int mCellCountX;                            // +0x50
	cIGZUnknown *field_0x54;
	cSC4BlockingLotOccupantFilter_006CB9A0 *mLotFilter;  // +0x58
	bool mForceEmptyLotBaseTextures;            // +0x5c
	char pad_0x5d[2];
	bool field_0x5f;
	int field_0x60;
	char pad_0x64[0xac - 0x64];
	int field_0xac;
	char pad_0xb0[0xbc - 0xb0];
	cScanningIterator_006CB9A0 *mBlockIterator;          // +0xbc
};

#pragma code_seg(".text$006CB9A0")
bool cSC4LotDeveloper_006CB9A0::Init()
{
	if (!mInitialized)
	{
		if (!DAT_00b49ae8_006CB9A0)
			DAT_00b49ae8_006CB9A0 = true;
		InitTuning_006CB9A0();
		if (!mCity)
		{
			mCity = DAT_00b43cec_006CB9A0;
			if (!mCity)
				return false;
			mCity->AddRef();
		}
		mCellCountX = mCity->CellCountX();
		mCellCountZ = mCity->CellCountZ();
		if (!mLotManager)
		{
			mLotManager = DAT_00b43d08_006CB9A0;
			if (!mLotManager)
				return false;
			mLotManager->AddRef();
		}
		if (!mOccupantManager)
		{
			mOccupantManager = DAT_00b43d0c_006CB9A0;
			if (!mOccupantManager)
				return false;
			mOccupantManager->AddRef();
		}
		if (!field_0x30)
		{
			field_0x30 = DAT_00b43d10_006CB9A0;
			if (!field_0x30)
				return false;
			field_0x30->AddRef();
		}
		if (!field_0x18)
		{
			field_0x18 = DAT_00b43d68_006CB9A0;
			if (!field_0x18)
				return false;
			field_0x18->AddRef();
		}
		if (!field_0x34)
		{
			field_0x34 = DAT_00b43da0_006CB9A0;
			if (!field_0x34)
				return false;
			field_0x34->AddRef();
		}
		if (!field_0x2c)
		{
			field_0x2c = DAT_00b43d94_006CB9A0;
			if (!field_0x2c)
				return false;
			field_0x2c->AddRef();
		}
		if (!field_0x38)
		{
			field_0x38 = DAT_00b43d80_006CB9A0;
			if (!field_0x38)
				return false;
			field_0x38->AddRef();
		}
		if (!mTerrain)
		{
			mTerrain = DAT_00b43cf4_006CB9A0;
			if (!mTerrain)
				return false;
			mTerrain->AddRef();
			mVertexCountX = mTerrain->CellCountX() + 1;
			mCitySizeX = mTerrain->CellCountX() * mTerrain->CellWidth();
			mCitySizeZ = mTerrain->CellCountZ() * mTerrain->CellWidth();
		}
		if (!field_0x54)
		{
			field_0x54 = DAT_00b43da8_006CB9A0;
			if (!field_0x54)
				return false;
			field_0x54->AddRef();
		}
		if (!field_0x20)
		{
			field_0x20 = DAT_00b43d00_006CB9A0;
			field_0x20->AddRef();
		}
		if (!mLotFilter)
		{
			mLotFilter = new cSC4BlockingLotOccupantFilter_006CB9A0;
			mLotFilter->AddRef();
		}
		field_0xac = 0;
		if (!mBlockIterator)
			mBlockIterator = new cScanningIterator_006CB9A0;
		mBlockIterator->SetArea(cRect_006CB9A0(0, 0, mCity->CellCountX() / 4 - 1, mCity->CellCountZ() / 4 - 1));

		cISC4Simulator_006CB9A0 *clock = DAT_00b43d5c_006CB9A0;
		if (!clock)
			return false;
		cRZString name("cSC4LotDeveloper");
		clock->AddAgent(this, 0, name, 2);
		clock->AddAgent(this, 4, name, 2);
		clock->AddAgent(this, 6, name, 2);
		if (!mMessageServer)
		{
			mMessageServer = DAT_00b43ccc_006CB9A0;
			if (!mMessageServer)
				return false;
			mMessageServer->AddRef();
			mMessageServer->AddNotification(this, 0x44778234);
			mMessageServer->AddNotification(this, 0x99ef1142);
			mMessageServer->AddNotification(this, 0x99ef1143);
			mMessageServer->AddNotification(this, 0xe8bda2e7);
			mMessageServer->AddNotification(this, 0xe99b3d4d);
			mMessageServer->AddNotification(this, 0x278e6003);
			mMessageServer->AddNotification(this, 0x8a07ae00);
			mMessageServer->AddNotification(this, 0x26d31ec4);
			mMessageServer->AddNotification(this, 0x69247dc7);
		}
		GetAnimationTimer_006CB9A0()->AddTickNotification(this, 0xc0);
		InitBoundaryRules_006CB9A0();
		mForceEmptyLotBaseTextures = !mForceEmptyLotBaseTextures;
		SetForceEmptyLotBaseTextures_006CB9A0(!mForceEmptyLotBaseTextures);
		field_0x5f = false;
		field_0x60 = 0;
		mInitialized = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
