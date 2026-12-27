// cSC4PropOccupantAutomataController_005EFF60::Init (005EFF60): reads the size and the controller template of a prop from its
// properties (names from the class tables; members named after their offset are inferred).
// SetSize 0x005ED220 stands inside the class with its real body: only then does cl know that the callee cannot
// reach the property values through the address of `size` and loads all three before it stores them (4 rows without it).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

// codegen-only: novtable, the binary stores only the cRZString vtable where a cRZString is built in line (as in the
// matched 00517D40); without the mark cl also stores the interface vtable (1 row more)
class __declspec(novtable) cIGZString
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

// cRZString with its default constructor and destructor inline (the binary expands both here).
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	virtual ~cRZString() {}
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
protected:
	uint32_t refCount;
};

class cISCPropertyHolder_005EFF60;

struct cS3DVector3_005EFF60
{
	float x, y, z;
	cS3DVector3_005EFF60() {}
	cS3DVector3_005EFF60(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_005EFF60 &operator=(const cS3DVector3_005EFF60 &other) { x = other.x; y = other.y; z = other.z; return *this; }
};
extern float DAT_00b231a0_005EFF60;                                 // fill value of an unset vector component

bool GetPropertyValue_005EFF60(cISCPropertyHolder_005EFF60 *properties, uint32_t id, std::vector<float> &values);   // 0x005FFCC0
bool GetPropertyValue_005EFF60(cISCPropertyHolder_005EFF60 *properties, uint32_t id, cRZString &value);             // 0x005FD570

class cISC4Occupant_005EFF60 : public cIGZUnknown
{
public:
	virtual bool Init();                                   // +0x0c
	virtual bool Shutdown();
	virtual bool IsInitialized() const;                    // +0x14
	virtual cISCPropertyHolder_005EFF60 *AsPropertyHolder_005EFF60();        // +0x18
	virtual uint32_t GetType_005EFF60() const;
	virtual bool GetPosition_005EFF60(float *position);             // +0x20
	virtual bool SetPosition_005EFF60(const float *position);       // +0x24
};

class cIOccupantPart0_005EFF60 { public: virtual void vfn_part0_005EFF60(); };
class cIOccupantPart1_005EFF60 { public: virtual void vfn_part1_005EFF60(); };
class cIOccupantPart2_005EFF60 { public: virtual void vfn_part2_005EFF60(); };

class cSC4Occupant_005EFF60 : public cISC4Occupant_005EFF60, public cIOccupantPart0_005EFF60, public cIOccupantPart1_005EFF60, public cIOccupantPart2_005EFF60
{
public:
	virtual bool Init();                                   // 0x005E8C90
protected:
	char pad_0x10[0x1f];
	unsigned char mFlags;                                  // +0x2f
	int pad_0x30;
};

class cISC4PropOccupant_005EFF60 : public cIGZUnknown
{
public:
	virtual cISC4Occupant_005EFF60 *AsOccupant_005EFF60();
};
class cIPropOccupantPart_005EFF60 { public: virtual void vfn_part_005EFF60(); };

class cSC4PropOccupant_005EFF60 : public cISC4PropOccupant_005EFF60, public cIPropOccupantPart_005EFF60, public cSC4Occupant_005EFF60
{
public:
	void SetSize(const cS3DVector3_005EFF60 &size)                  // 0x005ED220
	{
		cS3DVector3_005EFF60 position(DAT_00b231a0_005EFF60, DAT_00b231a0_005EFF60, DAT_00b231a0_005EFF60);
		GetPosition_005EFF60(&position.x);
		mBoundsMin.x = 0.0f;
		mBoundsMin.y = 0.0f;
		mBoundsMin.z = 0.0f;
		mSize = size;
		SetPosition_005EFF60(&position.x);
	}
protected:
	cS3DVector3_005EFF60 mBoundsMin;                                // +0x3c
	cS3DVector3_005EFF60 mSize;                                     // +0x48
	int pad_0x54[5];
};

class cISC4PropOccupantAutomataController_005EFF60 : public cIGZUnknown
{
public:
	virtual cISC4Occupant_005EFF60 *AsOccupant_005EFF60();
	virtual cISC4PropOccupant_005EFF60 *AsPropOccupant_005EFF60();
	virtual bool SetControllerTemplate_005EFF60(const char *name);  // +0x14
	virtual bool ActivateController_005EFF60(bool active);
};

class cISC4AutomataController_005EFF60 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005EFF60(); virtual void vfn_0x10_005EFF60(); virtual void vfn_0x14_005EFF60(); virtual void vfn_0x18_005EFF60(); virtual void vfn_0x1c_005EFF60();
	virtual void vfn_0x20_005EFF60(); virtual void vfn_0x24_005EFF60(); virtual void vfn_0x28_005EFF60(); virtual void vfn_0x2c_005EFF60(); virtual void vfn_0x30_005EFF60();
	virtual void vfn_0x34_005EFF60(); virtual void vfn_0x38_005EFF60(); virtual void vfn_0x3c_005EFF60(); virtual void vfn_0x40_005EFF60(); virtual void vfn_0x44_005EFF60();
	virtual bool Activate(bool active);                    // +0x48
};

class cSC4PropOccupantAutomataController_005EFF60 : public cISC4PropOccupantAutomataController_005EFF60, public cSC4PropOccupant_005EFF60
{
public:
	virtual bool Init();
private:
	cRZAutoRefCount<cISC4AutomataController_005EFF60> mController;  // +0x6c
	cRZString mTemplateName;                               // +0x70
	bool mHasController;                                   // +0x84
};

#pragma code_seg(".text$005EFF60")
bool cSC4PropOccupantAutomataController_005EFF60::Init()
{
	if (!IsInitialized())
	{
		cISCPropertyHolder_005EFF60 *properties = AsPropertyHolder_005EFF60();
		std::vector<float> values;
		cS3DVector3_005EFF60 size(16.0f, 16.0f, 16.0f);
		if (GetPropertyValue_005EFF60(properties, 0x27812810, values))
		{
			size.x = values[0];
			size.y = values[1];
			size.z = values[2];
		}
		SetSize(size);
		cRZString templateName;
		if (!GetPropertyValue_005EFF60(properties, 0xc98204b8, templateName))
			GetPropertyValue_005EFF60(properties, 0x20, templateName);
		if (!templateName.empty())
		{
			SetControllerTemplate_005EFF60(templateName.c_str());
			mHasController = true;
		}
		if (!IsInitialized())
			cSC4Occupant_005EFF60::Init();
		if (mHasController && mController && (mFlags & 2))
			mController->Activate(true);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
