// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cSC4AdviceSubject.h"

extern const float gFloatMin;       // 0x00A81054
void __cdecl WriteObjectRef(cIGZOStream *out, cIGZUnknown *object);                 // 0x005D99A0
void __cdecl ReadObjectRef(cIGZIStream *in, uint32_t iid, void *outPtr, int flags);  // 0x005D9730

// The copy assignment that tests this != &other first (cRZAutoRefCount.h describes both forms): SetObject, 0x0040D130, shows the test.
template <> inline cRZAutoRefCount<cIGZUnknown> &cRZAutoRefCount<cIGZUnknown>::operator=(const cRZAutoRefCount<cIGZUnknown> &other)
{
	if (&other != this)
	{
		cIGZUnknown *object = other.p;
		cIGZUnknown *old = p;
		if (object != old)
		{
			if (object)
				object->AddRef();
			p = object;
			if (old)
				old->Release();
		}
	}
	return *this;
}

#pragma code_seg(".text$0040CE00")
uint32_t cSC4AdviceSubject::GetGZCLSID()
{
	return 0x6A26D049;
}

#pragma code_seg(".text$0040CE10")
float cSC4AdviceSubject::GetLocationX()
{
	if (mHasLocation)
		return mX;
	return gFloatMin;
}

#pragma code_seg(".text$0040CE30")
float cSC4AdviceSubject::GetLocationZ()
{
	if (mHasLocation)
		return mZ;
	return gFloatMin;
}

#pragma code_seg(".text$0040CE50")
bool cSC4AdviceSubject::HasLocation()
{
	return mHasLocation;
}

#pragma code_seg(".text$0040CE60")
uint32_t cSC4AdviceSubject::GetData1()
{
	return mData1;
}

#pragma code_seg(".text$0040CE70")
uint32_t cSC4AdviceSubject::GetData2()
{
	return mData2;
}

#pragma code_seg(".text$0040CE80")
void cSC4AdviceSubject::SetData2(uint32_t value)
{
	mData2 = value;
}

#pragma code_seg(".text$0040CE90")
bool cSC4AdviceSubject::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x6A26D050:
		*outPtr = static_cast<cISC4AdviceSubject *>(this);
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return cRZUnknown::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$0040CF10")
cIGZUnknown *cSC4AdviceSubject::GetObject()
{
	return mObject;
}

#pragma code_seg(".text$0040CF20")
bool cSC4AdviceSubject::Write(cIGZOStream &out)
{
	out.SetUint16(4);
	bool has = mHasLocation != 0;
	out.SetSint8(has);
	if (has)
	{
		out.SetFloat32(mX);
		out.SetFloat32(mZ);
	}
	out.SetUint32(mData1);
	out.SetUint32(mData2);
	WriteObjectRef(&out, mObject);
	return !out.GetError();
}

#pragma code_seg(".text$0040CFA0")
bool cSC4AdviceSubject::Read(cIGZIStream &in)
{
	uint16_t version;
	in.GetUint16(version);
	if (version != 4)
		return false;
	int8_t flag;
	in.GetSint8(flag);
	mHasLocation = flag != 0;
	if (flag)
	{
		in.GetFloat32(mX);
		in.GetFloat32(mZ);
	}
	in.GetUint32(mData1);
	in.GetUint32(mData2);
	cIGZUnknown *old = mObject.p;
	if (old)
	{
		mObject.p = 0;
		old->Release();
	}
	ReadObjectRef(&in, 1, &mObject.p, 0);
	return !in.GetError();
}

#pragma code_seg(".text$0040D110")
void cSC4AdviceSubject::SetLocation(float x, float z)
{
	mX = x;
	mZ = z;
	mHasLocation = true;
	ClampLocation();
}

#pragma code_seg(".text$0040D130")
bool cSC4AdviceSubject::SetObject(cIGZUnknown *object)
{
	mObject = cRZAutoRefCount<cIGZUnknown>(object);
	return true;
}

#pragma code_seg(".text$0040D270")
cISC4AdviceSubject *CreateAdviceSubject()
{
	return new cSC4AdviceSubject;
}

#pragma code_seg(".text$0040D180")
bool cSC4AdviceSubject::Clone(cISC4AdviceSubject **out)
{
	cRZAutoRefCount<cISC4AdviceSubject> copy(new cSC4AdviceSubject);
	if (HasLocation())
		copy->SetLocation(GetLocationX(), GetLocationZ());
	copy->SetObject(GetObject());
	copy->SetData1(GetData1());
	copy->SetData2(GetData2());
	if (out)
	{
		*out = copy;
		copy->AddRef();
		return true;
	}
	return false;
}

#pragma code_seg()
