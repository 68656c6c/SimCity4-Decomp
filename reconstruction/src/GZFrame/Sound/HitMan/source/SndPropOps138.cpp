// flags: o1
// Property store helpers of the sound framework (names inferred): functions
// that copy and rescale property values between two property stores (the
// 0xFD584467 interface, vtable slot 3 = SetRegisterVal, 4 = GetRegisterVal).
#include "gzcom.h"

class cIPropertyStoreF138 : public cIGZUnknown
{
public:
	virtual bool SetRegisterVal(uint32_t id, uint32_t value, bool quiet) = 0;   // +0x0C
	virtual uint32_t GetRegisterVal(uint32_t id) = 0;                        // +0x10
};

// the service whose slot +0x7C reads a configuration value
class cIServiceF138 : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0;
	virtual void U07() = 0; virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0;
	virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0;
	virtual void U15() = 0; virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0;
	virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0;
	virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0;
	virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; virtual void U30() = 0;
	virtual int GetConfig(uint32_t id) = 0;   // +0x7C
};
cIServiceF138 *RZGetServiceF138();   // 0x00913CF6

struct cPropOpsF138
{
	bool UpdateVolPan(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst);   // 0x00944088
	bool ConfigureChannel(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst);   // 0x00944117
	bool CopyAll(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst);     // 0x009441E3
	bool CopyChild(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst);   // 0x00944351
};

#pragma code_seg(".text$00944088")
bool cPropOpsF138::UpdateVolPan(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst)
{
	uint32_t a = src->GetRegisterVal(0x16);
	int32_t w = src->GetRegisterVal(0x15);
	int32_t v = (int32_t)src->GetRegisterVal(0x14) * w / 0x400;
	int32_t limit = RZGetServiceF138()->GetConfig(0xFFAE9DDB);
	if (limit && (int32_t)src->GetRegisterVal(0xFFAE9DDB) < limit)
		v /= 2;
	dst->SetRegisterVal(0x16, a, true);
	dst->SetRegisterVal(0x15, v, false);
	return true;
}

#pragma code_seg(".text$00944117")
bool cPropOpsF138::ConfigureChannel(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst)
{
	dst->SetRegisterVal(0x13, src->GetRegisterVal(0x13), true);
	dst->SetRegisterVal(0x19, src->GetRegisterVal(0x19), true);
	dst->SetRegisterVal(0x1A, src->GetRegisterVal(0x1A), true);
	dst->SetRegisterVal(0x1B, src->GetRegisterVal(0x1B), true);
	dst->SetRegisterVal(0x23, src->GetRegisterVal(0x23), true);
	dst->SetRegisterVal(0x24, src->GetRegisterVal(0x24), true);
	dst->SetRegisterVal(0x25, src->GetRegisterVal(0x25), true);
	dst->SetRegisterVal(0x26, src->GetRegisterVal(0x26), true);
	dst->SetRegisterVal(0x33, src->GetRegisterVal(0x33), true);
	return true;
}

#pragma code_seg(".text$009441E3")
bool cPropOpsF138::CopyAll(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst)
{
	if (dst == src)
		return false;
	dst->SetRegisterVal(0x20, src->GetRegisterVal(0x20), true);
	dst->SetRegisterVal(0x21, src->GetRegisterVal(0x21), true);
	dst->SetRegisterVal(0x22, src->GetRegisterVal(0x22), true);
	dst->SetRegisterVal(0x40, src->GetRegisterVal(0x40), true);
	dst->SetRegisterVal(0x41, src->GetRegisterVal(0x41), true);
	dst->SetRegisterVal(0x42, src->GetRegisterVal(0x42), true);
	if (src->GetRegisterVal(0x1F) && src->GetRegisterVal(0x1F))
	{
		dst->SetRegisterVal(0x1E, src->GetRegisterVal(0x1E), true);
		dst->SetRegisterVal(0x1F, src->GetRegisterVal(0x1F), true);
	}
	else
	{
		int32_t t = src->GetRegisterVal(0x38);
		if (!t)
			t = 4;
		dst->SetRegisterVal(0x1E, t, true);
		dst->SetRegisterVal(0x1F, t * 500, true);
	}
	int32_t w = src->GetRegisterVal(0x15);
	int32_t v = (int32_t)src->GetRegisterVal(0x14) * w / 0x400;
	int32_t limit = RZGetServiceF138()->GetConfig(0xFFAE9DDB);
	if (limit && (int32_t)src->GetRegisterVal(0xFFAE9DDB) < limit)
		v /= 2;
	return dst->SetRegisterVal(0x15, v, false);
}

#pragma code_seg(".text$00944351")
bool cPropOpsF138::CopyChild(cIPropertyStoreF138 *src, cIPropertyStoreF138 *dst)
{
	dst->SetRegisterVal(0x1C, 1, true);
	{
		uint32_t v = src->GetRegisterVal(0x1D);
		dst->SetRegisterVal(0x1D, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x13);
		dst->SetRegisterVal(0x13, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x19);
		dst->SetRegisterVal(0x19, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x1A);
		dst->SetRegisterVal(0x1A, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x1B);
		dst->SetRegisterVal(0x1B, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x23);
		dst->SetRegisterVal(0x23, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x24);
		dst->SetRegisterVal(0x24, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x25);
		dst->SetRegisterVal(0x25, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x26);
		dst->SetRegisterVal(0x26, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x33);
		dst->SetRegisterVal(0x33, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x1E);
		dst->SetRegisterVal(0x1E, v, true);
	}
	{
		uint32_t v = src->GetRegisterVal(0x1F);
		dst->SetRegisterVal(0x1F, v, true);
	}
	return true;
}
#pragma code_seg()
